#include <stdio.h>

#define WIDTH   100
#define HEIGHT  100

static FILE *imgf;

int init_img(void) {
        imgf = fopen("img.ppm", "w");
        if (!imgf) {
                printf("Error: Failed to initialise output file.\n");
                return 0;
        }

        fprintf(imgf, "P3\n%d %d\n255\n", WIDTH, HEIGHT);
        return 1;
}

void render_px(
        int             x       ,
        int             y
) {
        int r = ((float)x / (float)WIDTH) * 255.f;
        int b = ((float)y / (float)HEIGHT) * 255.f;
        fprintf(imgf, "%d %d %d\n", r, 255 - r, b);
}

int main(void) {
        if (!init_img()) {
                return 0;
        }

        for (int x = 0; x < WIDTH; ++x) {
                for (int y = 0; y < HEIGHT; ++y) {
                        render_px(x, y);
                }
        }

        fclose(imgf);
        imgf = NULL;
        return 0;
}
