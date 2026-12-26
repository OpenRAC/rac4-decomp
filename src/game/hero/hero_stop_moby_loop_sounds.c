/* cflags: -fno-strength-reduce -fno-sched-interblock */
#include "common.h"
#include "names/game.h"

extern char *sound_from_handle(s16);
extern void sound_stop_handle(s32 a0);

/* For the nine slots at +0x2D30, release each one whose object matches its owner (default +0x2EF0). */
void hero_stop_moby_loop_sounds(u8 *arg0) {
    s32 id;
    s32 *p;
    s32 i;
    s16 key;
    char *obj;

    p = (s32 *)(arg0 + 0x2D30);
    for (i = 0; i < 9; i++) {
        id = p[9];
        key = p[0];
        if (id == 0) {
            id = *(s32 *)(arg0 + 0x2EF0);
        }
        obj = sound_from_handle(key);
        if (obj != 0 && id == *(s32 *)(obj + 0x1C) && *(u8 *)(obj + 0x10) != 0) {
            sound_stop_handle(p[0]);
            *p++ = -1;
        } else p++;
    }
}
