#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// NEXT UP: I'm getting "Invalid pointer" when realloc is called. Fix
int readFile(char** content, FILE* stream)
{
    printf("Reading input...\n");
    size_t bufferSize = 0;
    ssize_t charsRead = 0;
    size_t nLines = 0;
    char* buffer = NULL;

    while((charsRead = getline(&buffer, &bufferSize, stream)) != -1)
    {
        printf("Reading line: %zu", nLines);
        content = realloc(content, (nLines + 1) * sizeof(char*));
        content[nLines] = malloc(charsRead);

        memcpy(content[nLines], buffer, charsRead);
        ++nLines;
    }

    return 0;
}
