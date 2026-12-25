/* cflags: @ee296 -O2 -G0 -fno-optimize-sibling-calls -falign-jumps=1 */
#include "pal/net_text_layout.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Type2 Type2;
typedef struct Type3 Type3;

struct Type3 {
    char _p0[0x24];
    s32 (*fn24)(Type2 *);
    char _p28[0x18];
    void (*fn40)(Type2 *);
};

struct Type2 {
    u8 f0;
    char _p1[0xD7];
    Type3 *fD8;
};

extern u32 libc_strlen(const char *);
extern void func_01EF9E90(NetTextContext *, u8);
extern s32 func_01EFCFDC(u8 *, s32, u8 *, s32, s32);

/* Applies the on-screen keyboard's input to a text area: a control key is handled by
   func_01EF9E90, otherwise the last typed character is inserted at the cursor if there is room. */
void func_01EFA368(NetTextContext *tag, Type2 *keyboard) {
    u8 buf[2];
    s32 len;
    s32 v1;
    u8 *entered;
    u8 control_key;
    Type3 *vt;
    s32 v;

    vt = keyboard->fD8;
    entered = (u8 *)vt->fn24(keyboard);
    len = libc_strlen((const char *)entered);
    v1 = libc_strlen((const char *)tag->fB4);
    if (len > 0)
        buf[0] = entered[len - 1];
    else
        buf[0] = 0;
    buf[1] = 0;
    control_key = keyboard->f0;
    if (control_key != 0) {
        func_01EF9E90(tag, control_key);
    } else if (len > 0 && v1 < tag->fB8 - 1 && tag->fF4 < tag->fBC) {
        v = libc_strlen((const char *)buf);
        tag->fD4 = func_01EFCFDC(tag->fB4, tag->fB8, buf, v, tag->fD4);
        text_area_tag_relayout(tag);
        func_01EFAA2C(tag, (s32)tag->f80->f0);
    }
    vt = keyboard->fD8;
    vt->fn40(keyboard);
}
