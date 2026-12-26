#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern char moby_10a5_glow_colors[], D_00355220[];
extern s32 current_view;
extern s32 func_005D7668(s32);
extern void func_L00_005BC348(void *, s32, s32, s32, f32, f32, f32);
extern f32 func_L00_005BCFE8(f32 a, f32 b);
extern void func_L00_005DE048(void *, s32, void *);
extern f32 func_L00_005E61D0(void);
extern void func_L00_0067A870(void *, void *, void *, s32, s32, f32);
extern void func_L00_0067FD70(void *, void *, s32);
extern s32 func_L00_0067FF38(s32);
extern s32 func_L00_006A91A8(void *);
extern s32 hero_current_weapon_has_ammo(void *player);
typedef struct {
    u8 b[8];
} Blk8;
typedef s32 (*VFn)(void *);
/* For a moby of class 0x10A5 owned by the local camera's player, updates its beam, advances its
   spin angle and draws layered glow sprites at its first joint. */
void moby_10a5_glow_update(void *moby_ptr) {
    u8 *moby;
    u8 *player;
    u8 *pvars;
    u8 *joint_position;
    Blk8 buf;
    u8 joint_position_buf[16];
    s32 st;
    s32 t;
    s32 v;
    f32 zero;
    f32 q;
    f32 r;

    moby = (u8 *)moby_ptr;
    pvars = *(u8 **)(moby + 0xAC);
    if (moby == NULL) {
        return;
    }
    if (*(s16 *)(moby + 0xBC) != 0x10A5) {
        return;
    }
    st = moby[0x20];
    if (st == 0xFE) {
        return;
    }
    if (st == 0xFD) {
        return;
    }
    if (pvars == NULL) {
        return;
    }
    player = *(u8 **)(pvars + 0x54);
    if (player == NULL || player[0x266D] == 0) {
        return;
    }
    if (((VFn)(*(s32 *)(*(s32 *)(player + 0x14) + 0x4C)))(player) != current_view) {
        return;
    }
    buf = *(Blk8 *)moby_10a5_glow_colors;
    if (*(s32 *)(pvars + 0x44) == 0 || player[0x266D] == 0 || !(0.0f < *(f32 *)(player + 0x2E20))) {
        goto done;
    }
    t = *(s32 *)(player + 0x25CC);
    if (t == 0x17) {
        goto done;
    }
    if (t == 0x18) {
        goto done;
    }
    if (t == 0x19) {
        goto done;
    }
    if (t == 0x1A) {
        goto done;
    }
    if (func_005D7668(((VFn)(*(s32 *)(*(s32 *)(player + 0x14) + 0x4C)))(player)) != 0) {
        goto done;
    }
    if (*(s32 *)(pvars + 0x48) != 0) {
        u8 *pos = pvars + 0x10;
        v = func_L00_006A91A8(player);
        func_L00_0067A870(pvars, pos, NULL, 1, v, 1.0f);
    } else {
        u8 *pos = pvars + 0x10;
        v = func_L00_006A91A8(player);
        func_L00_0067A870(pvars, pos, &buf, 1, v, 1.0f);
    }
done:
    if (hero_current_weapon_has_ammo(player) == 0) {
        return;
    }
    v = *(s32 *)(player + 0x2EF0);
    if (v == 0) {
        return;
    }
    if (((((u8 *)v)[0x34] ^ 1) & 1) == 0) {
        return;
    }
    if (*(s16 *)(player + 0x2E34) != 0) {
        return;
    }
    if (moby[0x23] == 0) {
        return;
    }
    joint_position = joint_position_buf;
    func_L00_005DE048(moby, 0, joint_position);
    *(f32 *)(pvars + 0x58) = func_L00_005BCFE8(*(f32 *)(pvars + 0x58), 0.0174532924f);
    if (func_L00_0067FF38(0) != 0) {
        func_L00_0067FD70(joint_position, joint_position, 0);
    }
    zero = 0.0f;
    q = 0.25f;
    func_L00_005BC348(joint_position, 0x39, 0x50505050, 1, q, zero, func_L00_005BCFE8(*(f32 *)(pvars + 0x58) * 2.5f, 0.0f));
    func_L00_005BC348(joint_position, 0x2A, 0x307F2040, 1, q, zero, func_L00_005BCFE8(-*(f32 *)(pvars + 0x58) * 1.5f, 0.0f));
    func_L00_005BC348(joint_position, 0x2C, 0x307F2040, 1, q, zero, func_L00_005BCFE8(*(f32 *)(pvars + 0x58), 0.0f));
    r = 0.180000007f;
    func_L00_005BC348(joint_position, 0x31, 0x30FF7F00, 1, r, zero, *(f32 *)(pvars + 0x58) * 0.5f);
    func_L00_005BC348(joint_position, 0x31, 0x30FF7F, 1, r, zero, *(f32 *)(pvars + 0x58) * -0.5f);
    func_L00_005BC348(joint_position, 0x2F, 0x607F7F7F, 1, 0.0599999987f, zero, func_L00_005E61D0());
}
