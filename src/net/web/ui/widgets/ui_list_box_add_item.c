/* cflags: -falign-jumps=1 @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"
typedef struct { u8 _p0[0x80]; s32 (*f80)(void *, s32); } ListBoxVtable;
typedef struct { u8 _p0[0xB0]; ListBoxVtable *vtable; u8 _pB4[0xC]; s32 *items; s32 max_items; u8 _pC8[4]; s32 item_count; } ListBox;
extern char ui_list_box_file_name[];
extern void assert_fail(char *, s32);
/* Appends item `item` to a list box. Returns 0 when it is full or `item` is NULL, else 1. */
s32 ui_list_box_add_item(ListBox *list, s32 item)
{
  if (list->item_count < list->max_items)
  {
    if (item == 0)
    {
      assert_fail(ui_list_box_file_name, 0x1A4);
      return 0;
    }
    if (list->vtable->f80(list, item) != (-1))
    {
      assert_fail(ui_list_box_file_name, 0x1AB);
    }
    list->items[list->item_count] = item;
 do { list->item_count = list->item_count + 1; } while (0);
    return 1;
  }
  return 0;
}
