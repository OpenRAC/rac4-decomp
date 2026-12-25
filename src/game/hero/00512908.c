#include "common.h"

typedef struct {
    u8 pad0[0x22F0];
    void *f22F0;
    u8 pad22F4[0xF0];
    void *f23E4;
    u8 pad23E8[0xB08];
    void *f2EF0;
} Hero;

/* Returns the object that carries the hero's part: 0 the hero's own, 1 and 2 the two others. */
void *func_00512908(Hero *hero, s32 which) {
    if (which == 0) {
        return hero->f2EF0;
    }
    if (which == 1) {
        return hero->f23E4;
    }
    if (which == 2) {
        return hero->f22F0;
    }
    return 0;
}
