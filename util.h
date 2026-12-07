#ifndef UTIL_H
#define UTIL_H

#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)
#define RNDf() ((float)rand() / (float)(RAND_MAX + 1u)) // In [0, 1] 

#define MAT_DIFFUSE     1
#define MAT_LIGHT       2
#define MAT_MIRROR      3
// Any number n in 10-20 is taken as the fuzz factor of a fuzzy material (n -
// 10)/10.

typedef struct {
        float           x       ;
        float           y       ;
        float           z       ;
} f3;

struct sphere {
        f3              cnt     ;       // Centre.
        float           rad     ;       // Radius.
        f3              col     ;       // Colour.
        int             mat     ;       // Material.
};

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
