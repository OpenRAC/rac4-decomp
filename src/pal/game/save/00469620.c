#include "common.h"

typedef struct {
    u8 b[8];
} Bytes8_469620;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e[8];
    s32 g;
    s32 flag;
} Sub_469620;

typedef struct {
    u8 pad[0x34];
    Sub_469620 s[5];
} Row_469620;

extern Row_469620 D_001719C8[];
extern s32 func_004694C8(u8 *);

/* Fills the summary record of save save_index on card j from the file at file: whether its checksum fails,
   and several fields read at fixed offsets. */
void func_00469620(u8 *file, s32 card, s32 save_index) {
    D_001719C8[card].s[save_index].flag = func_004694C8(file) == 0;
    file += 0x10;
    D_001719C8[card].s[save_index].a = *(s32 *)file;
    file += 0xC;
    D_001719C8[card].s[save_index].b = *(s32 *)file;
    D_001719C8[card].s[save_index].c = file[0x26];
    file += 0x44;
    D_001719C8[card].s[save_index].d = *(s32 *)file;
    file += 0xC;
    *(Bytes8_469620 *)D_001719C8[card].s[save_index].e = *(Bytes8_469620 *)file;
    D_001719C8[card].s[save_index].g = *(s32 *)(file + 0x1C);
}
