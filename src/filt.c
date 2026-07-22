#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

#include "filt.h"

Header getHeader(FILE *f) {
  Header res;
  fread(&res, sizeof(res), 1, f);
  return res;
}

InfoHeader getInfoHeader(FILE *f) {
  InfoHeader res;
  fread(&res, sizeof(res), 1, f);
  return res;
}

Pixel** getImage(FILE *f, int width, int height, Header header) {
  // consider padding
  fseek(f, header.dataOffset, SEEK_SET);
  int padding = (4 - ((width * sizeof(Pixel)) % 4)) % 4;
  Pixel **img = (Pixel**) malloc(height * sizeof(Pixel *));
  for (int i = 0; i < height; i++) {
    img[i] = (Pixel*) malloc(width * sizeof(Pixel));
  }
  
  for (int h = 0; h < height; h++) {
    for (int w = 0; w < width; w++) {
      Pixel x;
      fread(&x, sizeof(x), 1, f);
      img[height - h - 1][w] = x;
    }
    fseek(f, padding, SEEK_CUR);
  }
  return img;
}

Pixel newColor(int r, int g, int b) {
  Pixel res;
  res.red = r;
  res.green = g;
  res.blue = b;
  return res;
}

void writeImage(Pixel **img, int width, int height, FILE* outfile, 
  Header header, InfoHeader infoHeader) {
  // write the header

  int padding = (4 - ((width * sizeof(Pixel)) % 4)) % 4;
  char pad[3] = {0, 0, 0};
  fwrite(&header, sizeof(header), 1, outfile);
  fwrite(&infoHeader, sizeof(infoHeader), 1, outfile);
  for (int h = 0; h < height; h++) {
    for (int w = 0; w < width; w++) {
      fwrite(&img[height - h - 1][w], sizeof(Pixel), 1, outfile);
    }
    fwrite(pad, 1, padding, outfile);
  }
}

void freeImage(Pixel **img, int width, int height) {
  for (int i = 0; i < height; i++) {
    free(img[i]);
  }
  free(img);
  return;
}

