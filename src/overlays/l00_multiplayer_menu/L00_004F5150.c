/* cflags: @ee296 -O2 -G0 */
#include "common.h"
extern s32 func_L00_004F3ED8(void);
extern void func_L00_004F3F50(void);
extern void func_L00_004FF7F8(s32 arg0);
extern s32 func_L00_004FFBC0(void *arg0);
extern s32 func_L00_00566440(s32 arg0, s32 arg1);
extern s32 D_00498D74[];
extern s32 D_00498D78[];
extern s32 D_00498D88[];
extern s32 D_00498D90[];

/* Tears down the pending state and resets the globals. */
s32 func_L00_004F5150(void)
{
  s32 r = func_L00_004F3ED8();
  if (D_00498D88[0] != 0)
  {
    if (D_00498D90[0] != 0)
    {
      func_L00_004FFBC0((void *) D_00498D90[0]);
      func_L00_004FF7F8(D_00498D90[0]);
      D_00498D90[0] = 0;
    }
  }
  if (D_00498D74[0] >= 0)
  {
    func_L00_00566440(D_00498D74[0], 0);
    D_00498D74[0] = -1;
  }
  D_00498D78[0] = 0;
  if (r >= 0)
  {
    func_L00_004F3F50();
  }
  return 0;
}
