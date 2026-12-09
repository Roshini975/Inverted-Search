#include "inverted_search.h"

/* ------------------------------------------------------------------ */
/*  Phase 2 : Hash Table                                              */
/* ------------------------------------------------------------------ */

void initialize_hash_table(MainNode *hash_table[HASH_SIZE])
{
    for (int i = 0; i < HASH_SIZE; i++)
        hash_table[i] = NULL;
}

int hash_function(const char *word)
{
    if (word == NULL || word[0] == '\0')
        return 26;

    if (isalpha((unsigned char)word[0]))
        return tolower((unsigned char)word[0]) - 'a';

    return 26;
}

/* FIXED: typo inserrt_db -> insert_db, !filename bug, MAX_WORD_LEW */
int insert_db(MainNode *hash_table[HASH_SIZE], const char *word, const char *filename)
{
    if (!hash_table || !word || !filename)          /* FIX: was !filename */
        return 0;

    if (strlen(word) >= MAX_WORD_LEN ||             /* FIX: was MAX_WORD_LEW */
        strlen(filename) >= MAX_FILENAME_LEN)
        return 0;

    int index = hash_function(word);

    /* Step 1 : search for the word */
    MainNode *main_temp = hash_table[index];
    while (main_temp != NULL)
    {
        if (strcmp(main_temp->word, word) == 0)
            break;
        main_temp = main_temp->main_link;
    }

    /* Step 2 : word not found -> create main node */
    if (main_temp == NULL)
    {
        main_temp = malloc(sizeof(MainNode));
        if (main_temp == NULL)
            return 0;

        strncpy(main_temp->word, word, MAX_WORD_LEN - 1);
        main_temp->word[MAX_WORD_LEN - 1] = '\0';
        main_temp->main_link = NULL;
        main_temp->file_count = 0;
        main_temp->sub_link = NULL;

        /* Step 3 : insert into slot */
        if (hash_table[index] == NULL)
        {
            hash_table[index] = main_temp;
        }
        else
        {
            MainNode *temp = hash_table[index];
            while (temp->main_link != NULL)
                temp = temp->main_link;
            temp->main_link = main_temp;
        }
    }

    /* Step 3 : search filename in sub-list */
    SubNode *sub_temp = main_temp->sub_link;
    while (sub_temp != NULL)
    {
        if (strcmp(sub_temp->filename, filename) == 0)
        {
            sub_temp->word_count++;
            return 1;
        }
        sub_temp = sub_temp->link;
    }

    /* Step 4 : filename not found -> create sub node */
    SubNode *new_sub = malloc(sizeof(SubNode));
    if (new_sub == NULL)
        return 0;

    strncpy(new_sub->filename, filename, MAX_FILENAME_LEN - 1);
    new_sub->filename[MAX_FILENAME_LEN - 1] = '\0';
    new_sub->word_count = 1;
    new_sub->link = NULL;

    /* Step 5 : append to sub-list */
    if (main_temp->sub_link == NULL)
    {
        main_temp->sub_link = new_sub;
    }
    else
    {
        SubNode *temp = main_temp->sub_link;
        while (temp->link != NULL)
            temp = temp->link;
        temp->link = new_sub;
    }

    main_temp->file_count++;
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Utility helpers                                                   */
/* ------------------------------------------------------------------ */

void to_lower_str(char *str)
{
    for (int i = 0; str[i] != '\0'; i++)
        str[i] = tolower((unsigned char)str[i]);
}

/* FIX: this was missing entirely from create_db */
void strip_punctuation(char *word)
{
    int len = (int)strlen(word);
    if (len == 0) return;

    /* trim trailing punctuation */
    while (len > 0 && ispunct((unsigned char)word[len - 1]))
        word[--len] = '\0';

    /* trim leading punctuation */
    int start = 0;
    while (word[start] != '\0' && ispunct((unsigned char)word[start]))
        start++;

    if (start > 0)
        memmove(word, word + start, strlen(word + start) + 1);
}

/* ------------------------------------------------------------------ */
/*  Phase 2 : Database creation                                       */
/* ------------------------------------------------------------------ */

int create_db(FileNode *file_head, MainNode *hash_table[HASH_SIZE])
{
    FileNode *file_temp = file_head;

    while (file_temp != NULL)
    {
        printf("INFO: Processing %s\n", file_temp->filename);
        FILE *fptr = fopen(file_temp->filename, "r");

        if (fptr == NULL)
        {
            printf("ERROR: Failed to open %s\n", file_temp->filename);
            file_temp = file_temp->link;
            continue;
        }

        char word[MAX_WORD_LEN];

        while (fscanf(fptr, "%99s", word) == 1)
        {
            /* lower-case */
            to_lower_str(word);

            /* FIX: actually strip punctuation ("apple," -> "apple") */
            strip_punctuation(word);

            /* FIX: skip words that became empty (e.g. "...") */
            if (word[0] == '\0')
                continue;

            if (!insert_db(hash_table, word, file_temp->filename))
            {
                printf("ERROR: Failed to insert word %s\n", word);
                fclose(fptr);
                return 0;
            }
        }
        fclose(fptr);
        file_temp = file_temp->link;
    }
    printf("INFO: Database Creation Completed\n");
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Display                                                           */
/* ------------------------------------------------------------------ */

void display_db(MainNode *hash_table[HASH_SIZE])
{
    printf("\n================== DATABASE ==================\n");
    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *m_temp = hash_table[i];
        while (m_temp != NULL)
        {
            printf("\n[%2d] Word      : %s\n", i, m_temp->word);
            printf("     File Count : %d\n", m_temp->file_count);

            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL)
            {
                printf("       File : %-20s | Count : %d\n",
                       s_temp->filename, s_temp->word_count);
                s_temp = s_temp->link;
            }
            m_temp = m_temp->main_link;
        }
    }
    printf("\n==============================================\n");
}

/* ------------------------------------------------------------------ */
/*  Phase 3 : Search  (FULLY IMPLEMENTED)                             */
/* ------------------------------------------------------------------ */

/* FIX: previously returned 1 without printing anything */
int search_db(MainNode *hash_table[HASH_SIZE], const char *word)
{
    if (word == NULL || word[0] == '\0' || strlen(word) >= MAX_WORD_LEN)
    {
        printf("Invalid Search word.\n");
        return 0;
    }

    /* Step 1 : copy + lowercase + strip punctuation */
    char search_word[MAX_WORD_LEN];
    strncpy(search_word, word, MAX_WORD_LEN - 1);
    search_word[MAX_WORD_LEN - 1] = '\0';
    to_lower_str(search_word);
    strip_punctuation(search_word);

    if (search_word[0] == '\0')
    {
        printf("Invalid Search word.\n");
        return 0;
    }

    /* Step 2 : hash index */
    int index = hash_function(search_word);

    /* Step 3 : search slot */
    MainNode *m_temp = hash_table[index];
    while (m_temp != NULL)
    {
        if (strcmp(m_temp->word, search_word) == 0)
        {
            /* Step 4 : display word information */
            printf("\n==========================================\n");
            printf(" Word       : %s\n", m_temp->word);
            printf(" File Count : %d\n", m_temp->file_count);
            printf("------------------------------------------\n");
            printf(" %-25s | %s\n", "File Name", "Word Count");
            printf("------------------------------------------\n");

            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL)
            {
                printf(" %-25s | %d\n",
                       s_temp->filename, s_temp->word_count);
                s_temp = s_temp->link;
            }
            printf("==========================================\n");
            return 1;
        }
        m_temp = m_temp->main_link;
    }

    printf("Word \"%s\" not found in database.\n", search_word);
    return 0;
}

/* ------------------------------------------------------------------ */
/*  Phase 4 : Save                                                    */
/* ------------------------------------------------------------------ */

/*
 * Backup format (one line per word):
 *    #word;file_count;file1:count,file2:count,...
 * Example:
 *    #apple;2;file1.txt:3,file2.txt:1
 */
int save_db(MainNode *hash_table[HASH_SIZE], const char *backup_filename)
{
    if (hash_table == NULL || backup_filename == NULL)
        return 0;

    FILE *fptr = fopen(backup_filename, "w");
    if (fptr == NULL)
    {
        printf("ERROR: Cannot create backup file %s\n", backup_filename);
        return 0;
    }

    int words_saved = 0;

    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *m_temp = hash_table[i];
        while (m_temp != NULL)
        {
            fprintf(fptr, "#%s;%d;", m_temp->word, m_temp->file_count);

            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL)
            {
                fprintf(fptr, "%s:%d", s_temp->filename, s_temp->word_count);
                if (s_temp->link != NULL)
                    fprintf(fptr, ",");
                s_temp = s_temp->link;
            }
            fprintf(fptr, "\n");
            words_saved++;

            m_temp = m_temp->main_link;
        }
    }

    fclose(fptr);
    printf("INFO: Database saved to \"%s\" (%d words).\n",
           backup_filename, words_saved);
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Phase 5 : Update  (loads backup file into hash table)             */
/* ------------------------------------------------------------------ */

int update_db(MainNode *hash_table[HASH_SIZE], const char *backup_filename)
{
    if (hash_table == NULL || backup_filename == NULL)
        return 0;

    FILE *fptr = fopen(backup_filename, "r");
    if (fptr == NULL)
    {
        printf("ERROR: Cannot open backup file %s\n", backup_filename);
        return 0;
    }

    char line[1024];
    int words_loaded = 0;

    while (fgets(line, sizeof(line), fptr) != NULL)
    {
        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] != '#')
            continue;

        /* ---- token 1 : word ---- */
        char *saveptr1 = NULL;
        char *token = strtok_r(line + 1, ";", &saveptr1);
        if (token == NULL) continue;

        char word[MAX_WORD_LEN];
        strncpy(word, token, MAX_WORD_LEN - 1);
        word[MAX_WORD_LEN - 1] = '\0';

        /* ---- token 2 : file_count (recomputed, ignored) ---- */
        if (strtok_r(NULL, ";", &saveptr1) == NULL) continue;

        /* ---- token 3 : file list ---- */
        char *file_list = strtok_r(NULL, ";", &saveptr1);
        if (file_list == NULL) continue;

        char *saveptr2 = NULL;
        char *pair = strtok_r(file_list, ",", &saveptr2);

        while (pair != NULL)
        {
            char *colon = strrchr(pair, ':');
            if (colon != NULL)
            {
                *colon = '\0';
                const char *fname = pair;
                int count = atoi(colon + 1);

                if (strlen(fname) < MAX_FILENAME_LEN && count > 0)
                {
                    /* insert 'count' times -> word_count becomes count */
                    for (int c = 0; c < count; c++)
                        insert_db(hash_table, word, fname);
                }
            }
            pair = strtok_r(NULL, ",", &saveptr2);
        }
        words_loaded++;
    }

    fclose(fptr);
    printf("INFO: Database updated from \"%s\" (%d words loaded).\n",
           backup_filename, words_loaded);
    return 1;
}

/* ------------------------------------------------------------------ */
/*  Cleanup                                                           */
/* ------------------------------------------------------------------ */

void free_db(MainNode *hash_table[HASH_SIZE])
{
    for (int i = 0; i < HASH_SIZE; i++)
    {
        MainNode *m_temp = hash_table[i];
        while (m_temp != NULL)
        {
            MainNode *m_next = m_temp->main_link;

            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL)
            {
                SubNode *s_next = s_temp->link;
                free(s_temp);
                s_temp = s_next;
            }
            free(m_temp);
            m_temp = m_next;
        }
        hash_table[i] = NULL;
    }
}

