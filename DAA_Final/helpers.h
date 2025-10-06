#ifndef HELPERS_H
#define HELPERS_H

#include "bmp.h"

#ifdef __cplusplus
extern "C" {
#endif

void reflect(int    height,
             int    width,
             RGBTRIPLE *image);

void grayscale(int    height,
               int    width,
               RGBTRIPLE *image);

void sepia(int    height,
           int    width,
           RGBTRIPLE *image);

void blur(int    height,
          int    width,
          RGBTRIPLE *image);

void edges(int    height,
           int    width,
           RGBTRIPLE *image);

#ifdef __cplusplus
}
#endif

#endif // HELPERS_H
