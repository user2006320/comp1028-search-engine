/* ============================================================
 * statistics.c  —  Member 4: Statistics, Report, Benchmark
 * ============================================================
 * Responsibilities:
 *   - Display index statistics
 *   - Save search results and statistics into a report file
 *   - Measure inverted-index search timing
 *
 * Note: Member 1's document loader and document-level statistics
 * are not part of this deliverable.
 * ============================================================
 */

#include "common.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

/* benchmark measurements, filled by runBenchmark() and read by saveReport() */
double benchLinearSec = 0.0;
double benchIndexSec  = 0.0;
int    benchQueries   = 0;

/* Count every term-document posting entry in the index. */
int countPostingsPublic(void)
{
    TermNode *t;
    Posting  *p;
    int       total = 0;

    for (t = indexHead; t != NULL; t = t->next)
        for (p = t->postings; p != NULL; p = p->next)
            total++;

    return total;
}

/* Print index statistics. */
void showStatistics(void)
{
    printf("\n---------- Statistics ----------\n");
    printf("Unique terms      : %d\n", termCount);
    printf("Posting entries   : %d\n", countPostingsPublic());
    printf("--------------------------------\n");
}

/* benchmark corpus: public-domain style football keywords. */
static const char *benchQueryList[] = {
    "messi",
    "goals",
    "trophy",
    "barcelona",
    "clean sheet",
    "ballon d'or",
    "quantumbanana",
    NULL
};

/* Index search: walk posting lists; return matched docs. */
static int indexScan(const char *query)
{
    char words[MAX_QUERY_WORDS][MAX_WORD_LEN];
    char qCopy[MAX_QUERY_LEN];
    char *token;
    int  qCount = 0;
    int  matched = 0;
    int  d, w;

    strncpy(qCopy, query, MAX_QUERY_LEN - 1);
    qCopy[MAX_QUERY_LEN - 1] = '\0';

    token = strtok(qCopy, " \t\r\n");
    while (token != NULL && qCount < MAX_QUERY_WORDS)
    {
        strncpy(words[qCount], token, MAX_WORD_LEN - 1);
        words[qCount][MAX_WORD_LEN - 1] = '\0';
        qCount++;
        token = strtok(NULL, " \t\r\n");
    }

    for (d = 0; d < MAX_DOCS; d++)
    {
        int score = 0;
        for (w = 0; w < qCount; w++)
        {
            TermNode *term = findTerm(words[w]);
            Posting  *p;
            if (term == NULL)
                continue;
            for (p = term->postings; p != NULL; p = p->next)
            {
                if (p->docId == d)
                {
                    score += p->freq;
                    break;
                }
            }
        }
        if (score > 0)
            matched++;
    }

    return matched;
}

/* Time inverted-index search over the query set, averaged. */
void runBenchmark(void)
{
    clock_t start, end;
    int     i, r;
    int     totalIndex = 0;
    const int ROUNDS = 20;

    if (indexHead == NULL)
    {
        printf("Please build the index first.\n");
        return;
    }

    start = clock();
    for (r = 0; r < ROUNDS; r++)
        for (i = 0; benchQueryList[i] != NULL; i++)
            totalIndex += indexScan(benchQueryList[i]);
    end = clock();
    benchIndexSec = (double)(end - start) / CLOCKS_PER_SEC / ROUNDS;

    benchQueries = 0;
    for (i = 0; benchQueryList[i] != NULL; i++)
        benchQueries++;

    printf("\n---------- Benchmark ----------\n");
    printf("Queries tested      : %d (averaged over %d rounds)\n",
           benchQueries, ROUNDS);
    printf("Index search time   : %.6f s  (matched %d docs)\n",
           benchIndexSec, totalIndex / ROUNDS);
    printf("-------------------------------\n");
}

/* Save index statistics and last search results to a file. */
void saveReport(void)
{
    FILE *fp;
    int   i, n;

    if (indexHead == NULL)
    {
        printf("Nothing to save: please build the index first.\n");
        return;
    }

    fp = fopen("search_report.txt", "w");
    if (fp == NULL)
    {
        printf("Error: cannot create search_report.txt.\n");
        return;
    }

    fprintf(fp, "FOOTBALL INFORMATION SEARCH ENGINE - REPORT\n");

    fprintf(fp, "\n[Index Statistics]\n");
    fprintf(fp, "Unique terms      : %d\n", termCount);
    fprintf(fp, "Posting entries   : %d\n", countPostingsPublic());

    fprintf(fp, "\n[Search Results]\n");
    if (lastResultCount == 0)
    {
        fprintf(fp, "No search has been performed yet.\n");
    }
    else
    {
        fprintf(fp, "Query: %s\n\n", lastQuery);
        fprintf(fp, "%-6s %-10s\n", "Rank", "Score");
        fprintf(fp, "----------------------------------\n");
        n = (lastResultCount < 10) ? lastResultCount : 10;
        for (i = 0; i < n; i++)
            fprintf(fp, "%-6d %-10d\n",
                    i + 1,
                    lastResults[i].score);
    }

    fprintf(fp, "\n[Benchmark: Inverted Index]\n");
    fprintf(fp, "Queries tested      : %d\n", benchQueries);
    fprintf(fp, "Index search time   : %.6f s\n", benchIndexSec);

    fclose(fp);
    printf("Report saved to search_report.txt\n");
}
