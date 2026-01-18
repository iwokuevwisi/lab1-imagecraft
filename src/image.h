#ifndef IMAGE_H
#define IMAGE_H

#include "color.h"

typedef struct {
    int width, height;
    Color** pixels;
} Image;

Image image_create(int width, int height);
void image_free(Image* img);
Color* image_at(Image* img, int x, int y);

int image_load_bmp(Image* img, const char* filename);
int image_save_bmp(const Image* img, const char* filename);

#endif