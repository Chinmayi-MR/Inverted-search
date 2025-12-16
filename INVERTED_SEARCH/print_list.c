#include "inverted.h"

int print_list(Slist *head)
{
	if (head == NULL)
	{
		printf("INFO : Files are not there\n");
		printf("INFO : Create database is not possible\n");
		printf("-> NULL\n");
		return FAILURE;
	}
    else
    {
	    while(head != NULL)		
	    {
		    printf("%s -> ", head -> str);
		    head = head -> link;
	    }

	    printf("NULL\n");
		return SUCCESS;
    }
}