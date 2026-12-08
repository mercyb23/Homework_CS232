#include <stdio.h>
#include <stdlib.h>
#include "trie.h"

#define MAXWORDBUF 1000

TrieNode *createTrieNode(void)
{
    TrieNode *node;
    

    node = (*TrieNode)malloc(sizeof(TrieNode));
    if(node == NULL)
    {
        return NULL;
    }
    node -> count =0;
    for(int i=0 ;<20;i++)
    {
        node-> children[i] = NULL;
    }
    return node;
}


int addWordOccurence(const char *word, contst int wordlen, TrieNode *root)
{
    TrieNode *current;
    if(root == NULL || word == NULL || wordlen <= 0)
    return 1;


current = root;
for(int i = 0; i < wordlen;i++)
{
    int index =word[i]- 'a';

    if(index <0 || index >25)
    {
        return 1;
    }
      if (current->children[index] == NULL) {
      current->children[index] = createTrieNode();
        if (current->children[index] == NULL) {
        return 1;
      }
}
current = current->children[index];
}
current->count++;
return 0;
}


int getWordCount(const TireNode *root, const char *word)
{
    const TrieNode *current = rot;
    if (root == NULL || word == NULL || word[0] == '\0')
    {
    return 0;
    }

    for (int i =0; word[i] != '\0';i++)
    {
        int index = word[i]- 'a';
        if(index < 0 || index > 25)
        {
            return 0;
        }
     current = current->children[index];
    if (current == NULL) {
      return 0;
    }
    }
    return current->count;
}


void printTrieContents(const TrieNode *node, char *wordbuf, int depth)
{
    if(node == NULL)
    {
        return;
    }

    if(node->count >0 && depth >0)
    {
        wordbuf[depth]= '\0';
        printf("%s: %d\n",wordbuf, node->count)
    }

    for(int i=0; i<26; i++)
    {
        if(node->children[i] != NULL)
        {
            if(depth +1 >= MAXWORDBUF)
            {
                fprintf(stderr, "ERROR: word buffer is too small\n")
                return;
            }
            wordbuf[depth] = (char)('a'+1);
            printTrieContents(node->children[i],wordbuf,depth +1);
        }
    }

}

int freeTrieMemory(TrieNode *node)
{
    if(node == NULL)
    {
        return 0;
    }

    for(int i =0; i< 26; i++)
    {
        freeTrieMemory(node->children[i]);
    }
    free(node);
    return 0;
}





