/* ============================================================
 * common.h - shared definitions for the whole group project.
 * Football Information Search Engine (Factorio Squad).
 *
 * This header is the contract between the four modules:
 *   Member 1: loader.c / tokenizer.c
 *   Member 2: index.c        (linked-list inverted index)
 *   Member 3: search.c       (search, scoring, ranking)
 *   Member 4: main.c / statistics.c
 * ============================================================
 */

#ifndef COMMON_H
#define COMMON_H

#define MAX_DOCS         200    /* at least 50 documents required */
#define MAX_NAME_LEN     256
#define MAX_PATH_LEN     512
#define MAX_WORD_LEN     64
#define MAX_QUERY_WORDS  10
#define MAX_QUERY_LEN    256

/* folder with the .txt documents (unzipped next to the .exe) */
#define DOCS_FOLDER      "documents"

/* ---- Member 1: one loaded document ---- */
typedef struct {
    int  id;                        /* unique document ID        */
    char name[MAX_NAME_LEN];        /* file name                 */
    char path[MAX_PATH_LEN];        /* full path                 */
    int  wordCount;                 /* words in this document    */
} Document;

/* ---- Member 2: inverted index (linked lists) ----
 * indexHead -> TermNode("messi") -> TermNode("goals") -> ...
 *                  |
 *                  v
 *              Posting(doc0, x8) -> Posting(doc2, x5) -> ...      */
typedef struct Posting {
    int docId;                      /* document containing term  */
    int freq;                       /* how many times it appears */
    struct Posting *next;
} Posting;

typedef struct TermNode {
    char term[MAX_WORD_LEN];        /* the unique word           */
    int  totalFreq;                 /* total frequency overall   */
    Posting *postings;              /* list of documents         */
    struct TermNode *next;
} TermNode;

/* ---- Member 3: one ranked search result ---- */
typedef struct {
    int docId;
    int score;
} SearchResult;

/* ---- shared globals ---- */
extern Document documents[MAX_DOCS];
extern int      docCount;
extern long     totalWords;
extern TermNode *indexHead;
extern int      termCount;
extern SearchResult lastResults[MAX_DOCS];
extern int  lastResultCount;
extern char lastQuery[MAX_QUERY_LEN];

/* ---- Member 1 functions ---- */
int   loadDocuments(const char *folder);
char *readFile(const char *path);
void  viewDocument(int docId);
void  normalizeText(char *text);
int   nextWord(const char **pos, char *word);
int   isStopword(const char *word);

/* ---- Member 2 functions ---- */
void      buildIndex(void);
void      insertTerm(const char *word, int docId);
TermNode *findTerm(const char *word);
void      freeIndex(void);

/* ---- Member 3 functions ---- */
void searchDocuments(void);
int  calculateScore(char queryWords[][MAX_WORD_LEN], int queryCount, int docId);

/* ---- Member 4 functions ---- */
void displayMenu(void);
void showStatistics(void);
void saveReport(void);
void runBenchmark(void);
int  countPostingsPublic(void);

#endif /* COMMON_H */
