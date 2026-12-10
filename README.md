# 🔎 Inverted Search — File Indexing and Search System

## 📖 Overview

The **Inverted Search** project is a menu-driven C application that creates an inverted index from multiple input text files. It stores each unique word along with the filenames in which it appears and the number of times it occurs in each file.

The application accepts one or more text filenames through command-line arguments and provides six operations:

1. **Create Database** — reads the supplied files and builds the inverted index.
2. **Display Database** — displays indexed words, hash indexes, filenames, and word counts.
3. **Search Word** — searches for a word and displays the files containing it and its occurrence count.
4. **Update Database** — adds a new input file to the existing database.
5. **Save Database** — saves the current inverted index to a backup text file.
6. **Exit** — releases the dynamically allocated database and filename-list nodes.

The project uses a **hash table with 27 entries**. Each hash-table entry points to a linked list of main nodes, and each main node maintains a linked list of file nodes. This structure maps each indexed word to the files in which it occurs.

## 🎯 Why This Project?

This project provides practical experience in organizing and searching text data using data structures. It demonstrates how an inverted index maps a word to the files in which it occurs, along with its occurrence count.

Key concepts practiced include:

- Command-line argument handling using `argc` and `argv`
- Modular programming in C
- Hash tables and hash-index calculation
- Singly linked lists and multiple linked-list relationships
- Dynamic memory allocation using `malloc()`
- Memory deallocation using `free()`
- File handling using `fopen()`, `fscanf()`, `fprintf()`, `fgetc()`, and `fclose()`
- Word extraction from multiple text files
- Word-to-file mapping and occurrence counting
- Searching and traversing linked lists
- Duplicate filename detection
- Updating an existing database with a new file
- Saving the database in a backup text file
- Input validation and error handling
- Terminal formatting using ANSI escape codes

## 🛠️ Technologies Used

| Technology / Concept | Usage |
| -------------------- | ----- |
| **C** | Core programming language |
| **Command-Line Arguments** | Accepts multiple input text filenames |
| **Hash Table** | Organizes words into 27 indexed buckets |
| **Singly Linked Lists** | Stores filename nodes, indexed-word nodes, and word-to-file nodes |
| **Structures** | Defines filename, main-word, sub-file, and hash-table node layouts |
| **Dynamic Memory Allocation** | Creates database and filename nodes using `malloc()` |
| **Pointers** | Connects hash buckets and linked-list nodes |
| **File Handling** | Reads input files and writes the backup database |
| **String Handling** | Compares words and filenames using `strcmp()` |
| **Database Searching** | Finds a word and displays its file mapping and occurrence counts |
| **Memory Management** | Releases allocated nodes using `free()` |
| **ANSI Escape Codes** | Displays colored menu options, tables, and status messages |
| **Modular Programming** | Separates database creation, display, search, update, save, and common operations |

The project uses standard C headers including `stdio.h`, `string.h`, and `stdlib.h`.

## 🏗️ System Architecture

```text
                     +---------------------------+
                     |          main.c           |
                     | Command-Line Arguments    |
                     | Input File Validation     |
                     | Menu and Operation Control|
                     +-------------+-------------+
                                   |
                                   v
                     +---------------------------+
                     |        inverted.h         |
                     | Structures and Prototypes |
                     | Status Codes and Colors   |
                     +-------------+-------------+
                                   |
               +-------------------+-------------------+
               |                   |                   |
               v                   v                   v
       +---------------+   +---------------+   +---------------+
       |   create.c    |   |  display.c    |   |   search.c    |
       | Read Files    |   | Display Index |   | Search Word   |
       | Extract Words |   | and File Data |   | Show File Map |
       | Build Index   |   |               |   | and Word Count|
       +-------+-------+   +---------------+   +---------------+
               |
               v
       +----------------+
       |  inverted.c    |
       | Hash Table     |
       | Word Insertion |
       | Node Creation  |
       | File List      |
       | Memory Cleanup |
       +-------+--------+
               |
       +-------+-----------------------+
       |                               |
       v                               v
+----------------+             +----------------+
|   update.c     |             |    save.c      |
| Add New File   |             | Save Database  |
| Check Duplicate|             | to Backup File |
| Update Index   |             |                |
+----------------+             +----------------+

                     +---------------------------+
                     |       Inverted Index      |
                     | Hash Table (27 Entries)   |
                     |          |                |
                     |          v                |
                     |      Main Nodes           |
                     |      (Unique Words)       |
                     |          |                |
                     |          v                |
                     |      Sub Nodes            |
                     | (Filename + Word Count)   |
                     +---------------------------+

          Input: Multiple Text Files (.txt)
          Output: Indexed Word / File Name / Word Count
```

## 🔄 Program Flow

```mermaid
flowchart TD
    A([Program Start]) --> B{Input Filenames Supplied?}
    B -->|No| C[Display Usage Message]
    C --> Z([Program Exit])
    B -->|Yes| D[Initialize 27 Hash Table Entries]
    D --> E[Validate Filenames and Build Filename List]
    E --> F{Validation Successful?}
    F -->|No| G[Display Duplicate or Memory Error]
    G --> H[Free Filename List]
    H --> Z
    F -->|Yes| I[Display Input Filename List]
    I --> J[Display Main Menu]
    J --> K{User Selection}
    K -->|1 Create| L[Read Input Files and Extract Words]
    L --> M[Calculate Hash Index and Insert or Update Word Nodes]
    M --> N[Display Creation Status]
    N --> J
    K -->|2 Display| O[Traverse Hash Table and Linked Lists]
    O --> P[Display Word, Index, Filename and Count]
    P --> J
    K -->|3 Search| Q[Read Search Word]
    Q --> R[Calculate Hash Index and Search Bucket]
    R --> S{Word Found?}
    S -->|Yes| T[Display Matching Files and Word Counts]
    S -->|No| U[Display Word Not Found]
    T --> J
    U --> J
    K -->|4 Update| V[Read New Filename]
    V --> W{Duplicate, Missing or Empty File?}
    W -->|Yes| X[Display Update Error]
    W -->|No| Y[Read New File and Add Its Words to Index]
    X --> J
    Y --> AA[Append Filename to Input List]
    AA --> AB[Display Update Status]
    AB --> J
    K -->|5 Save| AC[Read Backup Filename]
    AC --> AD[Write Hash Index, Words, Files and Counts]
    AD --> AE[Display Save Status]
    AE --> J
    K -->|6 Exit| AF[Free Database and Filename List]
    AF --> AG[Display Thank You Message]
    AG --> Z
    K -->|Other| AH[Display Invalid Menu Choice]
    AH --> J
```

## 📂 Project Structure

```text
Inverted-Search_Naveenkumar-Kammar/
│
├── README.md
├── main.c
├── inverted.h
├── inverted.c
├── create.c
├── display.c
├── search.c
├── update.c
├── save.c
│
├── f1.txt
├── f2.txt
├── f3.txt
├── backup.txt
├── a.out
│
└── Sample_Outputs/
    ├── Database_Creation_Success.png
    ├── Database_Display.png
    ├── Database_Save_Success.png
    ├── Database_Update_Success.png
    ├── Invalid_Arguments_Warning.png
    ├── Search_Word_Not_Found.png
    └── Search_Word_Success.png
```

The screenshot filenames above are descriptive names based on the supplied output images. If your actual `Sample_Outputs/` filenames differ, update this section to match your folder.

## 🔑 Key Functions

### 📁 Input File Validation

Input files are supplied through the command line:

```bash
./a.out <file1.txt> <file2.txt> ...
```

The `validate_files()` function:

1. Traverses the filenames supplied through `argv`.
2. Checks each filename against the filenames already stored in the linked list.
3. Rejects a duplicate filename with the `DUPLICATE_FILE` status.
4. Creates a filename node using `create_new_fnode()`.
5. Appends each valid filename node to the filename list.
6. Returns `SUCCESS` when all supplied filenames are processed successfully.

### 🏗️ Create Database

Database creation is performed by `create_database()`.

The database creation process:

1. Traverses the input filename linked list.
2. Opens each input file in read mode using `fopen()`.
3. Reads whitespace-separated words using `fscanf()`.
4. Passes each word and its filename to `add_word_to_database()`.
5. Checks whether a word already exists in its calculated hash bucket.
6. Increments the word count if the word is already associated with the same file.
7. Creates a new sub node if the word occurs in another file.
8. Creates a new main node if the word does not exist in the selected bucket.
9. Closes each input file and reports success or failure.

### 🧮 Hashing and Word Insertion

The `get_index()` function calculates the hash index using the first character of a word:

```c
index = word[0] % 97;
```

The `add_word_to_database()` function inserts words into the inverted index.

The insertion process:

1. Calculates the hash index for the word.
2. Traverses the selected hash bucket's main-node list.
3. Compares the current word with the new word using `strcmp()`.
4. If the word exists, searches its sub-node list for the filename.
5. Increments `word_count` when the filename already exists.
6. Creates and appends a sub node when the word occurs in a new file.
7. Creates a main node and its first sub node when the word is new.
8. Links the new main node into the selected hash bucket.

### 📊 Display Database

The `display_database()` function traverses all 27 hash-table entries.

It displays:

- Hash index
- Indexed word
- Filename containing the word
- Number of occurrences in that file

For words appearing in multiple files, the word and hash index are displayed on the first row, followed by the associated filenames and their individual word counts.

If no indexed entries are available, the application displays a database-empty warning.

### 🔍 Search Word

The `search_database()` function searches for a word entered by the user.

The search process:

1. Reads the search word from the user.
2. Calculates its hash index using `get_index()`.
3. Traverses the main-node list in the selected hash bucket.
4. Compares each stored word with the search word using `strcmp()`.
5. Displays a not-found message if no matching word exists.
6. If found, displays the word and its file count.
7. Traverses the corresponding sub-node list and displays each filename and word count.

### 🔄 Update Database

The `update_database()` function adds a new text file to the existing database.

The update process:

1. Prompts the user to enter a new filename.
2. Checks for extra characters in the input line.
3. Searches the existing filename list to reject duplicate filenames.
4. Opens the new file and checks whether it is empty.
5. Creates a new filename node.
6. Calls `create_database()` to add the new file's words to the existing hash table.
7. Appends the filename node to the input filename list.
8. Returns an appropriate status for success, duplicate file, empty file, memory error, or failure.

### 💾 Save Database

The `save_database()` function stores the current inverted index in a backup text file.

The saving process:

1. Prompts the user to enter a backup filename.
2. Opens the backup file in write mode.
3. Traverses all 27 hash-table entries.
4. Writes each populated hash index.
5. Writes each indexed word and its file count.
6. Writes the associated filenames and their word counts.
7. Checks for file-writing errors and closes the backup file.
8. Returns `SUCCESS` when the save operation completes successfully.

The backup is written as a structured text representation of the current index.

### 🧹 Memory Management

The project uses dynamic memory allocation for filename nodes, main word nodes, and sub file nodes.

| Function | Purpose |
| -------- | ------- |
| `create_new_fnode()` | Allocates and initializes an input filename node |
| `create_main_node()` | Allocates and initializes an indexed-word node |
| `create_sub_node()` | Allocates and initializes a word-to-file node |
| `free_database()` | Frees all main nodes and their associated sub nodes in the hash table |
| `free_filename_list()` | Frees all nodes in the input filename list |

When the user selects Exit, the application releases both the inverted-index nodes and the input filename-list nodes.

### 🛡️ Validation and Error Handling

The application checks:

1. That at least one input filename is supplied through the command line.
2. That duplicate input filenames are not added to the filename list.
3. That memory allocation succeeds when creating linked-list nodes.
4. That input files can be opened and read.
5. That filenames and words fit within their destination structure fields.
6. That an updated filename is not already present in the input list.
7. That an update file is not empty.
8. That the backup file can be opened, written, and closed successfully.
9. That the selected menu option is valid.

The program uses status codes including `SUCCESS`, `FAILURE`, `DUPLICATE_FILE`, `MEMORY_ERROR`, and `FILE_EMPTY` to communicate operation results.

## 💾 File Handling and Database Representation

### 📥 Database Creation

```text
       Input Text Files
          f1.txt, f2.txt
               |
               v
        Open Each File
               |
               v
      Read Words Using fscanf()
               |
               v
       Calculate Hash Index
               |
               v
       Search Existing Word
               |
        +------+------+
        |             |
        v             v
    Word Exists    New Word
        |             |
        v             v
 Check Filename   Create Main Node
        |          and Sub Node
   +----+----+
   |         |
   v         v
Same File  New File
   |         |
   v         v
Increment  Append Sub Node
Word Count
   |         |
   +----+----+
        |
        v
   Inverted Index
```

### 📤 Database Backup

```text
       Inverted Index
              |
              v
     Enter Backup Filename
              |
              v
      Open File in Write Mode
              |
              v
     Traverse Hash Table Entries
              |
              v
       Write Hash Index
              |
              v
       Write Indexed Word
              |
              v
      Write File Count and
       Filename / Word Count
              |
              v
        Close Backup File
              |
              v
          backup.txt
```

Input files are opened in read mode, and the backup file is opened in write mode. The project uses `fscanf()` to extract whitespace-separated words and `fprintf()` to write the indexed database fields into the backup file.

The Save Database operation writes a backup representation of the current index. The supplied implementation does not include a menu option or function to load that backup back into the hash table.

## 🚀 How to Run

### 🔧 Compile

Compile all source files together from the project directory:

```bash
gcc main.c inverted.c create.c display.c search.c update.c save.c
```

The command generates the default executable named `a.out`.

### ▶️ Run

Supply one or more text files as command-line arguments:

```bash
./a.out f1.txt f2.txt
```

The application displays the supplied filenames and then opens the main menu.

### 📋 Menu Operations

```text
1. Create Database
2. Display Database
3. Search Word
4. Update Database
5. Save Database
6. Exit
```

**Create Database**

Select option `1` to read the supplied files and create the inverted index.

**Display Database**

Select option `2` to display the indexed words, hash indexes, filenames, and word counts.

**Search Word**

Select option `3` and enter the word to search:

```text
Enter the word to search: hello
```

**Update Database**

Select option `4` and enter the new text filename:

```text
Enter the filename to update: f3.txt
```

**Save Database**

Select option `5` and enter the backup filename:

```text
Enter the backup filename: backup.txt
```

**Exit**

Select option `6` to free the allocated database and filename-list nodes and exit the application.

### ❌ Invalid Usage Examples

**No input filenames supplied**

```bash
./a.out
```

**Duplicate input filename**

```bash
./a.out f1.txt f1.txt
```

Provide at least one input text filename. The input files must be accessible from the current working directory or supplied with a valid path. The project stores filenames in a 20-character array and words in a 25-character array, so the implementation accepts filenames up to 19 characters and extracted words up to 24 characters.

## 📚 Learnings & Outcomes

- Improved understanding of command-line arguments using `argc` and `argv`.
- Practiced modular C programming by separating database creation, display, search, update, save, and common operations.
- Learned how an inverted index maps words to the files in which they occur.
- Implemented a hash table with 27 entries for word indexing.
- Strengthened understanding of linked lists through filename, main-word, and sub-file nodes.
- Practiced dynamic memory allocation using `malloc()` and memory deallocation using `free()`.
- Implemented word occurrence counting for each input file.
- Practiced searching linked lists using `strcmp()`.
- Implemented duplicate filename validation and database updates.
- Learned to serialize an indexed database into a backup text file using `fprintf()`.
- Strengthened file handling using `fopen()`, `fscanf()`, `fgetc()`, `fprintf()`, `ferror()`, and `fclose()`.
- Improved error handling for file operations, empty files, duplicate inputs, and memory allocation failures.
- Gained practical experience in building a menu-driven file indexing and search application in C.

## ⭐ Project Summary

> **Inverted Search — File Indexing and Search System** is a menu-driven C application that builds an inverted index from multiple text files using a hash table and linked lists. It supports database creation, display, word searching, database updates, and saving the index to a backup file. It demonstrates hashing, linked-list operations, file handling, dynamic memory allocation, word-frequency tracking, and modular programming.

## 👨‍💻 Author

**Naveenkumar Kammar**
