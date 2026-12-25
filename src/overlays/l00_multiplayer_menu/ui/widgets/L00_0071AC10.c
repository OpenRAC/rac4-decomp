#include "common.h"
#include "names/level_00.h"

typedef struct Type1 Type1;
typedef struct Type2 Type2;
struct Type1 {
    char _p0[0xB4];
    s32 fB4;
};
struct Type2 {
    char _p0[0x268];
    s32 f268;
    char _p26C[0xD];
    s8 f279;
};

s8 func_00741758(s32);
extern Type1 *mp_menu_manager;

/* Takes the menu's keyboard and returns its current type, which it also stores on the screen. */
s32 func_L00_0071AC10(Type2 *screen) {
    s32 keyboard;
    s8 keyboard_type;

    keyboard = mp_menu_manager->fB4;
    screen->f268 = keyboard;
    keyboard_type = func_00741758(keyboard);
    screen->f279 = keyboard_type;
    return keyboard_type & 0xFF;
}
