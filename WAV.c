#include <stdio.h>
#include <stdint.h>

int main(){
    FILE *input=fopen("song.wav","rb");
    FILE *output=fopen("output.wav","wb");

    if(input==NULL || output==NULL){
        printf("Error!");
        return 1;
    }

    char h[44];
    fread(h,1,44,input);
    fwrite(h,1,44,output);

    int16_t sample;
    while(fread(&sample,sizeof(int16_t),1,input)==1){
        int32_t value = sample * 2;
        if(value > 32767) value = 32767;
        if(value < -32768) value = -32768;
        sample = value;
        fwrite(&sample,sizeof(int32_t),1,output);
    }

    fclose(input);
    fclose(output);
}
