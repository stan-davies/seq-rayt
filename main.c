#include <stdio.h>
#include <math.h>

#include "util.h"

#define PI 3.1415926535f

static f3 sky = { 0.8f, 0.8f, 1.f };
static f3 ground = { 0.2f, 0.2f, 0.4f };
static f3 red = { 1.f, 0.f, 0.f };

#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)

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

static int bounces;

struct ray {
        f3              org     ;       // Origin.
        f3              dir     ;       // Direction.
};

struct sphere {
        f3              cnt     ;       // Centre.
        float           rad     ;       // Radius.
        f3              col     ;       // Colour.
};

struct hitrec {
        f3              inc     ;       // Point of incidence of last collision.
        f3              nrm     ;       // Surface normal at last collision.
        struct sphere  *S       ;       // Sphere collided with. NULL if miss.
};
        
static struct sphere S1 = {
        .cnt = { 1.f, 0.f, 8.f },
        .rad = 2.f,
        .col = { 1.f, 0.f, 0.f }
};

static struct sphere S2 = {
        .cnt = { -0.5f, 0.f, 3.f },
        .rad = 0.5f,
        .col = { 0.f, 0.f, 1.f }
};

static struct sphere world[2];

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
        return determ < 0 ? -1.f : MIN(h-sqrtdt, h+sqrtdt) / a;
}

struct hitrec transmit(
        struct ray      r
) {
        struct hitrec rec;
        float l;
        float nearest;
        int near_i = -1;
        for (int s = 0; s < 2; ++s) {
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

void render_px(
        float           x       ,
        float           y
) {
        struct ray r = {
                .org = { 0.f, 0.f, -cam.f_length },
                .dir = { x, y, cam.f_length }
        };
        struct float3 col = { 1.f, 1.f, 1.f };
        struct hitrec rec;

        for (int i = 0; i < bounces; ++i) {
                rec = transmit(r);
                if (!rec.S) {
//                        if (r.dir.y < 0.f) {
//                                col = atten3(col, ground);
//                        } else {
//                                col = atten3(col, sky);
//                        }
                        float a = 0.5f * (col.y / length3(r.dir) + 1.f);
                        col.x = 1.f - a + a * 0.5f;
                        col.y = 1.f - a + a * 0.7f;
                        col.z = 1.f;
                        break;
                }

//                col = atten3(col, rec.S->col);
                col.x = 0.5f * (rec.nrm.x + 1.f);
                col.y = 0.5f * (rec.nrm.y + 1.f);
                col.z = 0.5f * (rec.nrm.z + 1.f);

                r.org = rec.inc;
                r.dir = sub3(r.dir, scale3(rec.nrm, 2.f * dot3(r.dir, rec.nrm)));
        }

        col = scale3(col, 255.f);
        fprintf(imgf, "%d %d %d\n", (int)col.x, (int)col.y, (int)col.z);
}

int main(void) {
        cam.res      = 150;
        cam.f_aspect = 1.f;
        cam.f_length = 2.f;
        cam.f_width  = 1.f;
        cam.f_height = cam.f_width / cam.f_aspect;
        if (cam.f_aspect >= 1) {
                cam.img_w = cam.res;
                cam.img_h = cam.img_w / cam.f_aspect;
        } else {
                cam.img_h = cam.res;
                cam.img_w = cam.img_h * cam.f_aspect;
        }
        bounces = 1;

        if (!init_img()) {
                return 0;
        }

        world[0] = S1;
        world[1] = S2;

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
