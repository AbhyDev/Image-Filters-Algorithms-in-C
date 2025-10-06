#include <math.h>
#include <stdlib.h>
#include "helpers.h"


void reflect(int height, int width, RGBTRIPLE *image)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width / 2; x++)
        {
            int leftIdx  = y * width + x;
            int rightIdx = y * width + (width - 1 - x);

            // Swap the two pixels
            RGBTRIPLE temp       = image[leftIdx];
            image[leftIdx]       = image[rightIdx];
            image[rightIdx]      = temp;
        }
    }
}


void grayscale(int height, int width, RGBTRIPLE *image)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = y * width + x;
            BYTE red   = image[idx].rgbtRed;
            BYTE green = image[idx].rgbtGreen;
            BYTE blue  = image[idx].rgbtBlue;

            // Compute the average
            BYTE gray = (BYTE) round((red + green + blue) / 3.0);

            image[idx].rgbtRed   = gray;
            image[idx].rgbtGreen = gray;
            image[idx].rgbtBlue  = gray;
        }
    }
}


void sepia(int height, int width, RGBTRIPLE *image)
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = y * width + x;

            BYTE originalRed   = image[idx].rgbtRed;
            BYTE originalGreen = image[idx].rgbtGreen;
            BYTE originalBlue  = image[idx].rgbtBlue;

            int sepiaRed   = (int) round(0.393 * originalRed   + 0.769 * originalGreen + 0.189 * originalBlue);
            int sepiaGreen = (int) round(0.349 * originalRed   + 0.686 * originalGreen + 0.168 * originalBlue);
            int sepiaBlue  = (int) round(0.272 * originalRed   + 0.534 * originalGreen + 0.131 * originalBlue);

            image[idx].rgbtRed   = (sepiaRed   > 255) ? 255 : sepiaRed;
            image[idx].rgbtGreen = (sepiaGreen > 255) ? 255 : sepiaGreen;
            image[idx].rgbtBlue  = (sepiaBlue  > 255) ? 255 : sepiaBlue;
        }
    }
}


void blur(int height, int width, RGBTRIPLE *image)
{
    // Allocate a temporary flat copy of the original image
    RGBTRIPLE *copy = malloc(sizeof(RGBTRIPLE) * height * width);
    if (!copy)
    {
        // If malloc fails, just return (no blur)
        return;
    }

    // Copy original pixels into “copy”
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = y * width + x;
            copy[idx] = image[idx];
        }
    }

    // Now compute the blurred image in “image[]” using values from “copy[]”
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int sumRed   = 0;
            int sumGreen = 0;
            int sumBlue  = 0;
            int count    = 0;

            // Iterate over the 3×3 neighborhood
            for (int dy = -1; dy <= 1; dy++)
            {
                for (int dx = -1; dx <= 1; dx++)
                {
                    int ny = y + dy;
                    int nx = x + dx;

                    // Skip out‐of‐bounds neighbors
                    if (ny < 0 || ny >= height || nx < 0 || nx >= width)
                        continue;

                    int nidx = ny * width + nx;
                    sumRed   += copy[nidx].rgbtRed;
                    sumGreen += copy[nidx].rgbtGreen;
                    sumBlue  += copy[nidx].rgbtBlue;
                    count++;
                }
            }

            int idx = y * width + x;
            image[idx].rgbtRed   = (BYTE) round((float) sumRed   / count);
            image[idx].rgbtGreen = (BYTE) round((float) sumGreen / count);
            image[idx].rgbtBlue  = (BYTE) round((float) sumBlue  / count);
        }
    }

    free(copy);
}


void edges(int height, int width, RGBTRIPLE *image)
{
    // Copy original into a temp buffer
    RGBTRIPLE *copy = malloc(sizeof(RGBTRIPLE) * height * width);
    if (!copy)
    {
        // Malloc failed; just return without edges
        return;
    }
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int idx = y * width + x;
            copy[idx] = image[idx];
        }
    }

    // Sobel kernels
    int Gx[3][3] = {
        { -1,  0, +1 },
        { -2,  0, +2 },
        { -1,  0, +1 }
    };
    int Gy[3][3] = {
        { -1, -2, -1 },
        {  0,  0,  0 },
        { +1, +2, +1 }
    };

    // Apply Sobel to each pixel
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            int sumRx = 0, sumGx = 0, sumBx = 0;
            int sumRy = 0, sumGy = 0, sumBy = 0;

            // Convolve over 3×3 neighborhood
            for (int dy = -1; dy <= 1; dy++)
            {
                for (int dx = -1; dx <= 1; dx++)
                {
                    int ny = y + dy;
                    int nx = x + dx;

                    // If out of bounds, skip
                    if (ny < 0 || ny >= height || nx < 0 || nx >= width)
                        continue;

                    int nidx = ny * width + nx;
                    int fx = Gx[dy + 1][dx + 1];
                    int fy = Gy[dy + 1][dx + 1];

                    sumRx += copy[nidx].rgbtRed   * fx;
                    sumGx += copy[nidx].rgbtGreen * fx;
                    sumBx += copy[nidx].rgbtBlue  * fx;

                    sumRy += copy[nidx].rgbtRed   * fy;
                    sumGy += copy[nidx].rgbtGreen * fy;
                    sumBy += copy[nidx].rgbtBlue  * fy;
                }
            }

            // Compute magnitude
            int red   = (int) round(sqrt(sumRx * sumRx + sumRy * sumRy));
            int green = (int) round(sqrt(sumGx * sumGx + sumGy * sumGy));
            int blue  = (int) round(sqrt(sumBx * sumBx + sumBy * sumBy));

            int idx = y * width + x;
            image[idx].rgbtRed   = (red   > 255) ? 255 : red;
            image[idx].rgbtGreen = (green > 255) ? 255 : green;
            image[idx].rgbtBlue  = (blue  > 255) ? 255 : blue;
        }
    }

    free(copy);
}
