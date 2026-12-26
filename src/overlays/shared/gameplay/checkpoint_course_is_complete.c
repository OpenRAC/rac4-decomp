#include "common.h"
#include "names/levels.h"

typedef struct Inner {
    char pad0[0x88];
    u8 required_left;
} Inner;

typedef struct Outer {
    char pad0[0xAC];
    Inner *inner;
} Outer;

/* Returns true when the course has no required checkpoints left. */
s32 checkpoint_course_is_complete(Outer *moby) {
    return moby->inner->required_left == 0;
}
