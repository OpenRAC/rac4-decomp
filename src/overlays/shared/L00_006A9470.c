#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void func_L00_0061E110(void);
extern void func_L00_006A9338(void);
extern void moby_collect_classes_19c4_2f6(void);
extern void func_L00_006AA0D8(s32 arg0, s32 arg1);
extern void func_L00_006D2880(void);
extern void func_L00_006EAB90(s32 unused, s32 mode);
extern void func_L00_006F68F0(void);
extern void func_L00_006FF048(void);
extern void func_L00_00570A60(void);
extern s32 light_volumes;
extern s32 D_00222394;
extern s32 D_00222398;
extern s32 D_172160[];
extern u32 D_212148[];
extern s32 *hero_count_ptr;

// Rebuild the shared scene state, then reset the module tables.
void func_L00_006A9470(void)
{
  s32 s1;
  s1 = 0;
  func_L00_006A9338();
  func_L00_006D2880();
  func_L00_006AA0D8(D_172160[4], D_172160[0x254 >> 2]);
  func_L00_0061E110();
  if ((*hero_count_ptr) > 0)
  {
    do
    {
      func_L00_006EAB90(s1, 1);
      do
      {
        s1 += 1;
      }
      while (0);
    }
    while (s1 < (*hero_count_ptr));
  }
  s1 = 0x251;
  func_L00_006F68F0();
  moby_collect_classes_19c4_2f6();
  *((u8 *) (((u8 *) D_172160) + s1)) = 0;
  func_L00_006FF048();
  D_212148[2] = ((u32) (&func_L00_00570A60)) + 0x28;
  D_00222394 = 0;
  light_volumes = 0;
  D_00222398 = 0;
}
