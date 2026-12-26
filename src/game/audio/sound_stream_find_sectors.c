/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/game/audio/sound_stream_find_sectors.c, with the US names. */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    s32 e[41][2];
    s32 x;
} Row14C;

typedef struct {
    u8 pad0[0xBD4];
    s32 baseBD4;            /* 0xBD4 */
    s32 tblBD8[254];        /* 0xBD8 */
    s32 tblFD0[12][2];      /* 0xFD0 */
    s32 tbl1030[6][0x834];  /* 0x1030 */
    u8 padD510[0x30C];
    s32 baseD81C;           /* 0xD81C */
    s32 tblD820[83][2];     /* 0xD820 */
    s32 padDAB8;
    s32 baseDABC;           /* 0xDABC */
} BigC20C0;

extern u8 game_settings[];
extern BigC20C0 disc_file_table;
extern Row14C level_stream_sector_table[];
extern Row14C level_stream_end_sector_table[];

/* Looks up where a sound file of the given kind and index starts and, for some kinds, a second
   location; both stay 0 when there is no entry. Some kinds are offset by the byte at
   `game_settings`+0xBD, probably the language. */
void sound_stream_find_sectors(s32 a0, s32 index, s32 kind, s32 *start, s32 *end) {
    *start = 0;
    *end = 0;
    switch (kind) {
    case 2: {
        s32 language;
        s32 v;
        language = game_settings[0xBD];
        if (language != 0) {
            language--;
        }
        v = *(s32 *)((u8 *)disc_file_table.tbl1030 + language * 0x20D0 + index * 4);
        if (v != 0) {
            *start = v + disc_file_table.baseBD4;
        }
        break;
    }
    case 0: {
        s32 language;
        s32 v;
        language = game_settings[0xBD];
        if (language != 0) {
            language--;
        }
        v = disc_file_table.tblD820[index + language][0];
        if (v != 0) {
            *start = disc_file_table.baseD81C + v;
        }
        break;
    }
    case 3: {
        s32 v;
        s32 w;
        v = *(s32 *)((u8 *)level_stream_sector_table + index * 0x14C + game_settings[0xBD] * 8);
        if (v != 0) {
            *start = disc_file_table.baseDABC + v;
            w = level_stream_end_sector_table[index].e[game_settings[0xBD]][0];
            if (w != 0) {
                *end = disc_file_table.baseDABC + w;
            }
        }
        break;
    }
    case 4: {
        s32 v;
        v = disc_file_table.tblD820[index][0];
        if (v != 0) {
            *start = disc_file_table.baseD81C + v;
        }
        break;
    }
    case 1: {
        s32 language;
        s32 v;
        language = game_settings[0xBD];
        if (language != 0) {
            language--;
        }
        v = disc_file_table.tblBD8[index + language];
        if (v != 0) {
            *start = disc_file_table.baseBD4 + v;
        }
        break;
    }
    case 5:
        break;
    case 6: {
        s32 v;
        s32 w;
        v = disc_file_table.tblFD0[index][0];
        if (v != 0) {
            *start = disc_file_table.baseBD4 + v;
        }
        w = disc_file_table.tblFD0[index + 1][0];
        if (w != 0) {
            *end = disc_file_table.baseBD4 + w;
        }
        break;
    }
    }
}
