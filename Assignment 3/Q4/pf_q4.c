/*
    Name: Hasan Ilyas Khan
    Roll No: 26K-2508

    Question 4: Pentagon Pattern

    Description:
    This program prints a pentagon pattern using '*' for an odd value of N.
    The pattern is first stored in a 2D character array (canvas) and then
    displayed on the screen.
*/

#include <stdio.h>
#define MAXR 130
#define MAXC 260

int main()
{
    char canvas[MAXR][MAXC];
    int n;
    int rows, cols, mid;
    int r, c;
    int j;

    /* Ask the user to enter an odd value of N */
    printf("Enter an odd value of N (3 to 61): ");

    /* Check if the input is a valid integer */
    if (scanf("%d", &n) != 1)
    {
        printf("Invalid input.\n");
        return 1;
    }

    /* Validate the range and parity of N */
    if (n < 3 || n > 61 || n % 2 == 0)
    {
        printf("Invalid input. N must be odd and between 3 and 61.\n");
        return 1;
    }

    /* Calculate the dimensions of the canvas */
    rows = 2 * n - 1;
    cols = 4 * n - 3;
    mid = 2 * n - 2;

    /* Fill the entire canvas with blank spaces */
    for (r = 0; r < rows; r++)
    {
        for (c = 0; c < cols; c++)
        {
            canvas[r][c] = ' ';
        }
    }

    /* Draw the two upper sides of the pentagon */
    for (r = 0; r <= n - 1; r++)
    {
        canvas[r][mid - (2 * r)] = '*';
        canvas[r][mid + (2 * r)] = '*';
    }

    /* Draw the two lower slanting sides */
    for (j = 1; j <= n - 2; j++)
    {
        canvas[n - 1 + j][j] = '*';
        canvas[n - 1 + j][cols - 1 - j] = '*';
    }

    /* Draw the bottom side of the pentagon */
    for (c = n - 1; c <= 3 * n - 3; c = c + 2)
    {
        canvas[rows - 1][c] = '*';
    }

    /* Print the completed pentagon pattern */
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