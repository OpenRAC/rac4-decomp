/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *, s32);
extern s32 ui_list_box_file_name[];

// Checks the three range bounds of the object and returns the table entry at index word 0x34.
s32 ui_list_box_get_selected_item(s32 *arg0)
{
  int new_var4;
  int new_var;
  s32 *new_var2;
  s32 **new_var3;
  if (arg0[0x33] > arg0[0x31])
  {
    do
    {
      assert_fail(ui_list_box_file_name, 0x223);
    }
    while (0);
  }
  if (arg0[0x34] < arg0[0x35])
  {
    assert_fail(ui_list_box_file_name, 0x224);
  }
  new_var2 = arg0;
  if (new_var2[0x34] >= (new_var2[0x35] + new_var2[0x32]))
  {
    assert_fail(ui_list_box_file_name, 0x225);
  }
  new_var = 2;
  new_var3 = &new_var2;
  new_var4 = (*new_var3)[0x34];
  new_var4 = (new_var4 << new_var) + (*new_var3)[0x30];
  return *((s32 *) new_var4);
}
