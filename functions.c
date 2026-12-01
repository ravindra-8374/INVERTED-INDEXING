#include"header.h"
#include<string.h>
#include<stdlib.h>

void Create_hashtable(hash_t arr[],int size){
    for(int i=0;i<size;i++){
        arr[i].index=i;
        arr[i].main_node_link=NULL;
    }
}


int Insert_at_last(char filename[],Dlist **head,Dlist **tail){
    if(*head==NULL && *tail==NULL){
        Dlist *new=malloc(sizeof(Dlist));
        if(new==NULL){
            printf("Error : Memory is not allocated.\n");
            return FAILURE;
        }
        new->prev=new->next=NULL;
        strcpy(new->file_name,filename);
        *head=*tail=new;
        return SUCCESS;
    }else{
        Dlist *temp=*head;
        while(temp!=NULL){
            if(strcmp(filename,(temp->file_name))==0){
                return FAILURE;
            }
            temp=temp->next;
        }
        Dlist *new=malloc(sizeof(Dlist));
        if(new==NULL){
            printf("Error : Memory is not allocated.\n");
            return FAILURE;
        }
        new->prev=*tail;
        strcpy(new->file_name,filename);
        new->next=NULL;
        (*tail)->next=new;
        *tail=new;
    }
    return SUCCESS;
}

int Storing_Data_Into_File(char *filename,hash_t *hash_table){
    FILE *fp=fopen(filename,"w");
    if(fp==NULL){
        printf("ERROR: Unable to open file.\n");
        return FAILURE;
    }
    for(int i=0;i<27;i++){
        if(hash_table[i].main_node_link==NULL){
            continue;
        }
        fprintf(fp,"#");
        if(hash_table[i].main_node_link!=NULL){
            main_t *m_temp=hash_table[i].main_node_link;
            while(m_temp!=NULL){
                fprintf(fp,"%d,%s,%d,",i,m_temp->word,m_temp->file_count);
                sub_t *s_temp=m_temp->sub_link;
                while(s_temp!=NULL){
                    fprintf(fp,"%s,%d,",s_temp->file_name,s_temp->word_count);
                    s_temp=s_temp->next_sub_link;
                }
        
                m_temp=m_temp->next_main_link;
            }
        }
        fprintf(fp,"#\n");
    }
    fclose(fp);
    return SUCCESS;
}

void Clear_Hash_Table(hash_t hashtable[],int size){
    for(int i=0;i<size;i++){
        main_t *temp=hashtable[i].main_node_link;
        while(temp!=NULL){
            sub_t *sub_temp=temp->sub_link;
            while(sub_temp!=NULL){
                sub_t *sub_del=sub_temp;
                sub_temp=sub_temp->next_sub_link;
                free(sub_del);
            }
            main_t *main_del=temp;
            temp=temp->next_main_link;
            free(main_del);
        }
        hashtable[i].main_node_link=NULL;
        hashtable[i].index=i;
    }
}