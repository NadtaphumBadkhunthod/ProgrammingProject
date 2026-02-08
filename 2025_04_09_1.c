#include <stdio.h>
#include <string.h>

int main() {
    char str1[100];
    char str2[100];
    int lsub = 0;
    char str3[100];
    
    scanf("%s",&str1);
    scanf("%s",&str2);

    int l = 0;

    for (int i = 0; str1[i] != '\0'; i++) {
        for (int j = 0; str2[j] != '\0'; j++) {
            int x = i, y = j;
            l = 0;

            while (str1[x] != '\0' && str2[y] != '\0' && str1[x] == str2[y]) {
                l++;
                x++;
                y++;
            }

            if (l > lsub) {
                lsub = l;
                strncpy(str3, str1 + i, lsub);
                str3[lsub] = '\0';
            }
        }
    }

    printf("Longest substring = %s\n", str3);

    return 0;
}
