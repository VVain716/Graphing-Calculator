#include "helper.h"
#include "filt.h"

void grayscale(Pixel **img, int width, int height) {
    // average all the pixel values
    for (int h = 0; h < height; h++) {
        for (int w = 0; w < height; w++) {
            u16 r = img[h][w].red;
            u16 g = img[h][w].green;
            u16 b = img[h][w].blue;
            u16 x = (r + g + b) / 3;
            img[h][w].red = x; img[h][w].green = x; img[h][w].blue = x;
        }
    }
}


void flipOverY(Pixel **img, int width, int height) {
    for (int h = 0; h < height; h++) {
        for (int w = 0; w <= width / 2; w++) {
            Pixel tmp = img[h][width - w - 1];
            img[h][width - w - 1] = img[h][w];
            img[h][w] = tmp;
        }
    }
}

void flipOverX(Pixel **img, int width, int height) {
    for (int h = 0; h <= height / 2; h++) {
        for (int w = 0; w < width; w++) {
            Pixel tmp = img[height - h - 1][w];
            img[height - h - 1][w] = img[h][w];
            img[h][w] = tmp;
        }
    }
}

void blur(Pixel **img, int width, int height) {
    Pixel original[height][width];

    for (int h = 0; h < height; h++) {
        for (int w = 0; w < width; w++) {
            original[h][w] = img[h][w];
        }
    }

    for (int h = 0; h < height; h++) {
        for (int w = 0; w < width; w++) {
            int ct = 1;
            u16 red = original[h][w].red;
            u16 blue = original[h][w].blue;
            u16 green = original[h][w].green;

            // top left
            if (h > 0 && w > 0) {
                Pixel x = original[h - 1][w - 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            // top
            if (h > 0) {
                Pixel x = original[h - 1][w];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            // top right
            if (h > 0 && w < width - 1) {
                Pixel x = original[h - 1][w + 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            // left
            if (w > 0) {
                Pixel x = original[h][w - 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }

            // right
            if (w < width - 1) {
                Pixel x = original[h][w + 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }

            // bottom left
            if (h < height - 1 && w > 0) {
                Pixel x = original[h + 1][w - 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            // bottom
            if (h < height - 1) {
                Pixel x = original[h + 1][w];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            // bottom right
            if (h < height - 1 && w < width - 1) {
                Pixel x = original[h + 1][w + 1];
                red += x.red;
                blue += x.blue;
                green += x.green;
                ct++;
            }
            img[h][w].red = red / ct;
            img[h][w].green = green / ct;
            img[h][w].blue = blue / ct;
        }
    }
}

void rect(Pixel **img, int width, int height, int rectX, int rectY, 
    int rectWidth, int rectHeight, Pixel color) {
        for (int w = 0; w < rectWidth; w++) {
            // top line
            if (rectY >= 0 && rectY < height && rectX + w >= 0 && rectX + w < width) {
                img[rectY][rectX + w] = color;
            }
            // bottom line
            if (rectY + rectHeight >= 0 && rectY + rectHeight < height && rectX + w >= 0 &&
                rectX + w < width) {
                img[rectY + rectHeight][rectX + w] = color;
            }
        }
        for (int h = 0; h < rectHeight; h++) {
            // left line
            if (rectY + h >= 0 && rectY + h < height && rectX >= 0 && rectX < width) {
                img[rectY + h][rectX] = color;
            }
            if (rectY + h >= 0 && rectY + h < height && rectX + rectWidth >= 0 
                && rectX + rectWidth < width) {
                img[rectY + h][rectX + rectWidth] = color;
            }
        }
    }

void circle(Pixel **img, int width, int height, int centerX, int centerY, int radius, Pixel color) {
    for (double theta = 0; theta < 360; theta += 0.1) {
        i16 x = radius * cos(theta);
        i16 y = radius * sin(theta);
        i16 x_val = x + centerX;
        i16 y_val = y + centerY;
        if (y_val >= 0 && y_val < height && x_val >= 0 && x_val < width) {
            img[y_val][x_val] = color;
        }
    }
}