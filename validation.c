#include "inverted_search.h"

/* ================================================================== */
/*  INTERNAL HELPERS                                                  */
/* ================================================================== */

/* Case-insensitive string compare (portable, no strcasecmp dependency) */
static int str_ieq(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
        return 0;

    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

/* Return 1 if file is a directory (or otherwise not a regular file) */
static int is_directory(const char *path)
{
    FILE *f = fopen(path, "r");
    if (f == NULL) return 0;          /* can't open → not our concern here */

    int c = fgetc(f);
    if (c == EOF)
    {
        /* Could be empty OR a directory.  Distinguish via fseek. */
        if (fseek(f, 0, SEEK_END) != 0)
        {
            fclose(f);
            return 1;                 /* seek fails on directories on many OSes */
        }
        long size = ftell(f);
        fclose(f);
        return (size < 0);            /* negative → directory */
    }
    fclose(f);
    return 0;
}

/* Return 1 if file contains only whitespace */
static int is_whitespace_only(FILE *fptr)
{
    int c;
    while ((c = fgetc(fptr)) != EOF)
    {
        if (!isspace((unsigned char)c))
            return 0;
    }
    return 1;
}

/* ================================================================== */
/*  PHASE 1 : FILE VALIDATION                                         */
/* ================================================================== */

/*
 * validate_file()
 * ----------------
 * Checks performed (in order):
 *   1. filename is not NULL / empty
 *   2. extension is ".txt" (case-insensitive)
 *   3. filename is not a directory
 *   4. file exists and is readable
 *   5. file is not empty
 *   6. file does not contain only whitespace
 *
 * Returns 1 on success, 0 on any failure (with a descriptive message).
 */
int validate_file(const char *filename)
{
    /* -------- Step 1 : NULL / empty -------- */
    if (filename == NULL || filename[0] == '\0')
    {
        printf("Error: Invalid filename (NULL or empty)\n");
        return 0;
    }

    /* -------- Step 2 : .txt extension (case-insensitive) -------- */
    const char *extension = strrchr(filename, '.');
    if (extension == NULL || !str_ieq(extension, ".txt"))
    {
        printf("Error: '%s' is not a .txt file\n", filename);
        return 0;
    }

    /* -------- Step 3 : reject directories -------- */
    if (is_directory(filename))
    {
        printf("Error: '%s' is a directory, not a file\n", filename);
        return 0;
    }

    /* -------- Step 4 : open file -------- */
    FILE *fptr = fopen(filename, "r");
    if (fptr == NULL)
    {
        printf("Error: Unable to open file '%s'\n", filename);
        return 0;
    }

    /* -------- Step 5 : empty file -------- */
    int ch = fgetc(fptr);
    if (ch == EOF)
    {
        printf("Error: File '%s' is empty\n", filename);
        fclose(fptr);
        return 0;
    }

    /* -------- Step 6 : whitespace-only file -------- */
    rewind(fptr);
    if (is_whitespace_only(fptr))
    {
        printf("Error: File '%s' contains only whitespace\n", filename);
        fclose(fptr);
        return 0;
    }

    /* -------- Success -------- */
    fclose(fptr);
    return 1;
}

/* ================================================================== */
/*  PHASE 1 : FILE LIST HELPERS                                       */
/* ================================================================== */

/*
 * is_duplicate()
 * --------------
 * Returns 1 if `filename` already appears in the SLL, else 0.
 */
int is_duplicate(FileNode *head, const char *filename)
{
    if (head == NULL || filename == NULL)
        return 0;

    FileNode *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
            return 1;
        temp = temp->link;
    }
    return 0;
}

/*
 * insert_at_last()
 * ----------------
 * Appends a new FileNode holding a *copy* of `filename` at the end of the SLL.
 * Returns 1 on success, 0 on failure (memory error).
 */
int insert_at_last(FileNode **head, const char *filename)
{
    if (head == NULL || filename == NULL || filename[0] == '\0')
        return 0;

    /* ---- Step 1 : allocate node ---- */
    FileNode *new_node = malloc(sizeof(FileNode));
    if (new_node == NULL)
    {
        printf("ERROR: Memory allocation failed (node)\n");
        return 0;
    }

    /* ---- Step 2 : allocate filename buffer ---- */
    new_node->filename = malloc(strlen(filename) + 1);
    if (new_node->filename == NULL)
    {
        printf("ERROR: Memory allocation failed (filename)\n");
        free(new_node);                 /* no leak */
        return 0;
    }

    /* ---- Step 3 : copy filename ---- */
    strcpy(new_node->filename, filename);
    new_node->link = NULL;

    /* ---- Step 4 : insert at end ---- */
    if (*head == NULL)
    {
        *head = new_node;
        return 1;
    }

    FileNode *temp = *head;
    while (temp->link != NULL)
        temp = temp->link;
    temp->link = new_node;
    return 1;
}

/*
 * print_file_list()
 * -----------------
 * Pretty-prints the list of validated files.
 */
void print_file_list(FileNode *head)
{
    if (head == NULL)
    {
        printf("\n(no valid files)\n");
        return;
    }

    printf("\n============ VALID FILES ============\n");
    int idx = 1;
    FileNode *temp = head;
    while (temp != NULL)
    {
        printf(" %2d. %s\n", idx++, temp->filename);
        temp = temp->link;
    }
    printf("=====================================\n");
}

/*
 * free_file_list()
 * ----------------
 * Frees every node + its filename, and sets *head = NULL.
 */
void free_file_list(FileNode **head)
{
    if (head == NULL || *head == NULL)
        return;

    FileNode *temp = *head;
    while (temp != NULL)
    {
        FileNode *next = temp->link;
        free(temp->filename);
        free(temp);
        temp = next;
    }
    *head = NULL;
}

/*
 * count_files()
 * -------------
 * Convenience: returns the number of nodes in the SLL.
 */
int count_files(FileNode *head)
{
    int n = 0;
    while (head != NULL) { n++; head = head->link; }
    return n;
}