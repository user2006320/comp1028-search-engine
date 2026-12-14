/* ============================================================
 * loader.c  -  Member 1: Document Loading
 * ============================================================
 *   loadDocuments()  finds every .txt file in a folder
 *   readFile()       reads one whole file into memory
 *   viewDocument()   prints one document by its ID
 * ============================================================
 */

#include "common.h"

#include <dirent.h>     /* opendir, readdir (gcc / MinGW) */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Document documents[MAX_DOCS];
int      docCount = 0;

/* 1 if the file name ends in ".txt" (any capitals). */
static int isTxtFile(const char *name)
{
    size_t len = strlen(name);

    if (len < 5)
        return 0;

    name += len - 4;                        /* last four characters */
    return name[0] == '.' &&
           (name[1] == 't' || name[1] == 'T') &&
           (name[2] == 'x' || name[2] == 'X') &&
           (name[3] == 't' || name[3] == 'T');
}

/* Comparison function for qsort: alphabetical by file name. */
static int compareNames(const void *a, const void *b)
{
    return strcmp(((const Document *)a)->name, ((const Document *)b)->name);
}

/* Read a whole file into a new string. The caller must free() it.
 * Returns NULL if the file cannot be opened or memory runs out. */
char *readFile(const char *path)
{
    FILE  *fp;
    char  *text, *bigger;
    size_t size = 0;            /* characters read so far */
    size_t capacity = 4096;     /* space allocated        */
    size_t n;

    fp = fopen(path, "rb");
    if (fp == NULL)
        return NULL;

    text = malloc(capacity);
    if (text == NULL)
    {
        fclose(fp);
        return NULL;
    }

    /* keep one byte free for the final '\0' */
    while ((n = fread(text + size, 1, capacity - size - 1, fp)) > 0)
    {
        size += n;
        if (size == capacity - 1)           /* full: double the space */
        {
            capacity *= 2;
            bigger = realloc(text, capacity);
            if (bigger == NULL)
            {
                free(text);
                fclose(fp);
                return NULL;
            }
            text = bigger;
        }
    }

    if (ferror(fp))
    {
        free(text);
        fclose(fp);
        return NULL;
    }

    fclose(fp);
    text[size] = '\0';
    return text;
}

/* Find the .txt files in a folder and give each one an ID.
 * IDs follow alphabetical order, so they are the same every run.
 * Returns the number of documents. */
int loadDocuments(const char *folder)
{
    DIR           *dir;
    struct dirent *entry;
    int            i, written;
    int            skipped = 0;

    docCount = 0;

    dir = opendir(folder);
    if (dir == NULL)
    {
        printf("Cannot open folder '%s'.\n", folder);
        return 0;
    }

    while ((entry = readdir(dir)) != NULL)
    {
        Document *d;

        if (!isTxtFile(entry->d_name))
            continue;

        if (docCount >= MAX_DOCS || strlen(entry->d_name) >= MAX_NAME_LEN)
        {
            skipped++;
            continue;
        }

        d = &documents[docCount];
        strcpy(d->name, entry->d_name);     /* length checked above */

        written = snprintf(d->path, MAX_PATH_LEN, "%s/%s", folder, entry->d_name);
        if (written < 0 || written >= MAX_PATH_LEN)
        {
            skipped++;
            continue;
        }

        d->wordCount = 0;
        docCount++;
    }
    closedir(dir);

    qsort(documents, docCount, sizeof(Document), compareNames);

    for (i = 0; i < docCount; i++)
        documents[i].id = i;

    if (skipped > 0)
        printf("Warning: %d file(s) skipped (limit %d, or name too long).\n",
               skipped, MAX_DOCS);

    return docCount;
}

/* Print the text of one document. */
void viewDocument(int docId)
{
    char *text;

    if (docId < 0 || docId >= docCount)
    {
        printf("No document with ID %d.\n", docId);
        return;
    }

    text = readFile(documents[docId].path);
    if (text == NULL)
    {
        printf("Cannot read %s.\n", documents[docId].path);
        return;
    }

    printf("\n----- [%d] %s (%d words) -----\n",
           docId, documents[docId].name, documents[docId].wordCount);
    printf("%s\n", text[0] != '\0' ? text : "(this file is empty)");
    free(text);
}
