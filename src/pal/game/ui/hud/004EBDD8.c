#include "common.h"
#include "pal/record_001F1480.h"
#include "pal/menu_selection_00327A60.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"
extern s32 func_001588A8(s32), func_00157FA8(void);
extern void func_00489478(void);
extern s32 func_0045DFC8(s16, s16, s16, s32, f32, f32, f32, f32);
extern s32 is_online_game;
/* Leaves the preview screen: restarts the stream, shows one of two one-time messages outside
   mode 1 and marks no item as previewed. */
void func_004EBDD8(void)
{
    func_001588A8(0xCD);
    func_00489478();
    func_00157FA8();
    if (is_online_game != 1) {
        if (!message_records[1664].f0)
            func_0045DFC8(0x2FAB, 0x680, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
        else if (!message_records[1665].f0)
            func_0045DFC8(0x2FAC, 0x681, 2, 0, 0.0f, 1.0f, 0.0f, 64.0f);
    }
    D_00327A60[0].item = -1;
    D_00327A60[0].slot = -1;
}
