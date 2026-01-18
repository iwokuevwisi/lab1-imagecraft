#ifndef FILTERS_H
#define FILTERS_H

#include "image.h"

void filter_negative(Image* img);
void filter_grayscale(Image* img);
void filter_crop(Image* img, int new_width, int new_height);

#endif