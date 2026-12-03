#include <stdio.h>

struct Process {
    int id;
    int burstTime;
    int waitingTime;
    int turnaroundTime;
};

int main() {
    struct Process p[20];
    int n;
    float totalWaiting = 0;
    float totalTurnaround = 0;

    printf("Enter number of processes (1-20): ");
    scanf("%d", &n);

    if (n < 1 || n > 20) {
        printf("Invalid number of processes!\n");
        return 1;
    }

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;

        printf("Enter burst time for P%d: ", i + 1);
        scanf("%d", &p[i].burstTime);

        if (p[i].burstTime <= 0) {
            printf("Burst time must be positive!\n");
            return 1;
        }
    }

    p[0].waitingTime = 0;

    for (int i = 1; i < n; i++) {
        p[i].waitingTime =
            p[i - 1].waitingTime +
            p[i - 1].burstTime;
    }

    for (int i = 0; i < n; i++) {
        p[i].turnaroundTime =
            p[i].waitingTime +
            p[i].burstTime;

        totalWaiting += p[i].waitingTime;
        totalTurnaround += p[i].turnaroundTime;
    }

    printf("\n===== FCFS SCHEDULING RESULTS =====\n");

    printf("\nProcess\tBurst\tWaiting\tTurnaround\n");

    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n",
               p[i].id,
               p[i].burstTime,
               p[i].waitingTime,
               p[i].turnaroundTime);
    }

    printf("\nAverage Waiting Time: %.2f",
           totalWaiting / n);

    printf("\nAverage Turnaround Time: %.2f\n",
           totalTurnaround / n);

    return 0;
}
