#ifndef INVERTED_H
#define INVERTED_H

#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define SUCCESS 0
#define FAILURE -1

typedef struct file
{
	char *str;
    struct file *link;
}Slist;

typedef struct node
{
    int file_count;
    char word[50];
    struct node1 *sub_link;
    struct node *link;
}main_node;

typedef struct node1
{
    int word_count;
    char filename[50];
    struct node1 *link;
}sub_node;

typedef struct hash
{
    int index;
    main_node *link;
}hash_t;

int print_list(Slist *head);

int read_and_validation(char **argv, Slist **head);

int create_database(Slist **head, hash_t *HT, int size);

int display_database(hash_t *HT, int size);

int save_database(hash_t *HT, int size);

int search_database(hash_t *HT, int size);

int update_database(Slist **head, hash_t *HT, int size);

int sl_delete_element(Slist **head, char* data);

#endif