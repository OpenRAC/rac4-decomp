#include "common.h"
#include "object_record_lookup.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad[9];
    u8 f9;
    s16 fA;
} Type1;

typedef struct {
    u8 pad[0xAC];
    Type1 *pvars;
} Type2;

typedef struct {
    s32 (*callback)(f32, f32, f32, u8, s32, Type1 *);
} Hook;

typedef struct {
    void (*callback)(void);
} Hook2;

Type2 *weather_controller_moby = 0;
u8 weather_splash_hook_alternate = 0;
extern s32 current_level;

/* Looks up object class 0x2620 and calls its callback with the record at `weather_controller_moby`->fAC; in mode 11 it also toggles `weather_splash_hook_alternate` and, when it becomes 1, calls the callback of class 0x26EE. */
void func_L01_003CEE88(s32 arg0, f32 x, f32 y)
{
    Hook *hook;
    Hook2 *hook2;
    Type2 *obj;
    Type1 *inner;

    hook = class_vtable_get(0x2620, 0, 8);
    if (hook == NULL) {
        return;
    }
    obj = weather_controller_moby;
    if (obj == NULL) {
        return;
    }
    inner = obj->pvars;
    hook->callback((f32)inner->fA, x, y, inner->f9, arg0, inner);
    if (current_level != 0xB) {
        return;
    }
    weather_splash_hook_alternate ^= 1;
    if (weather_splash_hook_alternate == 0) {
        return;
    }
    hook2 = class_vtable_get(0x26EE, 0, 4);
    if (hook2 == NULL) {
        return;
    }
    hook2->callback();
}
