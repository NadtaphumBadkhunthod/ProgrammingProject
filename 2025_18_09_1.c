#include <stdio.h>
#include <string.h>

void swap(char *a, char *b) {
    char temp = *a;
    *a = *b;
    *b = temp;
}

void bubble_sort(char arr[]) {
    int n = strlen(arr);

    for (int i = 0; i <= n - 2; i++) {
        for (int j = 0; j <= n - i - 2; j++) {
            if (arr[j] > arr[j+1] && arr[j+1] != '\n') {
                swap(&arr[j],&arr[j+1]);
            }
        }
    }
}

int main()
{
    FILE *INPUT = fopen("Input.txt","r");
    FILE *OUTPUT = fopen("Output","w");
    char str[50];

    while (fgets(str, sizeof(str),INPUT) != NULL)
    {
        printf("%s",str);
        bubble_sort(str);
        fprintf(OUTPUT,"%s",str);
    }

    fclose(INPUT);
    fclose(OUTPUT);

    return 0;
}
