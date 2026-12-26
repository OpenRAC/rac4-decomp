/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "pal/net_text_layout.h"
#include "names/net.h"
#include "names/resident_data.h"

extern char str_text_area_tag_cpp[];
extern void assert_fail(char *arg0, s32 arg1);

/* Finds the line whose [f0,f2] range contains the column, clamping its f4. */
u16 text_area_tag_line_of_position(NetTextContext *ctx, u8 *s, s32 col)
{
  s32 i;
  s32 off;
  NetTextLine *e;
  i = 0;
  off = 0;
  for (; (off = i) < ctx->fBC; i++)
  {
    e = (NetTextLine *) ((u32)(off * 0xC) + (u32)ctx->f118);
    off += 0xC;
    if ((col >= e->f0) && (e->f2 >= col))
    {
      if (e->f4 > (ctx->fBC - 1))
      {
        e->f4 = ctx->fBC - 1;
      }
      return e->f4;
    }
  }

  assert_fail(str_text_area_tag_cpp, 0x742);
  return 0;
}
