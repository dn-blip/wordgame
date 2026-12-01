/*
 * wordgame.c: A word game similar to Wordle, but using letters like ! and * instead 
 * of a grey and yellow square. 
 *
 * So far fully functional.
 *
 * Written by me. */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#include "words.h"

#define true 1
#define false 0

static int version_major = 0;
static int version_minor = 0;
static int version_patch = 2;

/* Trick taken from qsort(3)'s man page. It turns out that w1 and w2 are char **, not 
 * char *.*/

  static int 
cmpwrd(const void *w1, const void *w2)
{
  return strcmp( *(const char **)w1, *(const char **)w2 );
}

  int 
exists(const char *word) 
{
  char **wordptr;

  wordptr = bsearch(&word, words, words_len, sizeof(words[0]), cmpwrd);

  if (wordptr == NULL) return false;

  return true;
}

  size_t 
totalocc(const char *s, char c)
{
  size_t i, occ;

  if (!s) return 0;
  if (c == '\0') return 1;

  occ = 0;

  for (i = 0; i < strlen(s); i++) 
    if (s[i] == c) occ++;

  return occ;
}


  char * 
mark(const char input[], const char correct[])
{
  size_t length;
  char *out;
  unsigned i;

  if (!input) return NULL;
  if (!correct) return NULL;

  length = strlen(input);

  out = (char *)malloc(length + 1);

  if (!out) return NULL;

  out[length] = '\0';

  for (i = 0; i < length; i++)
  {
    char letter;

    letter = input[i];

    if (strchr(correct, letter) == NULL) out[i] = '!';
    /* The letter is present. */
    else 
    {
      /* They guessed the letter in the right place. */
      if (correct[i] == letter) out[i] = letter;

      /* They guessed the letter in the wrong place or an extra of the letter. */
      if (correct[i] != letter) 
      {
        if (totalocc(input, letter) > totalocc(correct, letter)) out[i] = '!';
        else out[i] = '*';
      }

    }

  }


  return out;
}

void usage()
{
  fflush(stderr);

  fprintf(stderr, "wordgame: a Wordle-like word game.\n");
  fprintf(stderr, "No options. Just play.\n");
  fprintf(stderr, "An exclamation mark (!) means the letter is incorrect.\n");
  fprintf(stderr, "An asterisk (*) means the letter is somewhere else.\n");
  fprintf(stderr, "The character being echoed means it is correctly placed.\n");
  exit(EXIT_FAILURE);
}

void version()
{
  fflush(stderr);
  fprintf(stderr, "version %d.%d.%d\n", version_major, version_minor, version_patch);
  exit(EXIT_FAILURE);
}


  int 
main(int argc, char **argv)
{
  char word[7];
  const char *correct;
  unsigned short guesses;

  if (argc >= 2)
  {
    if (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)
      usage();
    if (strcmp(argv[1], "-v") == 0 || strcmp(argv[1], "--version") == 0)
      version();
  }

  /* Debugging mark()'s logic. */
  srand(time(NULL));
#ifndef DEBUG
  correct = words[rand() % words_len];
#else
  correct = "planet";
#endif

#ifdef DEBUG
  fflush(stderr);
  fprintf(stderr, "Correct word: %s [debug]\n", correct);
#endif

  guesses = 7;
  qsort(&words[0], words_len, sizeof(char *), cmpwrd);

  while(guesses > 0) 
  {
    size_t len;

    fflush(stderr);
    fprintf(stderr, "Enter a %u-letter word: ", (unsigned)sizeof(word) - 1);


    if (fgets(word, sizeof(word), stdin) == NULL) break;

    len = strlen(word);

    /* Overflow in stdin. */
    if (len > 0 && word[len - 1] != '\n')
    {
      int c;
      while ((c = getchar()) != '\n' && c != EOF) {}
    } else {
      word[strcspn(word, "\n")] = '\0';
    }


    if (exists(word)) 
    {
      char *marked;

      if (strcmp(word, correct) == 0) {
        fprintf(stderr, "Nice! You got it!\n");
        break;
      }

      marked = mark(word, correct);

      if (marked != NULL)
      {
        fprintf(stderr, "%s\n", marked);
        free(marked);
      }

      guesses--;

    } else {
      fprintf(stderr, "\nSorry: %s is not a word I know.\n", word);
    }

  }

  if (guesses == 0) 
  {
    fprintf(stderr, "You did your best, but the word was: %s.\n", correct);
    fprintf(stderr, "Please play again!\n");
  }

  return 0;
}
