#include "inverted.h"

/* Create the inverted index from the input files */
int create_database(hash *HT, F_node *head)
{
    /* Declaring variables */
    FILE *fp;
    F_node *temp = head;
    char word[25];
    int ch, index;

    /* Traverse the filename list */
    while (temp != NULL)
    {
        /* Open the current input file for reading */
        fp = fopen(temp->f_name, "r");

        /* Check whether the file was opened successfully */
        if (fp == NULL)
        {
            printf("❌ Unable to open file\n");
            return FAILURE;
        }

        /* Initialize the word buffer index */
        index = 0;

        /* Read each character from the input file */
        while ((ch = fgetc(fp)) != EOF)
        {
            /* Check whether the character is alphabetic */
            if (isalpha((unsigned char)ch))
            {
                /* Check whether the word buffer has available space */
                if (index < 24)
                {
                    /* Store the character in the word buffer */
                    word[index] = (char)tolower((unsigned char)ch);
                    index++;
                }
                else
                {
                    /* Handle oversized words */
                    word[index] = '\0';

                    /* Insert the current word into the database */
                    if (add_word_to_database(HT, word, temp->f_name) == FAILURE)
                    {
                        fclose(fp);
                        return FAILURE;
                    }

                    /* Reset the word buffer index */
                    index = 0;
                }
            }
            else
            {
                /* Check whether a word has been collected */
                if (index > 0)
                {
                    /* Add null terminator to the word */
                    word[index] = '\0';

                    /* Insert the word into the database */
                    if (add_word_to_database(HT, word, temp->f_name) == FAILURE)
                    {
                        fclose(fp);
                        return FAILURE;
                    }

                    /* Reset the word buffer index */
                    index = 0;
                }
            }
        }

        /* Insert the final word if any characters remain */
        if (index > 0)
        {
            /* Add null terminator to the word */
            word[index] = '\0';

            /* Insert the final word into the database */
            if (add_word_to_database(HT, word, temp->f_name) == FAILURE)
            {
                fclose(fp);
                return FAILURE;
            }
        }

        /* Check whether a file read error occurred */
        if (ferror(fp))
        {
            fclose(fp);
            return FAILURE;
        }

        /* Check whether the file closed successfully */
        if (fclose(fp) == EOF)
        {
            return FAILURE;
        }

        /* Move to the next input file */
        temp = temp->link;
    }

    return SUCCESS;
}
