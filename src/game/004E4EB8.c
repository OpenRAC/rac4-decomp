#include "common.h"
#include "names/core.h"
#include "names/game.h"

extern void func_00126E20(s32);
extern s32 snd_queue_command_50(u32 word0, u32 word1, u32 word2, u32 word3, u32 word4);
extern void func_004494E8(s32, s32);
extern void fill_words(void *p, s32 v, s32 n);
extern void func_0045DE88(void);
extern void func_004E4C50(s32 wait);
extern s32 D_00171FC8[];
extern u8 D_001D2200[];
extern s16 D_00206990[];
extern s32 D_00221E00;
extern s32 D_00221E04;
extern s32 D_00221E08;
extern s32 D_00221E0C;
extern s32 D_00221E10;
extern s32 D_00221E14;

/* Stops sound, stores a five-word request, switches to state 4, runs the request to completion
   and then sets the six screen alpha values to 0x400. */
void func_004E4EB8(s32 start, s32 size, s32 entry, s32 language, s32 special) {
    D_001D2200[0x43] |= 8;
    snd_queue_command_50(2, 0, 0, 0, 0);
    func_00126E20(0);
    D_00221E00 = start;
    D_00221E04 = size;
    D_00221E08 = entry;
    D_00221E0C = language;
    D_00221E10 = special;
    func_004494E8(4, 1);
    D_00221E14 = D_00206990[0];
    func_004E4C50(1);
    fill_words(D_00171FC8, 0x400, 0x18);
    func_0045DE88();
}
