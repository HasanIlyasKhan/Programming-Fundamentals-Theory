/*
    Name: Hasan Ilyas Khan
    Roll No: 26K-2508

    Question 2: 3D FFT Using 2D/1D FFT

    Description:
    This program performs a 3D Fast Fourier Transform (FFT) on data
    stored in a file. It first applies a 2D FFT on every sheet of the
    3D volume, then transposes the volume, and finally applies a 1D FFT
    along the remaining dimension. The magnitude of the frequency
    spectrum is displayed for the first slice.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265

/* Performs an in-place 1D Fast Fourier Transform */
void fft1D(float *real, float *imag, int N)
{
    int i, j, k;
    int len, bit;
    float temp;

    /* Perform bit-reversal reordering */
    j = 0;
    for (i = 1; i < N; i++)
    {
        bit = N / 2;
        while (j & bit)
        {
            j = j ^ bit;
            bit = bit / 2;
        }
        j = j ^ bit;
        if (i < j)
        {
            temp = real[i];
            real[i] = real[j];
            real[j] = temp;
            temp = imag[i];
            imag[i] = imag[j];
            imag[j] = temp;
        }
    }

    /* Perform butterfly operations */
    for (len = 2; len <= N; len = len * 2)
    {
        float angle = -2 * PI / len;
        for (i = 0; i < N; i = i + len)
        {
            for (k = 0; k < len / 2; k++)
            {
                float wr = cos(angle * k);
                float wi = sin(angle * k);
                int a = i + k;
                int b = i + k + len / 2;
                float vr = real[b] * wr - imag[b] * wi;
                float vi = real[b] * wi + imag[b] * wr;
                real[b] = real[a] - vr;
                imag[b] = imag[a] - vi;
                real[a] = real[a] + vr;
                imag[a] = imag[a] + vi;
            }
        }
    }
}

/* Performs a 2D FFT on one sheet of the volume */
void fft2D(float **real, float **imag, int N)
{
    int i, j;
    float *tempReal;
    float *tempImag;
    tempReal = (float *)malloc(N * sizeof(float));
    tempImag = (float *)malloc(N * sizeof(float));
    /* Check memory allocation */
    if (tempReal == NULL || tempImag == NULL)
    {
        printf("Memory allocation failed\n");
        return;
    }

    /* Apply 1D FFT on every row */
    for (i = 0; i < N; i++)
    {
        fft1D(real[i], imag[i], N);
    }

    /* Apply 1D FFT on every column */
    for (j = 0; j < N; j++)
    {
        for (i = 0; i < N; i++)
        {
            tempReal[i] = real[i][j];
            tempImag[i] = imag[i][j];
        }
        fft1D(tempReal, tempImag, N);
        for (i = 0; i < N; i++)
        {
            real[i][j] = tempReal[i];
            imag[i][j] = tempImag[i];
        }
    }
    free(tempReal);
    free(tempImag);
}

/* Allocates memory for a 3D volume */
float ***allocateVolume(int N, float **block)
{
    int i, j;
    float ***arr;
    *block = (float *)calloc(N * N * N, sizeof(float));
    if (*block == NULL)
        return NULL;
    arr = (float ***)malloc(N * sizeof(float **));
    if (arr == NULL)
    {
        free(*block);
        return NULL;
    }
    for (i = 0; i < N; i++)
    {
        arr[i] = (float **)malloc(N * sizeof(float *));

        if (arr[i] == NULL)
        {
            for (j = 0; j < i; j++)
            {
                free(arr[j]);
            }
            free(arr);
            free(*block);
            return NULL;
        }

        /* Map row pointers to the 1D block */
        for (j = 0; j < N; j++)
        {
            arr[i][j] = &(*block)[i * N * N + j * N];
        }
    }
    return arr;
}

/* Frees the allocated 3D volume */
void freeVolume(float ***arr, float *block, int N)
{
    int i;
    if (arr == NULL)
        return;
    for (i = 0; i < N; i++)
    {
        free(arr[i]);
    }
    free(arr);
    free(block);
}

int main()
{
    int N;
    int s, r, c;
    FILE *fp;
    float *blockR;
    float *blockI;
    float *blockTR;
    float *blockTI;
    float ***real;
    float ***imag;
    float ***tReal;
    float ***tImag;
    /* Open the input file */
    fp = fopen("grid3d.txt", "r");
    if (fp == NULL)
    {
        printf("Error: File not found\n");
        return 1;
    }
    /* Read the size of the volume */
    fscanf(fp, "%d", &N);
    /* Check if N is a power of 2 */
    if (N <= 0 || (N & (N - 1)) != 0)
    {
        printf("Error: N must be power of 2\n");
        fclose(fp);
        return 1;
    }

    /* Allocate memory for real and imaginary volumes */
    real = allocateVolume(N, &blockR);
    imag = allocateVolume(N, &blockI);
    if (real == NULL || imag == NULL)
    {
        printf("Memory allocation failed\n");
        freeVolume(real, blockR, N);
        freeVolume(imag, blockI, N);
        fclose(fp);
        return 1;
    }

    /* Read the input values */
    for (s = 0; s < N; s++)
    {
        for (r = 0; r < N; r++)
        {
            for (c = 0; c < N; c++)
            {
                fscanf(fp, "%f", &real[s][r][c]);
            }
        }
    }
    fclose(fp);

    /* Apply 2D FFT on every sheet */
    for (s = 0; s < N; s++)
    {
        fft2D(real[s], imag[s], N);
    }

    /* Allocate memory for the transposed volume */
    tReal = allocateVolume(N, &blockTR);
    tImag = allocateVolume(N, &blockTI);
    if (tReal == NULL || tImag == NULL)
    {
        printf("Memory allocation failed\n");
        freeVolume(real, blockR, N);
        freeVolume(imag, blockI, N);
        return 1;
    }

    /* Transpose the volume */
    for (s = 0; s < N; s++)
    {
        for (r = 0; r < N; r++)
        {
            for (c = 0; c < N; c++)
            {
                tReal[c][r][s] = real[s][r][c];
                tImag[c][r][s] = imag[s][r][c];
            }
        }
    }

    /* Apply 1D FFT on the remaining dimension */
    for (c = 0; c < N; c++)
    {
        for (r = 0; r < N; r++)
        {
            fft1D(tReal[c][r], tImag[c][r], N);
        }
    }

    /* Display the magnitude of the first slice */
    printf("Magnitude of frequency spectrum:\n\n");
    for (r = 0; r < N; r++)
    {
        for (c = 0; c < N; c++)
        {
            float re;
            float im;
            float mag;
            re = tReal[0][r][c];
            im = tImag[0][r][c];
            mag = sqrt(re * re + im * im);
            printf("%8.3f ", mag);
        }
        printf("\n");
    }

    /* Free all allocated memory */
    freeVolume(real, blockR, N);
    freeVolume(imag, blockI, N);
    freeVolume(tReal, blockTR, N);
    freeVolume(tImag, blockTI, N);

    return 0;
}