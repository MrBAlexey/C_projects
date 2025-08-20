#include <stdio.h>

void clear();

int main() {
    int high = 26;
    int width = 81;
    // int line = width / 2;
    int ball_x = width / 2;
    int ball_y = high / 2;
    int step_x = -1;
    int step_y = 1;
    int pl_1 = high / 2 - 1;
    int pl_2 = high / 2 - 1;
    int score1 = 0;
    int score2 = 0;
    char c;

    while (1) {
        printf("%20d %40d\n", score1, score2);
        if(score1 == 21 || score2 == 21) {
        printf("Congratulations you WIN!");
        return 0;
        }
        for (int y = 0; y <= high; y++) {
            for (int x = 0; x <= width; x++) {
                if (x == 0 || y == 0 || y == high || x == width) {
                    printf("X");

                // } else if (x == line) {
                    // printf("|");

                } else if (x == ball_x && y == ball_y) {
                    printf("@");

                } else if (ball_x == 4 && (ball_y == pl_1 || ball_y == pl_1 + 1 || ball_y == pl_1 + 2)) {
                    step_x *= -1;

                } else if (ball_x == 78 && (ball_y == pl_2 || ball_y == pl_2 + 1 || ball_y == pl_2 + 2)) {
                    step_x *= -1;

                } else if (ball_x <= 2 || ball_x >= 79) {
                    ball_x = width / 2;
                    ball_y = high / 2;
                    step_x *= -1;
                    step_y *= -1;

                } else if (x == 3 && (y == pl_1 || y == pl_1 + 1 || y == pl_1 + 2)) {
                    printf("|");

                } else if (x == 3 && ((pl_1 + 2) >= 26)) {
                    pl_1--;

                } else if (x == 3 && pl_1 <= 0) {
                    pl_1++;

                } else if (x == 78 && (y == pl_2 || y == pl_2 + 1 || y == pl_2 + 2)) {
                    printf("|");

                } else if (x == 79 && ((pl_2 + 2) >= 26)) {
                    pl_2--;

                } else if (x == 79 && pl_2 <= 0) {
                    pl_2++;

                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        if (ball_y == 1 || ball_y == high - 1) {
            step_y *= -1;
        }
        ball_x += step_x;
        ball_y += step_y;

        if (ball_x < 3) score1++;
        if (ball_x > 78) score2++;
        if (score1 == 22) break;
        if (score2 == 22) break;
        c = getchar();
        while (getchar() != '\n');

        switch (c) {
            case 'a':
                pl_1 = pl_1 - 1;
                break;
            case 'z':
                pl_1 = pl_1 + 1;
                break;
            case 'k':
                pl_2 = pl_2 - 1;
                break;
            case 'm':
                pl_2 = pl_2 + 1;
                break;
            case ' ':
                break;
        }
        clear();
    }
    return 0;
}

void clear() { printf("\033c"); }
