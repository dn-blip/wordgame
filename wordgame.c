/*
 * wordgame.c: A word game similar to Wordle, but using letters like ! and * instead 
 * of a grey and yellow square. 
 *
 * So far fully functional.
 *
 * Written by me. */

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#include "words.h"

#define true 1
#define false 0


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
  unsigned i;
  size_t occ;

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
  char *output;
  unsigned i;

  if (!input) return NULL;
  if (!correct) return NULL;

  length = strlen(input);

  output = (char *)malloc(sizeof(char) * length);

  if (!output) return NULL;

  output[length] = '\0';

  for (i = 0; i < length; i++)
  {
    char letter;

    letter = input[i];

    if (strchr(correct, letter) == NULL) output[i] = '!';
    /* The letter is present. */
    else 
    {
      /* They guessed the letter in the right place. */
      if (correct[i] == letter) output[i] = letter;

      /* They guessed the letter in the wrong place or an extra of the letter. */
      if (correct[i] != letter) 
      {
        /* I don't know why this works. I came up with it when I should have been doing
         * actual work. */
        if (totalocc(input, letter) > totalocc(correct, letter)) output[i] = '!';
        else output[i] = '*';
      }

    }

  }


  return output;
}

  const char *
getrandomword()
{
  unsigned int i, min, max;

  srand(time(NULL));
  min = 1;
  max = words_len;

  i = rand() % (max - min + 1) + min;

  return words[i];
}

  int 
main()
{
  char word[7];
  /* char correct[7]; */
  const char *correct;
  unsigned short guesses;

/* Debugging mark()'s logic. */
#ifndef DEBUG
  correct = getrandomword();
#else
  correct = "planet";
#endif

#ifdef DEBUG
  fprintf(stderr, "Correct word: %s [debug]\n", correct);
#endif

  guesses = 7;

  while(guesses > 0) 
  {
    size_t len;

    fprintf(stderr, "Enter a %u-letter word: ", (unsigned)sizeof(word) - 1);
    fflush(stderr);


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

    qsort(&words[0], words_len, sizeof(char *), cmpwrd);

    if (exists(word)) 
    {
      const char *marked;

      if (strcmp(word, correct) == 0) {
        fprintf(stderr, "Nice! You got it!\n");
        break;
      }

      marked = mark(word, correct);

      if (marked != NULL)
        fprintf(stderr, "%s\n", marked);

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
