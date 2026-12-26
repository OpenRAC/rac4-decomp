/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/game.h"
#include "names/levels.h"
typedef int u128 __attribute__((mode(TI)));

extern void fill_words(void *, s32, s32);
extern u8 *moby_spawn(s32 arg0, s32 arg1);
extern void moby_copy_placement(void *, void *);
extern s32 ribbon_moby_init(u8 *arg0, u8 *arg1, s32 arg2);
extern void ribbon_moby_store_end_point(u8 *, s32, s32, s32, u128 *, u8 *, u8 *);

u8 *ribbon_moby_spawn(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) STACK_ARGS;

// Allocate an object of class 0x2018 with room for segment_count entries, fill its header and set up its two entries.
u8 *ribbon_moby_spawn(s32 arg0, s32 arg1, s32 hold_frames, s32 segment_count, s32 arg4, s32 style, s32 arg6, s32 arg7, s32 color) {
    u128 buf;
    u8 *moby;
    u8 *vars;
    s32 size;

    size = (segment_count << 7) + 0x100;
    moby = moby_spawn(0x2018, size);
    if (moby != 0) {
        vars = *(u8 **)(moby + 0xAC);
        moby_copy_placement(moby, 0);
        fill_words(vars, 0, size);
        *(s16 *)(vars + 0) = hold_frames;
        vars[4] = segment_count;
        vars[5] = 1;
        *(s32 *)(vars + 0x1C) = color;
        vars[6] = 1;
        if (arg4 != 0) {
            vars[7] = 0;
            vars[8] = 0;
            vars[9] = 0;
            vars[10] = 0;
            vars[11] = 0;
        } else {
            vars[7] = 1;
            vars[10] = 2;
            vars[11] = 6;
            vars[8] = 0;
            vars[9] = 0;
        }
        ribbon_moby_init(moby, vars, style);
        ribbon_moby_store_end_point(vars + 0x40, arg6, arg0, 0, &buf, vars + 0x20, vars + 0x14);
        *(u128 *)(moby + 0x10) = buf;
        ribbon_moby_store_end_point(vars + 0x40, arg7, arg1, 1, &buf, vars + 0x30, vars + 0x18);
    }
    return moby;
}
