#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>

#pragma pack(push,1)

typedef struct {
    uint8_t blue;
    uint8_t green;
    uint8_t red;
} RGBTRIPLE;

#pragma pack(pop)

int main() {
    FILE *input = fopen("input.bmp", "rb");

    if (input == NULL) {
        printf("Error!");
        return 1;
    }

    uint8_t h[54];
    fread(h, 1, 54, input);

    int width = *(int*)&h[18];
    int height = *(int*)&h[22];

    int padding = (4 - (width * 3) % 4) % 4;

    RGBTRIPLE **image = malloc(height * sizeof(RGBTRIPLE*));
    RGBTRIPLE **copy = malloc(height * sizeof(RGBTRIPLE*));

    for (int i = 0; i < height; i++) {
        image[i] = malloc(width * sizeof(RGBTRIPLE));
        copy[i] = malloc(width * sizeof(RGBTRIPLE));
    }

    for (int i = 0; i < height; i++) {
        fread(image[i], sizeof(RGBTRIPLE), width, input);
        fseek(input, padding, SEEK_CUR);
    }

    printf("1. Grayscale\n");
    printf("2. Sepia\n");
    printf("3. Reflect\n");
    printf("4. Blur\n");

    int choice;
    printf("Choose: ");
    scanf("%d", &choice);

    if (choice == 1) {
        //1
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                int gray = round(0.299 * image[i][j].red
                               + 0.587 * image[i][j].green
                               + 0.114 * image[i][j].blue);

                image[i][j].red = gray;
                image[i][j].green = gray;
                image[i][j].blue = gray;
            }
        }
    }

    else if (choice == 2) {
        //2
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                int r = image[i][j].red;
                int g = image[i][j].green;
                int b = image[i][j].blue;

                int red = round(0.393*r + 0.769*g + 0.189*b);
                int green = round(0.349*r + 0.686*g + 0.168*b);
                int blue = round(0.272*r + 0.534*g + 0.131*b);

                if (red > 255) red = 255;
                if (green > 255) green = 255;
                if (blue > 255) blue = 255;

                image[i][j].red = red;
                image[i][j].green = green;
                image[i][j].blue = blue;
            }
        }
    }

    else if (choice == 3) {
        //3
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width / 2; j++) {
                RGBTRIPLE temp = image[i][j];

                image[i][j] = image[i][width - 1 - j];
                image[i][width - 1 - j] = temp;
            }
        }
    }

    else if (choice == 4) {
        //4
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                copy[i][j] = image[i][j];
            }
        }

        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                int red = 0, green = 0, blue = 0;
                int count = 0;

                for (int x = i - 1; x <= i + 1; x++) {
                    for (int y = j - 1; y <= j + 1; y++) {
                        if (x >= 0 && x < height &&
                            y >= 0 && y < width) {

                            red += copy[x][y].red;
                            green += copy[x][y].green;
                            blue += copy[x][y].blue;

                            count++;
                        }
                    }
                }

                image[i][j].red = round((double)red / count);
                image[i][j].green = round((double)green / count);
                image[i][j].blue = round((double)blue / count);
            }
        }
    }

    else {
        printf("Wrong choice!");
        return 1;
    }

    FILE *output = fopen("output.bmp", "wb");

    if (output == NULL) {
        printf("Error!");
        return 1;
    }

    fwrite(h, 1, 54, output);

    for (int i = 0; i < height; i++) {
        fwrite(image[i], sizeof(RGBTRIPLE), width, output);

        uint8_t zero[3] = {0, 0, 0};
        fwrite(zero, 1, padding, output);
    }

    for (int i = 0; i < height; i++) {
        free(image[i]);
        free(copy[i]);
    }

    free(image);
    free(copy);

    fclose(input);
    fclose(output);

    return 0;
}
