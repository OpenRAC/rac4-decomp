#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

/* Calls `snd_cd_read_sync` with (word 8, 2, src), (word 0, 1, src) and (word 0x10, 5, src) of 24-byte entries at `disc_file_table_pal` + 0xC430 (first by arg0, then by arg0 folded to 0..19, 0 from 40 up) and after each call copies words from src into D_001CEC70, D_001CF8D8 and D_001CFB78 up to the next table. */

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} Entry18;

typedef struct {
    u8 pad0[0xC430];
    Entry18 entries[1];
} DiscFileTable;

extern DiscFileTable disc_file_table_pal;
extern s32 D_001CEC70[];
extern s32 D_001CF8D8[];
extern s32 D_001CFB78[];
extern s32 D_001D2268[];

extern void snd_cd_read_sync(s32 arg0, s32 arg1, s32 arg2);

static inline void copy_words(s32 *src, s32 *dst, s32 *end) {
    while (dst != end) {
        *dst++ = *src++;
    }
}

/* Reads three groups of sectors (2, 1 and 5) listed in the disc table for entry 'index' and
   copies each into its own global table. The last two reads use the index folded to 0-19 (0 from
   40 up). */
void disc_level_tables_load(s32 index, s32 *buffer) {
    s32 folded_index;

    folded_index = index;
    if (folded_index >= 40) {
        folded_index = 0;
    } else if (folded_index >= 20) {
        folded_index -= 20;
    }
    snd_cd_read_sync(disc_file_table_pal.entries[index].f8, 2, (s32)buffer);
    copy_words(buffer, D_001CEC70, D_001CF8D8);
    snd_cd_read_sync(disc_file_table_pal.entries[folded_index].f0, 1, (s32)buffer);
    copy_words(buffer, D_001CF8D8, D_001CFB78);
    snd_cd_read_sync(disc_file_table_pal.entries[folded_index].f10, 5, (s32)buffer);
    copy_words(buffer, D_001CFB78, D_001D2268);
}
