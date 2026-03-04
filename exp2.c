// Write a program using the I/O system calls of UNIX operating system (open,read, write, etc) 

#include <stdio.h>
#include <sys/stat.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>

int main(int ag, char* arg[]) {
    char buf[100];
    struct stat s;
    int fd1, fd2, n;
    
    fd1 = open(arg[1], 0);
    fd2 = creat(arg[2], 0777);
    stat(arg[2], &s);
    
    if (fd2 == -1) {
        printf("ERROR IN CREATION");
    }
    
    while ((n = read(fd1, buf, sizeof(buf))) > 0) {
        if (write(fd2, buf, n) != n) {
            close(fd1);
            close(fd2);
        }
    }
    
    printf("\t\n UID FOR FILE.......>%d \n FILE ACCESS TIME.....>%s \n FILE MODIFIED TIME........>%s \n FILE I-NODE NUMBER.......>%d \n PERMISSION FOR FILE.....>%o\n\n",
           s.st_uid,
           ctime(&s.st_atime),
           ctime(&s.st_mtime),
           s.st_ino,
           s.st_mode);
    
    close(fd1);
    close(fd2);
    return 0;
}

//Run: gcc exp2.c -o exp2 && ./exp2 sourcefile.txt destfile.txt

// OUTPUT:
//  UID FOR FILE.......>0 
//  FILE ACCESS TIME.....>Wed Mar 04 11:55:34 2026
//  FILE MODIFIED TIME........>Wed Mar 04 11:55:34 2026
//  FILE I-NODE NUMBER.......>0 
//  PERMISSION FOR FILE.....>100666