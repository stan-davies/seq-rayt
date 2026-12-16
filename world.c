#include "world.h"

#include <stdlib.h>

static void create_world1(
        void
);

static void create_world2(
        void
);

void create_world(
        int             w
) {
        switch(w) {
        case 1:
                create_world1();
                break;
        case 2:
                create_world2();
                break;
        default:
                create_world2();
                break;
        }
}

void create_world1(
        void
) {
        world_sz = 6;
        world = calloc(world_sz, sizeof(struct sphere));

        world[0].cnt = _f3(1.0, -1.0, 9.0);
        world[0].rad = 3.0;
        world[0].col = _f3(1.0, 0.3, 0.3);
        world[0].mat = MAT_MIRROR;

        world[1].cnt = _f3(-0.5, 0.5, 4.0);
        world[1].rad = 0.8;
        world[1].col = _f3(0.0, 0.3, 0.9);
        world[1].mat = MAT_MIRROR;

        world[2].cnt = _f3(0.0, 999.0, 5.0);
        world[2].rad = 998.0;
        world[2].col = _f3(0.2, 0.2, 0.4);
        world[2].mat = MAT_DIFFUSE;

        world[3].cnt = _f3(15.0, -20.0, 1.0);
        world[3].rad = 20.0;
        world[3].col = _f3(3.0, 3.0, 3.0);
        world[3].mat = MAT_LIGHT;

        world[4].cnt = _f3(0.2, -0.6, 4.2);
        world[4].rad = 0.2;
        world[4].col = _f3(0.9, 0.8, 0.0);
        world[4].mat = MAT_MIRROR;

        world[5].cnt = _f3(-10.0, -1.0, 1.0);
        world[5].rad = 9.0;
        world[5].col = _f3(0.16, 0.07, 0.56);
        world[5].mat = MAT_DIFFUSE;

        cam.res      = 800;
        cam.f_aspect = 1.2;
        cam.f_length = 0.7;
        cam.f_width  = 1.0;
        cam.bounces  = 100;
        cam.samples  = 100;
}

void create_world2(
        void
) {
        world_sz = 4;
        world = calloc(world_sz, sizeof(struct sphere));

        world[0].cnt = _f3(-0.5, 1.0, 16.0);
        world[0].rad = 3.0;
        world[0].col = _f3(1.0, 0.1, 0.3);
        world[0].mat = MAT_DIFFUSE;

        world[1].cnt = _f3(-2.0, -2.5, 12.0);
        world[1].rad = 1.0;
        world[1].col = _f3(0.0, 0.3, 2.9);
        world[1].mat = MAT_LIGHT;

        world[2].cnt = _f3(0.0, 1000.0, 0.0);
        world[2].rad = 998.0;
        world[2].col = _f3(1.0, 1.0, 1.0);
        world[2].mat = 18;

        world[3].cnt = _f3(0.0, -1000.0, 0.0);
        world[3].rad = -990.0;
        world[3].col = _f3(1.0, 1.0, 1.0);
        world[3].mat = MAT_DIFFUSE;

        cam.res      = 200;
        cam.f_aspect = 1.2;
        cam.f_length = 0.7;
        cam.f_width  = 1.0;
        cam.bounces  = 20 ;
        cam.samples  = 20 ;
}

void destroy_world(
        void
) {
        free(world);
        world = NULL;
}
