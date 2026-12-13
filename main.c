#include<stdio.h>
#include<stdlib.h>
#include<string.h>
FILE *item = NULL;
FILE *feed = NULL;
void feed(){

}
void add(char food[],float p){
    item = fopen("menu.csv","a");
    if(item == NULL){
        printf("File not found!");
        exit(1);
    }
    fseek(item,0,SEEK_END);
    if(ftell(item)==0){
        fprintf(item,"Name,Prize\n");
    }
    fprintf(item,"%s,%.02f\n",food,p);
    fclose(item);
}
void show(){
    
    printf("Program started...\n");
    char line[1024];
    int row = 0;
    item = fopen("menu.csv","r");
    if(item == NULL){
        printf("File not found!");
        exit(1);
    }

    while(fgets(line,sizeof(line),item)!=NULL){
        line[strcspn(line,"\r\n")] ='\0';
        if (strlen(line) == 0) {
            continue;
        }
        char *food= strtok(line,",");
        char *p_str= strtok(NULL,",");
        
        if(food != NULL && p_str !=NULL ){
            if(row==0){
                printf("%s %s\n",food,p_str);
                printf("--------------------------------------------------------------\n");
            }else{
                float p = atof(p_str);
                printf("%s %.02f\n",food,p);
            }
        }
        row++;
    }
    fclose(item);
}
void main(){
    char food[100];
    float p;
    int n=1,i;
    printf("Admin(1) or Menu(2):\n");
    scanf("%d",&i);
    if(i==1){
        do{
            printf("Do u want to add a item?(0/1)\n");
            scanf("%d",&n);
            if(n==1){
            printf("Enter food name:");
            int c;
            while((c=getchar())!='\n' && c!=EOF);
            fgets(food,sizeof(food),stdin);
            food[strcspn(food, "\n")] = '\0';
            printf("Enter prize:");
            scanf("%f",&p);
            add(food,p);
        }
        }while(n==1);
        show(); 
    }else{
        show();
    }
}   