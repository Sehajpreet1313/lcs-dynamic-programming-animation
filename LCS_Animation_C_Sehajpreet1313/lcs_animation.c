/*
 * LCS Dynamic Programming - Console Animation
 * Name: Sehajpreet Singh
 * GitHub: Sehajpreet1313
 *
 * Compile:
 *   gcc lcs_animation.c -o lcs_animation
 *
 * Run:
 *   ./lcs_animation
 *   Windows (MinGW): lcs_animation.exe
 */

#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
void delay_ms(int ms) { Sleep(ms); }
#else
#include <unistd.h>
#define CLEAR_SCREEN() printf("\033[2J\033[H")
void delay_ms(int ms) { usleep(ms * 1000); }
#endif

#define MAX_LEN 18

int dp[MAX_LEN + 1][MAX_LEN + 1];

void printTable(const char X[], const char Y[], int m, int n,
                int activeI, int activeJ, int completed)
{
    int i, j;

    printf("                 LCS - Dynamic Programming\n");
    printf("          Name: Sehajpreet Singh | GitHub: Sehajpreet1313\n\n");

    printf("       ");
    for (j = 0; j <= n; j++) {
        if (j == 0) printf("%4s", "-");
        else printf("%4c", Y[j - 1]);
    }
    printf("\n");

    for (i = 0; i <= m; i++) {
        if (i == 0) printf("%4s   ", "-");
        else printf("%4c   ", X[i - 1]);

        for (j = 0; j <= n; j++) {
            if (!completed && i == activeI && j == activeJ)
                printf("\\033[1;33m%4d\\033[0m", dp[i][j]);
            else if (i > 0 && j > 0 && X[i - 1] == Y[j - 1])
                printf("\\033[1;32m%4d\\033[0m", dp[i][j]);
            else
                printf("%4d", dp[i][j]);
        }
        printf("\n");
    }
    printf("\nYellow = current cell | Green = matching characters\n");
}

void getLCS(const char X[], const char Y[], int m, int n)
{
    char result[MAX_LEN + 1];
    int i = m, j = n, index = 0;

    while (i > 0 && j > 0) {
        if (X[i - 1] == Y[j - 1]) {
            result[index++] = X[i - 1];
            i--;
            j--;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            i--;
        } else {
            j--;
        }
    }

    result[index] = '\\0';

    printf("\nTraceback: ");
    for (i = index - 1; i >= 0; i--) {
        printf("%c", result[i]);
        delay_ms(350);
    }

    printf("\nLCS length = %d\n", dp[m][n]);
    printf("LCS = ");
    for (i = index - 1; i >= 0; i--)
        printf("%c", result[i]);
    printf("\n");
}

int main(void)
{
    char X[MAX_LEN + 1], Y[MAX_LEN + 1];
    int m, n, i, j;

    printf("Longest Common Subsequence (LCS) Animation\n");
    printf("Enter sequence X (letters only, max %d): ", MAX_LEN);
    scanf("%18s", X);
    printf("Enter sequence Y (letters only, max %d): ", MAX_LEN);
    scanf("%18s", Y);

    m = (int)strlen(X);
    n = (int)strlen(Y);

    if (m == 0 || n == 0 || m > MAX_LEN || n > MAX_LEN) {
        printf("Invalid input. Please enter sequences from 1 to %d characters.\n",
               MAX_LEN);
        return 1;
    }

    memset(dp, 0, sizeof(dp));

    for (i = 1; i <= m; i++) {
        for (j = 1; j <= n; j++) {
            CLEAR_SCREEN();

            if (X[i - 1] == Y[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
                printf("Match: %c == %c\n", X[i - 1], Y[j - 1]);
                printf("dp[%d][%d] = dp[%d][%d] + 1 = %d\n",
                       i, j, i - 1, j - 1, dp[i][j]);
            } else {
                dp[i][j] = (dp[i - 1][j] > dp[i][j - 1])
                          ? dp[i - 1][j] : dp[i][j - 1];
                printf("Mismatch: %c != %c\n", X[i - 1], Y[j - 1]);
                printf("dp[%d][%d] = max(top %d, left %d) = %d\n",
                       i, j, dp[i - 1][j], dp[i][j - 1], dp[i][j]);
            }

            printTable(X, Y, m, n, i, j, 0);
            delay_ms(550);
        }
    }

    CLEAR_SCREEN();
    printTable(X, Y, m, n, -1, -1, 1);
    printf("\nTable completed! Starting traceback...\n");
    delay_ms(700);
    getLCS(X, Y, m, n);

    printf("\nTime Complexity: O(m*n)\n");
    printf("Space Complexity: O(m*n)\n");
    return 0;
}
