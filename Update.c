#include "header.h"
#include <string.h>
#include <stdlib.h>

int Update_Database(hash_t hashtable[],char *filename){
    if(strstr(filename,".txt")!=NULL){
        FILE *fp=fopen(filename,"r");
        if(fp==NULL){
            return FAILURE;
        }
        Clear_Hash_Table(hashtable,27);
        char str[4096];
        while(fgets(str,sizeof(str),fp)!=NULL){
            int len=strlen(str);
            if(len>0 && str[len-1]=='\n'){
                str[--len]='\0';
            }
            if(len > 0 && str[len-1] == '\r'){
                str[--len]='\0';
            }
            if(len<2 || str[0]!='#' || str[len-1]!='#'){
                printf("ERROR: Invalid file format\n");
                fclose(fp);
                return FAILURE;
            }
            str[len-1]='\0';
            char *token=strtok(str + 1,",");
            while(token!=NULL){
                int index=atoi(token);
                if(index<0 || index>=27){
                    fclose(fp);
                    return FAILURE;
                }
                token=strtok(NULL,",");
                if(token==NULL){
                    fclose(fp);
                    return FAILURE;
                }
                main_t *main=malloc(sizeof(main_t));
                if(main==NULL){
                    fclose(fp);
                    return FAILURE;
                }
                strcpy(main->word,token);
                token=strtok(NULL,",");
                if(token==NULL){
                    free(main);
                    fclose(fp);
                    return FAILURE;
                }
                main->file_count=atoi(token);
                main->sub_link=NULL;
                main->next_main_link=NULL;
                sub_t *s_tail=NULL;
                for(int i=0;i<main->file_count;i++){
                    token=strtok(NULL,",");
                    if(token==NULL){
                        fclose(fp);
                        return FAILURE;
                    }
                    sub_t *sub=malloc(sizeof(sub_t));
                    if(sub==NULL){
                        fclose(fp);
                        return FAILURE;
                    }
                    strcpy(sub->file_name,token);
                    token=strtok(NULL,",");
                    if(token==NULL){
                        free(sub);
                        fclose(fp);
                        return FAILURE;
                    }
                    sub->word_count=atoi(token);
                    sub->next_sub_link=NULL;
                    if(main->sub_link==NULL){
                        main->sub_link=s_tail=sub;
                    }else{
                        s_tail->next_sub_link=sub;
                        s_tail=sub;
                    }
                }
                if(hashtable[index].main_node_link==NULL){
                    hashtable[index].main_node_link=main;
                }else{
                    main_t *temp=hashtable[index].main_node_link;
                    while(temp->next_main_link!=NULL){
                        temp=temp->next_main_link;
                    }
                    temp->next_main_link=main;
                }
                token=strtok(NULL,",");
            }
        }
        fclose(fp);
        return SUCCESS;
    }else
    {
        printf("ERROR: File is not in .txt format.\n");
        return FAILURE;
    }
}
