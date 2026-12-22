#include <stdio.h>
#include "utils.h"

void setWidthAndHeight(char *message, char *errorMsg, int *width, int *height)
{
    while (1)
    {
        printf("%s\n", message);
        if (scanf("%d %d", width, height) == 2 && *width >= 3 && *height >= 3)
        {
           break;
        }

        printf("%s\n", errorMsg);
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
        {
        }
    }
}