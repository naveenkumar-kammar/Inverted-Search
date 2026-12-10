#include "inverted.h"

/* Run the menu-driven inverted search application. */
int main(int argc, char *argv[])
{
	/* Declaring variables */
    F_node *head = NULL;
    hash HT[27];
	int status;

    /*Validate_files */ 

	/* Check whether any input filenames were supplied. */
	if(argc == 1)
	{
		printf(RED BOLD "\n⚠️  WARNING\n" RESET RED "   Usage: ./a.out <file1.txt> <file2.txt> ...\n\n" RESET);
		return 1;
	}

	printf(BOLD CYAN "\n+=======================================+\n" RESET);
	printf(BOLD BLUE "|         🔍 INVERTED SEARCH            |\n" RESET);
	printf(BLUE "|    FILE INDEXING AND SEARCH SYSTEM    |\n" RESET);
	printf(BOLD CYAN "+=======================================+\n" RESET);

	/* Initialize all hash table entries. */
	hash_update(HT);

	/* Store the operation status. */
	status = validate_files(argv, &head);

	/* Check whether the input files were validated successfully. */
	if(status == SUCCESS)
	{
		printf(BOLD BLUE "\n📁 INPUT FILES\n" RESET);
		print_filenames(head);
	}

	/* Handle the duplicate filename status. */
	else if(status == DUPLICATE_FILE)
	{
		printf(RED BOLD "\n| ❌ ERROR: Duplicate input file found\n\n" RESET);
	}

	/* Handle the memory allocation error status. */
	else if(status == MEMORY_ERROR)
	{
		printf(RED BOLD "\n| ❌ ERROR : Memory allocation failed\n\n" RESET);
	}
	else
	{
		printf(RED BOLD "\n| ❌ ERROR : File validation failed\n\n" RESET);
	}

	/* Stop execution if input file validation failed. */
	if(status != SUCCESS)
	{
		/* Release the filename list before exiting. */
		free_filename_list(&head);
		return 1;
	}

	/* Store the user's menu selection. */
    int option;
    do
    {
		/* Display the main menu and available operations. */
		printf(BOLD BLUE "\n📋 MAIN MENU\n" RESET);
		printf(GRAY "+--------------------------------------+" RESET "\n");
		printf(GRAY "|" RESET BOLD WHITE "         AVAILABLE OPERATIONS         " RESET GRAY "|" RESET "\n");
		printf(GRAY "+--------------------------------------+" RESET "\n");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "1. Create Database");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "2. Display Database");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "3. Search Word");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "4. Update Database");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "5. Save Database");
		printf(GRAY "|" RESET "  " ORANGE "%-36s" RESET GRAY "|" RESET "\n", "6. Exit");
		printf(GRAY "+--------------------------------------+" RESET "\n");

		/* Prompt the user to select a menu option. */
		printf(YELLOW "Enter your choice : " RESET);

		/* Read the user's input. */
		scanf("%d", &option);

		/* Select an operation based on the user's choice. */
		switch (option)
		{
			/* Handle the selected menu operation. */
			case 1:
				printf(GRAY "\n+--------------------------------------+" RESET "\n");

				/* Check whether database creation succeeded. */
				if(create_database(HT, head) == SUCCESS)
				{
					printf(GREEN "| ✅ Database created successfully     |\n" RESET);
				}
				else
				{
					printf(RED "| ❌ ERROR : Database creation failed  |\n" RESET);
				}

				printf(GRAY "+--------------------------------------+" RESET "\n");
				break;

			/* Handle the selected menu operation. */
			case 2:
				/* Display the current database contents. */
				display_database(HT);
				break;

			/* Handle the selected menu operation. */
			case 3:
				/* Search for a word in the database. */
				search_database(HT);
				break;

			/* Handle the selected menu operation. */
			case 4:
				/* Store the operation status. */
				status = update_database(HT, &head);

				printf(GRAY "\n+--------------------------------------+" RESET "\n");

				/* Check the result of the database update. */
				if(status == SUCCESS)
				{
					printf(GREEN BOLD "| ✅ Database updated successfully     |\n" RESET);
				}

				/* Handle the duplicate filename status. */
				else if(status == DUPLICATE_FILE)
				{
					printf(RED BOLD "| ❌ ERROR : Duplicate file detected   |\n" RESET);
				}

				/* Handle the memory allocation error status. */
				else if(status == MEMORY_ERROR)
				{
					printf(RED BOLD "| ❌ ERROR : Memory allocation failed  |\n" RESET);
				}

				/* Handle the empty file status. */
				else if(status == FILE_EMPTY)
				{
					printf(RED BOLD "| ❌ ERROR : Input file is empty       |\n" RESET);
				}
				else
				{
					printf(RED BOLD "| ❌ ERROR : Database update failed    |\n" RESET);
				}

				printf(GRAY "+--------------------------------------+" RESET "\n");
				break;

			/* Handle the selected menu operation. */
			case 5:
				/* Check whether the database was saved successfully. */
				if(save_database(HT) == SUCCESS)
				{
					printf(GREEN BOLD "| ✅ Database saved successfully       |\n" RESET);
				}
				else
				{
					printf(RED BOLD "| ❌ ERROR : Database saving failed    |\n" RESET);
				}

				printf(GRAY "+--------------------------------------+" RESET "\n");
				break;

			case 6:
				/* Release all allocated database nodes. */
				free_database(HT);

				/* Release the filename list before exiting. */
				free_filename_list(&head);

				printf(BLUE "\n\r✨✨✨   THANK YOU!   ✨✨✨\n\n" RESET);
				break;
 
			/* Handle an invalid menu selection. */
			default:
				printf(YELLOW BOLD "\n⚠️  WARNING\n" RESET YELLOW "   Invalid choice! Please enter a valid choice\n" RESET);
		}
    } while(option != 6 );

    return 0;
}