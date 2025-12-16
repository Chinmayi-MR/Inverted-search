#include "inverted.h"

int display_database(hash_t *HT, int size) 
{
    printf("---DISPLAYING DATABASE ---\n");
    printf("\nIndex     Word                  File count      File name        Word count\n");
    printf("-----------------------------------------------------------------------------\n");
    int flag = 1;

    for (int i = 0; i < size; i++)
    {
        if (HT[i].link == NULL)
        {
            continue;
        }

        flag = 0;
        main_node *main_temp = HT[i].link;
        
        while (main_temp)
        {
            printf("%-9d ", i);
            printf("%-15s ", main_temp->word);
            printf("%10d ", main_temp->file_count);

            sub_node *sub_temp = main_temp->sub_link;
            
            while (sub_temp)
            {
                printf("%20s ", sub_temp->filename);
                printf("%10d \n", sub_temp->word_count);
                sub_temp = sub_temp->link;
            }
            main_temp = main_temp->link;
        }
    }

    if (flag)
    {
        return FAILURE;
    }

    return SUCCESS;
}
