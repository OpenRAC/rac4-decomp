#include "common.h"
#include "names/core.h"

extern u32 libc_snprintf(s8 *arg0, u32 arg1, s8 *arg2, ...);
extern s8 D_00221888[];
extern s8 D_00221898[];
extern s8 D_002218A8[];
extern s8 D_002218B0[];

typedef struct {
    s8 buf[0x40];
    u8 f40;
    u8 pad41[0x1F];
    s32 f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} Msg;

/* Fills channel creation settings: a formatted name, a 0xE0 player limit and filter words chosen
   by channel type (1, 2, 4 or 6); type 1 sets one bit for id `id` - 0x28 in two 32-bit masks.
   Returns the settings. */
Msg *func_L00_00778580(Msg *settings, s32 type, s32 id, s32 extra) {
    settings->f60 = 0xE0;
    settings->f40 = 0;
    if (type == 1) {
        settings->f64 = type;
        id -= 0x28;
        if (id < 0x20) {
            settings->f6C = 0;
            settings->f70 = 0;
            settings->f68 = (s32)((s64)1 << id);
        } else if (id < 0x40) {
            settings->f68 = 0;
            settings->f70 = 0;
            settings->f6C = (s32)((s64)1 << (id - 0x20));
        }
        libc_snprintf(settings->buf, 0x40, D_00221888, id, extra);
    } else if (type == 2) {
        settings->f64 = type;
        settings->f68 = id;
        settings->f70 = 0;
        settings->f6C = extra;
        libc_snprintf(settings->buf, 0x40, D_00221898, id, extra);
    } else if (type == 4) {
        settings->f64 = type;
        settings->f68 = id;
        settings->f6C = 0;
        settings->f70 = 0;
        libc_snprintf(settings->buf, 0x40, D_002218A8, id);
    } else if (type == 6) {
        settings->f64 = type;
        settings->f68 = 0;
        settings->f6C = 0;
        settings->f70 = 0;
        libc_snprintf(settings->buf, 0x40, D_002218B0, id);
    }
    settings->f74 = 0x20;
    return settings;
}
