// Write a program for Implement the Producer – Consumer problem using semaphores (using UNIX system calls).

#include <stdio.h>
#include <stdlib.h>


int mutex = 1, full = 0, empty = 3, x = 0;

int main() {
    int n;
    void producer();
    void consumer();
    int wait(int);
    int signal(int);
    printf("\n Producer-Consumer Problem \n");
    printf("1. PRODUCER\n");
    printf("2. CONSUMER\n");
    printf("3. EXIT\n");
    while (1) {
        printf("\nENTER YOUR CHOICE: ");
        scanf("%d", &n);
        switch (n) {
            case 1:
                if ((mutex == 1) && (empty != 0))
                    producer();
                else
                    printf("\n BUFFER IS FULL \n");
                break;
            case 2:
                if ((mutex == 1) && (full != 0))
                    consumer();
                else
                    printf("\n BUFFER IS EMPTY \n");
                break;
            case 3:
                printf("Exit\n");
                exit(0);
                break;
        }
    }
    return 0;
}

int wait(int s) { return (--s); }
int signal(int s) { return (++s); }
void producer() {
    mutex = wait(mutex);
    full = signal(full);
    empty = wait(empty);
    x++;
    printf("\n Producer produces item %d \n", x);
    mutex = signal(mutex);
}
void consumer() {
    mutex = wait(mutex);
    full = wait(full);
    empty = signal(empty);
    printf("\n Consumer consumes item %d \n", x);
    x--;
    mutex = signal(mutex);
}

// OUTPUT:
// ENTER YOUR CHOICE: 1

//  Producer produces item 1 

// ENTER YOUR CHOICE: 1

//  Producer produces item 2 

// ENTER YOUR CHOICE: 2

//  Consumer consumes item 2 

// ENTER YOUR CHOICE: 2

//  Consumer consumes item 1 

// ENTER YOUR CHOICE: 2

//  BUFFER IS EMPTY

// ENTER YOUR CHOICE: 3