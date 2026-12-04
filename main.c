#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#include "util.h"

#define PI 3.1415926535f

static f3 sky = { 0.5f, 0.7f, 1.f };
static f3 white = { 1.f, 1.f, 1.f };
// static f3 ground = { 0.2f, 0.2f, 0.4f };
// static f3 red = { 1.f, 0.f, 0.f };
// static f3 green = { 0.f, 1.f, 0.f };
// static f3 blue = { 0.f, 0.f, 1.f };

#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)
#define RNDf() ((float)rand() / (float)(RAND_MAX + 1u)) // In [0, 1] 

#define MAT_DIFFUSE     1
#define MAT_LIGHT       2
#define MAT_MIRROR      3
// Any number n in 10-20 is taken as the fuzz factor of a fuzzy material (n -
// 10)/10.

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
        f3              pos     ;       // Camera position in render space.
        f3              p00     ;       // Position of pixel 0,0 in render space.
        f3              f_du    ;       // Vector along x of render plane.
        f3              f_dv    ;       // Vector down y of render plane.
} cam;

struct ray {
        f3              org     ;       // Origin.
        f3              dir     ;       // Direction.
};

struct sphere {
        f3              cnt     ;       // Centre.
        float           rad     ;       // Radius.
        f3              col     ;       // Colour.
        int             mat     ;       // Material.
};

struct hitrec {
        f3              inc     ;       // Point of incidence of last collision.
        f3              nrm     ;       // Surface normal at last collision.
        struct sphere  *S       ;       // Sphere collided with. NULL if miss.
};
        
static struct sphere S1 = {
        .cnt = { 1.f, 0.f, 8.f },
        .rad = 2.f,
        .col = { 1.f, 0.5f, 0.5f },
        .mat = 14                       // Fuzzy, 0.4.
};

static struct sphere S2 = {
        .cnt = { -0.5f, 1.5f, 4.f },
        .rad = 0.5f,
        .col = { 0.f, 0.f, 1.f },
        .mat = MAT_DIFFUSE
};

static struct sphere S3 = {
        .cnt = { 0.f, 1000.f, 5.f },
        .rad = 998.f,
        .col = { 0.2f, 0.2f, 0.4f },
        .mat = MAT_DIFFUSE
};

static struct sphere S4 = {
        .cnt = { 2.f, 1.3f, 6.2f },
        .rad = 0.7f,
        .col = { 1.f, 1.f, 1.f },
        .mat = MAT_LIGHT
};

static int bounces;
static int samples;
static struct sphere world[4];
static f3 background_col;

int init_img(void) {
        imgf = fopen("img.ppm", "w");
        if (!imgf) {
                printf("Error: Failed to initialise output file.\n");
                return 0;
        }

        fprintf(imgf, "P3\n%d %d\n255\n", cam.img_w, cam.img_h);
        return 1;
}

float inter_sphere(
        struct ray      r       ,
        struct sphere   S
) {
        f3 oc = sub3(S.cnt, r.org);
        float a = dot3(r.dir, r.dir);
        float h = dot3(oc, r.dir);
        float c = dot3(oc, oc) - S.rad * S.rad;
        float determ = h * h - a * c;
        float sqrtdt = sqrtf(determ);
        if (determ < 0.f) {
                return -1.f;
        }
        float l = MIN(h-sqrtdt, h+sqrtdt) / a;
        if (l < 0.f) {
                return -1.f;
        }
        return l;
}

struct hitrec transmit(
        struct ray      r
) {
        struct hitrec rec;
        float l;
        float nearest;
        int near_i = -1;
        for (int s = 0; s < 4; ++s) {
                if (-1.f == (l = inter_sphere(r, world[s]))) {
                        continue;
                }

                if (-1 == near_i || l < nearest) {
                        nearest = l;
                        near_i = s;
                }
        }

        if (-1 == near_i) {
                rec.S = NULL;
                return rec;
        }

        rec.inc = add3(r.org, scale3(r.dir, nearest));
        rec.nrm = normalise3(sub3(rec.inc, world[near_i].cnt));
        if (dot3(rec.nrm, r.dir) > 0.f) {       // Inside sphere.
                rec.nrm = scale3(rec.nrm, -1.f);
        }
        rec.S = &world[near_i];
        return rec;
}

f3 sample_px(
        struct ray      r
) {
        struct hitrec rec;
        f3 col = { 1.f, 1.f, 1.f };
        for (int i = 0; i < bounces; ++i) {
                rec = transmit(r);
                if (!rec.S) {
                        float a = 0.5f * (normalise3(r.dir).y + 1.f);
                        col = atten3(col, add3(scale3(white, 1.f-a), scale3(background_col, a)));
                        break;
                } else if (MAT_LIGHT == rec.S->mat) {
                        col = atten3(col, rec.S->col);
                        break;
                }

                col = atten3(col, rec.S->col);

                r.org = rec.inc;
                if (MAT_MIRROR == rec.S->mat) {
                        r.dir = sub3(r.dir, scale3(rec.nrm, 2.f * dot3(r.dir, rec.nrm)));
                } else if (MAT_DIFFUSE == rec.S->mat) {
                        r.dir = _f3(RNDf(), RNDf(), RNDf());
                        if (dot3(r.dir, rec.nrm) < 0.f) {
                                r.dir = scale3(r.dir, -1.f);
                        }
                } else {
                        r.dir = sub3(r.dir, scale3(rec.nrm, 2.f * dot3(r.dir, rec.nrm)));
                        f3 fuzz = _f3(RNDf(), RNDf(), RNDf());
                        if (dot3(fuzz, rec.nrm) < 0.f) {
                                fuzz = scale3(fuzz, -1.f);
                        } 
                        r.dir = add3(normalise3(r.dir), scale3(normalise3(fuzz), (float)(rec.S->mat - 10) / 10.f));
                }
                r.dir = normalise3(r.dir);
        }

        return col;
}

void render_px(
        int             x       ,
        int             y
) {
        f3 col = { 0.f, 0.f, 0.f };
        struct ray r;

        for (int s = 0; s < samples; ++s) {
                r.org = cam.pos;
                r.dir = sub3(add3(cam.p00, _f3(
                        cam.f_du.x * ((RNDf() - 0.5f) + x),
                        cam.f_dv.y * ((RNDf() - 0.5f) + y),
                        cam.f_length
                )), r.org);
                col = add3(col, sample_px(r));
        }
        col = scale3(col, 255.f / (float)samples);
        fprintf(imgf, "%d %d %d\n", (int)col.x, (int)col.y, (int)col.z);
}

int main(void) {
        cam.res      = 300;
        cam.f_aspect = 1.f;
        cam.f_length = 0.5f;
        cam.f_width  = 1.f;
        cam.f_height = cam.f_width / cam.f_aspect;
        if (cam.f_aspect >= 1) {
                cam.img_w = cam.res;
                cam.img_h = cam.img_w / cam.f_aspect;
        } else {
                cam.img_h = cam.res;
                cam.img_w = cam.img_h * cam.f_aspect;
        }

        cam.pos  = _f3(0.f, 0.f, -cam.f_length);
        cam.f_du = _f3(cam.f_width / (float)cam.img_w, 0.f, 0.f);
        cam.f_dv = _f3(0.f, cam.f_height / (float)cam.img_h, 0.f);
        cam.p00  = _f3(
                 0.5f * (cam.f_du.x - cam.f_width),
                -0.5f * (cam.f_dv.y + cam.f_height),
                 0.f
        );

        bounces = 30;
        samples = 30;
        background_col = sky;

        if (!init_img()) {
                return 0;
        }

        srand(time(NULL));

        world[0] = S1;
        world[1] = S2;
        world[2] = S3;
        world[3] = S4;

        int stages = 15;
        int stage_w = (int)((float)cam.img_h / (float)stages);
        int stage = 1;

        printf("Rendering to `img.ppm`.\n");
        for (int y = 0; y < cam.img_h; ++y) {
                if (y / stage_w > stage) {
                        stage++;
                }
                printf("\rProgress: |%*c%*c|", stage, '.', stages - stage, ' ');
                fflush(stdout);
                for (int x = 0; x < cam.img_w; ++x) {
                        render_px(x, y);
                }
        }
        printf("\n");

        fclose(imgf);
        imgf = NULL;
        return 0;
}
