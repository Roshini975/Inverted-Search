# Inverted Search Engine in C

## 📌 Project Overview

The **Inverted Search Engine** is a menu-driven application developed using C programming. It uses a hash table and linked lists to create an inverted index of words from multiple text files.

Instead of searching through every file whenever a user searches for a word, the application maintains a database containing each unique word, the files in which it appears, and its frequency in each file.

This makes word searching and file indexing more organized and efficient.

## 🎯 Objectives

- Build an inverted index for multiple text files.
- Identify unique words and their occurrences.
- Search for words across indexed files.
- Maintain word frequency for each file.
- Save and restore the database using backup files.

## 🛠️ Technologies Used

- **Programming Language:** C
- **Data Structures:** Hash Table, Singly Linked List
- **Concepts:** Dynamic Memory Allocation, File Handling, String Manipulation, Pointers
- **Compiler:** GCC

## ⚙️ Features

1. **File Validation**
   - Validates `.txt` file extensions.
   - Checks file existence and readability.
   - Rejects empty and whitespace-only files.
   - Prevents duplicate file entries.

2. **Database Creation**
   - Reads words from multiple text files.
   - Converts words into lowercase.
   - Removes leading and trailing punctuation.
   - Stores unique words in a hash table.

3. **Word Search**
   - Searches for a specific word.
   - Displays the files containing the word.
   - Shows the occurrence count in each file.

4. **Database Display**
   - Displays all indexed words.
   - Shows the number of files containing each word.
   - Displays individual word frequencies.

5. **Database Save**
   - Saves the indexed database into a backup file.

6. **Database Update**
   - Loads the saved database from a backup file.

## 🧠 Data Structure Design

### Hash Table
- Uses an array of 27 slots.
- Slots 0–25 represent letters A–Z.
- Slot 26 handles non-alphabetic starting characters.

### Main Node
Stores:
- Unique word
- Number of files containing the word
- Link to the next main node
- Link to the sub-node list

### Sub Node
Stores:
- Filename
- Word occurrence count
- Link to the next sub-node

## 📂 Project Structure

```text
Inverted-Search/
│
├── main.c
├── Database.c
├── validation.c
├── inverted_search.h
└── README.md
```

## 🚀 Compilation and Execution

### Step 1: Compile

```bash
gcc main.c Database.c validation.c -o inverted_search
```

### Step 2: Run

```bash
./inverted_search file1.txt file2.txt file3.txt
```

On Windows:

```bash
inverted_search.exe file1.txt file2.txt
```

Replace the filenames with your own `.txt` input files.

## 📋 Menu Options

| Option | Operation |
|---|---|
| 1 | Create Database |
| 2 | Display Database |
| 3 | Search Word |
| 4 | Save Database |
| 5 | Update Database |
| 6 | Exit |

## 📊 Example

Suppose the input files contain:

**file1.txt**
```text
apple mango apple orange
```

**file2.txt**
```text
mango banana apple
```

Searching for `apple` produces:

```text
Word       : apple
File Count : 2

File Name                 | Word Count
------------------------------------------
file1.txt                 | 2
file2.txt                 | 1
```

## 📚 Concepts Learned

- Hash table implementation
- Singly linked list operations
- Dynamic memory allocation
- File handling in C
- String processing and manipulation
- Searching and indexing algorithms
- Modular programming
- Memory management and cleanup

## 👩‍💻 Author

**Roshini M**

GitHub: [Roshini975](https://github.com/Roshini975)

---

⭐ If you find this project useful, feel free to explore the source code and learn about inverted indexing using C.
