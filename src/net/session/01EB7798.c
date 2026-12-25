/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/resident_data.h"

typedef struct Inner {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 pad[0x34 - 0xC];
    u16 f34;
} Inner;

typedef struct T0 {
    u8 pad[0x184];
    Inner *f184;
    u8 pad2[0x1A2 - 0x188];
    s16 f1A2;
    s16 f1A4;
    u8 pad3[0x1E0 - 0x1A6];
    u16 f1E0;
} T0;

typedef struct DType {
    u8 pad[0x24];
    s32 (*f24)(s32, s32, void *);
    u8 pad2[0x54 - 0x28];
    void (*f54)(void *);
} DType;

extern DType *net_callbacks;
extern void func_01EB9880(void *, s32 *, u16 *);

/* Resets peer slot 0 to state 9 and clears the group's local indices, then sends a notice
   through the callback table when one is set. Stores -2 or 0 in *out_index; returns 0, 2 for NULL or
   0xD4E7 when func_01EB9880 finds it set. */
s32 func_01EB7798(T0 *group, s16 *out_index) {
    s32 buf[16];
    u16 sp40;
    s32 sp44;
    Inner *peer;

    sp40 = 0xFFFE;
    sp44 = 0;
    if (out_index == NULL) return 2;
    *out_index = -2;
    if (group == NULL) return 2;
    func_01EB9880(group, &sp44, &sp40);
    if (sp44 != 0) return 0xD4E7;
    peer = group->f184;
    peer->f34 = group->f1E0;
    *out_index = 0;
    peer->f0 = 9;
    peer->f8 = 0;
    group->f1A4 = 0;
    group->f1A2 = 0;
    peer->f4 = 0;
    if (net_callbacks != NULL) {
        net_callbacks->f54(buf);
        net_callbacks->f24(-1, 0, buf);
    }
    return 0;
}
