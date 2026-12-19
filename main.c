#include<stdio.h>
#include<stdlib.h>
#include<string.h>
FILE *item = NULL;
//FILE *feed = NULL;
FILE *temp = NULL;
void feed(){

}
void del(char name[]){
    //printf("Opening file!\n");
    temp = fopen("temp.csv","w");
    item = fopen("menu.csv","r");
    if(temp == NULL){
        printf("Temp not found!\n");
        exit(1);
    }
    if(item == NULL){
        printf("Item file not found!\n");
        exit(1);
    }
    char line[1024];
    char linecpy[1024];
    int found = 0;
    //printf("Removing content!\n");
    while(fgets(line,sizeof(line),item)!=NULL){
        strcpy(linecpy,line);
        linecpy[strcspn(linecpy,"\r\n")]='\0';
        char *firstcol = strtok(linecpy,",");
        if(firstcol != NULL && strcmp(firstcol,name)==0){
            found = 1;
            continue;
        }
        fputs(line,temp);
        
    }
    //printf("Clsoing file!\n");
    fclose(item);
    fclose(temp);
    if(found == 1){
        remove("menu.csv");
        rename("temp.csv","menu.csv");
        printf("Deleted!");
    }else{
        remove("temp.csv");
        printf("Not found!");
    }
    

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
    int n=1,i,j,a=1;
    printf("Admin(1) or Menu(0):\n");
    scanf("%d",&i);
    if(i==1){
        do{
        printf("What actions do you want to perform? (Back to menu(0)/Add item(1)/Remove item(2)):\n");
        scanf("%d",&j);
        if(j==1){
            while(n==1){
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
                printf("Do u want to add another item?(0/1)\n");
                scanf("%d",&n);
        }
        }else if(j==2){
            while(a==1){
                
                if(a==1){
                    char removeitem[100];
                    show();
                    printf("What item do u want to remove?\n");
                    scanf(" %99[^\n]", &removeitem);
                    printf("\n");
                    printf("Item to remove: %s\n",removeitem);
                    del(removeitem);
                }
                printf("Do u want to delete another item?(0/1)\n");
                scanf("%d",&a);
            }
        }
        show(); 
    }while(j!=0);
    }else{
        show();
    }
    system("pause");

}   