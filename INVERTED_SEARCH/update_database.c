#include "inverted.h"

int update_database(Slist **head, hash_t *HT, int size)
{
    char filename[100];
    printf("Enter the filename to update the database: ");
    scanf("%s", filename); 

    char *file_ext = strrchr(filename, '.'); 
    if (!file_ext || strcmp(file_ext, ".txt") != 0) 
    {
        printf("INFO: File must have a .txt extension.\n");
        return FAILURE; 
    }

    FILE *fptr = fopen(filename, "r"); 
    if (fptr == NULL) 
    {
        printf("INFO: Unable to open file.\n");
        return FAILURE; 
    }

    fseek(fptr, 0, SEEK_SET);
    char first_char;
    fscanf(fptr, " %c", &first_char); 
    if (first_char != '#') 
    {
        printf("INFO: Invalid database file.\n");
        fclose(fptr); 
        return FAILURE; 
    }

    fseek(fptr, -2, SEEK_END);
    char last_char;
    fscanf(fptr, "%c", &last_char); 
    if (last_char != '#') 
    {
        printf("INFO: Invalid database file.\n");
        fclose(fptr);
        return FAILURE; 
    }
    rewind(fptr); 

    char buffer[100];
    while (fgets(buffer, sizeof(buffer), fptr))
    {
        int index, file_count;
        char word[50];
        fscanf(fptr, "# %d; %[^;]; %d;", &index, word, &file_count); 
    
        main_node *main_new = (main_node *)malloc(sizeof(main_node));
        if (main_new == NULL) 
        {
            printf("INFO: Memory allocation failed.\n");
            fclose(fptr); 
            return FAILURE; 
        }
        strcpy(main_new->word, word); 
        main_new->file_count = file_count;
        main_new->link = NULL;
        main_new->sub_link = NULL;

        for (int i = 0; i < file_count; i++) 
        {
            char file_name[50];
            int word_count;
            fscanf(fptr, " %[^;]; %d;", file_name, &word_count); 
            
            sl_delete_element(head, file_name); 
            
            sub_node *sub_new = (sub_node *)malloc(sizeof(sub_node)); 
            if (sub_new == NULL) 
            {
                printf("INFO: Memory allocation failed.\n");
                free(main_new); 
                fclose(fptr); 
                return FAILURE; 
            }
            strcpy(sub_new->filename, file_name); 
            sub_new->word_count = word_count;
            sub_new->link = main_new->sub_link;
            main_new->sub_link = sub_new;

        }
        fscanf(fptr, " #\n"); 

        main_new->link = HT[index].link; 
        HT[index].link = main_new; 
    }
    
    fclose(fptr); 
    return SUCCESS; 
}

int sl_delete_element(Slist **head, char* data)
{
    if (*head == NULL) 
    {
        return FAILURE; 
    }
    Slist *temp = *head;
    Slist *prev = NULL;
    
    if (!strcmp(temp->str, data)) 
    {
        *head = temp->link; 
        free(temp); 
        return SUCCESS;
    }
    
    while (temp != NULL)
    {
        if (!strcmp(temp->str, data)) 
        {
            prev->link = temp->link;
            free(temp);
            return SUCCESS; 
        }
        prev = temp; 
        temp = temp->link; 
    }
  
    return 0;
    
}
