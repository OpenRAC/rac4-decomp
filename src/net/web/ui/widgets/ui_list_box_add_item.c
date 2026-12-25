/* cflags: -falign-jumps=1 @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { u8 _p0[0x80]; s32 (*f80)(void *, s32); } V_01F0B4EC;
typedef struct { u8 _p0[0xB0]; V_01F0B4EC *fB0; u8 _pB4[0xC]; s32 *fC0; s32 fC4; u8 _pC8[4]; s32 fCC; } T_01F0B4EC;
extern char ui_list_box_file_name[];
extern void assert_fail(char *, s32);
/* Appends item `item` to a list box. Returns 0 when it is full or `item` is NULL, else 1. */
s32 ui_list_box_add_item(T_01F0B4EC *list, s32 item)
{
  if (list->fCC < list->fC4)
  {
    if (item == 0)
    {
      assert_fail(ui_list_box_file_name, 0x1A4);
      return 0;
    }
    if (list->fB0->f80(list, item) != (-1))
    {
      assert_fail(ui_list_box_file_name, 0x1AB);
    }
    list->fC0[list->fCC] = item;
 do { list->fCC = list->fCC + 1; } while (0);
    return 1;
  }
  return 0;
}
