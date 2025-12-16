#include "inverted.h"

int create_database(Slist **head, hash_t *HT, int size)
{
    Slist *temp = *head;
    while (temp)
    {
        FILE *fptr = fopen(temp->str, "r");
        if (fptr == NULL)
        {
            return FAILURE;
        }

        char buffer[50];
        while (fscanf(fptr, "%s", buffer) != EOF)
        {
            int index;
            if (isupper(buffer[0]))
                index = buffer[0] - 'A'; 
            else if (islower(buffer[0]))
                index = buffer[0] - 'a'; 
            else
                index = 26;

            hash_t *hash_table = &HT[index];

            if (hash_table->link == NULL)
            {
                main_node *main_new = (main_node *)malloc(sizeof(main_node));
                if (main_new == NULL)
                {
                    fclose(fptr); 
                    return FAILURE;
                }
                strcpy(main_new->word, buffer);
                main_new->file_count = 1;
                main_new->link = NULL;

                sub_node *sub_new = (sub_node *)malloc(sizeof(sub_node));
                if (sub_new == NULL)
                {
                    free(main_new);
                    fclose(fptr);
                    return FAILURE;
                }
                strcpy(sub_new->filename, temp->str);
                sub_new->word_count = 1;
                sub_new->link = NULL;

                main_new->sub_link = sub_new;
                hash_table->link = main_new;
            }
            else
            {
                main_node *main_temp = hash_table->link;
                int word_found = 0;

                while (main_temp)
                {
                    if (strcmp(main_temp->word, buffer) == 0)
                    {
                        sub_node *sub_temp = main_temp->sub_link;
                        int file_found = 0;

                        while (sub_temp)
                        {
                            if (strcmp(sub_temp->filename, temp->str) == 0)
                            {
                                sub_temp->word_count++;
                                file_found = 1;
                                break;
                            }
                            sub_temp = sub_temp->link;
                        }

                        if (file_found == 0)
                        {
                            sub_node *sub_new = (sub_node *)malloc(sizeof(sub_node));
                            if (sub_new == NULL)
                            {
                                fclose(fptr);
                                return FAILURE;
                            }
                            strcpy(sub_new->filename, temp->str);
                            sub_new->word_count = 1;
                            sub_new->link = main_temp->sub_link;
                            main_temp->sub_link = sub_new;

                            main_temp->file_count++;
                        }

                        word_found = 1;
                        break;
                    }
                    main_temp = main_temp->link;
                }

                if (word_found == 0)
                {
                    main_node *main_new = (main_node *)malloc(sizeof(main_node));
                    if (!main_new)
                    {
                        fclose(fptr);
                        return FAILURE;
                    }
                    strcpy(main_new->word, buffer);
                    main_new->file_count = 1;
                    main_new->link = hash_table->link;
                    hash_table->link = main_new;

                    sub_node *sub_new = (sub_node *)malloc(sizeof(sub_node));
                    if (sub_new == NULL)
                    {
                        free(main_new);
                        fclose(fptr);
                        return FAILURE;
                    }
                    strcpy(sub_new->filename, temp->str);
                    sub_new->word_count = 1;
                    sub_new->link = NULL;

                    main_new->sub_link = sub_new;
                }
            }
        }
        printf("INFO : Successfully created DATABASE for file: %s\n", temp->str);
        fclose(fptr);
        temp = temp->link;
    }
    return SUCCESS;
}
