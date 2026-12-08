#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "crawler.h"

#define MAX_PAGE_SIZE 300000




static int findPage(const Page *pages, int numPages, const char *url)
{
    for(int i = 0; i < numPages; i++)
    {
        if(strcmp(pages[i].url,url) == 0)
        {
            return i;
        }
    }
    return -1;
}




static char *copyString(const char *s)
{
    char *copy = (char*)malloc(strlen(s)+1);
    if(copy != NULL)
    {
        strcpy(copy,s)
    }
    return copy;
}

TrieNode *indexPage(const char *url,int *pTotalNum)
{
    char *buffer;
    int bytesread;
    int total =0;
    TrieNode *root;

*pTotalNum =0;
root = createTrieNode();
if(root == NULL)
{
    fprintf(stderr,"ERROR: could not allocate root node\n");
    return NULL;
}
printf("%s\n",url);


buffer= (char*)malloc(MAX_PAGE_SIZE * sizeof(char));
if(buffer == NULL)
{
   fprintf(stderr, "ERROR: could not allocate page buffer\n");
    freeTrieMemory(root);
    return NULL; 
}

bytesRead = getText(url, buffer, MAX_PAGE_SIZE);
  if (bytesRead <= 0)
    {
    free(buffer);
    return root; 
  }


}
i = 0;
  while (i < bytesRead) {
    while (i < bytesRead && !isalpha((unsigned char)buffer[i])) {
      i++;
    }

    if (i < bytesRead) {
      int start = i;
      int wordLength;
      int j;
      char *word;

      while (i < bytesRead && isalpha((unsigned char)buffer[i])) {
        i++;
      }

      wordLength = i - start;
      word = (char *)malloc((wordLength + 1) * sizeof(char));
      if (word == NULL) {
        fprintf(stderr, "ERROR: could not allocate word buffer\n");
        free(buffer);
        freeTrieMemory(root);
        return NULL;
      }

      for (j = 0; j < wordLength; j++) {
        word[j] = (char)tolower((unsigned char)buffer[start + j]);
      }
      word[wordLength] = '\0';

      printf("\t%s\n", word);

      if (addWordOccurrence(word, wordLength, root) != 0) {
        fprintf(stderr, "ERROR: could not add word to trie\n");
        free(word);
        free(buffer);
        freeTrieMemory(root);
        return NULL;
      }
      total++;
      free(word);
    }
  }

  free(buffer);
  *pTotalNumTerms = total;
  return root;
}

Page *crawlPages(const char *urlFile, int maxN, int *pNumPages) {
  FILE *fp;
  Page *pages;
  int n = 0;
  int hopsLimit;
  char url[MAX_URL_LEN];
  char nextUrl[MAX_URL_LEN];
  int failed = 0;

  *pNumPages = 0;
  if (maxN <= 0) {
    return NULL;
  }

  fp = fopen(urlFile, "r");
  if (fp == NULL) {
    fprintf(stderr, "ERROR: could not open URL file %s\n", urlFile);
    return NULL;
  }

  pages = (Page *)calloc(maxN, sizeof(Page));
  if (pages == NULL) {
    fprintf(stderr, "ERROR: could not allocate pages array\n");
    fclose(fp);
    return NULL;
  }

  printf("Indexing...\n");

  /* while there is another start URL and n < MAX_N */
  while (!failed && n < maxN &&
         fscanf(fp, "%299s %d", url, &hopsLimit) == 2) {
    int hopNum = 0;

    while (1) {
      if (findPage(pages, n, url) < 0) {
        int total;
        TrieNode *trie = indexPage(url, &total);
        char *urlCopy;

        if (trie == NULL) {
          failed = 1;
          break;
        }
        urlCopy = copyString(url);
        if (urlCopy == NULL) {
          freeTrieMemory(trie);
          failed = 1;
          break;
        }
        pages[n].url = urlCopy;
        pages[n].trie = trie;
        pages[n].totalTerms = total;
        n++;
      }

      hopNum++;
      if (hopNum <= hopsLimit && n < maxN) {
        if (!getLink(url, nextUrl, MAX_URL_LEN)) {
          break; /* dead end */
        }
        strcpy(url, nextUrl);
      } else {
        break;
      }
    }
  }

  fclose(fp);

  if (failed) {
    freePages(pages, n);
    return NULL;
  }

  *pNumPages = n;
  return pages;
}

void freePages(Page *pages, int numPages) {
  int i;
  if (pages == NULL) {
    return;
  }
  for (i = 0; i < numPages; i++) {
    free(pages[i].url);
    freeTrieMemory(pages[i].trie);
  }
  free(pages);
}

/* You should not need to modify this function */
int getText(const char *srcAddr, char *buffer, const int bufSize) {
  FILE *pipe;
  int bytesRead;

  snprintf(buffer, bufSize, "curl -s \"%s\" | python3 getText.py", srcAddr);

  pipe = popen(buffer, "r");
  if (pipe == NULL) {
    fprintf(stderr, "ERROR: could not open the pipe for command %s\n",
            buffer);
    return 0;
  }

  bytesRead = fread(buffer, sizeof(char), bufSize - 1, pipe);
  buffer[bytesRead] = '\0';

  pclose(pipe);

  return bytesRead;
}

