/* ============================================================
 * tokenizer.c  -  Member 1: Text Preprocessing
 * ============================================================
 * Documents and queries go through the SAME functions, so a
 * typed word always matches the indexed word.
 *
 *   normalizeText()  lowercase, punctuation becomes spaces
 *   nextWord()       takes the next word out of the text
 *   isStopword()     very common words that are not indexed
 *
 * Rules:
 *   - "Messi's" becomes "messi"; other apostrophes are removed
 *     ("d'or" becomes "dor").
 *   - Accented letters (UTF-8, e.g. in "Mbappe" with an accent)
 *     are kept as part of the word, not turned into spaces.
 * ============================================================
 */

#include "common.h"

#include <ctype.h>
#include <string.h>

static const char *stopwords[] = {
    "a", "an", "and", "are", "as", "at", "be", "by", "for", "from",
    "has", "he", "in", "is", "it", "its", "of", "on", "or", "that",
    "the", "to", "was", "were", "will", "with", NULL
};

/* 1 if word is in the stopword list. */
int isStopword(const char *word)
{
    int i;
    for (i = 0; stopwords[i] != NULL; i++)
        if (strcmp(word, stopwords[i]) == 0)
            return 1;
    return 0;
}

/* Length of an apostrophe at s: 1 for ', 3 for the curly UTF-8
 * one, 0 if s is not an apostrophe. */
static int apostropheLength(const unsigned char *s)
{
    if (s[0] == '\'')
        return 1;
    if (s[0] == 0xE2 && s[1] == 0x80 && s[2] == 0x99)
        return 3;
    return 0;
}

/* Clean the text in place. It never gets longer, so we can read
 * with r and write with w inside the same array. */
void normalizeText(char *text)
{
    unsigned char *r = (unsigned char *)text;
    unsigned char *w = (unsigned char *)text;
    int len;

    while (*r != '\0')
    {
        len = apostropheLength(r);
        if (len > 0)
        {
            r += len;
            /* drop a possessive 's at the end of a word */
            if ((*r == 's' || *r == 'S') && !isalnum(r[1]))
                r++;
        }
        else if (r[0] == 0xE2 && r[1] == 0x80 && r[2] != '\0')
        {
            *w++ = ' ';             /* curly quotes, long dashes */
            r += 3;
        }
        else if (*r >= 0x80)
        {
            *w++ = *r++;            /* part of an accented letter */
        }
        else if (isalnum(*r))
        {
            *w++ = (unsigned char)tolower(*r++);
        }
        else
        {
            *w++ = ' ';
            r++;
        }
    }
    *w = '\0';
}

/* Copy the next word of normalised text into word and move *pos
 * past it. Returns 0 when there are no words left.
 * Words longer than MAX_WORD_LEN - 1 are cut short. */
int nextWord(const char **pos, char *word)
{
    const char *p = *pos;
    int len = 0;

    while (*p == ' ')
        p++;

    while (*p != '\0' && *p != ' ')
    {
        if (len < MAX_WORD_LEN - 1)
            word[len++] = *p;
        p++;
    }
    word[len] = '\0';
    *pos = p;
    return len > 0;
}
