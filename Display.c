#include"header.h"

void Display_Database(hash_t *hash_table,int size){
    printf("\n===========================================::Display::===============================================\n");
    printf("%-15s %-20s %-15s %-20s %-15s\n","Index","Word","File Count","File Name","Word Count");
    printf("===========================================::::::::::==============================================\n");
    for(int i=0;i<27;i++){
        if(hash_table[i].main_node_link!=NULL){
            main_t *m_temp=hash_table[i].main_node_link;
            while(m_temp!=NULL){
                printf("%-15d %-20s %-15d",i,m_temp->word,m_temp->file_count);
                sub_t *s_temp=m_temp->sub_link;
                while(s_temp!=NULL){
                    printf(" %-20s %-15d",s_temp->file_name,s_temp->word_count);
                    s_temp=s_temp->next_sub_link;
                }
                printf("\n");
                m_temp=m_temp->next_main_link;
            }
        }
    }
    printf("======================================================================================================\n\n\n");
}