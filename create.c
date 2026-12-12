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
            /* Append alphabetic characters and digits */
            if (isalnum((unsigned char)ch))
            {
                if (index < 24)
                {
                    /* Convert the character to lowercase and store it in the word buffer */
                    word[index] = (char)tolower((unsigned char)ch);
                    index++;
                }
                else
                {
                    /* Word exceeds the maximum allowed length */
                    fclose(fp);
                    printf("❌ Word length exceeds 24 characters\n");
                    return FAILURE;
                }
            }
            /* Accept leading special characters */
            else if (index == 0 && !isspace((unsigned char)ch))
            {
                /* Check whether the character is a punctuation mark */
                if (ispunct((unsigned char)ch))
                {
                    /* Store the leading special character in the word buffer */
                    word[index] = (char)ch;
                    index++;
                }
            }
            /* Handle word separator or trailing punctuation */
            else
            {
                if (index > 0)
                {
                    /* Add null terminator */
                    word[index] = '\0';

                    /* Insert the collected word */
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
            /* Add the null terminator to the final word */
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
