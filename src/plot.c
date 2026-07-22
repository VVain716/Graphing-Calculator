#include "plot.h"
#include "filt.h"

void plotGrid(Pixel** img, int width, int height) {
    Pixel black = newColor(0, 0, 0);
    i16 middleX = width / 2;
    i16 middleY = height / 2;
    for (int i = 0; i < height; i++) {
        img[i][middleX] = black;
    }
    for (int i = 0; i < width; i++) {
        img[middleY][i] = black;
    }
}

void plotLine(Pixel **img, int width, int height, double (*f)(double), Pixel color) {
    i16 middleX = width / 2;
    i16 middleY = height / 2;
    for (double i = 0; i < width; i+= 0.1) {
        double x_val = i - (double) middleX;
        double y_val = f((double) x_val);
        // round off x_val and y_val
        i16 true_x = round(x_val);
        i16 true_y = round(y_val);
        if (middleX + true_x >= 0 && middleX + true_x < width 
            && middleY - true_y >= 0 && middleY - true_y < height) {
                img[middleY - true_y][middleX + true_x] = color;
        }
    }
}