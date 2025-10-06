#include "helpers.h"
#include <math.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int colour = round(
                ((image[i][j].rgbtBlue) + (image[i][j].rgbtGreen) + (image[i][j].rgbtRed)) / 3.0);
            image[i][j].rgbtBlue = colour;
            image[i][j].rgbtGreen = colour;
            image[i][j].rgbtRed = colour;
        }
    }
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float sepiaRed = .393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                             .189 * image[i][j].rgbtBlue;
            float sepiaGreen = .349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen +
                               .168 * image[i][j].rgbtBlue;
            float sepiaBlue = .272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen +
                              .131 * image[i][j].rgbtBlue;
            if (sepiaRed > 255)
            {
                sepiaRed = 255;
            }
            if (sepiaBlue > 255)
            {
                sepiaBlue = 255;
            }
            if (sepiaGreen > 255)
            {
                sepiaGreen = 255;
            }
            image[i][j].rgbtRed = round(sepiaRed);
            image[i][j].rgbtGreen = round(sepiaGreen);
            image[i][j].rgbtBlue = round(sepiaBlue);
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < (width / 2.0); j++)
        {
            int temp;
            temp = image[i][j].rgbtRed;
            image[i][j].rgbtRed = image[i][width - j - 1].rgbtRed;
            image[i][width - j - 1].rgbtRed = temp;
            temp = image[i][j].rgbtGreen;
            image[i][j].rgbtGreen = image[i][width - j - 1].rgbtGreen;
            image[i][width - j - 1].rgbtGreen = temp;
            temp = image[i][j].rgbtBlue;
            image[i][j].rgbtBlue = image[i][width - j - 1].rgbtBlue;
            image[i][width - j - 1].rgbtBlue = temp;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sumb = 0;
            int sumg = 0;
            int sumr = 0;
            int k = -1;
            int l = -1;
            float count = 0;
            while (k < 2)
            {
                while (l < 2)
                {
                    int w_k = k + i;
                    int w_l = l + j;
                    if (!(w_k < 0 || w_l < 0 || w_k >= height || w_l >= width))
                    {
                        sumb += copy[i + k][j + l].rgbtBlue;
                        sumg += copy[i + k][j + l].rgbtGreen;
                        sumr += copy[i + k][j + l].rgbtRed;
                        count += 1;
                    }
                    l += 1;
                }
                k += 1;
                l = -1;
            }
            sumb = round(sumb / count);
            sumg = round(sumg / count);
            sumr = round(sumr / count);
            image[i][j].rgbtBlue = sumb;
            image[i][j].rgbtGreen = sumg;
            image[i][j].rgbtRed = sumr;
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            int sumbx = 0;
            int sumgx = 0;
            int sumrx = 0;
            int sumby = 0;
            int sumgy = 0;
            int sumry = 0;
            for (int k = -1; k < 2; k++)
            {
                for (int l = -1; l < 2; l++)
                {
                    int n_k = k + i;
                    int n_l = l + j;
                    if (n_k < 0 || n_l < 0 || n_k >= height || n_l >= width)
                    {
                        continue;
                    }
                    sumbx += (copy[n_k][n_l].rgbtBlue * Gx[k + 1][l + 1]);
                    sumgx += (copy[n_k][n_l].rgbtGreen * Gx[k + 1][l + 1]);
                    sumrx += (copy[n_k][n_l].rgbtRed * Gx[k + 1][l + 1]);
                    sumby += (copy[n_k][n_l].rgbtBlue * Gy[k + 1][l + 1]);
                    sumgy += (copy[n_k][n_l].rgbtGreen * Gy[k + 1][l + 1]);
                    sumry += (copy[n_k][n_l].rgbtRed * Gy[k + 1][l + 1]);
                }
            }
            int finalb = round(pow((pow(sumbx, 2) + pow(sumby, 2)), 0.5));
            int finalg = round(pow((pow(sumgx, 2) + pow(sumgy, 2)), 0.5));
            int finalr = round(pow((pow(sumrx, 2) + pow(sumry, 2)), 0.5));
            if (finalb > 255)
            {
                finalb = 255;
            }
            if (finalg > 255)
            {
                finalg = 255;
            }
            if (finalr > 255)
            {
                finalr = 255;
            }
            image[i][j].rgbtBlue = finalb;
            image[i][j].rgbtGreen = finalg;
            image[i][j].rgbtRed = finalr;
        }
    }
    return;
}
