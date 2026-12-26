/* cflags: @ee29 -O2 -G8 -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"

extern u8 *func_L00_005F2FB8(void);

/* Maps the flag bytes at 0x1FE-0x204 of the object from func_L00_005F2FB8 to a float. */
f32 squad_bot_get_max_health(void) {
    f32 var;
    u8 *p;

    p = func_L00_005F2FB8();
    if (p[0x204] != 0) {
        return 200.0f;
    }
    if (p[0x203] != 0) {
        return 180.0f;
    }
    if (p[0x202] != 0) {
        return 150.0f;
    }
    if (p[0x201] != 0) {
        return 120.0f;
    }
    if (p[0x200] != 0) {
        return 90.0f;
    }
    if (p[0x1FF] == 0) {
        var = 50.0f;
        if (p[0x1FE] != 0) {
            return var;
        }
        return 30.0f;
    }
    return 70.0f;
}
