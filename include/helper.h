#ifndef HELPER_H

#define HELPER_H

#include "filt.h"
#include <math.h>

void grayscale(Pixel **img, int width, int height);
void flipOverY(Pixel **img, int width, int height);
void flipOverX(Pixel **img, int width, int height);
void blur(Pixel **img, int width, int height);
void rect(Pixel **img, int width, int height, int rectX, int rectY, 
    int rectWidth, int rectHeight, Pixel color);
void circle(Pixel **img, int width, int height, int centerX, int centerY, int radius, Pixel color);
#endif