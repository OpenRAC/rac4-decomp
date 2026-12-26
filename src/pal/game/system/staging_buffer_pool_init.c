#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct S_001DFAF0 {
    u8 *base;
    s32 size;
    u8 pad08[0x28];
    u8 *cur;
    s32 used;
    u8 *end;
} S_001DFAF0;

typedef struct E_00323680 {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
} E_00323680;

extern u8 staging_first_buffer[];
extern s32 is_online_game;
extern u8 *D_0021DE04;
extern u8 *D_0021DE08;
extern S_001DFAF0 staging_buffer_pool_short;
extern E_00323680 staging_buffer_entries[];
extern void fill_words(void *, s32, s32);

void staging_buffer_pool_init(void) {
    s32 i;
    E_00323680 *p;

    fill_words(staging_first_buffer, 0, 0xD000);
    D_0021DE04 = staging_first_buffer;
    D_0021DE08 = staging_first_buffer + 0xC800;
    if (is_online_game == 1) {
        return;
    }
    staging_buffer_pool_short.base = staging_first_buffer;
    staging_buffer_pool_short.size = 0xC800;
    staging_buffer_pool_short.cur = staging_first_buffer;
    staging_buffer_pool_short.used = 0;
    staging_buffer_pool_short.end = staging_first_buffer + 0xC800;
    p = staging_buffer_entries;
    for (i = 63; i >= 0; i--) {
        p->a = 0;
        p->b = 0;
        p++;
    }
}
