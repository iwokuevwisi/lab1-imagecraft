#ifndef COLOR_H
#define COLOR_H

typedef struct {
    float r, g, b;
} Color;

Color color_create(float r, float g, float b);
void color_clamp(Color* c);
Color color_add(Color a, Color b);
Color color_mul_scalar(Color c, float s);

#endif