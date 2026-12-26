#include "common.h"
#include "names/levels.h"

extern void func_L00_0066CCE8(void *, s32);

/* Hides or shows the walker, its legs' four child mobys (or itself when there is only a shell):
   `hidden` nonzero clears collision and sets the hidden flags, zero restores them from the class. */
void walker_set_hidden(void *moby, s32 hidden) {
    s32 i;
    s32 collision;
    void **slot;
    void *vars;
    void *legs;
    void *leg;
    void *p;
    s32 flags;

    vars = *(void **)((u8 *)moby + 0xAC);
    if (hidden != 0) {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16)((*(u16 *)((u8 *)moby + 0x34) | 0x41) & 0xEFFF);
        func_L00_0066CCE8(moby, 1);
        *(u16 *)((u8 *)moby + 0x34) = (u16)(*(u16 *)((u8 *)moby + 0x34) | 2);
    } else {
        flags = *(u16 *)((u8 *)moby + 0x34);
        p = *(void **)((u8 *)moby + 0x24);
        flags &= 0xFFBE;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags = flags | (*(u16 *)((u8 *)p + 0x44) & 0x1000);
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags = flags & 0xFFFD;
        collision = *(s32 *)((u8 *)p + 0x10);
        *(u16 *)((u8 *)moby + 0x34) = flags;
        *(s32 *)((u8 *)moby + 0x98) = collision;
    }

    legs = *(void **)((u8 *)vars + 0x2F4);
    if (legs != NULL) {
        slot = (void **)((u8 *)*(void **)((u8 *)legs + 0xAC) + 0xD0);
        for (i = 3; i >= 0; i--) {
            leg = *slot;
            if (leg != NULL) {
                if (hidden != 0) {
                    void *e0;
                    *(u16 *)((u8 *)leg + 0x34) = (u16)(*(u16 *)((u8 *)leg + 0x34) | 0x41);
                    e0 = *slot;
                    *(u16 *)((u8 *)e0 + 0x34) = (u16)(*(u16 *)((u8 *)e0 + 0x34) & 0xEFFF);
                    *(s32 *)((u8 *)*slot + 0x98) = 0;
                    func_L00_0066CCE8(*slot, 1);
                } else {
                    void *e1;
                    void *e2;
                    *(u16 *)((u8 *)leg + 0x34) = (u16)(*(u16 *)((u8 *)leg + 0x34) & 0xFFBE);
                    e1 = *slot;
                    *(u16 *)((u8 *)e1 + 0x34) = (u16)(*(u16 *)((u8 *)e1 + 0x34) | (*(u16 *)((u8 *)*(void **)((u8 *)e1 + 0x24) + 0x44) & 0x1000));
                    e2 = *slot;
                    *(s32 *)((u8 *)e2 + 0x98) = *(s32 *)((u8 *)*(void **)((u8 *)e2 + 0x24) + 0x10);
                }
            }
            slot++;
        }
    } else {
        if (*(s32 *)((u8 *)vars + 0x358) != 0) {
            if (hidden != 0) {
                *(s32 *)((u8 *)moby + 0x98) = 0;
                *(u16 *)((u8 *)moby + 0x34) = (u16)((*(u16 *)((u8 *)moby + 0x34) | 0x41) & 0xEFFF);
                func_L00_0066CCE8(moby, 1);
                return;
            }
            flags = *(u16 *)((u8 *)moby + 0x34);
            p = *(void **)((u8 *)moby + 0x24);
            flags &= 0xFFBE;
            *(u16 *)((u8 *)moby + 0x34) = flags;
            flags = flags | (*(u16 *)((u8 *)p + 0x44) & 0x1000);
            *(u16 *)((u8 *)moby + 0x34) = flags;
            *(s32 *)((u8 *)moby + 0x98) = *(s32 *)((u8 *)p + 0x10);
        }
    }
}
