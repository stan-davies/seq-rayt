#include <stdio.h>

static FILE *imgf;

static struct {
// Can be set by user:
        int             res     ;       // Resolution.
        float           f_width ;       // Width of focal plane in render space.
        float           f_aspect;       // Focal aspect ratio.
        float           f_length;       // Focal length.
// Calculated:
        float           f_height;       // Height of focal plane in render space (calculated).
        int             img_w   ;       // Width of output image.
        int             img_h   ;       // Height of output image.
} cam;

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
        .cnt = { 1.4f, 2.f, 3.7f },
        .rad = 2.f
};
        
static struct sphere S2 = {
        .cnt = { -1.f, 0.f, 2.f },
        .rad = 2.f
};

static struct sphere S3 = {
        .cnt = { 0.f, -0.1f, 1.f },
        .rad = 0.4f
};

int init_img(void) {
        imgf = fopen("img.ppm", "w");
        if (!imgf) {
                printf("Error: Failed to initialise output file.\n");
                return 0;
        }

        fprintf(imgf, "P3\n%d %d\n255\n", cam.img_w, cam.img_h);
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
                .org = { 0.f, 0.f, -cam.f_length },
                .dir = { x, y, cam.f_length }
        };

        int red = inter_sphere(r, S1) * 255;
        int grn = inter_sphere(r, S3) * 255;
        int blu = inter_sphere(r, S2) * 255;

        fprintf(imgf, "%d %d %d\n", red, grn, blu);
}

int main(void) {
        cam.res      = 100;
        cam.f_aspect = 0.5f;
        cam.f_length = 1.3f;
        cam.f_width  = 1.f;
        cam.f_height = cam.f_width / cam.f_aspect;
        if (cam.f_aspect >= 1) {
                cam.img_w = cam.res;
                cam.img_h = cam.img_w / cam.f_aspect;
        } else {
                cam.img_h = cam.res;
                cam.img_w = cam.img_h * cam.f_aspect;
        }

        if (!init_img()) {
                return 0;
        }

        for (int y = 0; y < cam.img_h; ++y) {
                for (int x = 0; x < cam.img_w; ++x) {
                        render_px(
                                cam.f_width  * (-0.5f +              x  / (float)cam.img_w),
                                cam.f_height * (-0.5f + (cam.img_h - y) / (float)cam.img_h)
                        );
                }
        }

        fclose(imgf);
        imgf = NULL;
        return 0;
}
