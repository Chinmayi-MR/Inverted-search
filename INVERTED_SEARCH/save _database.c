#include "inverted.h"

int save_database(hash_t *HT, int size)
{
    char filename[100];
    printf("Enter the filename to save the database: ");
    scanf("%s", filename); 

    char *file_ext = strrchr(filename, '.'); 
    if (!file_ext || strcmp(file_ext, ".txt") != 0)
    {
        printf("INFO: %s => The file is not a .txt file.\n", filename);
        return FAILURE;
    }
    
    FILE *fptr = fopen(filename, "w"); 
    if (fptr == NULL)
    {
        printf("Error: Unable to open file.\n");
        return FAILURE;
    }

    printf("Saving database to file -> %s\n", filename);

    for (int i = 0; i < size; i++) 
    {
        if (HT[i].link == NULL)
        {
            continue; 
        }

        main_node *main_temp = HT[i].link; 
        while (main_temp) 
        {
            fprintf(fptr, "# %d; %s; %d;", i, main_temp->word, main_temp->file_count); 

            sub_node *sub_temp = main_temp->sub_link; 
            while (sub_temp) 
            {
                fprintf(fptr, " %s; %d ;", sub_temp->filename, sub_temp->word_count); 
                sub_temp = sub_temp->link; 
            }
            fprintf(fptr, " #\n");
            main_temp = main_temp->link; 
        }
    }

    fclose(fptr); 
    return SUCCESS; 
}
