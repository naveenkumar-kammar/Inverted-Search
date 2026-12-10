#include "inverted.h"

/* Define the database table border. */
#define LINE GRAY "+---------------------+------------+" RESET "\n"
#define SEP  GRAY "|" RESET

/* Search the inverted index for a word. */
void search_database(hash *HT)
{
    /* Declaring variables */
    int index;
    M_node *main_temp;
    S_node *sub_temp;
    char S_word[25];

    /* Prompt the user to enter a word for searching. */
    printf(YELLOW "Enter the word to search: " RESET);
    scanf("%24s", S_word);

    /* Find the hash bucket for the current word. */
    index = get_index(S_word);

    /* Select the first node in the hash bucket. */
    main_temp = HT[index].H_link;

    /* Traverse the main nodes in the selected hash bucket. */
    while(main_temp != NULL)
    {
        /* Check whether the word already exists in the bucket. */
        if(strcmp(main_temp->word, S_word) == 0)
        {
            break;
        }

        /* Move to the next main node. */
        main_temp = main_temp->main_link;
    }

    /* Check whether the search word was found. */
    if(main_temp == NULL)
    {
        /* Display a message when the word is not in the database. */
        printf(RED BOLD "\n❌ ERROR\n" MAGENTA "   Word = %s\n" RESET RED "   word not found\n" RESET, S_word);
    }

    /* Handle the alternative case. */
    else
    {
        /* Display the search result heading. */
        printf(BOLD BLUE "\n🔍 SEARCH RESULT\n" RESET);
        printf("-----------------\n");
                                 
        printf(MAGENTA "Word       : " RESET GREEN "%s\n" RESET, main_temp->word);
        printf(MAGENTA "File Count : " RESET YELLOW "%d\n" RESET, main_temp->file_count);

        /* Print the search result table border. */
        printf(LINE);
        printf(SEP BOLD MAGENTA " %-19s " RESET SEP BOLD MAGENTA " %-10s " RESET SEP "\n", "File Name", "Word Count");
        printf(LINE);

        /* Select the first file node for the word. */
        sub_temp = main_temp->sub_link;

        /* Traverse the file nodes linked to the found word. */
        while(sub_temp != NULL)
        {
            /* Display the corresponding database information. */
            printf(SEP " " CYAN "%-19s" RESET " " SEP " " YELLOW "%-10d" RESET " " SEP "\n", sub_temp->filename, sub_temp->word_count);

            /* Move to the next file node. */
            sub_temp = sub_temp->sub_link;
        }

        printf(LINE);
    }
}