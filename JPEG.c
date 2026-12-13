#include <stdio.h>
#include <stdint.h>

int main() {
    FILE *input = fopen("card.raw", "rb");

    if (input == NULL) {
        printf("Error!");
        return 1;
    }

    uint8_t buffer[512];
    FILE *output = NULL;
    int count = 0;

    char name[20];

    while (fread(buffer, 1, 512, input) == 512) {

        if (buffer[0]==0xff &&
            buffer[1] == 0xd8 &&
            buffer[2] ==0xff &&
            (buffer[3] & 0xf0) ==0xe0) {

            if (output != NULL) {
                fclose(output);
            }

            sprintf(name, "%03d.jpg",count);

            output = fopen(name, "wb");
            count++;
        }

        if(output!=NULL) {
            fwrite(buffer, 1, 512, output);
        }
    }

    if (output != NULL) {
        fclose(output);
    }

    fclose(input);

    return 0;
}
