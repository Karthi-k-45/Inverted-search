#include "inverted_search.h"

int update_database(hash_t *arr,char *backup,Slist **updated_list)
{
    FILE *fptr=fopen(backup,"r");
    if(fptr==NULL)
    {
      printf("File does not exist\n");
      return FAILURE;
    }
    char first=fgetc(fptr);
    fseek(fptr,-2,SEEK_END);
    char last=fgetc(fptr);
    rewind(fptr);

    if(first!='#' || last!='#')
    {
        printf("The file is not valid\n");
        return FAILURE;
    }
    for(int i=0;i<28;i++)
    {
        if(arr[i].link!=NULL)
        return FAILURE;
    }
      char ind[10];
      int index;
        char fc[10];
        int fcount;
      char wrd[50];

       while(fscanf(fptr,"#%[^;];%[^;];%[^;];",ind,wrd,fc)!=EOF)
       {
             
          main_n *mainnode=create_main_node(wrd);
        
          fcount=myatoi(fc); 
        mainnode->file_count=fcount;
          index=myatoi(ind);
        strcpy(mainnode->word,wrd);
    
        if(arr[index].link==NULL)
        {
          arr[index].link=mainnode;
         for(int i=0;i<fcount;i++)
        {
          char wc[20];
          int wcount;
          char fname[50]; 
          fscanf(fptr,"%[^;];%[^;];",fname,wc);
          wcount=myatoi(wc);
            sub_n *subnode=create_sub_node(fname);
            strcpy(subnode->filename,fname);
             
             add_to_list(updated_list, subnode->filename);
            subnode->word_count=wcount;
           if(mainnode->sub_link==NULL)
           {
            mainnode->sub_link=subnode;
           }
           else
           {
            sub_n *temp2=mainnode->sub_link;
            sub_n *prev2=NULL;
            while(temp2!=NULL)
            {
              prev2=temp2;
              temp2=temp2->sub_link;
            }
            prev2->sub_link=subnode;
           }
        }
      
        }
        else
        {
          main_n *temp=arr[index].link;
          main_n *prev1=NULL;
          while(temp!=NULL)
          {
            prev1=temp;
            temp=temp->main_link;

          }
          prev1->main_link=mainnode;

            for(int i=0;i<fcount;i++)
        {
          char wc[10];
          int wcount;
          char fname[50]; 
          fscanf(fptr,"%[^;];%[^;];",fname,wc);
          wcount=myatoi(wc);
          sub_n *subnode=create_sub_node(fname);
           strcpy(subnode->filename,fname);
             add_to_list(updated_list, subnode->filename);
            subnode->word_count=wcount;
           if(mainnode->sub_link==NULL)
           {
            mainnode->sub_link=subnode;
           }
           else
           {
            sub_n *temp2=mainnode->sub_link;
            sub_n *prev2=NULL;
            while(temp2!=NULL)
            {
              prev2=temp2;
              temp2=temp2->sub_link;
            }
            prev2->sub_link=subnode;
           }
        }
      
        }
        
   fscanf(fptr,"#\n");
        }

  return SUCCESS;
    }
    

int myatoi(char *str)
 {
    int i=0;
    int sum=0;
    
    while(str[i]!='\0')
    {
     sum=sum*10 +(str[i]-48);
        i++;
    }
    return sum;
 }

void add_to_list(Slist **updated_list, const char *file_name) 
 {
    Slist *temp = *updated_list;
    while (temp != NULL) 
    {
        if (strcmp(temp->name, file_name) == 0) 
        {
            return;
        }
        temp = temp->link;
    }

    Slist *newnode = (Slist *)malloc(sizeof(Slist));

    strcpy(newnode->name, file_name);
    newnode->link = NULL;

    if (*updated_list == NULL) 
    {
        *updated_list = newnode;
    } 
    else 
    {
        temp = *updated_list;
        while (temp->link != NULL) 
        {
            temp = temp->link;
        }
        temp->link = newnode;
    }
 }

