#include"header.h"

int main(int argc,char *argv[]){
    hash_t arr[27];
    Create_hashtable(arr,27);

    Dlist *head=NULL,*tail=NULL;

    if(Validate_arguments(argc,argv,&head,&tail)){
        printf("Validation is Successfull.\n");
    }else{
        printf("ERROR : Validation is Failed.\n");
    }
    int op=0;
    do{
        printf("============================================::MENU::================================================\n");
        printf("1.Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.Exit()\n");
        printf("=============================================::::::::================================================\n");
        printf("Enter the Option : ");
        if(scanf("%d",&op)==1){
            switch(op){
                case 1:
                    if(Create_Database(&head,&tail,arr,27)==SUCCESS){
                        printf("INFO : Create Database is Successfully Completed.\n");
                    }
                    break;
                case 2:
                    Display_Database(arr,27);
                    break;
                case 3:
                    char target[MAX_WORD];
                    printf("Enter the word to search : ");
                    scanf("%s",target);
                    if(Search_Database(arr,27,target)==SUCCESS){
                        //printf("Data Found\n");
                    }else{
                        printf("Error : Data not found\n");
                    }
                    break;
                case 4:
                    char file[MAX_FILENAME];
                    printf("Enter the File name : ");
                    scanf("%s",file);
                    if(Save_Database(arr,file)==SUCCESS){
                        printf("INFO: Data Stored Successfully.\n");
                    }
                    break;
                case 5:
                    char filename[10];
                    printf("Enter the filename: ");
                    scanf("%s",filename);
                    if(Update_Database(arr,filename)==SUCCESS){
                        printf("INFO : Update Database is Successfully Completed.\n");
                    }else{
                        printf("EROOR : Update Database is failed.\n");
                    }
                    break;
                case 6:
                    printf("Exiting...\n");
                    break;
                default:
                    printf("Error : Invalid Input.\n");
            }
        }else{
            printf("Error : Invalid Input\n");
        }
    }while(op>0 && op<6);
}

