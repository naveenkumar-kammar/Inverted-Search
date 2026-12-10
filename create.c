#include "inverted.h"

/* Create the inverted index from the input files. */
int create_database(hash *HT, F_node *head)
{
    /* Declaring variables */
    FILE *fp;
    F_node *temp = head;

    /* Traverse the filename list. */
    while(temp != NULL)
    {
        /* Open the current input file for reading. */
        fp = fopen(temp->f_name, "r");

        /* Check whether the file was opened successfully. */
        if(fp == NULL)
        {
            printf("Unable to open file\n");
            return FAILURE;
        }

        /* Store each word read from the file. */
        char word[25];

        /* Read words from the input file one at a time. */
        while(fscanf(fp, "%24s", word) == 1)
        {
            /* Add the current word to the database. */
            if(add_word_to_database(HT, word, temp->f_name) == FAILURE)
            {
                /* Close the file before returning an error. */
                fclose(fp);
                return FAILURE;
            }
        }

        /* Check whether a file read error occurred. */
        if (ferror(fp))
        {
            /* Close the file after a read error. */
            fclose(fp);
            return FAILURE;
        }

        /* Check whether the file closed successfully. */
        if (fclose(fp) == EOF)
        {
            return FAILURE;
        }

        /* Move to the next input file. */
        temp = temp->link;
    }

    return SUCCESS;
}
