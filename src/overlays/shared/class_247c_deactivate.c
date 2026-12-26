#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0xC];
    u8 fC;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *pvars;
} Outer;

/* Clears the pvar flag at +0xC. */
void class_247c_deactivate(Outer *moby) {
    moby->pvars->fC = 0;
}
