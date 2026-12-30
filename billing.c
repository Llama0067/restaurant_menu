#include <stdio.h>
#include <stdlib.h>
#include<string.h>
FILE *menu = NULL;
FILE *rec = NULL;
FILE *recf = NULL;
void order(int x){
    menu = fopen("menu.csv","r");
    rec = fopen("rec.txt","a");
    if(menu == NULL || rec==NULL){
        printf("Menu not present.");
        exit(1);
    }
    char line[1024];
    char linecpy[1024];
    int i=0;
    while(fgets(line,sizeof(line),menu)!=NULL){
            if(i==x){
                fputs(line,rec);
                break;
            }
            i++;
    }
    fclose(menu);
    fclose(rec);
    printf("Successfully Executed!");
}
void cpy_rec(){
    rec = fopen("rec.txt","r");
    recf = fopen("recf.txt","w");
    if(recf == NULL || rec==NULL){
        printf("File not present.");
        exit(1);
    }
    char ch[1024];
    while(fgets(ch,sizeof(ch),rec)!=NULL){
        fputs(ch,recf);
    }
    fclose(rec);
    fclose(recf);
}
void reset_rec(){
    rec = fopen("rec.txt","w");
    if(rec==NULL){
        printf("File not found.\n");
        exit(1);
    }
    fclose(rec);
    remove("rec.txt");
}