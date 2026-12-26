#include "common.h"

typedef struct {
    u8 pad[0x2B0];
    s32 f2B0;
} Vehicle;

typedef struct {
    u8 pad[0x2EF4];
    Vehicle *vehicle;
} Hero;

/* Word 0x2B0 of the object at +0x2EF4, or 0 when there is none. */
s32 func_L00_006EA508(Hero *o) {
    Vehicle *p = o->vehicle;
    if (p != 0) {
        return p->f2B0;
    }
    return 0;
}
