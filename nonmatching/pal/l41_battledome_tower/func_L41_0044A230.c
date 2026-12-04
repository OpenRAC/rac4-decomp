/* PAL SCES_532.85 near miss.
 * SIZE 256/264. Vector packing differs from the retail quadword store, and the prologue omits a move after sltiu.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0044A230 nonmatching/pal/l41_battledome_tower/func_L41_0044A230.c --diff
 */
typedef int u128 __attribute__((mode(TI)));
typedef union {
    u128 q;
    f32 f[4];
} Quad;

extern s32 *D_002207C0;
extern void func_0053DED0(s32 *, void *, s32);
extern void func_L41_00449DA8(u8 *);
extern void func_00470FD0(u8 *);

/* Apply a kind-0 message: position, height and scale, then update the object. */
void func_L41_0044A230(u8 *arg0, s32 *arg1) {
    s32 ok;
    u8 *extra;
    Quad slot;
    f32 height;
    s32 id;
    f32 scale;
    Quad out;

    ok = 0;
    extra = *(u8 **)(arg0 + 0xAC);
    if (arg1 != 0) {
        ok = *(s32 *)((u8 *)arg1 + 8) == *D_002207C0;
    }
    if ((ok & 0xFF) == 0) {
        return;
    }
    if ((*arg1 & 0xF) != 0) {
        return;
    }
    func_0053DED0(arg1, &slot, 0xC);
    func_0053DED0(arg1, &height, 4);
    func_0053DED0(arg1, &id, 4);
    func_0053DED0(arg1, &scale, 4);
    func_L41_00449DA8(arg0);
    out.f[0] = slot.f[0];
    out.f[1] = slot.f[1];
    out.f[2] = slot.f[2];
    out.f[3] = 0.0f;
    *(u128 *)(arg0 + 0x10) = out.q;
    *(f32 *)(arg0 + 0xF8) = height;
    *(s32 *)extra = id;
    *(f32 *)(extra + 0x18) = scale;
    func_00470FD0(arg0);
}
