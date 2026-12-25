#include "common.h"

extern void func_007751B0(void *);
extern void func_L00_00775010(s32);

/* Completion callback of an entry's transfer: updates its flags, processes its data and calls
   the entry's own callback with the status. */
void func_L00_007753A8(s32 arg0, s32 arg1, s32 status, u8 *entry) {
    void (*callback)(s32, s32, s32);

    func_007751B0(entry);
    if (status == 0) {
        if (*(u32 *)entry & 1) {
            *(u32 *)entry = (*(u32 *)entry & ~1) | 2;
        }
        if ((*(u32 *)entry & 0x20) == 0) {
            *(u32 *)entry |= 0x22;
        }
    }
    func_L00_00775010(*(s32 *)(entry + 0x14));
    callback = *(void (**)(s32, s32, s32))(entry + 0x18);
    if (callback != 0) {
        callback(status, *(s32 *)(entry + 0xC), *(s32 *)(entry + 0x1C));
    }
}
