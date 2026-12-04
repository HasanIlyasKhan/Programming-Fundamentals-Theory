/*
    Name: Hasan Ilyas Khan
    Roll No: 26K-2508

    Question 1: Conway's Game of Life

    Description:
    This program simulates Conway's Game of Life using dynamically
    allocated 2D arrays. The initial grid and the number of generations
    are read from an input file provided through the command line.
    The program applies the Game of Life rules and displays the grid
    after every generation.
*/

#include <stdio.h>
#include <stdlib.h>

/* Creates an N × N grid and initializes all cells with 0 */
int **createGrid(int n)
{
    int **g;
    int i, j;
    g = (int **)malloc(n * sizeof(int *));
    if (g == NULL)
        return NULL;
    for (i = 0; i < n; i++)
    {
        g[i] = (int *)calloc(n, sizeof(int));

        /* Free previously allocated memory if allocation fails */
        if (g[i] == NULL)
        {
            for (j = 0; j < i; j++)
                free(g[j]);
            free(g);
            return NULL;
        }
    }
    return g;
}

/* Frees the dynamically allocated grid */
void freeGrid(int **g, int n)
{
    int i;
    if (g == NULL)
        return;
    for (i = 0; i < n; i++)
        free(g[i]);
    free(g);
}

/* Counts the number of live neighbours around a cell */
int countNeighbors(int **g, int n, int r, int c)
{
    int count = 0;
    int dr, dc;
    int nr, nc;
    for (dr = -1; dr <= 1; dr++)
    {
        for (dc = -1; dc <= 1; dc++)
        {
            /* Skip the current cell */
            if (dr == 0 && dc == 0)
                continue;
            nr = r + dr;
            nc = c + dc;
            /* Count only valid neighbouring cells */
            if (nr >= 0 && nr < n && nc >= 0 && nc < n)
                count += g[nr][nc];
        }
    }
    return count;
}

/* Displays the current generation of the grid */
void printGrid(int **g, int n, int gen)
{
    int i, j;
    printf("Generation %d:\n", gen);
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (g[i][j] == 1)
                printf("# ");
            else
                printf(". ");
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[])
{
    FILE *fp;
    int n;
    int generations;
    int gen;
    int i, j;
    int nb;
    int **curr_grid;
    int **next_grid;
    int **temp;
    /* Check command-line arguments */
    if (argc != 2)
    {
        printf("Usage: %s input.txt\n", argv[0]);
        return 1;
    }
    /* Open the input file */
    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }
    /* Read the grid size and number of generations */
    if (fscanf(fp, "%d", &n) != 1 ||
        fscanf(fp, "%d", &generations) != 1 ||
        n <= 0 || generations < 0)
    {
        printf("Error: Invalid input.\n");
        fclose(fp);
        return 1;
    }
    /* Allocate memory for the current and next grids */
    curr_grid = createGrid(n);
    next_grid = createGrid(n);
    if (curr_grid == NULL || next_grid == NULL)
    {
        printf("Error: Memory allocation failed.\n");
        freeGrid(curr_grid, n);
        freeGrid(next_grid, n);
        fclose(fp);
        return 1;
    }
    /* Read the initial grid values from the file */
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (fscanf(fp, "%d", &curr_grid[i][j]) != 1)
            {
                printf("Error: Missing grid values.\n");
                freeGrid(curr_grid, n);
                freeGrid(next_grid, n);
                fclose(fp);
                return 1;
            }
        }
    }
    fclose(fp);

    /* Display the initial generation */
    printGrid(curr_grid, n, 0);

    /* Simulate each generation */
    for (gen = 1; gen <= generations; gen++)
    {
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n; j++)
            {
                /* Count the neighbours of the current cell */
                nb = countNeighbors(curr_grid, n, i, j);
                /* Apply Conway's Game of Life rules */
                if (curr_grid[i][j] == 1)
                {
                    if (nb == 2 || nb == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
                else
                {
                    if (nb == 3)
                        next_grid[i][j] = 1;
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        /* Swap the current and next grids */
        temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        /* Display the new generation */
        printGrid(curr_grid, n, gen);
    }

    /* Free all dynamically allocated memory */
    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
    return 0;
}