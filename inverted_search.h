#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include <ctype.h>

#define FAILURE 0
#define SUCCESS 1

typedef struct node
{
    char name[50];
    struct node *link;
}Slist;

typedef struct hash_table
{
    int index;
    struct main_node *link;
}hash_t;

typedef struct main_node
{
    int file_count;
    char word[50];
    struct main_node *main_link;
    struct sub_node *sub_link;
}main_n;

typedef struct sub_node
{
    int word_count;
    char filename[50];
    struct sub_node *sub_link;
}sub_n;



int read_val_cla(int argc,char **argv,Slist **head);
int insert_at_last(Slist **head, char *str);
void print_list(Slist *head);
void create_hash(hash_t *arr);
int create_database(hash_t *arr,Slist *head);
 main_n *create_main_node(char *str);
 sub_n *create_sub_node(char *str);
 Slist *create_node(const char *file);
 void add_node(Slist **head, const char *file);
int updatedd_list(Slist **list1, Slist **list2, Slist **unique_list);
int exists_in_list(Slist *head, const char *file);
int update_database(hash_t *arr,char *backup,Slist **updated_list);
void display_output(hash_t *arr);
void search(hash_t *arr,char *str);
void save(hash_t *arr,char *file);
int myatoi(char *str);
void add_to_list(Slist **updated_list, const char *file_name);
