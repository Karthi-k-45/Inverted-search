#include "inverted_search.h"

void display_output(hash_t *arr) {
    printf("Index     Word       Filecount      Filename       Wordcount\n");

    for (int i = 0; i < 28; i++) 
	{ 
        if (arr[i].link != NULL) 
		{
            main_n *temp1 = arr[i].link;

            while (temp1 != NULL) 
			{
                printf("%2d %10s %11d", i, temp1->word, temp1->file_count);

                sub_n *temp2 = temp1->sub_link;
                int flag = 0; 

                while (temp2 != NULL)
				{
                    if (flag==1)
                        printf("%25s", "");

                    printf("%18s %13d\n", temp2->filename, temp2->word_count);

                    temp2 = temp2->sub_link;
                    flag = 1;
                }
               // printf("\n"); 
                temp1 = temp1->main_link;
            }
        }
    }
}
