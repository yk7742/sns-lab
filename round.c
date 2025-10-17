#include <stdio.h>

int main() {
    int i, n, qt, temp;
    int at[20], bt[20], bt_cp[20], wt[20], tt[20], p[20];
    int gt[100], time[100] = {0};
    int completed = 0, l = 0, k = 1, current_time = 0;
    float wt_avg = 0, tt_avg = 0;

    printf("\nEnter the number of processes (Max 20): ");
    scanf("%d", &n);

    printf("\nEnter the Arrival Time and Burst Time of each process:\n");
    for (i = 0; i < n; i++) {
        p[i] = i + 1;
        printf("P%d (Arrival Burst): ", i + 1);
        scanf("%d %d", &at[i], &bt[i]);
        bt_cp[i] = bt[i];
        wt[i] = 0;
        tt[i] = 0;
    }

    printf("\nEnter the Time Slice (Quantum): ");
    scanf("%d", &qt);

    while (completed != n) {
        int all_idle = 1;
        for (i = 0; i < n; i++) {
            if (bt_cp[i] > 0 && at[i] <= current_time) {
                all_idle = 0;

                if (bt_cp[i] > qt) {
                    bt_cp[i] -= qt;
                    current_time += qt;
                } else {
                    current_time += bt_cp[i];
                    bt_cp[i] = 0;
                    tt[i] = current_time - at[i]; // turnaround time when process finishes
                    completed++;
                }

                gt[l++] = p[i];
                time[k++] = current_time;
            }
        }
        // If no process has arrived, increment time (CPU idle)
        if (all_idle)
            current_time++;
    }

    // Calculate Waiting and Average Times
    for (i = 0; i < n; i++) {
        wt[i] = tt[i] - bt[i];
        wt_avg += wt[i];
        tt_avg += tt[i];
    }

    wt_avg /= n;
    tt_avg /= n;

    // Print results
    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\n", p[i], at[i], bt[i], wt[i], tt[i]);
    }

    printf("\nAverage Waiting Time: %.2f ms", wt_avg);
    printf("\nAverage Turnaround Time: %.2f ms\n", tt_avg);

    // Print Gantt Chart
    printf("\nGantt Chart:\n|");
    for (i = 0; i < l; i++) {
        printf(" P%d |", gt[i]);
    }
    printf("\n0");
    for (i = 1; i < k; i++) {
        printf("   %d", time[i]);
    }
    printf("\n");

    return 0;
}
