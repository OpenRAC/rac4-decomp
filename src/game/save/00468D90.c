/* NTSC-U save-slot record import. Layout derived from OpenRAC PAL src/pal/game/save/00469620.c at 3181de05; U.S. bindings verified separately. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 b[8];
} Bytes8_468D90;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    u8 e[8];
    s32 g;
    s32 flag;
} Sub_468D90;

typedef struct {
    u8 pad[0x34];
    Sub_468D90 s[5];
} Row_468D90;

extern Row_468D90 memcard_state[];
extern s32 save_checksum_ok(u8 *);

/* Fills the summary record of save save_index on card j from the file at file: whether its checksum fails,
   and several fields read at fixed offsets. */
void func_00468D90(u8 *file, s32 card, s32 save_index) {
    memcard_state[card].s[save_index].flag = save_checksum_ok(file) == 0;
    file += 0x10;
    memcard_state[card].s[save_index].a = *(s32 *)file;
    file += 0xC;
    memcard_state[card].s[save_index].b = *(s32 *)file;
    memcard_state[card].s[save_index].c = file[0x26];
    file += 0x44;
    memcard_state[card].s[save_index].d = *(s32 *)file;
    file += 0xC;
    *(Bytes8_468D90 *)memcard_state[card].s[save_index].e = *(Bytes8_468D90 *)file;
    memcard_state[card].s[save_index].g = *(s32 *)(file + 0x1C);
}
