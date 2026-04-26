#include <stdio.h>

struct Process {
    int pid, at, bt, ct, tat, wt;
};

struct Gantt {
    int pid;    // process id (-1 for idle)
    int start;
    int end;
};

int main() {
    int n;
    printf("Enter number of processes: ");
    scanf("%d", &n);

    struct Process p[n];

   
    for(int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Enter AT and BT for P%d: ", p[i].pid);
        scanf("%d %d", &p[i].at, &p[i].bt);
    }

    
    for(int i = 0; i < n - 1; i++) {
        for(int j = i + 1; j < n; j++) {
            if(p[i].at > p[j].at) {
                struct Process temp = p[i];
                p[i] = p[j];
                p[j] = temp;
            }
        }
    }

    struct Gantt g[2*n]; 
    int g_index = 0;

    int current_time = 0;

   
    for(int i = 0; i < n; i++) {

       
        if(current_time < p[i].at) {
            g[g_index].pid = -1; // idle
            g[g_index].start = current_time;
            g[g_index].end = p[i].at;
            g_index++;

            current_time = p[i].at;
        }

       
        g[g_index].pid = p[i].pid;
        g[g_index].start = current_time;

        p[i].ct = current_time + p[i].bt;

        g[g_index].end = p[i].ct;
        g_index++;

        p[i].tat = p[i].ct - p[i].at;
        p[i].wt = p[i].tat - p[i].bt;

        current_time = p[i].ct;
    }

    printf("\nPID\tAT\tBT\tCT\tTAT\tWT\n");

    float total_tat = 0, total_wt = 0;

    for(int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
               p[i].pid, p[i].at, p[i].bt,
               p[i].ct, p[i].tat, p[i].wt);

        total_tat += p[i].tat;
        total_wt += p[i].wt;
    }

    printf("\nAverage TAT = %.2f", total_tat / n);
    printf("\nAverage WT = %.2f\n", total_wt / n);

    
    printf("\nGantt Chart:\n\n");

   
    for(int i = 0; i < g_index; i++) {
        printf("-------");
    }
    printf("\n|");

    for(int i = 0; i < g_index; i++) {
        if(g[i].pid == -1)
            printf(" Idle |");
        else
            printf(" P%d  |", g[i].pid);
    }

    printf("\n");

  
    for(int i = 0; i < g_index; i++) {
        printf("-------");
    }
    printf("\n");

    
    printf("%d", g[0].start);
    for(int i = 0; i < g_index; i++) {
        printf("      %d", g[i].end);
    }

    printf("\n");

    return 0;
}
