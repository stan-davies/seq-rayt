#include "cli.h"

#include <stdlib.h>

#define DEFAULT_WORLD   2

int cli(
        int             argc    ,
        char          **argv
) {
        if (2 != argc) {
                return DEFAULT_WORLD;
        }

        int world = atoi(argv[1]);

        return 0 == world ? DEFAULT_WORLD : world;
}
