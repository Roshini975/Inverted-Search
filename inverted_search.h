#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#define HASH_SIZE           27
#define MAX_WORD_LEN        100
#define MAX_FILENAME_LEN    100

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct FileNode
{
    char *filename;
    struct FileNode *link;
} FileNode;

typedef struct SubNode
{
    char filename[MAX_FILENAME_LEN];
    int  word_count;
    struct SubNode *link;
} SubNode;

typedef struct MainNode
{
    char word[MAX_WORD_LEN];
    int  file_count;
    struct MainNode *main_link;
    struct SubNode  *sub_link;
} MainNode;

/* Phase 1 : Validation */
int  validate_file(const char *filename);
int  is_duplicate(FileNode *head, const char *filename);
int  insert_at_last(FileNode **head, const char *filename);
void print_file_list(FileNode *head);
void free_file_list(FileNode **head);
int  count_files(FileNode *head);


/* Phase 2 */
void initialize_hash_table(MainNode *hash_table[HASH_SIZE]);
int  hash_function(const char *word);
int  insert_db(MainNode *hash_table[HASH_SIZE], const char *word, const char *filename);  /* was inserrt_db */
int  create_db(FileNode *file_head, MainNode *hash_table[HASH_SIZE]);
void display_db(MainNode *hash_table[HASH_SIZE]);

/* Phase 3 */
int  search_db(MainNode *hash_table[HASH_SIZE], const char *word);

/* Phase 4 */
int  save_db(MainNode *hash_table[HASH_SIZE], const char *backup_filename);

/* Phase 5 */
int  update_db(MainNode *hash_table[HASH_SIZE], const char *backup_filename);

/* Utilities */
void to_lower_str(char *str);
void strip_punctuation(char *word);
void free_db(MainNode *hash_table[HASH_SIZE]);

#endif