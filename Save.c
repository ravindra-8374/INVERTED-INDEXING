#include "header.h"
#include<string.h>


int Save_Database(hash_t *hashtable,char *filename){
    if(strstr(filename,".txt")!=NULL){
        FILE *fp=fopen(filename,"r");
        if(fp==NULL){
            printf("File is not present.\n");
            return FAILURE;
        }
        if(fseek(fp,0,SEEK_END)==0){
            long size=ftell(fp);
            if(size>0){
                fclose(fp);
                int op;
                printf("File have some content\n");
                printf("Do you want to overwrite:\n1.Yes\n2.No\n");
                printf("Enter the option: ");
                if(scanf("%d",&op)==1){
                    switch(op){
                        case 1:
                            if(Storing_Data_Into_File(filename,hashtable)==SUCCESS){
                                return SUCCESS;
                            }
                            break;
                        case 2:
                            return FAILURE;
                        default:
                            printf("Invalid Input\n");
                    }
                }
            }else{
                if(Storing_Data_Into_File(filename,hashtable)==SUCCESS){
                    return SUCCESS;
                }
            }
        }

    }else{
        printf("File is not in the format of .txt\n");
    }
}