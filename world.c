#include "world.h"

#include <stdlib.h>

void create_world1(
        void
) {
        world_sz = 6;
        world = calloc(world_sz, sizeof(struct sphere));

        world[0].cnt = _f3(1.f, -1.f, 9.f);
        world[0].rad = 3.f;
        world[0].col = _f3(1.f, 0.3f, 0.3f);
        world[0].mat = MAT_MIRROR;

        world[1].cnt = _f3(-0.5f, 0.5f, 4.f);
        world[1].rad = 0.8f;
        world[1].col = _f3(0.f, 0.3f, 0.9f);
        world[1].mat = MAT_MIRROR;

        world[2].cnt = _f3(0.f, 999.f, 5.f);
        world[2].rad = 998.f;
        world[2].col = _f3(0.2f, 0.2f, 0.4f);
        world[2].mat = MAT_DIFFUSE;

        world[3].cnt = _f3(15.f, -20.f, 1.f);
        world[3].rad = 20.f;
        world[3].col = _f3(3.f, 3.f, 3.f);
        world[3].mat = MAT_LIGHT;

        world[4].cnt = _f3(0.2f, -0.6f, 4.2f);
        world[4].rad = 0.2f;
        world[4].col = _f3(0.9f, 0.8f, 0.f);
        world[4].mat = MAT_MIRROR;

        world[5].cnt = _f3(-10.f, -1.f, 1.f);
        world[5].rad = 9.f;
        world[5].col = _f3(0.16f, 0.07f, 0.56f);
        world[5].mat = MAT_DIFFUSE;
}

void create_world2(
        void
) {
        world_sz = 3;
        world = calloc(world_sz, sizeof(struct sphere));

        world[0].cnt = _f3(-0.5f, 1.f, 16.f);
        world[0].rad = 3.f;
        world[0].col = _f3(1.f, 0.1f, 0.3f);
        world[0].mat = MAT_DIFFUSE;

        world[1].cnt = _f3(-2.f, -2.5f, 12.f);
        world[1].rad = 1.f;
        world[1].col = _f3(0.f, 0.3f, 2.9f);
        world[1].mat = MAT_LIGHT;

        world[2].cnt = _f3(0.f, 1000.f, 0.f);
        world[2].rad = 998.f;
        world[2].col = _f3(1.f, 1.f, 1.f);
        world[2].mat = 18;
}

void destroy_world(
        void
) {
        free(world);
        world = NULL;
}
