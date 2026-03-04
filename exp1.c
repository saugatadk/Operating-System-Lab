// To write  a program for implementing process management using the following system calls of UNIX operating  system: fork, exec, getpid, wait, exit. 

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>

int main(int arc, char* ar[]) {
    int pid;
    char s[100];
    pid = fork();
    if (pid < 0){
        printf("error");
        exit(1);
    }
    else if (pid > 0) {
        wait(NULL);
        printf("\n\nParent Process\n");
        printf("Parent Process ID: %d\n", getpid());
        printf("Executing 'cat %s'...\n\n", ar[1]);
        execlp("cat", "cat", ar[1], (char*)0);
        perror("can't execute cat");
    } else {
        printf("\nChild Process\n");
        printf("Child Process ID: %d\n", getpid());
        printf("Child Process Parent ID: %d\n", getppid());
        printf("Executing '%s'...\n\n", ar[2]);
        execvp(ar[2], &ar[2]);
        perror("can't execute command");
    }
    return 0;
}

// Compile and Run: gcc exp1.c -o exp1 && ./exp1 testfile.txt ls

// Output:
// Child Process
// Child Process ID: 169620
// Child Process Parent ID: 169619
// Executing 'ls'...

// destfile.txt  exp1  exp1.c  exp2  exp2.c  exp3  exp3.c  exp4  exp4.c  exp5  exp5.c  sourcefile.txt  testfile.txt


// Parent Process
// Parent Process ID: 169619
// Executing 'cat testfile.txt'...

// Test content for exp1