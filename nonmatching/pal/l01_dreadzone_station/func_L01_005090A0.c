/* PAL SCES_532.85 near miss.
 * SIZE 220/224. The candidate folds the row's owner offset into the base and changes the branch when the hit has no entity.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_005090A0 nonmatching/pal/l01_dreadzone_station/func_L01_005090A0.c --diff
 */
extern u8 D_002424C0[];
extern u8 *func_004756A8(u8 *object, u8 *hit, s32 mode);

/* Scale a weapon hit's float when its moby class is one of the four station ids. */
void func_L01_005090A0(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    u8 index = object[0x2C];
    u8 *hit = *(u8 **)(state + 0x2F8);
    u8 *moby;
    s16 classId;

    if (index == 0xFF) {
        hit = NULL;
    } else if (*(u8 **)(D_002424C0 + (index << 6) + 0x3C) == object) {
        hit = func_004756A8(object, hit, 0);
    } else {
        hit = NULL;
    }
    if (hit == NULL) {
        return;
    }
    moby = *(u8 **)(hit + 0x20);
    if (moby == NULL) {
        return;
    }
    classId = *(s16 *)(moby + 0xBC);
    if (classId == 0x1087 || classId == 0x108C) {
        *(f32 *)(hit + 0x2C) *= 0.66f;
    }
    moby = *(u8 **)(hit + 0x20);
    classId = *(s16 *)(moby + 0xBC);
    if (classId == 0x20AB || classId == 0x20E3) {
        *(f32 *)(hit + 0x2C) *= 0.2f;
    }
}
