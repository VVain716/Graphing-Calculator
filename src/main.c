#include "filt.h"
#include "helper.h"
#include "plot.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

double power(double x) {
  return x * x;
}

double cos_wave(double x) {
  return 2 * cos(x);
}

double exponential(double x) {
  return pow(2.71828, x);
}

double logarithmic(double x) {
  return log10(x);
}

void get_img(Pixel **img, int width, int height) {
  for (int h = 0; h < height; h++) {
    for (int w = 0; w < width; w++) {
      img[h][w] = newColor(255, 255, 255);
    }
  }
}

int main(int argc, char *argv[]) {
  // get infile and outfile through command line
  if (argc != 3) {
    printf("Usage: ./exec [infile] [outfile]\n");
    return 1;
  }
  FILE *infile = fopen(argv[1], "rb");
  if (infile == NULL) {
    printf("Infile loaded unsucessfully\n");
    return 2;
  }

  FILE *outfile = fopen(argv[2], "wb");
  if (outfile == NULL) {  
    printf("Outfile loaded unsucessfully\n");
    return 3;
  }


  Header header = getHeader(infile);
  if (header.sig != 19778) {
    printf("Infile is not a bmp file\n");
    return 4;
  }
  
  InfoHeader infoHeader = getInfoHeader(infile);

  int width = infoHeader.width;
  int height = infoHeader.height;

  Pixel **img = getImage(infile, width, height, header);
  labelAxes(img, width, height);
  plotGrid(img, width, height);
  plotLine(img, width, height, power, newColor(255, 0, 0)); 
  plotLine(img, width, height, cos_wave, newColor(0, 0, 0));
  plotLine(img, width, height, exponential, newColor(0, 0, 255));
  writeImage(img, width, height, outfile, header, infoHeader);

  freeImage(img, width, height);
  fclose(infile);
  fclose(outfile);
}
