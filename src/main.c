#include "filt.h"
#include "helper.h"
#include "plot.h"
#include <stdlib.h>
#include <stdio.h>

double f(double x) {
  return sin(x);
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
  for (int h = 0; h < height; h++) {
    for (int w = 0; w < width; w++) {
      img[h][w] = newColor(255, 255, 255);
    }
  }
  plotGrid(img, width, height);
  plotLine(img, width, height, f, newColor(255, 0, 0));
  writeImage(img, width, height, outfile, header, infoHeader);
}