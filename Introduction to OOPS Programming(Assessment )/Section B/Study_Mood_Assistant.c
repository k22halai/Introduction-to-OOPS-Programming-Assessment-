#include <stdio.h>

int main() {
    int hours;
    printf("Enter hours studied today: ");
    scanf("%d", &hours);

    if (hours >= 8) printf("Masterclass! You are unstoppable.\n");
    else if (hours >= 5) printf("Great work, keep the momentum going!\n");
    else if (hours >= 2) printf("Good effort, but try to push a little more tomorrow.\n");
    else printf("You need to focus! Let's start small.\n");

    return 0;
}