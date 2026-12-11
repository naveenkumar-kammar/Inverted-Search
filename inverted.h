#ifndef INVERTED_H
#define INVERTED_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* Define operation status codes */
#define SUCCESS 1
#define FAILURE 0
#define DUPLICATE_FILE -1
#define MEMORY_ERROR -2
#define FILE_EMPTY -3

/* ANSI color codes */
#define RESET "\033[0m"
#define BOLD "\033[1m"
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define BLUE "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN "\033[36m"
#define GRAY "\033[90m"
#define WHITE "\033[97m"
#define ORANGE "\033[38;5;208m"

/* Define the filename list node structure */
typedef struct file
{
    char f_name[20];
    struct file *link;
} F_node;

/* Define the word-to-file node structure */
typedef struct Sub
{
    int word_count;
    char filename[20];
    struct Sub *sub_link;
} S_node;

/* Define the indexed word node structure */
typedef struct Main
{
    char word[25];
    int file_count;
    S_node *sub_link;
    struct Main *main_link;
} M_node;

/* Define the hash table entry structure */
typedef struct Hashtable
{
    int index;
    M_node *H_link;
} hash;

/* Declare the hash table initialization function */
void hash_update(hash *HT);

/* Validate input files and build the filename list */
int validate_files(char *argv[], F_node **head);

/* Create a filename list node */
F_node *create_new_fnode(char argv[]);

/* Create the inverted index from the input files */
int create_database(hash *HT, F_node *head);

/* Calculate the hash index for a word */
int get_index(char *word);

/* Insert a word into the inverted index */
int add_word_to_database(hash *HT, char *word, char *filename);

/* Create a file node for an indexed word */
S_node *create_sub_node(char *filename);

/* Create a main node for an indexed word */
M_node *create_main_node(char *word);

/* Display all indexed words and file counts */
void display_database(hash *HT);

/* Search the inverted index for a word */
void search_database(hash *HT);

/* Save the inverted index to a backup file */
int save_database(hash *HT, F_node *head);

/* Add a new file to the existing database */
int update_database(hash *HT, F_node **head);

/* Free all nodes in the inverted index */
void free_database(hash *HT);

/* Free the input filename list */
void free_filename_list(F_node **head);

/* Display the list of input filenames */
void print_filenames(F_node *head);

#endif