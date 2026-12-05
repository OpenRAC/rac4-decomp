/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls -fno-gcse */
#include "common.h"

extern void *func_01EE34E0(s32 *out);
extern void func_01EE4CDC(void *arg0);
extern void func_01F0C090(char *arg0, s32 arg1);
extern u8 D_0019B460[];

typedef struct Type2 {
    u8 pad0[4];
    void *f4;
} Type2;

typedef struct Type1 {
    u8 pad0[0x635C];
    Type2 *f635C;
} Type1;

/* Reports an error when the entry at f635C already has f4 set, creates it via func_01EE34E0, reports failure when that returns 0, then calls func_01EE4CDC on f4. */
void func_01EE992C(Type1 *arg0) {
    Type2 *h;
    void *v;

    h = arg0->f635C;
    h = h->f4;
    if (h != 0) {
        func_01F0C090((char *)D_0019B460, 0xA4E);
    }
    v = func_01EE34E0((s32 *)arg0->f635C);
    arg0->f635C->f4 = v;
    if (v == 0) {
        func_01F0C090((char *)D_0019B460, 0xA52);
    }
    func_01EE4CDC(arg0->f635C->f4);
}
