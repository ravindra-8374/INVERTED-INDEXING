#include"header.h"
#include<string.h>

int Create_Database(Dlist **head, Dlist **tail,hash_t arr[],int size){
    for(int i=0;i<size;i++){
        if(arr[i].main_node_link!=NULL){
            printf("Database already created.\n");
            return FAILURE;
        }
    }
    Dlist *temp=*head;
    char word[MAX_WORD];
    int index;
    int flag=0;
    while(temp!=NULL){
        FILE* fp=fopen(temp->file_name,"r");
        if(fp==NULL){
            printf("Unable to open file\n");
            return FAILURE;
        }
        while(fscanf(fp,"%49s",word)==1){
            flag=0;
            if(word[0]>='a' && word[0]<='z'){
                index=word[0]-'a';
            }else if(word[0]>='A' && word[0]<='Z'){
                index=word[0]-'A';
            }else{
                index=26;
            }
            if(arr[index].main_node_link==NULL){
                main_t *main=malloc(sizeof(main_t));
                sub_t *sub=malloc(sizeof(sub_t));
                if(main==NULL || sub==NULL){
                    free(main);
                    free(sub);
                    fclose(fp);
                    return FAILURE;
                }
                strcpy(main->word,word);
                main->file_count=1;
                main->sub_link=sub;
                main->next_main_link=NULL;
                sub->word_count=1;
                strcpy(sub->file_name,temp->file_name);
                sub->next_sub_link=NULL;
                arr[index].main_node_link=main;
            }else if(arr[index].main_node_link!=NULL){
                main_t *m_temp=arr[index].main_node_link,*m_prev=NULL;
                while(m_temp!=NULL){
                    m_prev=m_temp;
                    if(strcmp(word,m_temp->word)==0){
                        flag=1;
                        //printf("The word is present %s\n",word);
                        sub_t *s_temp=m_temp->sub_link,*s_prev=NULL;
                        while(s_temp!=NULL){
                            s_prev=s_temp;
                            if(strcmp(s_temp->file_name,temp->file_name)==0){
                                (s_temp->word_count)++;
                                break;
                            }
                            s_temp=s_temp->next_sub_link;
                        }
                        if(s_temp==NULL){
                            sub_t *sub=malloc(sizeof(sub_t));
                            sub->word_count=1;
                            strcpy(sub->file_name,temp->file_name);
                            sub->next_sub_link=NULL;
                            s_prev->next_sub_link=sub;
                            (m_temp->file_count)++;

                        }
                    }
                    if(flag==1){
                        break;
                    }
                    m_temp=m_temp->next_main_link;
                }
                if(m_temp==NULL){
                    main_t *main=malloc(sizeof(main_t));
                    sub_t *sub=malloc(sizeof(sub_t));
                    strcpy(main->word,word);
                    main->file_count=1;
                    main->sub_link=sub;
                    main->next_main_link=NULL;
                    sub->word_count=1;
                    strcpy(sub->file_name,temp->file_name);
                    sub->next_sub_link=NULL;
                    m_prev->next_main_link=main;
                }
            }
        }
        fclose(fp);
        temp=temp->next;
    }
    return SUCCESS;

}