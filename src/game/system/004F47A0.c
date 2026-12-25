#include "common.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_0013C478(void *m);
extern void func_0013C518(void *dst, void *src, f32 angle);
extern void func_0013C5C0(void *dst, void *src, f32 angle);
extern void func_0013C668(void *dst, void *src, f32 angle);
extern void func_00447BA8(void);

typedef struct {
    u8 pad0[0x78];
    s32 f78;
    u8 pad7C[0x18];
    u8 *f94;
} Type1;

extern u8 D_229BC0[];
extern Type1 D_237000;
extern f32 D_2372F0[];

/* Copies camera position, FOV, and rotated basis vectors from the current D_237000 entry to D_229BC0. */
s32 func_004F47A0(void) {
    f32 mat[4][4];
    u8 *entry;
    f32 *rot;
    s32 ret;

    entry = D_237000.f94 + (D_237000.f78 << 5);
    rot = (f32 *)(entry + 0x10);
    ret = *(u8 *)(entry + 0xC) != 0;
    D_2372F0[0] = rot[3];
    func_00447BA8();
    *(u128 *)D_229BC0 = *(u128 *)entry;
    func_0013C478(mat);
    func_0013C5C0(mat, mat, rot[0]);
    func_0013C668(mat, mat, rot[1]);
    func_0013C518(mat, mat, rot[2]);
    *(f32 *)(D_229BC0 + 0x20) = -mat[2][0];
    *(f32 *)(D_229BC0 + 0x30) = -mat[0][0];
    *(f32 *)(D_229BC0 + 0x40) = mat[1][0];
    *(f32 *)(D_229BC0 + 0x24) = -mat[2][1];
    *(f32 *)(D_229BC0 + 0x34) = -mat[0][1];
    *(f32 *)(D_229BC0 + 0x44) = mat[1][1];
    *(f32 *)(D_229BC0 + 0x28) = -mat[2][2];
    *(f32 *)(D_229BC0 + 0x38) = -mat[0][2];
    *(f32 *)(D_229BC0 + 0x48) = mat[1][2];
    return ret;
}
