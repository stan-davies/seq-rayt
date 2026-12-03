#ifndef UTIL_H
#define UTIL_H

struct float3 {
        float           x       ;
        float           y       ;
        float           z       ;
};

typedef struct float3 f3;

f3 _f3(
        float           x       ,
        float           y       ,
        float           z
);

// u + v 
f3 add3(
        f3              u       ,
        f3              v 
);

// u - v 
f3 sub3(
        f3              u       ,
        f3              v
);

// s u
f3 scale3(
        f3              v       ,
        float           s
);

// |v| 
float length3(
        f3              v
);

// u • v 
float dot3(
        f3              u       ,
        f3              v
);

// v / |v| 
f3 normalise3(
        f3              v
);

// Dodgy made up componentwise multiplication, used for attenuating colours. 
f3 atten3(
        f3              c1      ,
        f3              c2
);

f3 runit3(
        void
);

#endif
