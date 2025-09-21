#include "inverted_search.h"

void save(hash_t *arr,char * file) 
{
    FILE * fp=fopen(file,"w");
    if(fp==NULL)
    return;
	
	char *str="#index;word;filecount;filename;worldcount;#\n";
	fprintf(fp,"%s",str);  
    for (int i = 0; i < 28; i++) 
	{ 
        if (arr[i].link != NULL) 
		{
            main_n *temp1 = arr[i].link;

            while (temp1 != NULL) 
			{
                fprintf(fp,"#%d;%s;%d;", arr[i].index, temp1->word, temp1->file_count);

                sub_n *temp2 = temp1->sub_link;

                while (temp2 != NULL)
				{
                    fprintf(fp,"%s;%d", temp2->filename, temp2->word_count);
                    temp2 = temp2->sub_link;
                    
                    if (temp2 != NULL) 
                        fprintf(fp, ";");  
                }
               // printf("\n"); 
               fprintf(fp, "#\n");
                temp1 = temp1->main_link;
            }
        }
    }
    fclose(fp);
}
