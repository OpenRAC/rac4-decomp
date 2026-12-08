#include "pal/l41_tower_slots.h"

extern s32 func_L01_006B4FC0(s32, s32, s32, s32);
extern void func_0053CAA8(u8 *, s32, s32);

/* Write a slot message when a stream is available and update the local slot. */
void func_L41_004100E0(s32 recipient, s32 slot, s32 group, s32 value)
{
    u8 *handle;
    struct {
        u8 byte;
        u8 pad[15];
        s32 word;
    } out;

    handle = (u8 *)func_L01_006B4FC0(recipient, 3, 0, 0xFA);
    if (handle != NULL) {
        out.word = slot;
        func_0053CAA8(handle, (s32)&out.word, 4);
        out.byte = (u8)group;
        func_0053CAA8(handle, (s32)&out.byte, 1);
        out.byte = (u8)value;
        func_0053CAA8(handle, (s32)&out.byte, 1);
    }

    if (group == 1) {
        D_0036D600.group1[slot] = (u8)value;
    } else if (group == 2) {
        D_0036D600.group2[slot] = (u8)value;
    } else if (group == 3) {
        D_0036D600.group3[slot] = (u8)value;
    }
    D_0036D600.slotWords[slot] = 0;
}
