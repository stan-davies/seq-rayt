#ifndef UTIL_H
#define UTIL_H

#define MIN(a, b) (a < b ? a : b)
#define MAX(a, b) (a > b ? a : b)
#define RNDf() ((double)rand() / (double)(RAND_MAX + 1u)) // In [0, 1] 

#define MAT_DIFFUSE     1
#define MAT_LIGHT       2
#define MAT_MIRROR      3
// Any number n in 10-20 is taken as the fuzz factor of a fuzzy material (n -
// 10)/10.

typedef struct {
        double          x       ;
        double          y       ;
        double          z       ;
} f3;

struct sphere {
        f3              cnt     ;       // Centre.
        double          rad     ;       // Radius.
        f3              col     ;       // Colour.
        int             mat     ;       // Material.
};

f3 _f3(
        double          x       ,
        double          y       ,
        double          z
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
        double          s
);

// |v| 
double length3(
        f3              v
);

// u • v 
double dot3(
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
