#include "common.h"
#include "names/core.h"
#include "names/level_00.h"

extern s32 D_00171D38[];
extern s8 D_0023BE91[];
extern s32 level_frame_count;
extern void func_00490878(void);
extern void func_L00_006772A0(void);
extern void func_L00_0059A0B0(void);
extern s32 sce_gs_sync_v(s32);

/* Ends a frame: when the frame timer is over budget and a flag is clear it runs two extra update
   calls, then updates rumble, waits for vertical sync and counts the frame. */
void func_L00_00595D38(void) {
    volatile s32 *timer_count = (volatile s32 *)0x10000800;
    s32 limit = D_00171D38[0] != 0 ? 0x2D00 : 0x2580;
    s32 count = *timer_count;

    if (limit < count && D_0023BE91[0] == 0) {
        func_00490878();
        func_L00_006772A0();
    }
    func_L00_0059A0B0();
    sce_gs_sync_v(0);
    level_frame_count++;
}
