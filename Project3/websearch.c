#include <stdio.h>
#include <stdlib.h>
#include "crawler.h"

int main(int argc, char **argv)
{
    Page *pages;
    int numpages;
    int maxnum;


    if(argc != 4)
    {
        fprintf(stderr,"Usage: %s <urlFile> <maxPages> <seed>\n", argv[0]);
        return 1;

    }
    maxnum = atoi(argv[2]);
    srand(atoi(argv[3]));




    pages = crawlPages(argv[1],maxnum, &numPages);
    if(pages == NULL && numPages ==0)
    {
        return 1;
    }





}