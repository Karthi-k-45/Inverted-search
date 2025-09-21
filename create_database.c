#include "inverted_search.h"

int create_database(hash_t *arr, Slist *head) { 
    char word[50];
  
    if (head == NULL) return FAILURE;

    Slist *temp = head;
    while (temp != NULL) {
        FILE *fptr = fopen(temp->name, "r");
        if (fptr == NULL) 
		return FAILURE;

        while (fscanf(fptr, "%s", word) != EOF) 
		{
              int index;
            if((word[0]>=65 && word[0]<=90) || (word[0]>=97 && word[0]<=122))
            {
                if(word[0]>=65 && word[0]<=90)
                word[0] = tolower(word[0]); // Normalize to lowercase
                index = word[0] - 'a';  // Hash index calculation
            }
             else if((word[0]>=48 && word[0]<=57))
             {
                index=26;
             }
             else
             {
                index=27;
             }

            if (arr[index].link == NULL) 
            {
                main_n *mainnode = create_main_node(word);
                arr[index].link = mainnode;
                mainnode->sub_link = create_sub_node(temp->name);
            } 
			else
			 {
                main_n *temp1 = arr[index].link;
                main_n *prev1 = NULL;
                int flag1 = 0;

                while (temp1 != NULL) {
                    if (strcmp(temp1->word, word) == 0) {
                        flag1 = 1;
                        break;
                    }
                    prev1 = temp1;
                    temp1 = temp1->main_link;
                }

                if (flag1==0) {
                    main_n *mainnode = create_main_node(word);
                    prev1->main_link = mainnode;
                    mainnode->sub_link = create_sub_node(temp->name);
                } 
				else 
				{
                    sub_n *temp2 = temp1->sub_link;
                    sub_n *prev2 = NULL;
                    int flag2 = 0;

                    while (temp2 != NULL) {
                        if (strcmp(temp2->filename, temp->name) == 0) {
                            flag2 = 1;
                            break;
                        }
                        prev2 = temp2;
                        temp2 = temp2->sub_link;
                    }

                    if (flag2==0) {
                        sub_n *subnode = create_sub_node(temp->name);
                        prev2->sub_link = subnode;
                        temp1->file_count++;
                    } 
					else 
					{
                        temp2->word_count++;
                    }
                } 
            }
        }
        fclose(fptr);  // Close the file after reading
        temp = temp->link;
    }
    return SUCCESS;
}

main_n *create_main_node(char *str) {
    main_n *mainnode = (main_n *)malloc(sizeof(main_n));
    if (mainnode == NULL) 
	{
        printf("Memory allocation failed for main node\n");
        return NULL;
    }

    strcpy(mainnode->word, str);
    mainnode->file_count = 1;
    mainnode->main_link = NULL;
    mainnode->sub_link = NULL;

    return mainnode;
}


sub_n *create_sub_node(char *str) {
    sub_n *subnode = (sub_n *)malloc(sizeof(sub_n));
    if (subnode == NULL) {
        printf("Memory allocation failed for sub node\n");
        return NULL;
    }

    strcpy(subnode->filename, str);
    subnode->word_count = 1;
    subnode->sub_link = NULL;

    return subnode;
}

