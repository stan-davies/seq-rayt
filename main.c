#include <stdio.h>

#define RES_X   100     // Image width.
#define RES_Y   100     // Image height.
#define VP_X    1       // Viewport width.
#define VP_Y    1       // Viewport height.

static FILE *imgf;

struct float3 {
        float           x       ;
        float           y       ;
        float           z       ;
};

struct ray {
        struct float3   org     ;       // Origin.
        struct float3   dir     ;       // Direction.
};

struct sphere {
        struct float3   cnt     ;       // Centre.
        float           rad     ;       // Radius.
};

static struct sphere S1 = {
        .cnt = { 0.f, 0.f, 5.f },
        .rad = 1.f
};
        

int init_img(void) {
        imgf = fopen("img.ppm", "w");
        if (!imgf) {
                printf("Error: Failed to initialise output file.\n");
                return 0;
        }

        fprintf(imgf, "P3\n%d %d\n255\n", RES_X, RES_Y);
        return 1;
}

void render_px(
        float           x       ,
        float           y
) {
        struct ray r = {
                .org = { 0.f, 0.f, 0.f },
                .dir = { x, y, 1.f }
        };

        float a = (r.dir.x * r.dir.x + r.dir.y * r.dir.y + r.dir.z * r.dir.z);
        float b = 2.f * (r.org.x * r.dir.x - r.dir.x * S1.cnt.x +
                         r.org.y * r.dir.y - r.dir.y * S1.cnt.y +
                         r.org.z * r.dir.z - r.dir.z * S1.cnt.z);
        float c = r.org.x * r.org.x - 2.f * r.org.x * S1.cnt.x + S1.cnt.x * S1.cnt.x
                + r.org.y * r.org.y - 2.f * r.org.y * S1.cnt.y + S1.cnt.y * S1.cnt.y
                + r.org.z * r.org.z - 2.f * r.org.z * S1.cnt.z + S1.cnt.z * S1.cnt.z
                - S1.rad;

        float determ = b * b - 4.f * a * c;

        int col = determ >= 0 ? 255 : 0;
        fprintf(imgf, "%d %d %d\n", col, col, col);
}

int main(void) {
        if (!init_img()) {
                return 0;
        }

        for (int y = 0; y < RES_Y; ++y) {
                for (int x = 0; x < RES_X; ++x) {
                        float vp_x = (x / (float)RES_X - 0.5f) * VP_X;
                        float vp_y = ((RES_Y - y) / (float)RES_Y - 0.5f) * VP_Y;
                        render_px(vp_x, vp_y);
                }
        }

        fclose(imgf);
        imgf = NULL;
        return 0;
}
