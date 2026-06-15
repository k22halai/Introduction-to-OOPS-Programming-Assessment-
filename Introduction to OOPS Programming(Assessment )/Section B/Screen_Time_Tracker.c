#include <stdio.h>

int main() {
    float time[7], total = 0;
    for(int i = 0; i < 7; i++) {
        printf("Enter screen time for day %d: ", i + 1);
        scanf("%f", &time[i]);
        total += time[i];
    }
    float avg = total / 7;
    printf("Total: %.2f hours, Average: %.2f hours\n", total, avg);
    if (avg > 5.0) printf("Warning: Average exceeds healthy limit!\n");
    return 0;
}