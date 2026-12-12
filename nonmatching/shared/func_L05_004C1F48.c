/* Not matching yet: BYTES 14/124 (tools/try_func.py func_L05_004C1F48 --diff). Not part of the build. */
extern void func_L00_005DD4A0(void *);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern u8 *D_00222A18;

// Resets the state block, then frees the object unless the indexed entry has a positive count, in which case it enters state 1.
void func_L05_004C1F48(u8 *obj) {
    u8 *p = *(u8 **)(obj + 0xAC);
    s32 off;

    *(f32 *)(p + 0x14) = *(f32 *)(obj + 0x18);
    *(u8 *)(p + 0x18) = 1;
    *(s32 *)(p + 0x10) = 0;
    if (*(s32 *)p == -1 || (off = *(s32 *)p * 0x30, *(s16 *)(D_00222A18 + off + 0x32) <= 0)) {
        func_L00_005DD4A0(obj);
    } else {
        *(s32 *)(p + 0x28) = 0;
        func_L01_00591BD8(obj, 1, -1);
    }
}
