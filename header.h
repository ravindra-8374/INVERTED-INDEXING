#ifndef HEADER_H
#define HEADER_H

#include<stdio.h>
#include<stdlib.h>

#define SUCCESS 1
#define FAILURE 0
#define DATA_NOT_FOUND 2

#define MAX_WORD 50
#define MAX_FILENAME 100

typedef struct sub_node{
    int word_count;
    char file_name[MAX_FILENAME];
    struct sub_node *next_sub_link;
}sub_t;

typedef struct main_node{
    char word[MAX_WORD];
    int file_count;
    struct sub_node *sub_link;
    struct main_node *next_main_link;
}main_t;

typedef struct hash_table{
    int index;
    struct main_node *main_node_link;
}hash_t;

typedef struct Node{
    struct Node *prev;
    char file_name[10];
    struct Node *next;
}Dlist;

void Create_hashtable(hash_t arr[],int size);
int Validate_arguments(int argc,char *argv[],Dlist **head,Dlist **tail);
int Insert_at_last(char filename[],Dlist **head,Dlist **tail);
int Create_Database(Dlist **head, Dlist **tail,hash_t arr[],int size);
void Display_Database(hash_t *hash_table,int size);
int Search_Database(hash_t *arr,int size,char *target);
int Save_Database(hash_t *hashtable,char *filename);
int Storing_Data_Into_File(char *filename,hash_t *hash_table);
void Clear_Hash_Table(hash_t hashtable[],int size);
int Update_Database(hash_t hashtable[],char *filename);

#endif


