#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 D_0021DD7C;
extern s32 is_online_game;
extern s32 staging_buffer_pool_short[];
extern s32 staging_first_buffer[];
extern s32 D_1EDE00[];
extern s32 staging_buffer_entries[];
extern s32 D_0021DD80;

// Clears the buffer pool and resets its allocator state and slot table.
void staging_buffer_pool_init(void)
{
  s32 i;
  s32 *p;
  s32 *new_var;
  fill_words(staging_first_buffer, 0, 0xD000);
  new_var = staging_first_buffer;
  D_0021DD7C = (s32) new_var;
  D_0021DD80 = (s32) D_1EDE00;
  if (is_online_game != 1)
  {
    staging_buffer_pool_short[1] = 0xC800;
    i = 13;
    staging_buffer_pool_short[0] = (s32) staging_first_buffer;
    new_var = D_1EDE00;
    staging_buffer_pool_short[12] = (s32) staging_first_buffer;
    staging_buffer_pool_short[i] = 0;
    staging_buffer_pool_short[14] = (s32) new_var;
    i = 0x3F;
    p = staging_buffer_entries;
    do
    {
      p[0] = 0;
      i--;
      p[1] = 0;
      p += 4;
    }
    while (i >= 0);
  }
}
