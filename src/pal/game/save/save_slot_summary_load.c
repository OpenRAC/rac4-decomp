#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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
} SaveSlotSummary;

typedef struct {
    u8 pad[0x34];
    SaveSlotSummary s[5];
} Row_469620;

extern Row_469620 memcard_state_pal[];
extern s32 save_checksum_ok_pal(u8 *);

/* Fills the summary record of save save_index on card j from the file at file: whether its checksum fails,
   and several fields read at fixed offsets. */
void save_slot_summary_load(u8 *file, s32 card, s32 save_index) {
    memcard_state_pal[card].s[save_index].flag = save_checksum_ok_pal(file) == 0;
    file += 0x10;
    memcard_state_pal[card].s[save_index].a = *(s32 *)file;
    file += 0xC;
    memcard_state_pal[card].s[save_index].b = *(s32 *)file;
    memcard_state_pal[card].s[save_index].c = file[0x26];
    file += 0x44;
    memcard_state_pal[card].s[save_index].d = *(s32 *)file;
    file += 0xC;
    *(Bytes8_469620 *)memcard_state_pal[card].s[save_index].e = *(Bytes8_469620 *)file;
    memcard_state_pal[card].s[save_index].g = *(s32 *)(file + 0x1C);
}
