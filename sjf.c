#include <stdio.h>

void sjf(int n, int AT[], int BT[]);
void printGanttChart(int order[], int CT[], int n);

int main() {
    int n;
    int AT[10], BT[10];
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    for (int i = 0; i < n; i++) {
        printf("Enter the arrival time of process %d: ", i + 1);
        scanf("%d", &AT[i]);
        printf("Enter the burst time of process %d: ", i + 1);
        scanf("%d", &BT[i]);
    }

    printf("\n--- SJF (Non-Preemptive) Scheduling ---\n");
    sjf(n, AT, BT);
    return 0;
}

void sjf(int n, int AT[], int BT[]) {
    int CT[10], TAT[10], WT[10], order[10];
    int completed[10] = {0};
    int totalTAT = 0, totalWT = 0;
    float avgTAT, avgWT;

    int time = 0, completedCount = 0;

    while (completedCount < n) {
        int idx = -1, minBT = 9999;

        // Find process with minimum burst time among arrived ones
        for (int i = 0; i < n; i++) {
            if (AT[i] <= time && !completed[i] && BT[i] < minBT) {
                minBT = BT[i];
                idx = i;
            }
        }

        if (idx == -1) {
            time++; // CPU idle
        } else {
            time += BT[idx];
            CT[idx] = time;
            TAT[idx] = CT[idx] - AT[idx];
            WT[idx] = TAT[idx] - BT[idx];
            totalTAT += TAT[idx];
            totalWT += WT[idx];
            completed[idx] = 1;
            order[completedCount] = idx; // Track execution order
            completedCount++;
        }
    }

    avgTAT = (float)totalTAT / n;
    avgWT = (float)totalWT / n;

    printf("\nProcess\tAT\tBT\tCT\tTAT\tWT\n");
    for (int i = 0; i < n; i++)
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n", i + 1, AT[i], BT[i], CT[i], TAT[i], WT[i]);

    printf("\nAverage Turn Around Time: %.2f\n", avgTAT);
    printf("Average Waiting Time: %.2f\n", avgWT);

    printGanttChart(order, CT, n);
}

void printGanttChart(int order[], int CT[], int n) {
    printf("\nGantt Chart:\n|");
    for (int i = 0; i < n; i++)
        printf(" P%d |", order[i] + 1);
    printf("\n0");

    for (int i = 0; i < n; i++)
        printf("   %d", CT[order[i]]);
    printf("\n");
}
