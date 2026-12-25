#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void fill_words(void *p, s32 v, s32 n);
extern s32 D_0021DD7C;
extern s32 is_online_game;
extern s32 D_1DFA70[];
extern s32 D_1E1600[];
extern s32 D_1EDE00[];
extern s32 D_323680[];
extern s32 D_0021DD80;

// Clears the buffer pool and resets its allocator state and slot table.
void func_004E28F0(void)
{
  s32 i;
  s32 *p;
  s32 *new_var;
  fill_words(D_1E1600, 0, 0xD000);
  new_var = D_1E1600;
  D_0021DD7C = (s32) new_var;
  D_0021DD80 = (s32) D_1EDE00;
  if (is_online_game != 1)
  {
    D_1DFA70[1] = 0xC800;
    i = 13;
    D_1DFA70[0] = (s32) D_1E1600;
    new_var = D_1EDE00;
    D_1DFA70[12] = (s32) D_1E1600;
    D_1DFA70[i] = 0;
    D_1DFA70[14] = (s32) new_var;
    i = 0x3F;
    p = D_323680;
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
