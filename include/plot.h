#ifndef PLOT_H

#include "filt.h"

#define PLOT_H
#define SCALE 60
#define X_WINDOW 100
#define Y_WINDOW 100
#define DEFAULT_THICKNESS 7
void drawPixel(Pixel **img, int width, int height, int pixelX, int pixelY, int thickness, Pixel color);
void plotGrid(Pixel** img, int width, int height);
void plotLine(Pixel **img, int width, int height, double (*f)(double), Pixel color);
void labelAxes(Pixel **img, int width, int height);
int scalePixel(double val);

#endif
