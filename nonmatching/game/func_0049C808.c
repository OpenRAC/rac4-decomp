/* Not matching yet: BYTES 49/384 (tools/try_func.py func_0049C808 --diff). Not part of the build. */
extern f32 func_0049B528(void *value, s32 target);
extern void func_0049C988(s32 a, s32 b);
extern s32 func_00505B20(void);
extern u8 D_306FFC[];
extern u8 D_3071A8[];

void func_0049C808(void) {
    s32 i;
    s32 off_a;
    s32 off_b;
    s32 slot;
    u8 *base;
    u8 *p;
    s32 active;
    s32 hit;
    s32 shared;

    i = 0;
    off_a = 0;
    off_b = 0;
    shared = 4;
    slot = func_00505B20();
    base = D_3071A8 + (slot << 9);
    do {
        if (slot == shared) {
            p = D_306FFC + off_a;
        } else {
            p = base + off_b;
        }
        if (*(f32 *)(p + 0x38) != 0.0f || *(u8 *)(p + 0x34) != 0) {
            hit = (func_0049B528(p, 1) != 0.0f);
            active = hit;
            hit = (func_0049B528(p + 0x38, *(u8 *)(p + 0x34)) != 0.0f);
            active = (hit | active) != 0;
            hit = (func_0049B528(p + 0x28, *(u8 *)(p + 0x24)) != 0.0f);
            active = (hit | active) != 0;
            hit = (func_0049B528(p + 0x30, *(u8 *)(p + 0x2C)) != 0.0f);
            if (hit | active) {
                func_0049C988(slot, i);
            }
        }
        i++;
        off_b += 0x3C;
        off_a += 0x3C;
    } while (i < 2);
}
