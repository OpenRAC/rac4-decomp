/* cflags: @ee296 -O2 -G0 */
#include "common.h"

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

extern DType *D_001681A0;
extern void func_01EB9880(void *, s32 *, u16 *);

s32 func_01EB7798(T0 *arg0, s16 *arg1) {
    s32 buf[16];
    u16 sp40;
    s32 sp44;
    Inner *inner;

    sp40 = 0xFFFE;
    sp44 = 0;
    if (arg1 == NULL) return 2;
    *arg1 = -2;
    if (arg0 == NULL) return 2;
    func_01EB9880(arg0, &sp44, &sp40);
    if (sp44 != 0) return 0xD4E7;
    inner = arg0->f184;
    inner->f34 = arg0->f1E0;
    *arg1 = 0;
    inner->f0 = 9;
    inner->f8 = 0;
    arg0->f1A4 = 0;
    arg0->f1A2 = 0;
    inner->f4 = 0;
    if (D_001681A0 != NULL) {
        D_001681A0->f54(buf);
        D_001681A0->f24(-1, 0, buf);
    }
    return 0;
}
