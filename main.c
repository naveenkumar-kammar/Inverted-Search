#include "inverted.h"

/* Run the menu-driven inverted search application */
int main(int argc, char *argv[])
{
	/* Declaring variables */
	F_node *head = NULL;
	hash HT[27];
	int status;
	int option = 0;
	int database_created = 0;
	char input[100];
	char *endptr;
	long choice;
	int i;

	/* Check whether any input filenames were supplied */
	if (argc == 1)
	{
		printf(RED BOLD "\n⚠️  WARNING\n" RESET RED "   Usage: ./a.out <file1.txt> <file2.txt> ...\n\n" RESET);
		return 1;
	}

	printf(BOLD CYAN "\n+=======================================+\n" RESET);
	printf(BOLD BLUE "|         🔍 INVERTED SEARCH            |\n" RESET);
	printf(BLUE "|    FILE INDEXING AND SEARCH SYSTEM    |\n" RESET);
	printf(BOLD CYAN "+=======================================+\n" RESET);

	/* Initialize all hash table entries */
	hash_update(HT);

	/* Validate the input filenames */
	status = validate_files(argv, &head);

	/* Check whether the input files were validated successfully */
	if (status == SUCCESS)
	{
		printf(BOLD BLUE "\n📁 INPUT FILES\n" RESET);
		print_filenames(head);
	}

	/* Handle the duplicate filename status */
	else if (status == DUPLICATE_FILE)
	{
		printf(RED BOLD "\n| ❌ ERROR: Duplicate input file found\n\n" RESET);
	}

	/* Handle the memory allocation error status */
	else if (status == MEMORY_ERROR)
	{
		printf(RED BOLD "\n| ❌ ERROR : Memory allocation failed\n\n" RESET);
	}

	/* Handle the empty input file status */
	else if (status == FILE_EMPTY)
	{
		printf(RED BOLD "\n| ❌ ERROR : Input file is empty\n\n" RESET);
	}

	/* Handle other file validation errors */
	else
	{
		printf(RED BOLD "\n| ❌ ERROR : File validation failed\n\n" RESET);
	}

	/* Stop execution if input file validation failed */
	if (status != SUCCESS)
	{
		/* Release the filename list before exiting */
		free_filename_list(&head);
		return 1;
	}

	/* Display the main menu until the user selects Exit */
	do
	{
		/* Display the main menu and available operations */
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

		/* Prompt the user to select a menu option */
		printf(YELLOW "Enter your choice : " RESET);

		/* Read the complete menu input line */
		if (fgets(input, sizeof(input), stdin) == NULL)
		{
			printf(YELLOW "\nInput stream closed Exiting application\n" RESET);
			option = 6;
			break;
		}

		/* Check whether the complete input line was read */
		if (strchr(input, '\n') == NULL && !feof(stdin))
		{
			/* Clear the remaining characters from the input line */
			while ((i = getchar()) != '\n' && i != EOF)
				;

			printf(RED "\n⚠️  Invalid input!\n   Please enter a number from 1 to 6.\n" RESET);
			continue;
		}

		/* Convert the input string into an integer */
		choice = strtol(input, &endptr, 10);

		/* Check whether the conversion failed */
		if (endptr == input)
		{
			printf(RED "\n⚠️  Invalid input!\n   Please enter a number from 1 to 6.\n" RESET);
			continue;
		}

		/* Skip any remaining whitespace characters */
		while (isspace((unsigned char)*endptr))
		{
			endptr++;
		}

		/* Check whether extra non-whitespace characters exist */
		if (*endptr != '\0')
		{
			printf(RED "\nInvalid input! Please enter a valid number\n" RESET);
			continue;
		}

		/* Check whether the selected option is within the valid range */
		if (choice < 1 || choice > 6)
		{
			printf(YELLOW BOLD "\n⚠️  WARNING\n" RESET YELLOW "   Invalid choice! Please enter a choice from 1 to 6.\n" RESET);
			continue;
		}

		/* Store the validated menu selection */
		option = (int)choice;

		/* Select an operation based on the user's choice */
		switch (option)
		{
			/* Handle database creation */
			case 1:

				/* Prevent repeated database creation */
				if (database_created == 1)
				{
					printf(ORANGE "\n⚠️  Database already exists\n" RESET);
					printf(YELLOW "   Creation is not required again\n" RESET);
				}
				else
				{
					printf(GRAY "\n+--------------------------------------+" RESET "\n");

					/* Check whether database creation succeeded */
					status = create_database(HT, head);

					if (status == SUCCESS)
					{
						/* Mark the database as successfully created */
						database_created = 1;

						printf(GREEN "| ✅ Database created successfully     |\n" RESET);
					}
					else
					{
						printf(RED "| ❌ ERROR : Database creation failed  |\n" RESET);
					}
					
					printf(GRAY "+--------------------------------------+" RESET "\n");
				}

				break;

			/* Handle database display */
			case 2:
				/* Check whether the database has been created */
				if (database_created == 0)
				{
					printf(YELLOW "\n⚠️  Create the database first\n" RESET);
				}
				else
				{
					/* Display the current database contents */
					display_database(HT);
				}
				break;

			/* Handle word searching */
			case 3:
				/* Check whether the database has been created */
				if (database_created == 0)
				{
					printf(YELLOW "\n⚠️  Create the database first\n" RESET);
				}
				else
				{
					/* Search for a word in the database */
					search_database(HT);
				}
				break;

			/* Handle database updating */
			case 4:
				/* Check whether the database has been created */
				if (database_created == 0)
				{
					printf(YELLOW "\n⚠️  Create the database first\n" RESET);
					break;
				}

				/* Store the operation status */
				status = update_database(HT, &head);

				printf(GRAY "\n+--------------------------------------+" RESET "\n");

				/* Check the result of the database update */
				if (status == SUCCESS)
				{
					printf(GREEN BOLD "| ✅ Database updated successfully     |\n" RESET);
				}

				/* Handle the duplicate filename status */
				else if (status == DUPLICATE_FILE)
				{
					printf(RED BOLD "| ❌ ERROR : Duplicate file detected   |\n" RESET);
				}

				/* Handle the memory allocation error status */
				else if (status == MEMORY_ERROR)
				{
					printf(RED BOLD "| ❌ ERROR : Memory allocation failed  |\n" RESET);
				}

				/* Handle the empty file status */
				else if (status == FILE_EMPTY)
				{
					printf(RED BOLD "| ❌ ERROR : Input file is empty       |\n" RESET);
				}
				else
				{
					printf(RED BOLD "| ❌ ERROR : Database update failed    |\n" RESET);
				}

				printf(GRAY "+--------------------------------------+" RESET "\n");
				break;

			/* Handle database saving */
			case 5:
				/* Check whether the database has been created */
				if (database_created == 0)
				{
					printf(YELLOW "\n⚠️  Create the database first\n" RESET);
					break;
				}

				/* Check whether the database was saved successfully */
				if (save_database(HT, head) == SUCCESS)
				{
					printf(GREEN BOLD "| ✅ Database saved successfully       |\n" RESET);
				}
				else
				{
					printf(RED BOLD "| ❌ ERROR : Database saving failed    |\n" RESET);
				}

				printf(GRAY "+--------------------------------------+" RESET "\n");
				break;

			/* Handle application exit */
			case 6:
				printf(BLUE "\n\r✨✨✨   THANK YOU!   ✨✨✨\n\n" RESET);
				break;
		}
	} while (option != 6);

	/* Release all allocated database nodes */
	free_database(HT);

	/* Release the filename list before exiting */
	free_filename_list(&head);

	return 0;
}