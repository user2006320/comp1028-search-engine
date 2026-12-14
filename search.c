/* ============================================================
 * search.c  -  Member 3: Search Engine & Ranking
 * Project:   Football Information Search Engine
 *            (search players, clubs, leagues, trophies...)
 * ============================================================
 * Responsibilities:
 *   1. Let the user enter keywords (e.g. "messi barcelona")
 *   2. Search using the inverted index (built by Member 2)
 *   3. Find matching football documents
 *   4. Calculate relevance scores
 *   5. Sort documents by highest score
 *   6. Display the top 5 or 10 results
 *
 * Functions implemented:
 *   searchDocuments()
 *   calculateScore()
 *   sortResults()
 *   displayResults()
 *
 * The query is normalized with Member 1's normalizeText() and
 * nextWord(), so a typed word always matches the indexed word.
 * ============================================================
 */

#include "common.h"

#include <stdio.h>
#include <string.h>

#define TOP_N_DEFAULT 10   /* display the top 5 or 10 results */

/* last search, kept so Member 4 can save it into a report */
SearchResult lastResults[MAX_DOCS];
int  lastResultCount = 0;
char lastQuery[MAX_QUERY_LEN] = "";

/* ------------------------------------------------------------
 * calculateScore()
 * ------------------------------------------------------------
 * Calculates the relevance score of ONE document for the
 * query words. Score = sum of each query word's frequency
 * in that document (taken from the inverted index).
 *
 * Example: query "messi goals"
 *   -> doc01.txt contains "messi" x8 and "goals" x4
 *   -> score = 8 + 4 = 12
 * ------------------------------------------------------------ */
int calculateScore(char queryWords[][MAX_WORD_LEN], int queryCount, int docId)
{
    int score = 0;
    int q;

    for (q = 0; q < queryCount; q++)
    {
        /* findTerm() is Member 2's function:
         * returns the term node in the linked-list index,
         * or NULL if the word is not indexed.               */
        TermNode *term = findTerm(queryWords[q]);
        Posting  *p;

        if (term == NULL)
            continue;                       /* word not indexed */

        /* Walk the term's posting list; if this document
         * contains the term, add its frequency to the score. */
        for (p = term->postings; p != NULL; p = p->next)
        {
            if (p->docId == docId)
            {
                score += p->freq;
                break;
            }
        }
    }
    return score;
}

/* ------------------------------------------------------------
 * sortResults()
 * ------------------------------------------------------------
 * Sorts the results array by score, highest first.
 * Simple bubble sort: the result set is at most MAX_DOCS
 * documents, and because bubble sort is stable, documents
 * with equal scores keep ascending document-ID order -
 * our consistent tie-breaking rule.
 * ------------------------------------------------------------ */
void sortResults(SearchResult results[], int count)
{
    int i, j;
    for (i = 0; i < count - 1; i++)
    {
        for (j = 0; j < count - 1 - i; j++)
        {
            if (results[j].score < results[j + 1].score)
            {
                SearchResult temp = results[j];
                results[j]         = results[j + 1];
                results[j + 1]     = temp;
            }
        }
    }
}

/* ------------------------------------------------------------
 * displayResults()
 * ------------------------------------------------------------
 * Prints the top N results (N = 5 or 10) to the screen.
 * ------------------------------------------------------------ */
void displayResults(SearchResult results[], int count, int topN)
{
    int i;

    if (count == 0)
    {
        printf("\nNo matching documents found.\n");
        printf("Tip: try player names (messi, ronaldo), club names\n");
        printf("(barcelona, liverpool) or keywords (goals, trophy).\n");
        return;
    }

    if (topN > count)
        topN = count;

    printf("\n----- Top %d Search Results -----\n", topN);
    printf("%-6s %-25s %-10s\n", "Rank", "Document", "Score");
    printf("------------------------------------------\n");

    for (i = 0; i < topN; i++)
    {
        printf("%-6d %-25s %-10d\n",
               i + 1,
               documents[results[i].docId].name,
               results[i].score);
    }
    printf("------------------------------------------\n");
}

/* ------------------------------------------------------------
 * searchDocuments()
 * ------------------------------------------------------------
 * Main entry point called from Member 4's menu.
 * ------------------------------------------------------------ */
void searchDocuments(void)
{
    char query[MAX_QUERY_LEN];
    char queryWords[MAX_QUERY_WORDS][MAX_WORD_LEN];
    int  queryCount = 0;
    SearchResult results[MAX_DOCS];
    int  resultCount = 0;
    int  docId;
    const char *pos;

    /* 1. Let the user enter keywords */
    printf("\nEnter football keywords (player, club or topic): ");
    if (fgets(query, sizeof(query), stdin) == NULL)
    {
        printf("Input error.\n");
        return;
    }

    /* remember the raw query for Member 4's report */
    strncpy(lastQuery, query, MAX_QUERY_LEN - 1);
    lastQuery[MAX_QUERY_LEN - 1] = '\0';
    lastQuery[strcspn(lastQuery, "\r\n")] = '\0';

    /* 2. Normalize the query with the SAME rules as the
     *    documents, then split it into words. Stopwords are
     *    skipped because they are not indexed.             */
    normalizeText(query);
    pos = query;
    while (queryCount < MAX_QUERY_WORDS &&
           nextWord(&pos, queryWords[queryCount]))
    {
        if (!isStopword(queryWords[queryCount]))
            queryCount++;
    }

    if (queryCount == 0)
    {
        printf("Please enter at least one keyword.\n");
        return;
    }

    /* 3 + 4. Score every document; keep matches only */
    for (docId = 0; docId < docCount; docId++)
    {
        int score = calculateScore(queryWords, queryCount, docId);
        if (score > 0)
        {
            results[resultCount].docId = docId;
            results[resultCount].score = score;
            resultCount++;
        }
    }

    /* 5. Sort by highest score */
    sortResults(results, resultCount);

    /* keep the results for Member 4's saveReport() */
    memcpy(lastResults, results, sizeof(SearchResult) * resultCount);
    lastResultCount = resultCount;

    /* 6. Display the top 10 results */
    displayResults(results, resultCount, TOP_N_DEFAULT);
}
