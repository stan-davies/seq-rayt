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
        .cnt = { 1.4f, 2.f, 4.f },
        .rad = 1.f
};
        
static struct sphere S2 = {
        .cnt = { -1.f, 0.f, 2.f },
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

int inter_sphere(
        struct ray      r       ,
        struct sphere   S
) {
        float a = (r.dir.x * r.dir.x + r.dir.y * r.dir.y + r.dir.z * r.dir.z);
        float b = 2.f * (r.org.x * r.dir.x - r.dir.x * S.cnt.x +
                         r.org.y * r.dir.y - r.dir.y * S.cnt.y +
                         r.org.z * r.dir.z - r.dir.z * S.cnt.z);
        float c = r.org.x * r.org.x - 2.f * r.org.x * S.cnt.x + S.cnt.x * S.cnt.x
                + r.org.y * r.org.y - 2.f * r.org.y * S.cnt.y + S.cnt.y * S.cnt.y
                + r.org.z * r.org.z - 2.f * r.org.z * S.cnt.z + S.cnt.z * S.cnt.z
                - S.rad;

        return b * b - 4.f * a * c >= 0;
}

void render_px(
        float           x       ,
        float           y
) {
        struct ray r = {
                .org = { 0.f, 0.f, -1.f },
                .dir = { x, y, 1.f }
        };

        int red = inter_sphere(r, S1) ? 255 : 0;
        int blu = inter_sphere(r, S2) ? 255 : 0;

        fprintf(imgf, "%d %d %d\n", red, 0, blu);
}

int main(void) {
        if (!init_img()) {
                return 0;
        }

        for (int y = 0; y < RES_Y; ++y) {
                for (int x = 0; x < RES_X; ++x) {
                        render_px(
                                VP_X * (-0.5f +          x  / (float)RES_X),
                                VP_Y * (-0.5f + (RES_Y - y) / (float)RES_Y)
                        );
                }
        }

        fclose(imgf);
        imgf = NULL;
        return 0;
}
