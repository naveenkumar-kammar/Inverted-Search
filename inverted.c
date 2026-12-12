#include "inverted.h"

/* Function definitions */

/* Initialize the hash table */
void hash_update(hash *HT)
{
    /* Declaring variables */
    int i;

    /* Iterate through all hash table entries */
    for (i = 0; i < 27; i++)
    {
        /* Store the index in the hash table entry */
        HT[i].index = i;

        /* Initialize the hash bucket as empty */
        HT[i].H_link = NULL;
    }
}

/* Validate input files and build the filename list */
int validate_files(char *argv[], F_node **head)
{
    /* Declaring variables */
    int i = 1;
    int ch;
    FILE *fp;
    F_node *temp;
    F_node *prev;
    F_node *new;

    /* Process each filename passed through the command line */
    while (argv[i] != NULL)
    {
        /* Start from the beginning of the filename list */
        temp = *head;
        prev = NULL;

        /* Traverse the filename list */
        while (temp != NULL)
        {
            /* Check whether the filename is already in the list */
            if (strcmp(temp->f_name, argv[i]) == 0)
            {
                return DUPLICATE_FILE;
            }

            /* Update the previous-node pointer */
            prev = temp;
            temp = temp->link;
        }

        /* Check whether the filename length exceeds the limit */
        if (strlen(argv[i]) >= sizeof(new->f_name))
        {
            return FAILURE;
        }

        /* Open the current input file in read mode */
        fp = fopen(argv[i], "r");

        /* Check whether the file was opened successfully */
        if (fp == NULL)
        {
            return FAILURE;
        }

        /* Read the first character from the file */
        ch = fgetc(fp);

        /* Check whether the file is empty */
        if (ch == EOF)
        {
            fclose(fp);
            return FILE_EMPTY;
        }

        /* Close the input file */
        fclose(fp);

        /* Create a node for the current input filename */
        new = create_new_fnode(argv[i]);

        /* Check whether memory allocation succeeded */
        if (new == NULL)
        {
            return MEMORY_ERROR;
        }

        /* Check whether the filename list is empty */
        if (*head == NULL)
        {
            /* Set the first node as the list head */
            *head = new;
        }
        else
        {
            /* Link the new filename node at the end of the list */
            prev->link = new;
        }

        /* Move to the next command-line argument */
        i++;
    }

    return SUCCESS;
}

/* Create a filename list node */
F_node *create_new_fnode(char argv[])
{
    /* Allocate memory for a filename node */
    F_node *new = malloc(sizeof(F_node));

    /* Check whether memory allocation succeeded */
    if (new == NULL)
    {
        return NULL;
    }

    /* Check whether the input fits in the destination field */
    if (strlen(argv) >= sizeof(new->f_name))
    {
        /* Release the allocated node memory */
        free(new);
        return NULL;
    }

    /* Copy the validated value into the new node */
    strcpy(new->f_name, argv);
    new->link = NULL;

    /* Return the result to the calling function */
    return new;
}

/* Display the list of input filenames */
void print_filenames(F_node *head)
{
    /* Declaring variables */
    F_node *temp = head;
    int count = 1;

    /* Print the filename table heading */
    printf(GRAY "+------+---------------------+" RESET "\n");
    printf(GRAY "|" RESET BOLD MAGENTA " %-4s " RESET GRAY "|" RESET BOLD MAGENTA " %-19s " RESET GRAY "|" RESET "\n", "No", "File Name");
    printf(GRAY "+------+---------------------+" RESET "\n");

    /* Print each filename in the list */
    while (temp != NULL)
    {
        /* Display the current filename and its sequence number */
        printf(GRAY "|" RESET " " CYAN "%-4d" RESET " " GRAY "|" RESET " " YELLOW "%-19s" RESET " " GRAY "|" RESET "\n", count, temp->f_name);

        /* Increment the displayed filename number */
        count++;
        temp = temp->link;
    }

    /* Print the bottom border of the filename table */
    printf(GRAY "+------+---------------------+" RESET "\n");
}

/* Calculate the hash index for a word */
int get_index(char *word)
{
    /* Declaring variables */
    int index;

    /* Check whether the word is NULL or empty */
    if (word == NULL || word[0] == '\0')
    {
        return -1;
    }

    /* Check whether the first character is an alphabet */
    if (isalpha((unsigned char)word[0]))
    {
        /* Convert the first character to lowercase */
        word[0] = tolower((unsigned char)word[0]);

        /* Check whether the first character is between a and z */
        if (word[0] < 'a' || word[0] > 'z')
        {
            return -1;
        }

        /* Calculate the hash index */
        index = word[0] - 'a';

        /* Return the result to the calling function */
        return index;
    }
    else
    {
        return 26;
    }
}

/* Insert a word into the inverted index */
int add_word_to_database(hash *HT, char *word, char *filename)
{
    /* Check whether the input pointers are valid */
    if (HT == NULL || word == NULL || filename == NULL)
    {
        return FAILURE;
    }

    /* Calculate the hash index for the word */
    int index = get_index(word);

    /* Validate the calculated hash index */
    if (index < 0 || index >= 27)
    {
        return FAILURE;
    }

    /* Initialize pointers to traverse the main nodes */
    M_node *main_temp = HT[index].H_link;
    M_node *prev = NULL;

    /* Traverse the main nodes in sorted order */
    while (main_temp != NULL)
    {
        /* Check whether the word already exists */
        if (strcmp(main_temp->word, word) == 0)
        {
            break;
        }

        /* Check whether the current word is greater alphabetically */
        if (strcmp(main_temp->word, word) > 0)
        {
            break;
        }

        /* Move the previous pointer to the current node */
        prev = main_temp;

        /* Move to the next main node */
        main_temp = main_temp->main_link;
    }

    /* Check whether the word already exists in the bucket */
    if (main_temp != NULL && strcmp(main_temp->word, word) == 0)
    {
        /* Start searching the word's file list */
        S_node *sub_temp = main_temp->sub_link;

        /* Traverse the file nodes linked to the word */
        while (sub_temp != NULL)
        {
            /* Check whether the word is already linked to this file */
            if (strcmp(sub_temp->filename, filename) == 0)
            {
                /* Increment the word occurrence count */
                sub_temp->word_count++;

                return SUCCESS;
            }

            /* Move to the next file node */
            sub_temp = sub_temp->sub_link;
        }

        /* Create a file node for the word */
        S_node *new_sub = create_sub_node(filename);

        /* Check whether the new file node was created */
        if (new_sub == NULL)
        {
            return FAILURE;
        }

        /* Select the first file node for the word */
        sub_temp = main_temp->sub_link;

        /* Find the last file node linked to the word */
        while (sub_temp->sub_link != NULL)
        {
            /* Move to the next file node */
            sub_temp = sub_temp->sub_link;
        }

        /* Link the new file node at the end */
        sub_temp->sub_link = new_sub;

        /* Increment the file count */
        main_temp->file_count++;

        return SUCCESS;
    }

    /* Create a main node for the new word */
    M_node *new_main = create_main_node(word);

    /* Check whether memory allocation succeeded */
    if (new_main == NULL)
    {
        return FAILURE;
    }

    /* Create a file node for the word */
    S_node *new_sub = create_sub_node(filename);

    /* Check whether the new file node was created */
    if (new_sub == NULL)
    {
        /* Release the allocated main node memory */
        free(new_main);

        return FAILURE;
    }

    /* Attach the first file node to the new word */
    new_main->sub_link = new_sub;

    /* Check whether the new word should be inserted at the beginning */
    if (prev == NULL)
    {
        /* Link the new node to the current first node */
        new_main->main_link = HT[index].H_link;

        /* Update the hash bucket's head pointer */
        HT[index].H_link = new_main;
    }
    else
    {
        /* Link the new node to the next main node */
        new_main->main_link = main_temp;

        /* Link the previous node to the new main node */
        prev->main_link = new_main;
    }

    return SUCCESS;
}

/* Create a file node for an indexed word */
S_node *create_sub_node(char *filename)
{
    /* Allocate memory for a file node */
    S_node *new = malloc(sizeof(S_node));

    /* Check whether memory allocation succeeded */
    if (new == NULL)
    {
        return NULL;
    }

    /* Check whether the input fits in the destination field */
    if (strlen(filename) >= sizeof(new->filename))
    {
        /* Release the allocated node memory */
        free(new);

        return NULL;
    }

    /* Copy the validated value into the new node */
    strcpy(new->filename, filename);
    new->word_count = 1;
    new->sub_link = NULL;

    /* Return the result to the calling function */
    return new;
}

/* Create a main node for an indexed word */
M_node *create_main_node(char *word)
{
    /* Allocate memory for a main word node */
    M_node *new = malloc(sizeof(M_node));

    /* Check whether memory allocation succeeded */
    if (new == NULL)
    {
        return NULL;
    }

    /* Check whether the input fits in the destination field */
    if (strlen(word) >= sizeof(new->word))
    {
        /* Release the allocated node memory */
        free(new);

        return NULL;
    }

    /* Copy the validated value into the new node */
    strcpy(new->word, word);
    new->file_count = 1;
    new->sub_link = NULL;
    new->main_link = NULL;

    /* Return the result to the calling function */
    return new;
}

/* Free all nodes in the inverted index */
void free_database(hash *HT)
{
    /* Check whether the hash table pointer is valid */
    if (HT == NULL)
    {
        return;
    }

    /* Track the current main node during cleanup */
    M_node *m_curr = NULL;
    M_node *m_temp = NULL;

    /* Track the current file node during cleanup */
    S_node *s_curr = NULL;
    S_node *s_temp = NULL;

    /* Iterate through all hash table entries */
    for (int i = 0; i < 27; i++)
    {
        /* Select the first main node in the bucket */
        m_curr = HT[i].H_link;

        /* Traverse the main nodes for cleanup */
        while (m_curr != NULL)
        {
            /* Select the first file node for cleanup */
            s_curr = m_curr->sub_link;

            /* Traverse the file nodes for cleanup */
            while (s_curr != NULL)
            {
                /* Save the current file node before freeing it */
                s_temp = s_curr;

                /* Move to the next file node */
                s_curr = s_curr->sub_link;

                /* Release the allocated node memory */
                free(s_temp);
            }

            /* Save the current main node before freeing it */
            m_temp = m_curr;

            /* Move to the next main node */
            m_curr = m_curr->main_link;

            /* Release the allocated node memory */
            free(m_temp);
        }

        /* Initialize the hash bucket as empty */
        HT[i].H_link = NULL;
    }
}

/* Free the input filename list */
void free_filename_list(F_node **head)
{
    /* Check whether the filename list pointer is valid */
    if (head == NULL)
    {
        return;
    }

    /* Start traversing the existing filename list */
    F_node *temp = *head;
    F_node *next_node = NULL;

    /* Traverse the filename list */
    while (temp != NULL)
    {
        /* Save the next node before freeing the current node */
        next_node = temp->link;

        /* Release the allocated node memory */
        free(temp);

        /* Continue with the next filename node */
        temp = next_node;
    }

    /* Reset the filename list after cleanup */
    *head = NULL;
}