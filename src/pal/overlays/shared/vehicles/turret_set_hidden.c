#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern void sound_stop_moby_voices(void *, s32);

/* Sets or clears the flag bits of this object and of the entries of the table in its owner's child. */
void turret_set_hidden(void *moby, s32 hidden) {
    s32 i;
    s32 val;
    void **leg_slot;
    void *vars;
    void *walker;
    void *leg;
    void *p;
    s32 flags;

    vars = *(void **)((u8 *)moby + 0xAC);
    if (hidden != 0) {
        *(s32 *)((u8 *)moby + 0x98) = 0;
        *(u16 *)((u8 *)moby + 0x34) = (u16)((*(u16 *)((u8 *)moby + 0x34) | 0x41) & 0xEFFF);
        sound_stop_moby_voices(moby, 1);
        *(u16 *)((u8 *)moby + 0x34) = (u16)(*(u16 *)((u8 *)moby + 0x34) | 2);
    } else {
        flags = *(u16 *)((u8 *)moby + 0x34);
        p = *(void **)((u8 *)moby + 0x24);
        flags &= 0xFFBE;
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags = flags | (*(u16 *)((u8 *)p + 0x44) & 0x1000);
        *(u16 *)((u8 *)moby + 0x34) = flags;
        flags = flags & 0xFFFD;
        val = *(s32 *)((u8 *)p + 0x10);
        *(u16 *)((u8 *)moby + 0x34) = flags;
        *(s32 *)((u8 *)moby + 0x98) = val;
    }

    walker = *(void **)((u8 *)vars + 0x228);
    if (walker != NULL) {
        leg_slot = (void **)((u8 *)*(void **)((u8 *)walker + 0xAC) + 0xD0);
        for (i = 3; i >= 0; i--) {
            leg = *leg_slot;
            if (leg != NULL) {
                if (hidden != 0) {
                    void *e0;
                    *(u16 *)((u8 *)leg + 0x34) = (u16)(*(u16 *)((u8 *)leg + 0x34) | 0x41);
                    e0 = *leg_slot;
                    *(u16 *)((u8 *)e0 + 0x34) = (u16)(*(u16 *)((u8 *)e0 + 0x34) & 0xEFFF);
                    *(s32 *)((u8 *)*leg_slot + 0x98) = 0;
                    sound_stop_moby_voices(*leg_slot, 1);
                } else {
                    void *e1;
                    void *e2;
                    *(u16 *)((u8 *)leg + 0x34) = (u16)(*(u16 *)((u8 *)leg + 0x34) & 0xFFBE);
                    e1 = *leg_slot;
                    *(u16 *)((u8 *)e1 + 0x34) = (u16)(*(u16 *)((u8 *)e1 + 0x34) | (*(u16 *)((u8 *)*(void **)((u8 *)e1 + 0x24) + 0x44) & 0x1000));
                    e2 = *leg_slot;
                    *(s32 *)((u8 *)e2 + 0x98) = *(s32 *)((u8 *)*(void **)((u8 *)e2 + 0x24) + 0x10);
                }
            }
            leg_slot++;
        }
    } else {
        if (*(s32 *)((u8 *)vars + 0x274) != 0) {
            if (hidden != 0) {
                *(s32 *)((u8 *)moby + 0x98) = 0;
                *(u16 *)((u8 *)moby + 0x34) = (u16)((*(u16 *)((u8 *)moby + 0x34) | 0x41) & 0xEFFF);
                sound_stop_moby_voices(moby, 1);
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
