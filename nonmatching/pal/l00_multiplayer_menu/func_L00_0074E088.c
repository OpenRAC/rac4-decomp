/* PAL SCES_532.85 near miss.
 * SIZE 300/336. The first clamp uses the opposite conditional move, and strength reduction removes the indexed widget address.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0074E088 nonmatching/pal/l00_multiplayer_menu/func_L00_0074E088.c --diff
 */
extern void func_L00_00769E78(s32, s32, s32, void *, f32);
extern void func_L00_0071F750(void *, s32, s32);

typedef struct Obj4E088 Obj4E088;
typedef struct {
    u8 pad0[0x24];
    void (*f24)(Obj4E088 *, s32, s32);
} Vt4E088;
struct Obj4E088 {
    u8 pad0[0x58];
    Vt4E088 *f58;
};

// Clamp the visible row and refresh six menu slots from the list at +0x260.
void func_L00_0074E088(u8 *arg0, s32 arg1) {
    s32 count;
    s32 last;
    s32 v;
    s32 i;
    Obj4E088 **widgets;
    s32 *words;

    count = *(s32 *)(arg0 + 0x660);
    last = count - 1;
    v = last;
    if (!(last < arg1)) {
        v = arg1;
    }
    if (!(-1 < v)) {
        v = 0;
    }
    *(s32 *)(arg0 + 0x668) = v;
    *(s32 *)(arg0 + 0x664) = v;
    if (!(v + 5 < count)) {
        s32 w;

        w = count - 6;
        if (last < w) {
            w = last;
        }
        if (!(-1 < w)) {
            w = 0;
        }
        *(s32 *)(arg0 + 0x664) = w;
    }
    widgets = (Obj4E088 **)(arg0 + 0xB0);
    words = (s32 *)(arg0 + 0x260);
    for (i = 0; i < 6; i++) {
        s32 base;
        s32 idx;

        base = *(s32 *)(arg0 + 0x664);
        idx = i + base;
        if (idx < *(s32 *)(arg0 + 0x660)) {
            func_L00_00769E78(words[idx], 0, *(s32 *)(arg0 + 0x240) | 0x14, widgets[i + 1], 1.0f);
            widgets[i + 1]->f58->f24(widgets[i + 1], 4, 0);
        } else {
            widgets[i + 1]->f58->f24(widgets[i + 1], 1, 0);
        }
    }
    func_L00_0071F750(arg0, *(s32 *)(arg0 + 0x668) - *(s32 *)(arg0 + 0x664) + 1, 0);
}
