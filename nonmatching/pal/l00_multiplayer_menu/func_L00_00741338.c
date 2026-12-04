/* PAL SCES_532.85 near miss.
 * BYTES 16/248 (14 words). The saved widget and loop bases occupy exchanged registers.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00741338 nonmatching/pal/l00_multiplayer_menu/func_L00_00741338.c --diff
 */
typedef struct Obj41338 Obj41338;
typedef struct {
    u8 pad0[0x20];
    void (*f20)(Obj41338 *, s32, s32);
} Vt41338;
struct Obj41338 {
    u8 pad0[0x58];
    Vt41338 *f58;
};

// Call method +0x20 with (2, 0) on the menu widgets at +0xB0, +0xC4, +0xF4 and the 10x4 grid.
void func_L00_00741338(u8 *arg0) {
    Obj41338 **base;
    Obj41338 **p;
    Obj41338 *o;
    s32 i;
    s32 row;
    s32 col;
    u32 off;

    base = (Obj41338 **)(arg0 + 0xB0);
    o = *base;
    o->f58->f20(o, 2, 0);
    o = *(Obj41338 **)(arg0 + 0xC4);
    o->f58->f20(o, 2, 0);
    i = 4;
    p = (Obj41338 **)(arg0 + 0xF4);
    do {
        o = *p;
        p += 1;
        o->f58->f20(o, 2, 0);
    } while (--i >= 0);
    for (row = 0; row < 10; row++) {
        col = 3;
        off = (u32)(row << 4) + 0x58;
        p = (Obj41338 **)(off + (u32)base);
        do {
            o = *p;
            p += 1;
            o->f58->f20(o, 2, 0);
        } while (--col >= 0);
    }
}
