/*
    Name: Hasan Ilyas Khan
    Roll No: 26k-2508

    Question 5: Star (Pentagram-like) Pattern

    Description:
    This program prints a star pattern for an odd value of N.
    The pattern is first stored in a 2D character array and
    then displayed on the screen.
*/
#include <stdio.h>
#define MAXR 200
#define MAXC 260

int main()
{
    char canvas[MAXR][MAXC];
    int n;
    int rows, cols;
    int mid;
    int r, c;
    int k;
    printf("Enter an odd value of N (3 to 61): ");
    if (scanf("%d", &n) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }
    if (n < 3 || n > 61 || n % 2 == 0)
    {
        printf("Invalid input. N must be odd and between 3 and 61.\n");
        return 1;
    }
    rows = 3 * n - 2;
    cols = 4 * n - 3;
    mid = 2 * n - 2;

    /* Fill the canvas with spaces */

    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            canvas[r][c] = ' ';
        }
    }

    /* Draw the two upper sides */

    for (r = 0; r <= n - 1; r++)
    {
        canvas[r][mid - r] = '*';
        canvas[r][mid + r] = '*';
    }

    /* Draw the horizontal arms */

    for (c = 0; c < n; c++)
    {
        canvas[n - 1][c] = '*';
        canvas[n - 1][cols - 1 - c] = '*';
    }

    /* Draw the downward inward lines */

    for (r = n - 1; r <= 3 * n - 4; r++)
    {
        k = r - (n - 1);

        canvas[r][k] = '*';
        canvas[r][cols - 1 - k] = '*';
    }

    /* Draw the lower legs */

    for (r = 2 * n - 2; r <= 3 * n - 3; r++)
    {
        k = 3 * n - 3 - r;

        canvas[r][k] = '*';
        canvas[r][cols - 1 - k] = '*';
    }

    /* Print the pattern */

    printf("\n");
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            printf("%c", canvas[r][c]);
        }
        printf("\n");
    }
    return 0;
}