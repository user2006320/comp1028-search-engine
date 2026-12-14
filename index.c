/* ============================================================
 * index.c  —  Member 2: Inverted Index
 * (adapted to the common.h shared contract: global indexHead)
 * ============================================================
 * Responsibilities:
 *   - Create the data structure for the index
 *   - Store unique words
 *   - Store document IDs containing each word
 *   - Count word frequencies
 *   - Find words in the index
 * ============================================================
 */

#include "common.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* shared globals (defined here, declared in common.h) */
TermNode *indexHead = NULL;
int       termCount = 0;

/* Walk the term list; return the matching node or NULL. */
TermNode *findTerm(const char *word)
{
    TermNode *cur = indexHead;
    while (cur != NULL)
    {
        if (strcmp(cur->term, word) == 0)
            return cur;
        cur = cur->next;
    }
    return NULL;
}

/* Add one occurrence of word in document docId to the index. */
void insertTerm(const char *word, int docId)
{
    TermNode *term;
    Posting  *p;

    if (word == NULL || word[0] == '\0')
        return;
    if ((int)strlen(word) >= MAX_WORD_LEN)
        return;

    term = findTerm(word);

    if (term == NULL)
    {
        term = (TermNode *)malloc(sizeof(TermNode));
        if (term == NULL)
        {
            printf("Memory allocation failed.\n");
            return;
        }
        strncpy(term->term, word, MAX_WORD_LEN - 1);
        term->term[MAX_WORD_LEN - 1] = '\0';
        term->totalFreq = 0;
        term->postings  = NULL;
        term->next      = indexHead;
        indexHead       = term;
        termCount++;
    }

    term->totalFreq++;

    p = term->postings;
    while (p != NULL)
    {
        if (p->docId == docId)
        {
            p->freq++;
            return;
        }
        p = p->next;
    }

    p = (Posting *)malloc(sizeof(Posting));
    if (p == NULL)
    {
        printf("Memory allocation failed.\n");
        return;
    }
    p->docId = docId;
    p->freq  = 1;
    p->next  = term->postings;
    term->postings = p;
}

/* Build the inverted index from Member 1's loader and tokeniser. */
void buildIndex(void)
{
    char        word[MAX_WORD_LEN];
    char       *text;
    const char *pos;
    int         i;

    loadDocuments(DOCS_FOLDER);

    for (i = 0; i < docCount; i++)
    {
        text = readFile(documents[i].path);
        if (text == NULL)
        {
            printf("Cannot read %s, skipped.\n", documents[i].path);
            continue;
        }

        normalizeText(text);
        pos = text;
        while (nextWord(&pos, word))
        {
            documents[i].wordCount++;
            if (!isStopword(word))
                insertTerm(word, i);
        }

        if (documents[i].wordCount == 0)
            printf("Note: %s has no words.\n", documents[i].name);
        free(text);
    }
}

/* Release all memory used by the index. */
void freeIndex(void)
{
    TermNode *t = indexHead;
    while (t != NULL)
    {
        TermNode *nextTerm = t->next;
        Posting  *p = t->postings;
        while (p != NULL)
        {
            Posting *nextPosting = p->next;
            free(p);
            p = nextPosting;
        }
        free(t);
        t = nextTerm;
    }
    indexHead = NULL;
    termCount = 0;
}
