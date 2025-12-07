#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0 // Success status code
#define FAILURE -1 // Failure status code


typedef struct sub // Structure definition for sub node (stores file-specific word information)
{
    int word_count;
    char file_name[30];
    struct sub *link;
}Sub_node;

typedef struct main // Structure definition for main node (stores word information)
{
    int file_count;
    char word[30];
    struct sub *slink;
    struct main *mlink;
}main_node;

typedef struct hash // Structure definition for hash table
{
    int index;
    struct main *link;
}Hash_t;

typedef struct file_name // Structure definition for files (store files list)
{
    char file[30];
    struct file_name *link;
}Slist;
/* Function Prototypes */
int insert_at_last(Slist **head, char *file);
int create_database(Slist *head, Hash_t hash_table[]);
void display_database(Hash_t hash[]);
int save_database(Hash_t hash[]);
int search_database(Hash_t hash[]);
int update_database(Hash_t *hash, Slist **head);
int remove_slist_node(Slist **head, const char *name);


#endif