#include "inverted.h"

/* Add a new file to the existing database. */
int update_database(hash *HT, F_node **head)
{ 
    /* Declaring variables */
    char N_filename[20];
    int ch;
    int read_error;
    int close_status;
    FILE *fp;
    F_node *temp = *head;

    /* Prompt the user to enter the filename to add. */
    printf(YELLOW "Enter the filename to update: " RESET);
    if (scanf("%19s", N_filename) != 1)
    {
        return FAILURE;
    }

    /* Check whether extra characters remain after the filename. */
    if ((ch = getchar()) != '\n' && ch != EOF)
    {
        /* Discard the remaining characters from the input line. */
        while ((ch = getchar()) != '\n' && ch != EOF);
        return FAILURE; 
    }

    /* Check the existing filename list for duplicates. */
    while(temp != NULL)
    {
        /* Check whether the filename is already in the list. */
        if(strcmp(temp->f_name, N_filename) == 0)
        {
            return DUPLICATE_FILE;
        }

        /* Move to the next filename node. */
        temp = temp->link;
    }

    /* Open the new input file for reading. */
    fp = fopen(N_filename, "r");

    /* Check whether the file was opened successfully. */
    if(fp == NULL)
    {
        printf("Unable to open file\n");
        return FAILURE;
    }

    /* Read the first character to check whether the file is empty. */
    ch = fgetc(fp);

    /* Check whether the file contains any data. */
    if(ch == EOF)
    {
        /* Check whether reading the file failed. */
        read_error = ferror(fp);

        /* Close the file and store the close status. */
        close_status = fclose(fp);

        /* Check whether reading or closing the file failed. */
        if(read_error || close_status == EOF)
        {
            return FAILURE;
        }

        /* Return the empty-file status. */
        return FILE_EMPTY;
    }

    /* Close the input file after checking its contents. */
    if(fclose(fp) == EOF)
    {
        return FAILURE;
    }

    /* Create a filename node for the new input file. */
    F_node *new = create_new_fnode(N_filename);

    /* Check whether memory allocation succeeded. */
    if(new == NULL)
    {
        return MEMORY_ERROR;
    }

    /* Build database entries from the new input file. */
    if(create_database(HT, new) == FAILURE)
    {
        /* Release the allocated node memory. */
        free(new);
        return FAILURE;
    }

    /* Check whether the filename list is empty. */
    if(*head == NULL)
    {
        /* Set the new node as the filename list head. */
        *head = new;
    }

    /* Handle the alternative case. */
    else
    {
        temp = *head;

        /* Find the last node in the filename list. */
        while(temp->link != NULL)
        {
            /* Move to the next filename node. */
            temp = temp->link;
        }

        /* Append the new filename node to the list. */
        temp->link = new;
    }

    /* Return the result to the calling function. */
    return SUCCESS;
}
