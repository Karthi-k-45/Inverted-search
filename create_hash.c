#include "inverted_search.h"

void create_hash(hash_t *arr)
{
    for(int i=0;i<28;i++)
    {
     arr[i].index=i;
     arr[i].link=NULL;
    }
}