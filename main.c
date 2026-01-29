#include<stdio.h>
#include<stdlib.h>
#include "vote.h"

int main() {
    int choice;

    while (1) {
        printf("-----Voting System-----\n");
        printf("\n1. Add Candidate");
        printf("\n2. Cast Vote");
        printf("\n3. Show Results");
        printf("\n4. Export Results");
        printf("\n5. Exit\n\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: add_candidate(); break;
            case 2: cast_vote(); break;
            case 3: show_results(); break;
            case 4: export_results(); break;
            case 5: exit(0);
            default: printf("\nInvalid choice!\n\n");
        }
    }
}
