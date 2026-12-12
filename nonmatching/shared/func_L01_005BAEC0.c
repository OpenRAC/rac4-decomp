/* Not matching yet: BYTES 14/164 (tools/try_func.py func_L01_005BAEC0 --diff). Not part of the build. */
typedef int u128 __attribute__((mode(TI)));

extern s32 func_L00_004F7240(void *arg0);
extern void func_L00_00605A50(void *);

/* Initialises an entry: resets its base block, copies a quadword in, stores the parameters and looks up its id. */
void func_L01_005BAEC0(u8 *obj, u128 *src, s32 arg2, f32 x, f32 y)
{
    func_L00_00605A50(obj + 0x10);
    *(s32 *)(obj + 0x34) = arg2;
    *(f32 *)(obj + 0x44) = y;
    *(f32 *)(obj + 0x38) = x * x;
    *(u128 *)(obj + 0x0) = *src;
    *(s32 *)(obj + 0x30) = 0;
    *(s16 *)(obj + 0x3C) = 0;
    *(u128 *)(obj + 0x20) = *(u128 *)(obj + 0x10);
    *(s16 *)(obj + 0x3E) = func_L00_004F7240(obj + 0x10);
    *(s16 *)(obj + 0x42) = -1;
    *(s16 *)(obj + 0x40) = -1;
}
