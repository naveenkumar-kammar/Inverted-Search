#include "inverted.h"

/* Remove the entries of a file from the database */
static void rollback_database(hash *HT, char *filename)
{
    /* Declaring variables */
    int i;
    M_node *main_temp;
    M_node *prev_main;
    S_node *sub_temp;
    S_node *prev_sub;

    /* Traverse all hash table entries */
    for (i = 0; i < 27; i++)
    {
        /* Select the first main node in the hash bucket */
        main_temp = HT[i].H_link;
        prev_main = NULL;

        /* Traverse the main nodes in the hash bucket */
        while (main_temp != NULL)
        {
            /* Select the first sub node for the current word */
            sub_temp = main_temp->sub_link;
            prev_sub = NULL;

            /* Traverse the sub nodes linked to the current word */
            while (sub_temp != NULL)
            {
                /* Check whether the filename matches the new file */
                if (strcmp(sub_temp->filename, filename) == 0)
                {
                    /* Remove the matching sub node */
                    if (prev_sub == NULL)
                    {
                        main_temp->sub_link = sub_temp->sub_link;
                    }
                    else
                    {
                        prev_sub->sub_link = sub_temp->sub_link;
                    }

                    /* Release the sub node memory */
                    free(sub_temp);

                    /* Decrement the file count */
                    main_temp->file_count--;

                    break;
                }

                /* Update the previous sub-node pointer */
                prev_sub = sub_temp;
                sub_temp = sub_temp->sub_link;
            }

            /* Check whether the main node has any remaining sub nodes */
            if (main_temp->sub_link == NULL)
            {
                /* Remove the main node from the hash bucket */
                if (prev_main == NULL)
                {
                    HT[i].H_link = main_temp->main_link;
                }
                else
                {
                    prev_main->main_link = main_temp->main_link;
                }

                /* Release the main node memory */
                M_node *delete = main_temp;
                main_temp = main_temp->main_link;
                free(delete);
            }
            else
            {
                /* Move to the next main node */
                prev_main = main_temp;
                main_temp = main_temp->main_link;
            }
        }
    }
}

/* Add a new file to the existing database */
int update_database(hash *HT, F_node **head)
{
    /* Declaring variables */
    char N_filename[20];
    int ch;
    int found_word_character = 0;
    int read_error;
    int close_status;
    FILE *fp;
    F_node *temp = *head;
    F_node *new;

    /* Prompt the user to enter the filename to add */
    printf(YELLOW "Enter the filename to update: " RESET);

    /* Read the filename from the user */
    if (scanf("%19s", N_filename) != 1)
    {
        return FAILURE;
    }

    /* Check whether extra characters remain after the filename */
    if ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard the remaining characters from the input line */
        while ((ch = getchar()) != '\n' && ch != EOF);

        return FAILURE;
    }

    /* Check the existing filename list for duplicates */
    while (temp != NULL)
    {
        /* Check whether the filename is already in the list */
        if (strcmp(temp->f_name, N_filename) == 0)
        {
            return DUPLICATE_FILE;
        }

        /* Move to the next filename node */
        temp = temp->link;
    }

    /* Open the new input file for reading */
    fp = fopen(N_filename, "r");

    /* Check whether the file was opened successfully */
    if (fp == NULL)
    {
        printf("❌ Unable to open file\n");
        return FAILURE;
    }

    /* Read characters to check for at least one alphabetic character */
    while ((ch = fgetc(fp)) != EOF)
    {
        /* Check whether the character is alphabetic */
        if (isalpha((unsigned char)ch))
        {
            /* Mark that the file contains an indexable character */
            found_word_character = 1;
            break;
        }
    }

    /* Check whether a file read error occurred */
    read_error = ferror(fp);

    /* Close the input file and store the close status */
    close_status = fclose(fp);

    /* Check whether reading or closing the file failed */
    if (read_error || close_status == EOF)
    {
        return FAILURE;
    }

    /* Check whether the file contains any alphabetic characters */
    if (found_word_character == 0)
    {
        return FILE_EMPTY;
    }

    /* Create a filename node for the new input file */
    new = create_new_fnode(N_filename);

    /* Check whether memory allocation succeeded */
    if (new == NULL)
    {
        return MEMORY_ERROR;
    }

    /* Build database entries from the new input file */
    if (create_database(HT, new) == FAILURE)
    {
        /* Roll back the database entries of the new file */
        rollback_database(HT, N_filename);

        /* Release the allocated filename node memory */
        free(new);

        return FAILURE;
    }

    /* Check whether the filename list is empty */
    if (*head == NULL)
    {
        /* Set the new node as the filename list head */
        *head = new;
    }
    else
    {
        temp = *head;

        /* Find the last node in the filename list */
        while (temp->link != NULL)
        {
            /* Move to the next filename node */
            temp = temp->link;
        }

        /* Append the new filename node to the list */
        temp->link = new;
    }

    /* Return the result to the calling function */
    return SUCCESS;
}
