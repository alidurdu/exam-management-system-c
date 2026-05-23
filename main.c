#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TASKS 6

typedef struct Candidate {

    int candidateId;

    int scores[TASKS];

    char justifications[TASKS][100];

    int finalScore;

    char grade;

    struct Candidate *next;

    struct Candidate *prev;

} Candidate;

Candidate *head = NULL;
Candidate *tail = NULL;


/*
    Calculate final score
*/

int calculateFinalScore(Candidate *c) {

    int sum = 0;

    for(int i = 0; i < TASKS; i++) {

        sum += c->scores[i];
    }

    return sum;
}


/*
    Calculate grade
*/

char calculateGrade(int score) {

    if(score >= 90) return 'A';

    else if(score >= 80) return 'B';

    else if(score >= 70) return 'C';

    else if(score >= 60) return 'D';

    return 'F';
}


/*
    Add candidate
*/

void addCandidate() {

    Candidate *newCandidate = malloc(sizeof(Candidate));

    if(newCandidate == NULL) {

        printf("Memory allocation failed\n");

        return;
    }

    printf("Enter candidate ID: ");

    scanf("%d", &newCandidate->candidateId);

    for(int i = 0; i < TASKS; i++) {

        newCandidate->scores[i] = 0;

        strcpy(newCandidate->justifications[i], "Not graded");
    }

    newCandidate->finalScore = 0;

    newCandidate->grade = 'F';

    newCandidate->next = NULL;

    newCandidate->prev = tail;

    if(head == NULL) {

        head = newCandidate;

        tail = newCandidate;
    }

    else {

        tail->next = newCandidate;

        tail = newCandidate;
    }

    printf("Candidate added successfully\n");
}


/*
    Grade candidate
*/

void gradeCandidate() {

    int id;

    printf("Enter candidate ID: ");

    scanf("%d", &id);

    Candidate *current = head;

    while(current != NULL) {

        if(current->candidateId == id) {

            for(int i = 0; i < TASKS; i++) {

                printf("Enter score for task %d: ", i + 1);

                scanf("%d", &current->scores[i]);

                printf("Enter justification: ");

                scanf(" %[^\n]", current->justifications[i]);
            }

            current->finalScore = calculateFinalScore(current);

            current->grade = calculateGrade(current->finalScore);

            printf("Candidate graded successfully\n");

            return;
        }

        current = current->next;
    }

    printf("Candidate not found\n");
}


/*
    Print all candidates
*/

void printCandidates() {

    Candidate *current = head;

    while(current != NULL) {

        printf("\nCandidate ID: %d\n", current->candidateId);

        printf("Final Score: %d\n", current->finalScore);

        printf("Grade: %c\n", current->grade);

        current = current->next;
    }
}


/*
    Print by grade
*/

void printByGrade() {

    char grade;

    printf("Enter grade: ");

    scanf(" %c", &grade);

    Candidate *current = head;

    while(current != NULL) {

        if(current->grade == grade) {

            printf("Candidate ID: %d\n", current->candidateId);
        }

        current = current->next;
    }
}


/*
    Print ungraded candidates
*/

void printUngraded() {

    Candidate *current = head;

    while(current != NULL) {

        if(current->finalScore == 0) {

            printf("Ungraded candidate: %d\n", current->candidateId);
        }

        current = current->next;
    }
}


/*
    Print candidate details
*/

void printCandidateDetails() {

    int id;

    printf("Enter candidate ID: ");

    scanf("%d", &id);

    Candidate *current = head;

    while(current != NULL) {

        if(current->candidateId == id) {

            printf("\nCandidate ID: %d\n", current->candidateId);

            for(int i = 0; i < TASKS; i++) {

                printf("Task %d Score: %d\n", i + 1, current->scores[i]);

                printf("Justification: %s\n", current->justifications[i]);
            }

            printf("Final Score: %d\n", current->finalScore);

            printf("Grade: %c\n", current->grade);

            return;
        }

        current = current->next;
    }

    printf("Candidate not found\n");
}


/*
    Free memory
*/

void freeMemory() {

    Candidate *current = head;

    while(current != NULL) {

        Candidate *temp = current;

        current = current->next;

        free(temp);
    }
}


/*
    Main menu
*/

int main() {

    int choice;

    do {

        printf("\n===== EXAM SYSTEM =====\n");

        printf("1. Add candidate\n");

        printf("2. Grade candidate\n");

        printf("3. Print all candidates\n");

        printf("4. Print by grade\n");

        printf("5. Print ungraded candidates\n");

        printf("6. Print candidate details\n");

        printf("0. Exit\n");

        printf("Enter choice: ");

        scanf("%d", &choice);

        switch(choice) {

            case 1:

                addCandidate();

                break;

            case 2:

                gradeCandidate();

                break;

            case 3:

                printCandidates();

                break;

            case 4:

                printByGrade();

                break;

            case 5:

                printUngraded();

                break;

            case 6:

                printCandidateDetails();

                break;

            case 0:

                printf("Exiting...\n");

                break;

            default:

                printf("Invalid choice\n");
        }

    } while(choice != 0);

    freeMemory();

    return 0;
}