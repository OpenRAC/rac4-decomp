/* cflags: -G64 */
#include "common.h"
#include "cpu.h"
#include "names/core.h"
#include "names/game.h"

extern s32 D_0021DE68[2];
extern s32 D_00221EA8;
typedef struct {
    s32 f0, f4;
    u32 lists[2];
    s32 f10;
    volatile s32 sent, on, blanks, shown, field, busy; /* volatile: this interrupt handler of the vertical blank */
} Player;
extern Player D_00221ED8;
extern u32 *func_00139AB8(s32);
extern void sce_dma_send(u32 *, s32 *);
extern s32 func_00131A08(s32, s32);
extern void func_00488A98(u32, s32);
extern s32 *vo_buf_get_tag(s32);

/* The interrupt handler of the vertical blank during a movie: sends the half of the next frame that the field on the
 * screen needs. */
s32 func_004F03D0(void) {
    u32 *channel = func_00139AB8(2);
    s32 *frame;

    D_00221ED8.field = D_0021DE68[1] ? D_00221ED8.field ^ 1 : (*(volatile u64 *)0x12001000 >> 13) & 1;
    if (D_00221ED8.on != 0) {
        D_00221ED8.blanks++;
        D_00221ED8.busy = func_00131A08(1, 0);
        if (D_00221ED8.busy == 0) {
            frame = vo_buf_get_tag(D_00221EA8);
            if (frame == 0) {
                CpuSync();
                CpuEnableInt();
                return 0;
            }
            if (D_00221ED8.field == 0 && *frame == 2) {
                func_00131A08(0, 0);
                func_00488A98((D_00221ED8.lists[0] & 0x0FFFFFFF) | 0x20000000, 0);
                sce_dma_send(channel, frame + 0x10);
                *frame = 1;
                D_00221ED8.sent++;
            } else if (D_00221ED8.field == 1 && *frame == 1) {
                func_00131A08(0, 0);
                func_00488A98((D_00221ED8.lists[1] & 0x0FFFFFFF) | 0x20000000, 0);
                sce_dma_send(channel, frame + 0x4FD0);
                *frame = 0;
                D_00221ED8.sent++;
                D_00221ED8.shown = 1;
            }
        }
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
