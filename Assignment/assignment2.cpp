#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int i = 0;

void BoyerMoore(char *text, char *data);

int main()
{
    FILE *input = fopen("boyer-moore.txt", "r");
    char text[1300];
    char data[] = "AI";

    while (fgets(text, sizeof(text), input) != NULL)
    {
        i++;
        BoyerMoore(text, data);
    }

    return 0;
}

void BoyerMoore(char *text, char *data)
{
    int tlen = strlen(text);
    int dlen = strlen(data);

    int shift = 0;

    int indexCharPos[256];

    for (int index = 0; index < 256; index++)
    {
        indexCharPos[index] = -1;
    }

    for (int index = 0; index < dlen; index++)
    {
        indexCharPos[(unsigned char)data[index]] = index;
    }

    while (shift <= (tlen - dlen))
    {
        int index = dlen - 1;

        while (index >= 0 && data[index] == text[index + shift])
        {
            index--;
        }

        if (index < 0)
        {
            printf("line %d column %d\n", i, shift + 1);

            shift += (shift + dlen < tlen) ? dlen - indexCharPos[(unsigned char)text[dlen + shift]] : 1;
        }
        else
        {
            shift += (index - indexCharPos[text[index + shift]] > 1) ? index - indexCharPos[(unsigned char)text[index + shift]] : 1;
        }
    }
}
