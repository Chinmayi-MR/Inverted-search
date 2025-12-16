#include "inverted.h"

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        printf("INFO : Insufficient argumets\n");
        printf("Please pass the arguments like a.out <txt file>\n");
        return FAILURE;
    }

    Slist *head = NULL;
    hash_t arr[27]; 
     for (int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL; 
    }

    if (read_and_validation(argv, &head) == SUCCESS)
    {
        printf("INFO : Validation completed successfully.\n");
    }
    else
    {
        printf("INFO : Validation failed. Please check the input file.\n");
        return FAILURE;
    }

    printf("------------------------------------------------\n");

    int  flag = 0;
    while (1)
    {
        printf("DISPLAY MENU -> \n");
        printf("1. Create database\n");
        printf("2. Display database\n");
        printf("3. Save database\n");
        printf("4. Search database\n");
        printf("5. Update database\n");
        printf("6. Exit\n");

        int option;
        printf("Enter the option: ");
        scanf("%d", &option);

        printf("\n");

        switch (option)
        {
            case 1:
                if(flag == 0)
                {
                    if (create_database(&head, arr, 27) == SUCCESS)
                    {
                        printf("INFO : Database creation completed successfully.\n");
                        flag = 1;
                    }
                    else
                    {
                        printf("INFO : Database creation failed.\n");
                    }
                }
                else
                {
                    printf("INFO : create databse is not possible\n");
                }
                break;

            case 2:
                if (display_database(arr, 27) == SUCCESS)
                {
                    printf("INFO : Database displayed successfully.\n");
                }
                else
                {
                    printf("INFO : Database is empty. Nothing to display.\n");
                }
                break;

            case 3:
                if (save_database(arr, 27) == SUCCESS)
                {
                    printf("INFO : Database saved successfully to backup.txt.\n");
                }
                else
                {
                    printf("INFO : Failed to save database.\n");
                }
                break;

            case 4:
                if (search_database(arr, 27) == SUCCESS)
                {
                    printf("INFO : Search completed successfully.\n");
                }
                else
                {
                    printf("INFO : Word is not found in the database.\n");
                }
                break;

            case 5:
                if(flag == 0)
                {
                    if (update_database(&head, arr, 27) == SUCCESS)
                    {
                        printf("INFO: Database updated successfully.\n");
                        if(print_list(head) != SUCCESS)
                        {
                            flag = 1;
                        }
                        else
                        {
                            create_database(&head, arr, 27);
                        }
        
                    }
                    else
                    {
                        printf("INFO : Database update failed.\n");
                    }
                }
                else
                {
                    printf("INFO : Update database is not possible.\n");
                }
                break;

            case 6:
                printf("Exiting program\n");
                return SUCCESS;

            default:
                printf("INFO : Invalid option. Please enter a number between 1 and 6.\n");
                break;
        }

        printf("------------------------------------------------\n");
    }

    return SUCCESS;
}
