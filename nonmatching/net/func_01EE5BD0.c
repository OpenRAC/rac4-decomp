/* Not matching yet: BYTES 59/288 (tools/try_func.py func_01EE5BD0 --diff). Not part of the build. */
/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
typedef struct Node Node;
typedef struct NodeVtbl {
    char pad[8];
    void (*unk8)(Node *, s32);
} NodeVtbl;

struct Node {
    char pad[0x264];
    NodeVtbl *vtbl;
};

extern void func_01EE676C(void *arg0);
extern void func_01EF0B14(void *arg0, s32 arg1);
extern void func_01F0C470(void *arg0, s32 arg1);
extern s32 func_01EE5BA0(char *arg0);

s32 func_01EE5BD0(char *arg0, s32 arg1) {
    char *base = arg0;
    char *s2;
    char *s0;

    s2 = base + 0x3538;
    func_01EE676C(base);
    func_01F0C470(base + 0x5B24, 2);
    func_01EF0B14(base + 0x5AFC, 2);

    if (s2 != (char *)0) {
        s0 = base + 0x3A08;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    s2 = base + 0x1A9C;
    if (s2 != (char *)0) {
        s0 = base + 0x3514;
        if (s2 != s0) {
            do {
                s0 -= 0x268;
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
            } while (s2 != s0);
        }
    }

    if (base != (char *)0) {
        s0 = base + 0x1A78;
        if (base != s0) {
            s0 -= 0x268;
            do {
                ((Node *)s0)->vtbl->unk8((Node *)s0, 2);
                s0 -= 0x268;
            } while (base != s0);
        }
    }

    if ((arg1 & 1) != 0) {
        return func_01EE5BA0(base);
    }
}
