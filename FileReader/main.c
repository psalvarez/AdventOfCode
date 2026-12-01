#include "./include/FileReader.h"

#include <stdio.h>

// File reader tester
int main()
{
    char** text = NULL;
    readFile(text, stdin);
    printf("%s", text[0]);

    return 0;
}
