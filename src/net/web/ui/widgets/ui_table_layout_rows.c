/* cflags: @ee296 -Os -G0 -mno-split-addresses -Wa,-mips4 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct UiTable UiTable;
struct UiTable {
    char _p0[0x1C];
    f32 y;
    char _p20[0x8];
    f32 height;
    char _p2C[0x94];
    s32 visible_row_count;
    char _pC4[0x10];
    char *row_slots;
    char _pD8[0x20];
    f32 header_height;
};

extern void assert_fail(char *arg0, s32 arg1);
extern s32 str_grid_tag_cpp[];

/* Accumulates entry offsets and checks the running sum. */
void ui_table_layout_rows(UiTable *arg0)
{
  s32 i;
  f32 sum;
  i = 0;
  arg0->height = arg0->header_height;
  sum = arg0->y + arg0->header_height;
  if (arg0->visible_row_count > 0)
  {
    do
    {
      ((f32 *)arg0->row_slots)[i * 4 + 1] = sum;
      arg0->height = arg0->height + ((f32 *)arg0->row_slots)[i * 4];
      sum += ((f32 *)arg0->row_slots)[i * 4];
      i++;
      if (sum != (arg0->height + arg0->y))
      {
        assert_fail((char *) str_grid_tag_cpp, 0x423);
      }
    }
    while (i < arg0->visible_row_count);
  }
}
