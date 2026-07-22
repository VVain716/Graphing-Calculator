#include "plot.h"
#include "filt.h"
#include <limits.h>
void drawPixel(Pixel **img, int width, int height, int pixelX, int pixelY, int thickness, Pixel color) {
    // horizontal
    for (int x_diff = -thickness/2; x_diff <= thickness/2; x_diff++) {
        for (int y_diff = -thickness/2; y_diff <= thickness/2; y_diff++) {
            if (pixelX + x_diff >= 0 && pixelX + x_diff < width 
                && pixelY + y_diff >= 0 && pixelY + y_diff < height) {
                img[pixelY + y_diff][pixelX + x_diff] = color;
            }
        }
    }
}

void plotGrid(Pixel** img, int width, int height) {
    printf("%i, %i\n", width, height);
    Pixel black = newColor(0, 0, 0);
    i16 middleX = width / 2;
    i16 middleY = height / 2;
    for (int i = 0; i < height; i++) {
        drawPixel(img, width, height, middleX, i, DEFAULT_THICKNESS, black);
    }
    for (int i = 0; i < width; i++) {
        drawPixel(img, width, height, i, middleY, DEFAULT_THICKNESS, black);
    }
}

void plotLine(Pixel **img, int width, int height, double (*f)(double), Pixel color) {
    i16 middleX = width / 2;
    i16 middleY = height / 2;
    // go through each pixel one by one
    for (double x_val = -X_WINDOW; x_val <= X_WINDOW; x_val += 0.01) {
        if (scalePixel(f(x_val)) > SHRT_MAX) {
            continue;
        }
        i16 x_pixel = middleX + scalePixel(x_val);
        i16 y_pixel = middleY - scalePixel(f(x_val));
        if (x_pixel >= 0 && x_pixel < width && y_pixel >= 0 && y_pixel < height) {
            drawPixel(img, width, height, x_pixel, y_pixel, DEFAULT_THICKNESS, color);
        }
    }
}

void labelAxes(Pixel **img, int width, int height) {
    int middleX = width / 2;
    int middleY = height / 2;
    Pixel color = newColor(0, 0, 0);
    for (int i = 0; i < width || i < height; i += SCALE) {
        // right
        if (middleX + i < width) {
            drawPixel(img, width, height, middleX + i, middleY, DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX + i, middleY + DEFAULT_THICKNESS, DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX + i, middleY - DEFAULT_THICKNESS, DEFAULT_THICKNESS, color);
        }
        if (middleX - i < width) {
            drawPixel(img, width, height, middleX - i, middleY, DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX - i, middleY + DEFAULT_THICKNESS
                      , DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX - i, middleY - DEFAULT_THICKNESS
                      , DEFAULT_THICKNESS, color);
        }
        if (middleY + i < height) {
            drawPixel(img, width, height, middleX, middleY + i, DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX + DEFAULT_THICKNESS, middleY + i
                      , DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX - DEFAULT_THICKNESS, middleY + i
                      , DEFAULT_THICKNESS, color);
        }
        if (middleY + i < height) {
            drawPixel(img, width, height, middleX, middleY - i, DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX + DEFAULT_THICKNESS, middleY - i
                      , DEFAULT_THICKNESS, color);
            drawPixel(img, width, height, middleX - DEFAULT_THICKNESS, middleY - i
                      , DEFAULT_THICKNESS, color);
        }
    }
}

int scalePixel(double val) {
    return val * SCALE;
}
