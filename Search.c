#include"header.h"
#include<string.h>


int Search_Database(hash_t *hash_table,int size,char *target){ 
    int flag=0,i;
    if(target[0]>='a' && target[0]<='z'){
        i=target[0]-'a';
    }else if(target[0]>='A' && target[0]<='Z'){
        i=target[0]-'A';
    }else{
        i=26;
    }
    if(hash_table[i].main_node_link!=NULL){
        main_t *m_temp=hash_table[i].main_node_link;
        while(m_temp!=NULL){
            if(strcmp(m_temp->word,target)==0){
                flag=1;
                printf("\n===========================================::DATA FOUND::===============================================\n");
                printf("%-15s %-20s %-15s %-20s %-15s\n","Index","Word","File Count","File Name","Word Count");
                printf("===========================================::::::::::==============================================\n");
                printf("%-15d %-20s %-15d",i,m_temp->word,m_temp->file_count);
                sub_t *s_temp=m_temp->sub_link;
                while(s_temp!=NULL){
                    printf(" %-20s %-15d",s_temp->file_name,s_temp->word_count);
                    s_temp=s_temp->next_sub_link;
                }
                printf("\n======================================================================================================\n\n\n");
                break;
                
                
            }else{
                m_temp=m_temp->next_main_link;
            }
        }
    }
    
    if(flag==0){
        return DATA_NOT_FOUND;
    }

    return SUCCESS;
}