#include "filters.h"
#include <math.h>

// Применение негатива: инвертирование каждого цветового канала
void filter_negative(Image* img) {
    for (int y = 0; y < img->height; ++y) {
        for (int x = 0; x < img->width; ++x) {
            Color* c = image_at(img, x, y);
            c->r = 1.0f - c->r;
            c->g = 1.0f - c->g;
            c->b = 1.0f - c->b;
        }
    }
}

// Преобразование в оттенки серого по формуле яркости
void filter_grayscale(Image* img) {
    for (int y = 0; y < img->height; ++y) {
        for (int x = 0; x < img->width; ++x) {
            Color* c = image_at(img, x, y);
            float gray = 0.299f * c->r + 0.587f * c->g + 0.114f * c->b;
            c->r = gray;
            c->g = gray;
            c->b = gray;
        }
    }
}

// Обрезка изображения до указанных ширины и высоты (левый верхний угол)
void filter_crop(Image* img, int new_width, int new_height) {
    if (new_width <= 0 || new_height <= 0) return;
    
    // Ограничиваем размеры
    if (new_width > img->width) new_width = img->width;
    if (new_height > img->height) new_height = img->height;
    
    // Создаём новое изображение
    Image cropped = image_create(new_width, new_height);
    
    // Копируем пиксели из верхнего левого угла
    for (int y = 0; y < new_height; ++y) {
        for (int x = 0; x < new_width; ++x) {
            Color* src = image_at(img, x, y);
            Color* dst = image_at(&cropped, x, y);
            *dst = *src;
        }
    }
    
    // Заменяем старое изображение
    image_free(img);
    *img = cropped;
}
