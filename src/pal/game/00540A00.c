#include "common.h"

typedef struct {
    u8 pad0[0x98];
    u32 f98;
    u8 pad9C[0x22];
    u8 fBE;
} Type1;

typedef struct {
    u8 pad0[0x2E8];
    f32 f2E8;
} Type2;

extern s32 D_0021EE54;
extern Type2 *func_0053E038(Type1 *);

/* Checks the live interface payload and the object's two flag bits. */
s32 func_00540A00(Type1 *arg0, s32 arg1)
{
    Type2 *payload;
    s32 mode;
    u8 flags;

    if (arg0->f98 == 0) {
        return 0;
    }
    payload = func_0053E038(arg0);
    if (payload != NULL) {
        if (!(payload->f2E8 <= 0.0f)) {
            mode = D_0021EE54;
            if (mode == 1) {
                flags = arg0->fBE;
                if (flags & 0x18) {
                    if (!(flags & 8) || arg1 != mode) {
                        if (flags & 0x10) {
                            if (arg1 == 0) {
                                return 0;
                            }
                        }
                        return 1;
                    }
                    return 0;
                }
                return 1;
            }
        }
    }
    return 0;
}
