#include "common.h"
void func_L00_007751E8(void *);                  /* extern */

/* Completion callback of an entry write: clears flag 0x80, sets 0x102 on success and calls the
   entry's own callback with the status. */
void func_L00_007754D0(s32 arg0, s32 arg1, s32 status, void *entry) {
    s32 (*callback)(s32, s32, s32);

    func_L00_007751E8(entry);
    if (status == 0) {
        (*(s32 *)((u8 *)(entry) + 0)) = (s32) ((*(s32 *)((u8 *)(entry) + 0)) | 0x102);
    }
    callback = (*(s32 (**)(s32, s32, s32))((u8 *)(entry) + 0x18));
    if (callback != NULL) {
        callback(status, (*(s32 *)((u8 *)(entry) + 0xC)), (*(s32 *)((u8 *)(entry) + 0x1C)));
    }
}
