/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern void ui_focus_links_clear(void *arg0);
extern s32 str_tag_class_not_set[];

/* Clears and initialises the object's fields, then calls its virtual slot 0x48 with 1. */
void ui_widget_reset(void *arg0)
{
  u8 *a = (u8 *) arg0;
  s32 *vt;
  libc_memset(a + 0x38, 0, 0x40);

  *((s32 *) (a + 0x0)) = 0;
  *((s32 *) (a + 0x10)) = 1;
  vt = *((s32 **) (a + 0xB0));
  *((s32 *) (a + 0x30)) = 0xFFFF0000;
  *((s32 **) (a + 0xA0)) = str_tag_class_not_set;
  *((s32 *) (a + 0x4)) = 0;
  *((s32 *) (a + 0x8)) = 0;
  *((s32 *) (a + 0x18)) = 0;
  *((s32 *) (a + 0x1C)) = 0;
  *((s32 *) (a + 0x20)) = 0;
  *((s32 *) (a + 0x24)) = 0;
  *((s32 *) (a + 0x28)) = 0;
  *((s32 *) (a + 0x94)) = 0;
  *((s32 *) (a + 0x34)) = 0;
  *((s32 *) (a + 0x78)) = 0;
  *((s32 *) (a + 0x7C)) = 0;
  *((s32 *) (a + 0xC)) = 0;
  *((s32 *) (a + 0x14)) = 0;

  (*((void (**)(void *, s64)) (((u8 *) vt) + 0x48)))(arg0, 1);
  ui_focus_links_clear(a + 0x84);

  *((s32 *) (a + 0x98)) = 0;
  *((s32 *) (a + 0x9C)) = 0;
  *((s32 *) (a + 0xA8)) = 0;

}
