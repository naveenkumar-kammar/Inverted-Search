#include "inverted.h"

/* Define the database table border */
#define LINE GRAY "+-------+--------------------------+------------+---------------------+------------+" RESET "\n"
#define SEP GRAY "|" RESET

/* Display all indexed words and file counts */
void display_database(hash *HT)
{
    /* Declaring variables */
    int i;
    int found = 0;
    int first;
    M_node *main_temp;
    S_node *sub_temp;

    /* Iterate through all hash table entries */
    for (i = 0; i < 27; i++)
    {
        /* Check whether the hash bucket contains any words */
        if (HT[i].H_link != NULL)
        {
            /* Select the first node in the hash bucket */
            main_temp = HT[i].H_link;

            /* Traverse the main nodes in the hash bucket */
            while (main_temp != NULL)
            {
                /* Print the table heading before the first record */
                if (found == 0)
                {
                    /* Display the corresponding database information */
                    printf(BOLD BLUE "\n📊 DATABASE DISPLAY\n" RESET);
                    printf(LINE);
                    printf(SEP BOLD MAGENTA " %-5s " RESET SEP BOLD MAGENTA " %-24s " RESET SEP BOLD MAGENTA " %-10s " RESET 
                            SEP BOLD MAGENTA " %-19s " RESET SEP BOLD MAGENTA " %-10s " RESET SEP "\n", "Index", "Word", "File Count",
                            "File Name", "Word Count");
                    printf(LINE);
                    found = 1;
                }

                /* Select the first file node for the word */
                sub_temp = main_temp->sub_link;
                first = 1;

                /* Traverse the file nodes linked to the current word */
                while (sub_temp != NULL)
                {
                    /* Print the word details only for its first file entry */
                    if (first)
                    {
                        /* Display the corresponding database information */
                        printf(SEP " " MAGENTA "%-5d" RESET " " SEP " " GREEN "%-24s" RESET " " SEP " " YELLOW "%-10d" RESET " " SEP " " 
                                CYAN "%-19s" RESET " " SEP " " YELLOW "%-10d" RESET " " SEP "\n", HT[i].index, main_temp->word, 
                                main_temp->file_count, sub_temp->filename, sub_temp->word_count);

                        first = 0;
                    }
                    else
                    {
                        /* Display the remaining file information */
                        printf(SEP " %-5s " SEP " %-24s " SEP " %-10s " SEP " " CYAN "%-19s" RESET " " SEP " " YELLOW "%-10d" RESET " " 
                                SEP "\n", "", "", "", sub_temp->filename, sub_temp->word_count);
                    }

                    /* Move to the next file node */
                    sub_temp = sub_temp->sub_link;
                }

                /* Display the corresponding database information */
                printf(LINE);

                /* Move to the next main node */
                main_temp = main_temp->main_link;
            }
        }
    }

    /* Check whether any database entries were displayed */
    if (found == 0)
    {
        printf(YELLOW BOLD "\n⚠️  WARNING\n" RESET YELLOW "Database is empty\n" RESET);
    }
}
