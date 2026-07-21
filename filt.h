#ifndef FILT_H

#define FILT_H

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef struct __attribute__((packed)) Header {
  u16 sig; 
  u32 fileSize;
  u16 reserved1;
  u16 reserved2;
  u32 dataOffset;
}Header;

typedef struct __attribute__((packed)) InfoHeader {
  u32 size;
  u32 width;
  u32 height;
  u16 planes;
  u16 bitsPerPixel;
  u32 compression;
  u32 imageSize;
  u32 xPixelsPerM;
  u32 yPixelsPerM;
  u32 colorsUsed;
  u32 importantColors;
}InfoHeader;

typedef struct __attribute__((packed)) Pixel {
  u8 blue;
  u8 green;
  u8 red;
}Pixel;

Header getHeader(FILE* f);
InfoHeader getInfoHeader(FILE *f);
Pixel** getImage(FILE *f, int width, int height, Header header);
Pixel newColor(int r, int g, int b);
void writeImage(Pixel **img, int width, int height, FILE* outfile, 
  Header header, InfoHeader infoHeader);
void freeImage(Pixel** img, int width, int height);

#endif