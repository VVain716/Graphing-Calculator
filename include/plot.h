#ifndef PLOT_H

#define PLOT_H
#include "filt.h"


void plotGrid(Pixel** img, int width, int height);
void plotLine(Pixel **img, int width, int height, double (*f)(double), Pixel color);

#endif