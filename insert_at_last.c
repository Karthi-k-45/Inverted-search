#include "inverted_search.h"

int insert_at_last(Slist **head, char * str)
{
  Slist * new=(Slist *)malloc(sizeof(Slist));
  if(new==NULL)
  {
  printf("List is Empty\n");
  return FAILURE;
  }

  strcpy(new->name,str);
  new->link=NULL;

  if(*head==NULL)
  {
    *head=new;
    return SUCCESS;
  }
  Slist *temp=*head;
  while(temp->link!=NULL)
  {
    temp=temp->link;
  }
  temp->link=new;
  return SUCCESS;
}
