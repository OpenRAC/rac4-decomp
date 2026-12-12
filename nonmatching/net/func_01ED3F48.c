/* Not matching yet: BYTES 23/240 (tools/try_func.py func_01ED3F48 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 */
typedef struct {
    u32 f0;
    u32 f4;
    u8 f8[0x1F8];
} Type2;

typedef struct {
    u32 f0;
    u32 f4;
    s32 f8;
} Type1;

extern void func_0011A370(u8 *, u8 *, s32);

/* Store a keyed record (up to 0x1F8 bytes) in slot key&0x3F unless the slot holds a newer key */
void func_01ED3F48(Type1 *p, u32 a1, u8 *a2, u32 a3) {
    Type2 *r;
    u32 key;
    u32 idx;

    idx = a1 & 0x3F;
    key = a1 & 0x1FFFFFFF;
    if (p == 0) return;
    r = (Type2 *)((u8 *)p + (idx << 9) + 0xC);
    if (r->f4 != 0) {
        if ((((r->f0 & 0x3F) - key) & 0x1FFFFFFF) - 1 < 0x0FFFFFFE) return;
        r->f4 = 0;
        p->f8--;
    }
    if (a1 & 0x40000000) {
        if ((key - (p->f4 & 0x1FFFFFFF)) & 0x40) p->f4 = a1;
    }
    r->f0 = a1;
    if (a3 == 0) return;
    if (a3 > 0x1F8) return;
    func_0011A370(r->f8, a2, a3);
    r->f4 = a3;
    p->f8++;
}
