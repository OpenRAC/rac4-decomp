#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
extern void func_L00_0061E110(void);
extern void match_pick_frame_rate(void);
extern void moby_collect_classes_19c4_2f6(void);
extern void guber_set_client_indices(s32 arg0, s32 arg1);
extern void hero_skin_classes_register(void);
extern void hero_init_by_mode(s32 unused, s32 mode);
extern void shot_pool_reset(void);
extern void weapon_overrides_apply(void);
extern void func_L00_00570A60(void);
extern s32 light_volumes;
extern s32 light_volume_count;
extern s32 D_00222398;
extern s32 online_session_state_short[];
extern u32 net_message_zero_game_handler_short[];
extern s32 *hero_count_ptr;

// Rebuild the shared scene state, then reset the module tables.
void match_level_state_reset(void)
{
  s32 s1;
  s1 = 0;
  match_pick_frame_rate();
  hero_skin_classes_register();
  guber_set_client_indices(online_session_state_short[4], online_session_state_short[0x254 >> 2]);
  func_L00_0061E110();
  if ((*hero_count_ptr) > 0)
  {
    do
    {
      hero_init_by_mode(s1, 1);
      do
      {
        s1 += 1;
      }
      while (0);
    }
    while (s1 < (*hero_count_ptr));
  }
  s1 = 0x251;
  shot_pool_reset();
  moby_collect_classes_19c4_2f6();
  *((u8 *) (((u8 *) online_session_state_short) + s1)) = 0;
  weapon_overrides_apply();
  net_message_zero_game_handler_short[2] = ((u32) (&func_L00_00570A60)) + 0x28;
  light_volume_count = 0;
  light_volumes = 0;
  D_00222398 = 0;
}
