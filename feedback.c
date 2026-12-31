#include<stdio.h>
#include<stdlib.h>
#include<string.h>
FILE *fd = NULL;
void text(char ch[]){
    fd=fopen("feedback.txt","a");
    if(fd==NULL){
        printf("Feedback file doesn't exist.");
        exit(1);
    }
    fputs(ch,fd);
    //fprintf(fd,"\n");
    fclose(fd);
    printf("Executed!");
}
