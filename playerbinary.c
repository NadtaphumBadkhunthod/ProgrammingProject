#include <stdio.h>
#include <string.h>

typedef struct {
    char name[3];
    int level;
    int score;
} Player;

int main() {
    Player p[7];
    FILE *fp = fopen("output.txt", "w");

    for (int i = 0; i < 5; i++) {
        printf("Player %d\n", i + 1);
        printf("Enter name: ");
        scanf("%s", p[i].name);

        printf("Enter level: ");
        scanf("%d", &p[i].level);

        printf("Enter score: ");
        scanf("%d", &p[i].score);
        printf("\n");
    }
    
    fwrite(p, sizeof(Player), 5, fp);

    fclose(fp);

    return 0;
}
