#include "image.h"
#include "bmp.h"
#include <stdio.h>
#include <stdlib.h>

// Создание изображения заданного размера с выделением памяти
Image image_create(int width, int height) {
    Image img;
    img.width = width;
    img.height = height;
    
    // Выделяем память для строк
    img.pixels = (Color**)malloc(height * sizeof(Color*));
    for (int y = 0; y < height; ++y) {
        img.pixels[y] = (Color*)malloc(width * sizeof(Color));
        // Инициализируем чёрным цветом
        for (int x = 0; x < width; ++x) {
            img.pixels[y][x] = color_create(0, 0, 0);
        }
    }
    return img;
}

// Освобождение памяти, занятой изображением
void image_free(Image* img) {
    if (!img || !img->pixels) return;
    
    for (int y = 0; y < img->height; ++y) {
        free(img->pixels[y]);
    }
    free(img->pixels);
    img->width = 0;
    img->height = 0;
    img->pixels = NULL;
}

// Получение указателя на пиксель по координатам (x, y)
Color* image_at(Image* img, int x, int y) {
    if (x < 0 || x >= img->width || y < 0 || y >= img->height) {
        return NULL;
    }
    return &(img->pixels[y][x]);
}

// Загрузка изображения из 24-битного BMP файла без сжатия
int image_load_bmp(Image* img, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Не удалось открыть файл: %s\n", filename);
        return 0;
    }

    BMPFileHeader file_header;
    BMPInfoHeader info_header;

    if (fread(&file_header, sizeof(file_header), 1, file) != 1) {
        fclose(file);
        return 0;
    }
    
    if (fread(&info_header, sizeof(info_header), 1, file) != 1) {
        fclose(file);
        return 0;
    }

    // Проверка формата
    if (file_header.type != 0x4D42) { // 'BM'
        fprintf(stderr, "Это не BMP файл\n");
        fclose(file);
        return 0;
    }
    if (info_header.bits_per_pixel != 24) {
        fprintf(stderr, "Поддерживаются только 24-битные BMP\n");
        fclose(file);
        return 0;
    }
    if (info_header.compression != 0) {
        fprintf(stderr, "Сжатые BMP не поддерживаются\n");
        fclose(file);
        return 0;
    }

    // Создаём изображение
    *img = image_create(info_header.width, info_header.height);

    // Переходим к данным пикселей
    fseek(file, file_header.offset, SEEK_SET);

    // Чтение пикселей (с учётом выравнивания)
    int row_padded = (info_header.width * 3 + 3) & (~3);
    uint8_t* row = (uint8_t*)malloc(row_padded);
    if (!row) {
        fclose(file);
        image_free(img);
        return 0;
    }

    // BMP хранит строки снизу вверх
    for (int y = img->height - 1; y >= 0; --y) {
        if (fread(row, 1, row_padded, file) != row_padded) {
            free(row);
            fclose(file);
            image_free(img);
            return 0;
        }
        for (int x = 0; x < img->width; ++x) {
            Color* c = image_at(img, x, y);
            // BMP хранит цвета в порядке BGR
            c->b = row[x * 3 + 0] / 255.0f;
            c->g = row[x * 3 + 1] / 255.0f;
            c->r = row[x * 3 + 2] / 255.0f;
        }
    }

    free(row);
    fclose(file);
    return 1;
}

// Сохранение изображения в 24-битный BMP файл
int image_save_bmp(const Image* img, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Не удалось создать файл: %s\n", filename);
        return 0;
    }

    // Вычисляем размер строки с выравниванием
    int row_padded = (img->width * 3 + 3) & (~3);
    int image_size = row_padded * img->height;
    int file_size = 54 + image_size; // 54 байта = заголовки

    // Заголовок файла
    BMPFileHeader file_header = {
        0x4D42,           // 'BM'
        file_size,
        0, 0,             // зарезервировано
        54                // смещение к данным пикселей
    };

    // Заголовок информации
    BMPInfoHeader info_header = {
        40,               // размер этого заголовка
        img->width,
        img->height,
        1,                // количество плоскостей
        24,               // бит на пиксель
        0,                // без сжатия
        image_size,
        2835, 2835,       // 72 DPI
        0,                // используемые цвета
        0                 // важные цвета
    };

    // Записываем заголовки
    fwrite(&file_header, sizeof(file_header), 1, file);
    fwrite(&info_header, sizeof(info_header), 1, file);

    // Буфер для строки
    uint8_t* row = (uint8_t*)malloc(row_padded);
    if (!row) {
        fclose(file);
        return 0;
    }

    // Записываем пиксели (снизу вверх, как требует формат BMP)
    for (int y = img->height - 1; y >= 0; --y) {
        for (int x = 0; x < img->width; ++x) {
            Color* c = image_at((Image*)img, x, y);
            // Преобразуем RGB в BGR и в диапазон 0..255
            row[x * 3 + 0] = (uint8_t)(c->b * 255.0f); // B
            row[x * 3 + 1] = (uint8_t)(c->g * 255.0f); // G
            row[x * 3 + 2] = (uint8_t)(c->r * 255.0f); // R
        }
        // Заполняем выравнивание нулями
        for (int i = img->width * 3; i < row_padded; ++i) {
            row[i] = 0;
        }
        fwrite(row, 1, row_padded, file);
    }

    free(row);
    fclose(file);
    return 1;
}