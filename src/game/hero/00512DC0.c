#include "common.h"

extern void func_00512D50(void *, unsigned char, int, int, int);
extern s32 func_0051B130(void *arg0, f32 fparg0);

/* In hero mode 1, plays footstep sounds when the animation passes the step frames of the current
   sequence. */
void func_00512DC0(void *hero_ptr) {
    unsigned char *hero = hero_ptr;
    unsigned char surface;

    if (*(s32 *)(hero + 0x25D4) != 1) {
        return;
    }
    if (*(s32 *)(hero + 0x25CC) == 2 && *(s32 *)(hero + 0x370) < 15) {
        return;
    }
    surface = hero[0x43B];
    if (*(s32 *)(hero + 0x25CC) == 2 && *(s32 *)(hero + 0x370) == 0x16) {
        func_00512D50(hero, surface, 0, 1, 0x1E);
    }
    switch ((*(unsigned char **)(hero + 0x2EF0))[0x54]) {
    case 5:
    case 6:
        if (func_0051B130(hero, 38.5f)) {
            func_00512D50(hero, surface, 0, 1, 0x1E);
        }
        if (func_0051B130(hero, 12.0f)) {
            func_00512D50(hero, surface, 1, 1, 0x1E);
        }
        break;
    case 7:
    case 86:
    case 92:
    case 94:
    case 96:
        if (func_0051B130(hero, 12.0f)) {
            func_00512D50(hero, surface, 0, 1, 0x1E);
        }
        if (func_0051B130(hero, 1.0f)) {
            func_00512D50(hero, surface, 1, 1, 0x1E);
        }
        break;
    case 8:
    case 91:
    case 93:
    case 95:
    case 97:
        if (func_0051B130(hero, 8.0f)) {
            func_00512D50(hero, surface, 0, 1, 0x1E);
        }
        if (func_0051B130(hero, 21.0f)) {
            func_00512D50(hero, surface, 1, 1, 0x1E);
        }
        break;
    }
}
