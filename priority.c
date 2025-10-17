#include <stdio.h>

int main() {
    int i, j, n, temp, sum = 0;
    int bt[20], tt[20], wt[20], p[20], priority[20];
    float wt_avg = 0, tt_avg = 0;

    printf("\nEnter the number of Processes (Max 20): ");
    scanf("%d", &n);

    printf("\nEnter the Burst Time and Priority of each process:\n");
    for (i = 0; i < n; i++) {
        p[i] = i + 1;
        printf("P%d (Burst Time, Priority): ", i + 1);
        scanf("%d %d", &bt[i], &priority[i]);
    }

   
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (priority[j] > priority[j + 1]) {
               
                temp = priority[j];
                priority[j] = priority[j + 1];
                priority[j + 1] = temp;

                
                temp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = temp;

                
                temp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = temp;
            }
        }
    }

        for (i = 0; i < n; i++) {
        sum += bt[i];
        tt[i] = sum;
        wt[i] = tt[i] - bt[i];
        wt_avg += wt[i];
        tt_avg += tt[i];
    }

    wt_avg /= n;
    tt_avg /= n;

    
    printf("\nProcess\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\t\t%d\n", p[i], bt[i], priority[i], wt[i], tt[i]);
    }

    printf("\nAverage Waiting Time: %.2f ms", wt_avg);
    printf("\nAverage Turnaround Time: %.2f ms\n", tt_avg);

    return 0;
}
