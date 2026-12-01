#include"header.h"
#include<string.h>


int Validate_arguments(int argc,char *argv[],Dlist **head,Dlist **tail){
    int count=0;
    for(int i=1;argv[i]!=NULL;i++){
        if(strstr(argv[i],".txt")!=NULL){
            FILE *fp=fopen(argv[i],"r");
            if(fp!=NULL){
                if(fseek(fp, 0, SEEK_END)==0){
                    long size=ftell(fp);
                    fclose(fp);
                    if(size>0){
                       if(Insert_at_last(argv[i],head,tail)){
                            count++;
                            printf("Node Created Successfully.\n");
                       }else{
                            printf("%s File is already added.\n",argv[i]);
                       } 
                    }
                }else{
                    printf("%s File is empty\n",argv[i]);
                }
            }else{
                printf("%s File is not present in the directory\n",argv[i]);
            }
        }else{
            printf("%s File is not in .txt format\n",argv[i]);
        }
    }
    if(count==0){
        return FAILURE;
    }else{
        return SUCCESS;
    }
}