#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern void func_L00_00709AC8();
extern char D_00220B30[];
extern s32 D_003F41F4[];
s32 mp_lobby_channel_id = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

// Formats a message into a stack record and submits it.
void func_L00_0070E978(s32 arg0) {
    Type1 rec;

    rec.f0 = D_003F41F4[0];
    rec.f4 = 1;
    rec.f8 = arg0;
    libc_sprintf(rec.f1B, D_00220B30, mp_lobby_channel_id);
    func_L00_00709AC8(&rec);
}
