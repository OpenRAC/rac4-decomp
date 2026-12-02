/* cflags: -fno-schedule-insns2 */
/* Not matching yet: BYTES 20/116 (10 words differ). Global load, mask registers and entry saves differ. Call sites and length handling agree.
 * Reproduce with python tools/check_func.py --version pal func_L00_006EFD70 nonmatching/pal/shared/func_L00_006EFD70.c --diff
 */
#include "common.h"

typedef struct {
    u8 pad00[0x50];
    s32 destination;
} MessageBuffer;

extern s32 D_001721F0;
extern MessageBuffer *func_0053CA80(void);
extern void func_00453F30(MessageBuffer *, const void *, u32);

s32 func_L00_006EFD70(void *arg0, void *arg1, s32 owner, const u32 *message) {
    s32 size = ((message[0] >> 4) & 0x3F) + 12;
    s32 current = D_001721F0;

    if (current != owner) {
        MessageBuffer *buffer = func_0053CA80();
        func_00453F30(buffer, message, size);
        buffer->destination = -1;
    }
    return size;
}
