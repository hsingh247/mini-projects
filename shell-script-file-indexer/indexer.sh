#!/bin/bash

# Note: used printf in some places since i had issued with newlines

## Check argument

# Incorrect number of directories
if [ $# -ne 1 ]; then 
    echo "Error: Please provide exactly one directory." >&2
    exit 1
fi

# Directory does not exist
if [ ! -d "$1" ];then
    echo "Error: Not a valid directory." >&2
    exit 1
fi

# Normalize Path
ROOT=$(realpath "$1")


## Change formatting
escape_json() {
    name="$1"

    # Replace backslash with double backslash
    name="${name//\\/\\\\}"

    # Replace " with \"
    name="${name//\"/\\\"}"

    # Surround with quotes and print
    printf "\"%s\""  "$name"
}

## Determine the outer directory
compute_outer() {

    current="$1"

    # If at the root directory
    if [ "$current" = "$ROOT" ]; then
        echo "\".\""
        return
    fi

    # Remove the root part from the path
    relative="${current#$ROOT/}"

    depth=0
    temp="$relative"

    # Count how many folders deep we are
    while [[ "$temp" == */* ]]; do
        depth=$((depth + 1))
        temp="${temp#*/}"
    done

    depth=$((depth + 1))

    # Build "../.." string based on depth
    result=".."
    i=1
    while [ $i -lt $depth ]; do
        result="$result/.."
        i=$((i + 1))
    done

    echo "\"$result\""

}


index_directory() {
    dir="$1"

    files=()
    directories=()
    special_files=()
    special_directories=()

    blacklist=()
    special=()

    if [ -f "$dir/_blacklist" ]; then    # checks if blacklist is a regular file that exists in the inputted directory
        while read -r line; do           # reads every line
            blacklist+=("$line")         # adds each line to blacklist
        done < "$dir/_blacklist"         # complete
    fi

    if [ -f "$dir/_special" ]; then
        while read -r line; do           # same as blacklist
            special+=("$line")
        done < "$dir/_special"
    fi

    
    # loop through directory
     for entry in "$dir"/*; do

        # Skip empty directory
        [ ! -e "$entry" ] && continue

        name=$(basename "$entry")

        # Skip control files
        if [ "$name" = "_blacklist" ] || \
           [ "$name" = "_special" ] || \
           [ "$name" = "index.json" ]; then
            continue
        fi

        # CHECK BLACKLIST

        skip=false
        for b in "${blacklist[@]}"; do
            if [ "$name" = "$b" ]; then
                skip=true
            fi
        done


        # if its blacklisted, then skip it
        $skip && continue

        # CHECK SPECIAL

          is_special=false
        for s in "${special[@]}"; do
            if [ "$name" = "$s" ]; then
                is_special=true
            fi
        done

         # CATEGORIZE ENTRY

        # if its a special file, place in special files array, otherwise place in files array
        if [ -f "$entry" ]; then
            if $is_special; then
                special_files+=("$name")
            else
                files+=("$name")
            fi

        # if its a special directory, place in special directory array, otherwise place in directory array
        elif [ -d "$entry" ]; then
            if $is_special; then
                special_directories+=("$name")
            else
                directories+=("$name")
            fi
        fi
    done


    # SORT ARRAYS

    files=($(printf "%s\n" "${files[@]}" | sort))
    directories=($(printf "%s\n" "${directories[@]}" | sort))
    special_files=($(printf "%s\n" "${special_files[@]}" | sort))
    special_directories=($(printf "%s\n" "${special_directories[@]}" | sort))


    # WRITING THE index.json FILE

    {

      echo "{"
      
       # files
        echo -n '  "files": ['
        for i in "${!files[@]}"; do
            [ $i -ne 0 ] && printf ", "
            printf "%s" "$(escape_json "${files[$i]}")"

        done
        echo "],"

        # directories
        echo -n '  "directories": ['
        for i in "${!directories[@]}"; do
            [ $i -ne 0 ] && printf ", "
            printf "%s" "$(escape_json "${directories[$i]}")"
        done
        echo "],"

        # special_files
        echo -n '  "special_files": ['
        for i in "${!special_files[@]}"; do
            [ $i -ne 0 ] && printf ", "
            printf "%s" "$(escape_json "${special_files[$i]}")"
        done
        echo "],"

        # special_directories
        echo -n '  "special_directories": ['
        for i in "${!special_directories[@]}"; do
            [ $i -ne 0 ] && printf ", "
            printf "%s" "$(escape_json "${special_directories[$i]}")"
        done
        echo "],"


        # outer
        echo -n '  "outer":  '
        compute_outer "$dir"
        echo "}"
      } > "$dir/index.json"



      # PROCESS SUBDIRECTORIES

      for sub in "${directories[@]}" "${special_directories[@]}"; do
        index_directory "$dir/$sub"
      done
}



# START

index_directory "$ROOT"

exit 0
