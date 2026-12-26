#include "common.h"
#include "names/levels.h"

extern void func_L00_005B0038(void *, void *, s32);
extern void *func_L00_005BD3C0(s16);
extern s32 func_L00_0066D220(s32, s32, void *);
extern void turret_update_joint_aim(void *);
extern void turret_draw_aim_line(void);
extern s32 D_222A98;

// Refresh the object, make sure its handle at +0x620 is live (allocating one if not), then register the callback.
void turret_queue_aim_line(u8 *arg0) {
    u8 *data = *(u8 **)(arg0 + 0xAC);
    u8 *p;
    s32 ok;

    turret_update_joint_aim(arg0);
    if (*(s32 *)(*(u8 **)(data + 0x5F0) + 0x50) != 0) {
        return;
    }
    ok = 0;
    p = func_L00_005BD3C0(*(s16 *)(data + 0x620));
    if (p != 0 && arg0 == *(u8 **)(p + 0x1C)) {
        ok = *(u8 *)(p + 0x10) != 0;
    }
    if (!ok) {
        *(s32 *)(data + 0x620) = func_L00_0066D220(0xB, 4, arg0);
    }
    func_L00_005B0038(&D_222A98, turret_draw_aim_line, (s32)arg0);
}
