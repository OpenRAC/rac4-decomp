/* cflags: @ee296 -O2 -G8 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

extern s32 usb_input_state[];
extern void func_00126BC0(s32);
extern void func_00126BE0(s32);

/* Opens keyboard number 'unit' and stores its handle in *handle. Returns 0, or an error code for
   a bad argument, an already open keyboard, or no usable keyboard with that number. */
s32 usb_keyboard_open(s32 unit, s32 *handle)
{
  s32 i;
  s32 max_keyboards;
  s32 state;
  s32 six;
  s32 two;
  s32 *p;
  s32 *keyboard;
  s32 *base;
  p = usb_input_state;
  if (((p[0x10] < unit) || (unit < 0)) || (handle == 0))
  {
    return 0x80000004;
  }
  *handle = -1;
  i = 0;
  if (usb_input_state[0x10] > 0)
  {
    p = p + 0x22;
    max_keyboards = usb_input_state[0x10];
    six = 6;
    two = 2;
    keyboard = p;
    do
    {
      if (keyboard[6] == unit)
      {
        state = keyboard[7];
        if (state == 4)
        {
          return 0x80000005;
        }
        if (state == six)
        {
          return 0x80000006;
        }
        if (state == two)
        {
          base = p - 0x22;
          func_00126BE0(base[11]);
          state = i + 1;
          keyboard[5] = state;
          keyboard[7] = 4;
          base[22] = base[22] + 1;
          func_00126BC0(base[11]);
          *handle = keyboard[5];
          return 0;
        }
      }
      i++;
      keyboard = keyboard + 0x44;
    }
    while (i < max_keyboards);
  }
  return 0x80000002;
}
