#include "inverted_search.h"

int main(int argc, char *argv[])
{
	/* Define the main function here */
    int c_flag=0,u_flag=0;
	Slist * head=NULL;
	Slist *updated_list=NULL;
    Slist *unique_list=NULL;


	if(argc>1)
	{
		if(read_val_cla(argc,argv,&head)==SUCCESS)
          print_list(head);
	}
	else
	{
	printf("It requires atleast one argument");
	return FAILURE;
    }
    
	hash_t arr[28];

	create_hash(arr);

    
	int choice;
while(1)
{
	printf("\nEnter your choice :\n");
	printf("1.Create Database\n2.Display Database\n3.Search Database\n4.Save Database\n5.Update Database\n6.exit\n");
	int ch=scanf(" %d",&choice);
	getchar();
	if(ch!=1)
	{
	printf("\nInvalid choice!!!\n");
	}
else
{
	switch(choice)
	{
		
		case 1: if(c_flag==1)
	{
	printf("Database can be created only once.\n");
	}
	if(c_flag==0)
	{
		if(u_flag==0)
		{
	       if(create_database(arr,head)==SUCCESS)
	       c_flag=1;
		   
	       printf("Database created successfully!!!\n");
		}
		if(u_flag==1)
		{
			updatedd_list(&head,&updated_list,&unique_list);
			if(create_database(arr,unique_list)==SUCCESS)
	       c_flag=1;
		    print_list(unique_list);
            printf("Database created successfully!!!\n");
		}
	}
	break;


		case 2:display_output(arr);
		break;
        
		case 3:printf("Enter the word to search:\n");
		 char str[20];
		scanf(" %[^\n]",str);
        search(arr,str);
        break;
       
	    case 4:
	printf("Enter the file name :");
	char file[50];
	scanf("%s",file);
	char *ext=strrchr(file,'.');
	if(ext!=NULL&&strcmp(ext,".txt")==0)
	{
	save(arr,file);
	printf("File saved successfully!!!\n");
	}
	else
	{
	printf("The file should have extension .txt\n");
	}
    break;
    
	case 5:if(c_flag==1)
	{
		 printf("After creating updating is not possible\n");
            break;
	}
	if(u_flag==1)
    {
      printf("Database can be updated only once.\n");
	  break;
    }
	if(u_flag==0)
	{
	printf("Enter the backup file name :");
	char backup[50];
	scanf("%s",backup);
	printf("%s\n",backup);
	char *ex=strrchr(backup,'.');
	
	if(ex!=NULL&&(strcmp(ex,".txt")==0))
    {
	
       if(update_database(arr,backup,&updated_list))
	   {
		printf("The files include.\n");
		 u_flag=1;
		   print_list(updated_list);
         printf("File is successfully updated to the hash table.\n");
	   }
	   else
	   {
		printf("Can't update\n");
		break;
	   }
	}
	else
	{
		printf("The file should have extension .txt\n");
	}
    }
	break;

	   case 6:exit(0);
	   break;

	   default:
	   printf("Error:Enter proper choice..\n");
		
		        
	}
}
}
}

