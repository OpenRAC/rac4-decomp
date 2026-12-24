/* Not matching yet: SIZE ours 756 / disc 768 (tools/try_func.py func_L00_006C9EE8 --diff). Not part of the build. */
/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
typedef struct {
    u8 pad0[152];
    float f98;
    u8 pad1[400 - 156];
    u8 sub190[16];
    float f1A0;
    u8 pad2[5172 - 420];
    s16 h1434;
    u8 pad3;
    u8 b1437;
    u8 pad4[5808 - 5176];
    s32 mode;
    u8 pad5[9716 - 5812];
    u8 b25F4;
} HeroStrafeView;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[28];
    s32 cuboid;
    f32 range;
} SwingNodePvars;
typedef struct {
    u8 pad0[16];
    s128 pos;
    u8 pad32[17];
    u8 b49;
    u8 pad50[2];
    u16 h52;
    u8 pad54[50];
    SwingNodePvars *pv;
} SwingNodeMoby;
typedef struct {
    u8 p0[9676];
    s32 state;
} HeroPositionView;
extern f32 func_0038CF00(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern HeroStrafeView D_001A4BE0;
extern f32 func_0038CF00(void *a, void *b);
extern f32 func_005157E0(f32 a, f32 b, f32 c, f32 d, SwingNodeMoby *m, s32 *out);
extern s32 func_00382380(void *v, s32 a, s32 b);
extern s32 func_003D3CB0(void *a, void *b, s32 c, s32 d, s32 e);
typedef struct {
    s32 x0;
    f32 f4;
    s32 x8;
    u8 pad0C[0x1C - 0xC];
    s32 cuboid;
    f32 range;
} SwingNodeAltPvars;
typedef struct {
    u8 p0[16];
    s128 pos;
    u8 p20[17];
    u8 b49;
    u8 p50[2];
    u16 h52;
    u8 p54[50];
    SwingNodeAltPvars *pv;
} SwingNodeAltMoby;
typedef struct {
    u8 p0[0x80];
    s128 v128;
    u8 p90[8];
    f32 f152;
    u8 p9C[0x212 - 0x9C];
    s16 h530;
    u8 p214[0x5EC - 0x214];
    f32 f1516;
    u8 p5F0[0xA24 - 0x5F0];
    SwingNodeAltMoby *target;
    s32 found;
    u8 pA2C[0x1EB8 - 0xA2C];
    s32 xA38;
    u8 pA3C[4];
    f32 fA40;
    f32 fA44;
    u8 pA48[0x25CC - 0xA48];
    s32 mode;
} HeroSwingNodeAltView;
extern HeroPositionView D_001A4C60;
extern SwingNodeAltMoby *D_00244740[];
extern float func_0038CF00(void *, void *);
extern float func_0038CF38(void *, void *);

s32 func_L00_006C9EE8(void) {
    SwingNodeAltMoby *moby;
    SwingNodeAltPvars *pv;
    float best_score, distance, aim_yaw, cone, rise, range, score;
    s32 rejected;
    s128 ray[2];
    SwingNodeAltMoby *best_moby;
    s32 i;

    if ((*(HeroSwingNodeAltView *)&D_001A4BE0).mode == 13) return (*(HeroSwingNodeAltView *)&D_001A4BE0).found;
    (*(HeroSwingNodeAltView *)&D_001A4BE0).found = 0;
    if ((*(HeroSwingNodeAltView *)&D_001A4BE0).h530 != 0) return 0;
    best_score = 100000000.0f;
    best_moby = 0;
    for (i = 0; i < 32; i++) {
        moby = D_00244740[i];
        if (moby == 0) break;
        if (moby->h52 & 1) continue;
        if (!(moby->h52 & 0x1000)) continue;
        pv = moby->pv;
        if (pv->x0 != 0) continue;
        distance = func_0038CF00(&D_001A4C60, &moby->pos);
        if (pv->range != 0.0f && pv->range < distance) continue;
        if (30.0f < distance) continue;
        cone = 0.52359879f;
        rise = -1.0f;
        if (D_001A4C60.state == 1 || D_001A4C60.state == 29) {
            cone = rise = 0.08726646f;
        }
        aim_yaw = (*(HeroSwingNodeAltView *)&D_001A4BE0).f152;
        if ((*(HeroSwingNodeAltView *)&D_001A4BE0).mode == 15) aim_yaw = (*(HeroSwingNodeAltView *)&D_001A4BE0).f1516;
        range = 30.0f;
        if (pv->range != 0.0f) range = pv->range;
        score = func_005157E0(aim_yaw, range, cone, rise, (SwingNodeMoby *)moby, &rejected);
        if (rejected != 0) continue;
        if (func_0038CF38(&(*(HeroSwingNodeAltView *)&D_001A4BE0).v128, &moby->pos) < 4.0f) continue;
        if (moby->b49 == 0) score += 10.0f;
        if (pv->cuboid >= 0 && func_00382380(&(*(HeroSwingNodeAltView *)&D_001A4BE0).v128, pv->cuboid, 0)) continue;
        if (score < best_score) {
            best_score = score;
            best_moby = moby;
        }
    }
    if (best_moby) {
        SwingNodeAltPvars *best_pvars;

        ray[0] = (*(HeroSwingNodeAltView *)&D_001A4BE0).v128;
        (*(HeroSwingNodeAltView *)&D_001A4BE0).target = best_moby;
        ((float *)&ray[0])[2] += 0.5f;
        ray[1] = best_moby->pos;
        best_pvars = best_moby->pv;
        (*(HeroSwingNodeAltView *)&D_001A4BE0).xA38 = best_pvars->x8;
        (*(HeroSwingNodeAltView *)&D_001A4BE0).fA40 = best_pvars->f4;
        (*(HeroSwingNodeAltView *)&D_001A4BE0).fA44 = best_score;
        if (func_003D3CB0(&ray[0], &ray[1], 2, 0, 0) == 0) (*(HeroSwingNodeAltView *)&D_001A4BE0).found = 1;
    }
    return (*(HeroSwingNodeAltView *)&D_001A4BE0).found;
}
