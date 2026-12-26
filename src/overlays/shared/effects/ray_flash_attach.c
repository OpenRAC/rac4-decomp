#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern u8 *func_005869E0(s32, s32);
extern void func_00587A98(u8 *, s32, u8 *);
extern void func_00591BD8(u8 *, s32, s32);
extern void func_00587930(u8 *, s32, u128 *);
extern void func_00596470(u128 *, u8 *);

/* Spawns a ray flash effect of class 0x200F that follows the given joints of the owner, with the
   given size relative to the owner scale. Returns 1, or 0 without a free moby or an owner. */
s32 ray_flash_attach(u8 *owner, s32 position_joint, s32 rotation_joint, s32 flags, f32 scale) {
    u128 mtx[4];
    u8 pos[0x10];
    u8 *moby = func_005869E0(0x200F, 0x10);
    u8 *vars;
    u8 *attachment;
    u8 *parent;
    f32 size_ratio;
    u128 *rows;

    if (moby == NULL) {
        return 0;
    }
    if (owner == NULL) {
        return 0;
    }
    vars = *(u8 **)(moby + 0xAC);
    if (flags & 8) {
        vars[0xA] = 1;
    } else {
        vars[0xA] = 0;
    }
    func_00587A98(owner, vars[8], pos);
    attachment = *(u8 **)(moby + 0xAC);
    *(u8 **)(moby + 0xB8) = owner;
    moby[0x30] = 0xFF;
    *(s16 *)(moby + 0x32) = 0xFF;
    attachment[8] = position_joint;
    parent = *(u8 **)(moby + 0xB8);
    if (parent != NULL && parent[0x20] != 0xFE && parent[0x20] != 0xFD) {
        size_ratio = *(f32 *)(parent + 0x70) / *(f32 *)(*(u8 **)(parent + 0x24) + 0x24);
    } else {
        size_ratio = 1.0f;
    }
    *(f32 *)(moby + 0x70) = scale * size_ratio * 0.4f;
    *(s32 *)(attachment + 0) = flags;
    func_00591BD8(moby, 0, -1);
    *(s16 *)(attachment + 4) = 0x2D;
    vars[9] = rotation_joint;
    func_00587930(*(u8 **)(moby + 0xB8), (s8)rotation_joint, mtx);
    func_00596470(mtx, moby + 0xF0);
    rows = (u128 *)(moby + 0xC0);
    rows[0] = mtx[0];
    rows[1] = mtx[1];
    rows[2] = mtx[2];
    return 1;
}
