/* Not matching yet: BYTES 10/268 (tools/try_func.py func_L01_0043A498 --diff). Not part of the build. */
/* cflags: -ffast-math */
typedef int u128 __attribute__((mode(TI)));

#define MIN(a, b) ((a) < (b) ? (a) : (b))

extern f32 D_00222BFC;
extern u8 *D_00222C18;
extern void func_L00_005E7538(void *, s32, f32);
extern void func_L01_0056E200(void *arg0, void *arg1, void *arg2);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A8A28(u8 *obj);

/* Reset the linked actor, clamp its saved height, then pick state 7 or 1. */
void func_L01_0043A498(u8 *object)
{
    u8 *linked = *(u8 **)(object + 0xAC);
    u8 *list;
    s32 i;

    *(u128 *)(linked + 0x4C0) = *(u128 *)(object + 0x10);
    func_L00_005E7538(object, 0, 0.0f);
    func_L01_005A8A28(object);
    *(s32 *)(linked + 0x33C) = 3;
    *(s32 *)(linked + 0x334) = 0;
    if (*(f32 *)(linked + 0x2C8) == 0.0f) {
        f32 offset;
        f32 f;

        /* The do/while keeps the constant ahead of the field load, as in retail. */
        do {
            offset = 10.0f;
        } while (0);
        f = *(f32 *)(object + 0x18) - offset;
        *(f32 *)(linked + 0x2C8) = MIN(D_00222BFC, f);
    }
    i = 0;
    list = linked + 0x484;
    for (; i < 6; i++) {
        if (list[i] == 0xA) {
            func_L01_0056E200((*(s32 *)(linked + 0x80) * 0x30 + 0x20) + D_00222C18, linked + 0x4D0, 0);
            func_L01_00591BD8(object, 7, -1);
            return;
        }
    }
    func_L01_00591BD8(object, 1, -1);
}
