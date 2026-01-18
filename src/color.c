#include "color.h"

// Создание цвета из компонентов R, G, B
Color color_create(float r, float g, float b) {
    Color c;
    c.r = r;
    c.g = g;
    c.b = b;
    return c;
}

// Ограничение значений цвета в диапазон [0, 1]
void color_clamp(Color* c) {
    if (c->r < 0.0f) c->r = 0.0f;
    if (c->r > 1.0f) c->r = 1.0f;
    if (c->g < 0.0f) c->g = 0.0f;
    if (c->g > 1.0f) c->g = 1.0f;
    if (c->b < 0.0f) c->b = 0.0f;
    if (c->b > 1.0f) c->b = 1.0f;
}

// Сложение двух цветов (покомпонентно)
Color color_add(Color a, Color b) {
    Color c;
    c.r = a.r + b.r;
    c.g = a.g + b.g;
    c.b = a.b + b.b;
    color_clamp(&c);
    return c;
}

// Умножение цвета на скаляр
Color color_mul_scalar(Color c, float s) {
    Color result;
    result.r = c.r * s;
    result.g = c.g * s;
    result.b = c.b * s;
    color_clamp(&result);
    return result;
}