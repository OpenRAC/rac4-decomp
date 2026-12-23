/* Not matching yet: BYTES 0/432, kept out of src/ by the build rules (hardcoded_addresses 4) (tools/try_func.py func_004DF2B8 --diff). Not part of the build. */
typedef struct {
    u8 pad0[0x10];
    u8 *base;
    s16 count;
    s16 texture;
    s16 points;
    s16 colors;
    s16 faces;
    s16 pad1E;
} Strip;
typedef struct {
    s16 count;
    u16 flags;
    u8 pad4[0xC];
    Strip strips[1];
} Shell;

extern u32 *D_00221E20;
extern s32 D_001DFCF0[];
extern u8 D_001716E0[];
extern void func_004FE4A0(void);
extern void func_004FE4D8(void);
extern void func_004DFDD8(Strip *, s32, u8 *);
extern void func_004DF848(void);
extern s32 func_004DF8F0(u8 *, u8 *, s32);
extern void func_004DF9E8(s32, u8 *, u8 *, u8 *);
extern void func_004E7990(s32, unsigned long, unsigned long);

/* Draws a gouraud sky shell: culls its strips into the scratchpad, sends every one that is left, then sets the test and frame registers back. */
void func_004DF2B8(Shell *shell) {
    Strip *strips;
    Strip *strip;
    u8 *hidden;
    s32 i;

    if (*(s16 *)shell != 0) {
        strips = shell->strips;
        func_004FE4A0();
        func_004DFDD8(strips, *(s16 *)shell, (u8 *)0x70003F00);
        func_004DF848();
        hidden = (u8 *)0x70003F00;
        strip = strips;
        D_00221E20[0] = 0x30000007;
        D_00221E20[1] = (u32)D_001716E0;
        D_00221E20[2] = 0;
        D_00221E20[3] = 0x50000007;
        D_00221E20 += 4;
        for (i = 0; i < *(s16 *)shell; i++, strip++, hidden++) {
            if (*hidden == 0) {
                u8 *base = strip->base;
                u8 *faces = base + strip->faces;
                u8 *points = base + strip->points;
                u8 *colors = base + strip->colors;
                if (func_004DF8F0(points, (u8 *)0x70000000, strip->count) == 0) {
                    func_004DF9E8(shell->strips[i].texture, faces, colors, (u8 *)0x70000000);
                }
            }
        }
        func_004FE4D8();
        func_004E7990(0x47, 0x3180B, 0);
        {
            s32 *frame = D_001DFCF0;
            func_004E7990(0x4E, ((frame[2] >> 13) | 0x1000000) | 0x100000000L, 0);
        }
    }
}
