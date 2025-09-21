#include "inverted_search.h"

Slist *create_node(const char *file)
 {
    Slist *new_node = (Slist *)malloc(sizeof(Slist));
    if (!new_node) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    strcpy(new_node->name, file);
    new_node->link = NULL;
    return new_node;
}

// Function to add a node at the end of the list
void add_node(Slist **head, const char *file)
 {
    Slist *new_node = create_node(file);
    if (!*head) {
        *head = new_node;
        return;
    }
    Slist *temp = *head;
    while (temp->link)
        temp = temp->link;
    temp->link = new_node;
}

// Function to check if a file exists in a list
int exists_in_list(Slist *head, const char *file) 
{
    while (head) {
        if (strcmp(head->name, file) == 0)
            return 1;
        head = head->link;
    }
    return 0;
}

// Function to create a list of unique files and return their count
int updatedd_list(Slist **list1, Slist **list2, Slist **unique_list) 
{
    Slist *temp = *list1;
    while (temp) {
        if (!exists_in_list(*list2, temp->name)) {
            add_node(unique_list, temp->name);
        }
        temp = temp->link;
    }

}
