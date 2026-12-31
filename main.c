#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include "admin.h"
#include "billing.h"
#include "feedback.h"
//FILE *item = NULL;
//FILE *feed = NULL;
//FILE *temp = NULL;

void bill(){
    int tem=0;
    do{
            show(); 
            printf("What do u want to order (starts from 1):");
            int y;
            scanf("%d",&y);
            order(y);
            cpy_rec();
            printf("Do u want to order again?(0/1)");
            scanf("%d",&tem);
        }while(tem!=0);
        reset_rec();
}
void feed(){
    int i=1;
    while(i!=0){
        printf("Do want to give any feedback?(0/1)\n");
        scanf("%d",&i);
        if(i==0){
            break;
        }
        char line[1024];
        printf("Enter your feedback: ");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        fgets(line,sizeof(line),stdin);
        printf("\n");
        text(line);
        i=0;
    }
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
        bill();
        feed();
    }while(j!=0);
    }else{
        bill();
        feed();
    }
    system("pause");

}   