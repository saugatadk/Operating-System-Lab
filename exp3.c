// Write a program for implementing the  FCFS Scheduling algorithm 

#include <stdio.h>
#include <string.h>

int main() {
    float avgwt, avgtt;
    char pname[10][10], c[10][10];
    int wt[10], tt[10], bt[10], at[10], t, q, i, n, sum = 0, sbt = 0, j;
    
    printf("\n Enter the number of processes: ");
    scanf("%d", &n);
    printf("\n Enter the NAME , BURST TIME and ARRIVAL TIME of the process");
    
    for (i = 0; i < n; i++) {
        printf("\n NAME : ");
        scanf("%s", pname[i]);
        printf("\n BURST TIME : ");
        scanf("%d", &bt[i]);
        printf("\n ARRIVAL TIME : ");
        scanf("%d", &at[i]);
    }
    
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            if (at[i] > at[j]) {
                t = at[i];
                at[i] = at[j];
                at[j] = t;
                
                q = bt[i];
                bt[i] = bt[j];
                bt[j] = q;
                
                strcpy(c[i], pname[i]);
                strcpy(pname[i], pname[j]);
                strcpy(pname[j], c[i]);
            }
        }
    }
    
    int current_time = 0;
    for (i = 0; i < n; i++) {
        if (current_time < at[i]) {
            current_time = at[i];
        }
        
        wt[i] = current_time - at[i];
        tt[i] = wt[i] + bt[i];
        current_time += bt[i];
        
        sum = sum + wt[i];
        sbt = sbt + tt[i];
    }
    
    avgwt = (float)sum / n;
    avgtt = (float)sbt / n;
    
    printf("\n Average waiting time = %f", avgwt);
    printf("\n Average turn-around time = %f", avgtt);
    printf("\n GANTT CHART\n");
    
    for (i = 0; i < n; i++) {
        printf("|\t%s\t", pname[i]);
    }
    printf("|\n");
    
    current_time = 0;
    for (i = 0; i < n; i++) {
        if (current_time < at[i]) {
            current_time = at[i];
        }
        printf("%d\t\t", current_time);
        current_time += bt[i];
    }
    printf("%d\n", current_time);
    
    return 0;
}


// Output:
//  Enter the number of processes: 4

//  Enter the NAME , BURST TIME and ARRIVAL TIME of the process
//  NAME : P1
//  BURST TIME : 4
//  ARRIVAL TIME : 0

//  NAME : P2
//  BURST TIME : 9
//  ARRIVAL TIME : 2

//  NAME : P3
//  BURST TIME : 8
//  ARRIVAL TIME : 4

//  NAME : P4
//  BURST TIME : 3
//  ARRIVAL TIME : 3
//  Average waiting time = 6.000000
//  Average turn-around time = 12.000000
//  GANTT CHART
// |       P1      |       P2      |       P4      |       P3      |
// 0               4               13              16              24