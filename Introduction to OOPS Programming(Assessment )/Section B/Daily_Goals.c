#include <stdio.h>

int main() {
    FILE *fptr;
    char goal[100];

    // Write Mode
    fptr = fopen("goals.txt", "w");
    printf("Enter today's goal: ");
    fgets(goal, 100, stdin);
    fprintf(fptr, "%s", goal);
    fclose(fptr);

    // Read Mode
    fptr = fopen("goals.txt", "r");
    printf("Your saved goal: ");
    while(fgets(goal, 100, fptr)) printf("%s", goal);
    fclose(fptr);

    return 0;
}