#include "inverted_search.h"

/* ---------------------------------------------------------------- */
/*  Internal helpers                                                */
/* ---------------------------------------------------------------- */

static void print_menu(void)
{
    printf("\n=========== INVERTED SEARCH MENU ===========\n");
    printf(" 1. Create Database\n");
    printf(" 2. Display Database\n");
    printf(" 3. Search Word\n");
    printf(" 4. Save Database\n");
    printf(" 5. Update Database (from backup)\n");
    printf(" 6. Exit\n");
    printf("============================================\n");
    printf(" Enter choice: ");
    fflush(stdout);                          /* FIX #7 */
}

/* Return 1 if hash_table has at least one entry */
static int db_is_empty(MainNode *hash_table[HASH_SIZE])
{
    for (int i = 0; i < HASH_SIZE; i++)
        if (hash_table[i] != NULL)
            return 0;
    return 1;
}

/* Safe prompt + read into buffer; returns 1 on success, 0 on empty */
static int read_string(const char *prompt, char *buf, size_t buflen)
{
    if (buf == NULL || buflen == 0)
        return 0;

    if (prompt) { printf("%s", prompt); fflush(stdout); }

    /* Create a format string like "%99s" based on buflen */
    char fmt[32];
    snprintf(fmt, sizeof(fmt), "%%%zus", buflen - 1);

    if (scanf(fmt, buf) != 1)
    {
        while (getchar() != '\n');
        return 0;
    }
    return 1;
}
/* ---------------------------------------------------------------- */
/*  main                                                            */
/* ---------------------------------------------------------------- */

int main(int argc, char *argv[])
{
    if (argc == 1)
    {
        printf("Usage: %s file1.txt [file2.txt ...]\n", argv[0]);
        return 1;
    }

    /* ================= Phase 1 : file validation ================= */
    FileNode *head = NULL;
    int accepted = 0, rejected = 0;

    for (int i = 1; i < argc; i++)
    {
        if (!validate_file(argv[i]))          { rejected++; continue; }
        if (is_duplicate(head, argv[i]))
        {
            printf("Error: Duplicate file '%s' — skipped\n", argv[i]);
            rejected++; continue;
        }
        if (insert_at_last(&head, argv[i]))
        {
            printf("INFO: '%s' added successfully\n", argv[i]);
            accepted++;
        }
        else
        {
            rejected++;
        }
    }

    printf("\n---- File summary: %d accepted, %d rejected ----\n",
           accepted, rejected);

    /* ================= Phase 2 : create database ================= */
    MainNode *hash_table[HASH_SIZE];
    initialize_hash_table(hash_table);

    int db_created = 0;

    if (head != NULL)
    {
        if (create_db(head, hash_table))
        {
            printf("Database created SUCCESSFULLY!\n");
            db_created = 1;
        }
        else
        {
            /* FIX #1 / #8 : roll back partial inserts */
            printf("Database creation FAILED — rolling back\n");
            free_db(hash_table);
            initialize_hash_table(hash_table);
        }
    }
    else
    {
        printf("No valid files — database not created.\n");
    }

    /* ================= Interactive menu ========================== */
    int choice;
    char word[MAX_WORD_LEN];
    char backup[MAX_FILENAME_LEN];

    while (1)
    {
        print_menu();
        if (scanf("%d", &choice) != 1) { while (getchar() != '\n'); continue; }

        switch (choice)
        {
        case 1:  /* Create Database */
            if (db_created)
            {
                printf("Database already created.\n");
                break;
            }
            if (head == NULL)
            {
                printf("No valid files to process.\n");
                break;
            }
            if (!db_is_empty(hash_table))
            {
                /* FIX #8 : protect against silent double-insertion */
                printf("Hash table not empty — clear it first (use Update or restart).\n");
                break;
            }
            if (create_db(head, hash_table))
            {
                printf("Database created SUCCESSFULLY!\n");
                db_created = 1;
            }
            else
            {
                printf("Database creation FAILED — rolling back\n");
                free_db(hash_table);
                initialize_hash_table(hash_table);
            }
            break;

        case 2:  /* Display Database */
            if (db_is_empty(hash_table))
                printf("Database is empty.\n");
            else
                display_db(hash_table);
            break;

        case 3:  /* Search */
            if (db_is_empty(hash_table))
            {
                printf("Database is empty — create or update first.\n");
                break;
            }
            if (!read_string("Enter word to search: ", word, sizeof(word)))
            {
                printf("Invalid input.\n");
                break;
            }
            search_db(hash_table, word);
            break;

        case 4:  /* Save */
            if (db_is_empty(hash_table))
            {
                printf("Database is empty — nothing to save.\n");
                break;
            }
            if (!read_string("Enter backup filename: ", backup, sizeof(backup)))
            {
                printf("Invalid input.\n");
                break;
            }
            save_db(hash_table, backup);
            break;

        case 5:  /* Update */
            if (!read_string("Enter backup filename to load: ", backup, sizeof(backup)))
            {
                printf("Invalid input.\n");
                break;
            }
            /* FIX #4 : only mark created on success */
            if (update_db(hash_table, backup))
                db_created = 1;
            break;

        case 6:  /* Exit */
            free_db(hash_table);
            free_file_list(&head);
            printf("Exiting...\n");
            return 0;

        default:
            printf("Invalid choice. Try again.\n");
        }
    }
    return 0;
}