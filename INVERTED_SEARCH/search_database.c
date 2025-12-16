#include "inverted.h"

int search_database(hash_t *HT, int size)
{
    char search_word[50];
    printf("Enter the word to search: \n");
    scanf("%s", search_word); 

    int index;
    if (isupper(search_word[0])) 
        index = search_word[0] - 'A'; 
    else if (islower(search_word[0]))
        index = search_word[0] - 'a'; 
    else
        index = 26; 

    if (HT[index].link == NULL) 
    {
        return FAILURE; 
    }

    main_node *main_temp = HT[index].link; 

    while (main_temp) 
    {
        if (strcmp(main_temp->word, search_word) == 0)
        {
            printf("Word %s is present in %d files\n", main_temp->word, main_temp->file_count);
            sub_node *sub_temp = main_temp->sub_link; 
            while (sub_temp)
            {
                printf("In file: %s %d times\n", sub_temp->filename, sub_temp->word_count); 
                sub_temp = sub_temp->link; 
            }
            return SUCCESS; 
        }
        main_temp = main_temp->link; 
    }

    return FAILURE; 
}
