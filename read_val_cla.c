#include "inverted_search.h"

int read_val_cla(int argc, char **argv, Slist **head)
{
    for (int i = 1; i < argc; i++)
    {
        char *comp =strrchr(argv[i], '.');
        if(comp!=NULL && strcmp(comp,".txt")==0)
        {

            FILE *fptr = fopen(argv[i], "r");
            if(fptr==NULL)
            {
             printf("INFO : %s =>This file not exsist in the current directory\n",argv[i]);
            }

            if (fptr != NULL)
            {
                fseek(fptr, 0, SEEK_END);
                if (ftell(fptr) != 0)
                {
                    int flag=0;
                    for (int j = 1; j < i; j++)
                    {
                        if (strcmp(argv[i], argv[j]) == 0)
                        flag=1;
                    }
                       if(flag==0)
                       {
                          if (insert_at_last(head, argv[i]) != SUCCESS)
                              return FAILURE;
                       }
                }
                else
                {
                    printf("%s file is empty\n", argv[i]);
                }
            }
           fclose(fptr); 
        }
        else
        {
            printf("argument %d has no .txt extension\n", i);
        }
    }
    return SUCCESS;
}