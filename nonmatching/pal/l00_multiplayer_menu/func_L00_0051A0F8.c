/* cflags: @ee29 -O2 -G0 */
/* PAL draft. BYTES 16/196. The two argument moves and the two sign-extension instructions are scheduled in opposite order before the tail call.
 * Compare with: python tools/check_func.py --version pal func_L00_0051A0F8 nonmatching/pal/l00_multiplayer_menu/func_L00_0051A0F8.c --diff
 */
#include "common.h"

typedef struct {
    u32 words[2];
} MenuDescriptorRecord;

typedef struct {
    u8 pad00[4];
    s32 f04;
    u8 pad08[4];
    MenuDescriptorRecord f0C;
    u8 pad14[0x18];
    MenuDescriptorRecord f2C;
    u8 pad34[0x44];
    unsigned long *f78;
} MenuDescriptor;

extern s32 func_L00_0051AC18(MenuDescriptor *descriptor);
extern s64 func_L00_0051AC38(MenuDescriptor *descriptor);
extern void func_L00_00525D68(void *state, s32 size, const void *key, s64 bits);

void func_L00_0051A0F8(MenuDescriptor *descriptor, const void *key,
                       const MenuDescriptorRecord *record)
{
    unsigned long *state = descriptor->f78;

    if (record != NULL) {
        descriptor->f0C = *record;
    }
    descriptor->f2C = descriptor->f0C;
    if (key != NULL) {
        s64 bits = func_L00_0051AC38(descriptor);
        if (bits == 0) {
            bits = func_L00_0051AC18(descriptor) * 8;
        }
        func_L00_00525D68(state, func_L00_0051AC18(descriptor), key, (s32)bits);
    }
}
