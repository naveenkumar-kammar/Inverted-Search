#include "inverted.h"

/* Save the inverted index to a backup file */
int save_database(hash *HT, F_node *head)
{
    /* Declaring variables */
    char B_filename[25];
    M_node *main_temp;
    S_node *sub_temp;
    F_node *file_temp = head;
    int i;
    int empty = 1;
    int write_err;
    FILE *fp;

    /* Check whether the database contains any indexed words */
    for (i = 0; i < 27; i++)
    {
        if (HT[i].H_link != NULL)
        {
            empty = 0;
            break;
        }
    }

    /* Display a message when the database is empty */
    if (empty)
    {
        printf(YELLOW BOLD "\n⚠️  WARNING\n" RESET YELLOW "Nothing to save Database is empty!\n" RESET);
        return FAILURE;
    }

    /* Prompt the user to enter the backup filename */
    printf(YELLOW "Enter the backup filename: " RESET);

    /* Read the backup filename from the user */
    if (scanf("%24s", B_filename) != 1)
    {
        return FAILURE;
    }

    /* Check whether extra characters remain after the filename */
    i = getchar();

    if (i != '\n' && i != EOF)
    {
        /* Discard the remaining characters from the input line */
        while ((i = getchar()) != '\n' && i != EOF)
            ;

        return FAILURE;
    }

    /* Check whether the backup filename matches an input filename */
    while (file_temp != NULL)
    {
        if (strcmp(B_filename, file_temp->f_name) == 0)
        {
            printf(RED "\n❌ Error: Backup filename matches an input file\n" RESET);
            return FAILURE;
        }

        file_temp = file_temp->link;
    }

    printf(GRAY "\n+--------------------------------------+" RESET "\n");

    /* Open the backup file for writing */
    fp = fopen(B_filename, "w");

    /* Check whether the file was opened successfully */
    if (fp == NULL)
    {
        printf("❌ Unable to open file\n");
        return FAILURE;
    }

    /* Iterate through all hash table entries */
    for (i = 0; i < 27; i++)
    {
        /* Check whether the hash bucket contains indexed words */
        if (HT[i].H_link != NULL)
        {
            /* Write the current database field to the backup file */
            fprintf(fp, "#");
            fprintf(fp, "%d;\n", HT[i].index);

            /* Select the first node in the hash bucket */
            main_temp = HT[i].H_link;

            /* Traverse the main nodes in the current hash bucket */
            while (main_temp != NULL)
            {
                /* Write the current database field to the backup file */
                fprintf(fp, "%s;", main_temp->word);
                fprintf(fp, "%d;", main_temp->file_count);

                /* Select the first file node for the word */
                sub_temp = main_temp->sub_link;

                /* Traverse the file nodes linked to the current word */
                while (sub_temp != NULL)
                {
                    /* Write the current database field to the backup file */
                    fprintf(fp, "%s;", sub_temp->filename);
                    fprintf(fp, "%d", sub_temp->word_count);

                    /* Check whether another file node follows */
                    if (sub_temp->sub_link != NULL)
                    {
                        fprintf(fp, ";");
                    }

                    /* Move to the next file node */
                    sub_temp = sub_temp->sub_link;
                }

                /* Write the current database field to the backup file */
                fprintf(fp, "#\n");

                /* Move to the next main node */
                main_temp = main_temp->main_link;
            }
        }
    }

    /* Store the backup file write-error status */
    write_err = ferror(fp);

    /* Check whether the backup file was closed successfully */
    if (fclose(fp) == EOF || write_err)
    {
        return FAILURE;
    }

    return SUCCESS;
}
