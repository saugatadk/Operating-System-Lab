// Write a program for implement the contiguous file allocation technique.

#include <stdio.h>

int main() {
    int nf, fc[20], mb[100], i, j, k, fb[100], fs[20], mc = 0;
    
    printf("\n CONTIGUOUS FILE ALLOCATION \n");
    printf("\nEnter the number of files: ");
    scanf("%d", &nf);
    for (i = 0; i < nf; i++) {
        printf("\nFile %d:", i + 1);
        printf("\n  Enter the capacity: ");
        scanf("%d", &fc[i]);
        printf("  Enter the starting address: ");
        scanf("%d", &fs[i]);
    }
    
    printf("\n\nALLOCATION RESULTS \n");
    for (i = 0; i < 100; i++) fb[i] = 1;
    for (i = 0; i < nf; i++) {
        j = fs[i];
        {
            if (fb[j] == 1) {
                for (k = j; k < (j + fc[i]); k++) {
                    if (fb[k] == 1) mc++;
                }
                if (mc == fc[i]) {
                    for (k = fs[i]; k < (fs[i] + fc[i]); k++) {
                        fb[k] = 0;
                    }
                    printf("\nFile %d: Allocated in memory blocks %d to %d", i+1, fs[i], fs[i]+fc[i]-1);  
                }
            } else
                printf("\nFile %d: NOT allocated - %d contiguous blocks not available from address %d", i+1, fc[i], fs[i]);  
        }
        mc = 0;
    }
    return 0;
}



// OUTPUT
//  CONTIGUOUS FILE ALLOCATION 

// Enter the number of files: 3

// File 1:
//   Enter the capacity: 21
//   Enter the starting address: 21

// File 2:
//   Enter the capacity: 24
//   Enter the starting address: 36

// File 3:
//   Enter the capacity: 2
//   Enter the starting address: 54


// ALLOCATION RESULTS 

// File 1: Allocated in memory blocks 21 to 41
// File 2: NOT allocated - 24 contiguous blocks not available from address 36
// File 3: Allocated in memory blocks 54 to 55