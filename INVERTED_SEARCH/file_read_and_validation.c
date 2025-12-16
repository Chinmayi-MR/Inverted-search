#include "inverted.h"

int read_and_validation(char **argv, Slist **head)
{
    for (int i = 1; argv[i] != NULL; i++)
    {
        if (strcmp(strstr(argv[i], "."), ".txt") != 0)
        {
            printf("INFO : %s -> This file is not a .txt file\n", argv[i]);
            continue;
        }

        FILE *fptr = fopen(argv[i], "r");
        if (fptr == NULL)
        {
            printf("INFO : %s This file does not exist or cannot be opened\n", argv[i]);
            continue;
        }

        fseek(fptr, 0, SEEK_END);
        unsigned long size = ftell(fptr);
        fclose(fptr);
        if (size == 0)
        {
            printf("INFO : %s This file is empty\n", argv[i]);
            continue;
        }

        Slist *temp = *head;
        int flag = 0;
        while (temp)
        {
            if (strcmp(temp->str, argv[i]) == 0)
            {
                printf("INFO : %s -> This file is repeated, so it will not be stored in the list\n", argv[i]);
                flag = 1;
                break;
            }
            temp = temp->link;
        }
        if (flag)
        {
            continue;
        }

        Slist *new = malloc(sizeof(Slist));
        if (new == NULL)
        {
            return FAILURE;
        }
        new->str = malloc(strlen(argv[i]) + 1);
        strcpy(new->str, argv[i]);
        new->link = NULL;

        if (*head == NULL)
        {
            *head = new;
        }
        else
        {
            Slist *temp1 = *head;
            while (temp1->link)
            {
                temp1 = temp1->link;
            }
            temp1->link = new;
        }

        printf("INFO : successfully inserted file name %s into the linked list\n", argv[i]);
    }
    printf("\n");
    print_list(*head);
    return SUCCESS;
}
