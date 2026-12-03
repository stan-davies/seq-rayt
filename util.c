#include "util.h"
#include <math.h>
#include <stdlib.h>

f3 _f3(
        float           x       ,
        float           y       ,
        float           z
) {
        f3 v = { x, y, z };
        return v;
}

f3 add3(
        f3              u       ,
        f3              v 
) {
        f3 w = {
                u.x + v.x,
                u.y + v.y,
                u.z + v.z
        };
        return w;
}

f3 sub3(
        f3              u       ,
        f3              v
) {
        f3 w = {
                u.x - v.x,
                u.y - v.y,
                u.z - v.z
        };
        return w;
}

f3 scale3(
        f3              v       ,
        float           s
) {
        f3 w = {
                v.x * s,
                v.y * s,
                v.z * s
        };
        return w;
}

float length3(
        f3              v
) {
        return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

float dot3(
        f3              u       ,
        f3              v
) {
        return u.x * v.x + u.y * v.y + u.z * v.z;
}

f3 normalise3(
        f3              v
) {
        return scale3(v, 1.f / length3(v));
}

f3 atten3(
        f3              c1      ,
        f3              c2
) {
        f3 c3 = {
                c1.x * c2.x,
                c1.y * c2.y,
                c1.z * c2.z
        };
        return c3;
}

f3 runit3(
        void
) {
        f3 v = {
                rand(),
                rand(),
                rand()
        };
        return normalise3(v);
}
