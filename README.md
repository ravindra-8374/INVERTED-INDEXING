# Inverted Indexing Using C

**A File-Based Word Indexing and Retrieval System Using Hash Tables and Linked Lists**

---

## Project Overview

Inverted Indexing is a C-based application designed to organize, index, and retrieve words from multiple text files efficiently.

The application reads multiple input files, extracts individual words, and creates an inverted index that maps each unique word to the files in which it appears. It also maintains the occurrence count of each word within individual files.

The project uses a **Hash Table, Singly Linked Lists, and Doubly Linked Lists** to organize and manage the indexed information.

It also provides database persistence through file handling, allowing users to save the generated index and restore it whenever required.

## Project Objectives

- Implement an inverted indexing mechanism using C.
- Organize unique words using a hash table.
- Maintain word occurrence counts across multiple files.
- Retrieve file information associated with a searched word.
- Implement database storage and restoration.
- Apply dynamic memory allocation and file handling concepts.

## Key Features

| Feature | Description |
|---|---|
| Create Database | Creates an inverted index from multiple text files. |
| Display Database | Displays indexed words, file counts, filenames, and word frequencies. |
| Search Database | Searches for a word and retrieves its associated file information. |
| Save Database | Stores the generated database in a `.txt` file. |
| Update Database | Restores a previously saved database from a text file. |
| Exit | Terminates the application. |

## Data Structures Used

### 1. Hash Table (`hash_t`)

- Implemented using an array of 27 indexes.
- Indexes 0–25 represent the English alphabet (A–Z).
- Index 26 stores words beginning with digits and special characters.
- Each index maintains a pointer to the first main node.

### 2. Main Node (`main_t`)

Each main node represents a unique word in the database.

**Structure Members:**

| Member | Description |
|---|---|
| `word[MAX_WORD]` | Stores the unique word. |
| `file_count` | Stores the number of files containing the word. |
| `sub_link` | Points to the first sub-node. |
| `next_main_link` | Points to the next main node. |

### 3. Sub Node (`sub_t`)

Each sub-node maintains the information about a particular file containing the corresponding word.

**Structure Members:**

| Member | Description |
|---|---|
| `word_count` | Number of occurrences of the word in the file. |
| `file_name[MAX_FILENAME]` | Stores the filename. |
| `next_sub_link` | Points to the next sub-node. |

### 4. Doubly Linked List (`Dlist`)

Used to maintain the list of input filenames provided through command-line arguments.

**Structure Members:**

| Member | Description |
|---|---|
| `prev` | Points to the previous filename node. |
| `file_name[MAX_FILENAME]` | Stores the input filename. |
| `next` | Points to the next filename node. |

## Data Structure Relationship

The project maintains the following relationship:

```text
                 HASH TABLE
              (27 Indexes: 0-26)
                      |
                      v
               MAIN NODE LIST
                      |
          +-----------+-----------+
          |                       |
          v                       v
      MAIN NODE 1             MAIN NODE 2
      Word: apple             Word: mango
      File Count: 2           File Count: 2
          |                       |
          v                       v
       SUB NODE LIST           SUB NODE LIST
          |                       |
     +----+----+             +----+----+
     |         |             |         |
     v         v             v         v
   f1.txt    f2.txt        f1.txt    f2.txt
   Count: 2  Count: 1      Count: 1  Count: 2
```

Each hash index points to a linked list of main nodes. Every main node points to its own linked list of sub-nodes.

## Working Methodology

1. **Input Validation:** Accepts multiple `.txt` files through command-line arguments and validates their availability.
2. **File Management:** Maintains the validated input filenames using a doubly linked list.
3. **File Processing:** Reads words from each input file.
4. **Hash Index Calculation:** Determines the appropriate hash index based on the first character of each word.
5. **Word Insertion:** Checks whether the word already exists in the corresponding main-node list.
6. **Occurrence Tracking:** Updates the word count if the word already exists in a file.
7. **Sub-Node Creation:** Creates a new sub-node when the same word appears in another file.
8. **Database Display:** Displays the complete inverted index.
9. **Database Search:** Retrieves the files and occurrence counts associated with a searched word.
10. **Database Storage:** Saves the indexed information into a text file.
11. **Database Restoration:** Reconstructs the hash table and linked-list structures from the saved database.

## Technologies and Concepts

**Programming Language**
- C

**Data Structures**
- Hash Tables
- Singly Linked Lists
- Doubly Linked Lists

**Programming Concepts**
- Pointers and Structures
- Dynamic Memory Allocation
- File Handling
- String Manipulation
- Command-Line Arguments
- Searching and Data Organization

## Project Structure

```text
INVERTED-INDEXING/
│
├── main.c
├── header.h
│
├── create_database.c
├── display_database.c
├── search_database.c
├── save_database.c
├── update_database.c
├── validate_arguments.c
│
├── input1.txt
├── input2.txt
│
└── README.md
```

*Note: Adjust the source filenames and folder structure to match the actual project files.*

## Compilation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/ravindra-8374/INVERTED-INDEXING.git
```

### Step 2: Navigate to the Project Directory

```bash
cd INVERTED-INDEXING
```

### Step 3: Compile the Source Files

```bash
gcc *.c -o inverted_index
```

### Step 4: Execute the Application

```bash
./inverted_index input1.txt input2.txt
```

Provide valid `.txt` files as command-line arguments.

## Application Menu

```text
============================================::MENU::================================================
1.Create Database
2.Display Database
3.Search Database
4.Save Database
5.Update Database
6.Exit()
=============================================::::::::================================================
Enter the Option :
```

## Database Persistence

The application supports saving and restoring the inverted index through file handling.

**Save Database**
- Serializes the hash table and linked-list information.
- Stores indexed words, file counts, filenames, and word frequencies.
- Saves the information in a `.txt` file.

**Update Database**
- Reads the previously saved database.
- Extracts the stored information.
- Reconstructs the main-node and sub-node linked lists.
- Restores the indexed data into the hash table.

This functionality allows the saved database to be reused without processing the original input files again.

## Learning Outcomes

Through this project, I gained practical experience in:

- Implementing hash tables and linked-list data structures.
- Managing dynamically allocated memory.
- Handling multiple files using C file operations.
- Working with pointers and structures.
- Implementing searching and indexing techniques.
- Saving and restoring structured data using files.
- Understanding the relationship between different data structures.

##  Author

**Venkata Ravindra Nandhem**

B.Tech – Electronics and Communication Engineering

GitHub: [ravindra-8374](https://github.com/ravindra-8374)

---

If you find this project interesting, feel free to explore the repository!