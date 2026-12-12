/* Not matching yet: BYTES 5/192 (tools/try_func.py func_01F06034 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
typedef struct Type1 {
    u8 pad0[0xC0];
    void *fC0[100];
    s32 f250;
    s32 f254;
    s32 f258;
} Type1;

extern void func_01F0C090(char *arg0, s32 arg1);
extern s32 D_0019E200;

/* Removes entry arg1 from the pointer list at +0xC0, shifting the later entries down; returns 1 if it was set, else 0. */
s32 func_01F06034(Type1 *arg0, s32 arg1) {
    s32 i;
    s32 n;
    s32 m;
    void **p;

    if (arg0->f250 >= 0x65) {
        func_01F0C090((char *)&D_0019E200, 0x273);
    }
    n = arg0->f258;
    if (arg1 >= n) {
        return 0;
    }
    if (arg0->fC0[arg1] == NULL) {
        return 0;
    }
    i = arg1;
    if (i < n - 1) {
        p = (void **)(i * 4 + (u32)arg0 + 0xC0);
    loop:
        p[0] = p[1];
        i++;
        p++;
        if (i < n - 1) {
            goto loop;
        }
    }
    m = arg0->f258;
    arg0->f258 = m - 1;
    arg0->fC0[m] = NULL;
    return 1;
}
