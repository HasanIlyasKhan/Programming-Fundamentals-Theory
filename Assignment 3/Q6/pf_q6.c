/* 
    Name: Hasan Ilyas Khan
    Roll No: 26k-2508
    Question 6: First N taxicab numbers
   Idea: test T = 1, 2, 3, ... one by one (so there is NO fixed upper limit).
   For each T we look for pairs a <= b with a^3 + b^3 = T using two
   pointers (a from the left, b from the right). When a T has at least two
   different pairs it is a taxicab number. We stop after N of them.      */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    int n, found = 0;
    unsigned long long T = 0, a, b, bmax = 1, sum;
    unsigned long long pa[2], pb[2];     /* first two pairs found */
    int pairCount;

    /* validate command-line input */
    if (argc != 2)
    {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    n = atoi(argv[1]);
    if (n < 1)
    {
        printf("Error: N must be at least 1.\n");
        return 1;
    }
    while (found < n)
    {
        T++;
        /* bmax = largest number whose cube is <= T */
        while ((bmax + 1) * (bmax + 1) * (bmax + 1) <= T)
            bmax++;
        pairCount = 0;
        a = 1;
        b = bmax;
        while (a <= b)
        {
            sum = a * a * a + b * b * b;
            if (sum == T)
            {
                if (pairCount < 2)
                {
                    pa[pairCount] = a;
                    pb[pairCount] = b;
                }
                pairCount++;
                a++;
                b--;
            }
            else if (sum < T)
                a++;
            else
                b--;
        }
        if (pairCount >= 2)
        {
            found++;
            printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                   found, T, pa[0], pb[0], pa[1], pb[1]);
        }
    }
    return 0;
}