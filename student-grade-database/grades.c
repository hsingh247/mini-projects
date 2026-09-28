#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/stat.h>
#include "grades.h"


bool file_exists(char *filename) {
    struct stat buffer;
    return (stat(filename, &buffer) == 0);
}


Node* createNode(char *id, char *assignment, int grade) {  // *var to get value of pointer
    Node *newNode = malloc(sizeof(Node));
    if (newNode == NULL){                                         // malloc failed
        fprintf(stderr, "Memory Allocation Failed\n");
        exit(1);

    }

    strcpy(newNode->entry.studentId, id);  // assign id, assignment, grade to data of node
    strcpy(newNode->entry.assignmentName, assignment);
    newNode->entry.grade = grade;

    newNode->next = NULL; // assign next pointer to null

    return newNode;
}

void addToList(Node **head, char *id, char *assignment, int grade) { // **head 

    Node *newNode = createNode(id, assignment, grade);

    if (*head == NULL) {  // empty list
        *head = newNode;   // set new node to first node
        return;
    }

    Node *temp = *head;   // non-empty list
    while (temp->next != NULL)  // traverse to end of list
        temp = temp->next;

    temp->next = newNode;  // set new node to last node of list
}

void removeFromList(Node **head, char *id, char *assignment) {

    Node *temp = *head;  // var for current node
    Node *prev = NULL;   // var for previous node

    while (temp != NULL) {

        if (strcmp(temp->entry.studentId, id) == 0 &&   // if id and assignment are both equal 
            strcmp(temp->entry.assignmentName, assignment) == 0) {
    
          // temp.id, temp.assignment; values that are traversing through list
          // id, assignment values that are being compared with (from user)


            if (prev == NULL)         // node to remove is first node
                *head = temp->next;
            else                     // node to remove is somewhere else in list
                prev->next = temp->next; 

            free(temp);
            return;
        }

        prev = temp;       // traverse through list
        temp = temp->next;
    }

    printf("Entry does not exist. Please try again.\n");
}

void stats(Node *head, char *assignment) {
    int min = 101;
    int max = -1;
    int count = 0;
    int sum = 0;

    Node *temp = head;  // create temp var

    while (temp != NULL) {

        if (strcmp(temp->entry.assignmentName, assignment) == 0) {  // if assignment found
 
            int g = temp->entry.grade;  // create 

            if (g < min) min = g;  // change minimum grade 
            if (g > max) max = g;  // change maximum grade

            sum += g;
            count++;
        }

        temp = temp->next;
    }

    if (count == 0) {
        printf("No grades for that assignment\n");
        return;
    }

    double mean = (double)sum / count;   // (double)sum to correctly calculate sum as a float, not as an integer

    printf("Grade statistics for %s\n", assignment);
    printf("Min: %d\n", min);
    printf("Max: %d\n", max);
    printf("Mean: %.2f\n", mean);
}

void printList(Node *head) {

    printf("%-10s | %-20s | %s\n", "StudentID", "AssignmentName", "Grade");
    printf("-------------------------------------------\n");

    Node *temp = head;

    while (temp != NULL) {    // print each node

        printf("%-10s | %-20s | %hu\n", 
               temp->entry.studentId,
               temp->entry.assignmentName,
               temp->entry.grade);

        temp = temp->next;
    }
}

void loadFile(Node **head, char *filename) {    // func to open file

    FILE *file = fopen(filename, "r");
    if (file == NULL) {                               // if error opening file
        printf("Failed to open file\n");
        exit(1);
    }


    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, file) != -1) {


        char id[11];
        char assignment[21];
        int grade;

        char *token;

        token = strtok(line, ":");
        if (token == NULL) continue;
        strcpy(id, token);

        token = strtok(NULL, ":");
        if (token == NULL) continue;
        strcpy(assignment, token);

        token = strtok(NULL, ":");
        if (token == NULL) continue;
        grade = atoi(token);

        addToList(head, id, assignment, grade);
    }
    free(line);
    fclose(file);
}

void saveFile(Node *head, char *filename) {   // update file after changes from user

    FILE *file = fopen(filename, "w");

    Node *temp = head;

    while (temp != NULL) {

        fprintf(file, "%s:%s:%hu\n",
                temp->entry.studentId,
                temp->entry.assignmentName,
                temp->entry.grade);

        temp = temp->next;
    }

    fclose(file);
}

void userCommands(Node **head) {  // function for all user commands
      char *line = NULL;
      size_t len = 0;

      while (getline(&line, &len, stdin) != -1) {


        line[strcspn(line, "\n")] = '\0';  // remove newline

        char *command = strtok(line, " ");  // seperate command from line
        if (command == NULL) continue;

        if (strcmp(command, "print") == 0) {  // print command
            printList(*head);
        }

        else if (strcmp(command, "add") == 0){  // add command
            
            char *arguments = strtok(NULL, " ");   // continue tokenizing from same line from user with command removed

            if (arguments == NULL) {                // fix segfault error
                printf("Invalid Argument\n");
                continue;
            }

            char *id = strtok(arguments, ":");
            char *assignment = strtok(NULL, ":");
            char *gradeStr = strtok(NULL, ":");

            if (id && assignment && gradeStr) {  // all arguments exists
                int grade = atoi(gradeStr);
                addToList(head, id, assignment, grade);
            } 
            else {
                printf("Invalid argument\n");
            }
        }
        
        else if (strcmp(command, "remove") == 0) {   // remove command

            char *args = strtok(NULL, " ");
            if (args == NULL) {
                 printf("Invalid Argument\n");
                 continue;
             }
            char *id = strtok(args, ":");
            char *assignment = strtok(NULL, ":");

            if (id && assignment) {       // id and assignment exist
                removeFromList(head, id, assignment);
            } 
            else {
                printf("Invalid argument\n");
            }
        }
        else if (strcmp(command, "stats") == 0) {   // stats command

            char *assignment = strtok(NULL, " ");

            if (assignment) {             // assignment exists
                stats(*head, assignment);
            } 
            else {
                printf("Invalid argument\n");
            }
        }
    }
}    

void freeList(Node *head) {
    Node *temp;

    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

int main(int ac, char **av) {

    if (ac != 2) {
        printf("ERROR: Incorrect Number of Arguments\n");
        return 1;
    }

    if (file_exists(av[1]))
        printf("%s exists\n", av[1]);
    else
        printf("%s does not exist\n", av[1]);

    Node *head = NULL;

    loadFile(&head, av[1]);
    userCommands(&head);
    saveFile(head, av[1]);
    freeList(head);
    return 0;
}


