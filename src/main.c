#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "image.h"
#include "filters.h"

// Справка
void print_help() {
    printf("ImageCraft - simple image processor\n");
    printf("Usage: image_craft input.bmp output.bmp [-filter ...]\n");
    printf("Available filters:\n");
    printf("  -neg          : Negative\n");
    printf("  -gs           : Grayscale\n");
    printf("  -crop W H     : Crop to WxH (top-left)\n");
    printf("Example: ./image_craft in.bmp out.bmp -crop 100 100 -neg\n");
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        print_help();
        return 1;
    }

    // Загружаем изображение
    Image img;
    if (!image_load_bmp(&img, argv[1])) {
        fprintf(stderr, "Failed to load image: %s\n", argv[1]);
        return 1;
    }
    printf("Loaded image: %dx%d\n", img.width, img.height);

    // Применяем фильтры
    for (int i = 3; i < argc; ++i) {
        if (strcmp(argv[i], "-neg") == 0) {
            printf("Applying Negative filter...\n");
            filter_negative(&img);
        } 
        else if (strcmp(argv[i], "-gs") == 0) {
            printf("Applying Grayscale filter...\n");
            filter_grayscale(&img);
        }
        else if (strcmp(argv[i], "-crop") == 0) {
            if (i + 2 >= argc) {
                fprintf(stderr, "Error: -crop requires width and height\n");
                return 1;
            }
            int width = atoi(argv[i+1]);
            int height = atoi(argv[i+2]);
            printf("Applying Crop filter: %dx%d\n", width, height);
            filter_crop(&img, width, height);
            i += 2; // Пропускаем два параметра
        }
        else {
            fprintf(stderr, "Unknown filter: %s\n", argv[i]);
            print_help();
            image_free(&img);
            return 1;
        }
    }

    // Сохраняем результат
    if (!image_save_bmp(&img, argv[2])) {
        fprintf(stderr, "Failed to save image: %s\n", argv[2]);
        image_free(&img);
        return 1;
    }
    printf("Image saved to: %s\n", argv[2]);

    // Очищаем память
    image_free(&img);
    printf("Done!\n");
    return 0;
}