#ifndef GRADES_H
#define GRADES_H
#include <stdbool.h>

typedef struct GradeEntry {
    char studentId[11];
    char assignmentName[21];
    unsigned short grade;
} GradeEntry;

typedef struct Node {
    GradeEntry entry;
    struct Node *next;
} Node;

// Linked list
Node* createNode(char *id, char *assignment, int grade);
void addToList(Node **head, char *id, char *assignment, int grade);
void removeFromList(Node **head, char *id, char *assignment);
void printList(Node *head);
void stats(Node *head, char *assignment);

// File Functions
void loadFile(Node **head, char *filename);
void saveFile(Node *head, char *filename);
bool file_exists(char *filename);

// Command loop
void commandLoop(Node **head);

#endif
