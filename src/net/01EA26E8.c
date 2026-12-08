/* cflags: @ee296 -O2 -G0 */
#include "net_session.h"

/* Fills a 0x14-byte stack block, stores 4 at obj+0x454, then calls the function pointer at obj+0x430 with the block. */
extern void func_0011A518(void *, s32, s32);

typedef struct Type1 {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} Type1;

void func_01EA26E8(u8 *obj, s32 unusedEvent) {
    Type1 msg;
    void (*fn)(void *);

    if (*(s32 *)(obj + 0x430) != 0) {
        func_0011A518(&msg, 0, 0x14);
        msg.f0 = (s32)obj;
        *(s32 *)(obj + 0x454) = 4;
        msg.f4 = 4;
        msg.f8 = 1;
        msg.f10 = *(s32 *)(obj + 0x434);
        msg.fC = 0;
        fn = (void (*)(void *))*(s32 *)(obj + 0x430);
        fn(&msg);
    }
}
