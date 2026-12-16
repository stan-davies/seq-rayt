#ifndef WORLD1_H
#define WORLD1_H

#include "util.h"

struct CC {
// Set in world:
        int             res     ;       // Resolution.
        double          f_width ;       // Width of focal plane in render space.
        double          f_aspect;       // Focal aspect ratio.
        double          f_length;       // Focal length.
        int             bounces ;       // Max bounces per ray.
        int             samples ;       // Max samples per pixel.
// Calculated:
        double          f_height;       // Height of focal plane in render space (calculated).
        int             img_w   ;       // Width of output image.
        int             img_h   ;       // Height of output image.
        f3              pos     ;       // Camera position in render space.
        f3              p00     ;       // Position of pixel 0,0 in render space.
        f3              f_du    ;       // Vector along x of render plane.
        f3              f_dv    ;       // Vector down y of render plane.
};

struct CC cam;
struct sphere *world;
int world_sz;

void create_world(
        int             w
);

void destroy_world(
        void
);

#endif
