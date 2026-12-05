/* PAL SCES_532.85 near miss.
 * SIZE 256/288. The class tests and the two address forms for the same entity schedule differently.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_0050DA28 nonmatching/pal/l01_dreadzone_station/func_L01_0050DA28.c --diff
 */
typedef int u128 __attribute__((mode(TI)));

extern u8 D_00242440[];
extern void func_004EF038(s32);
extern s32 func_004416B0(u128 *, u128 *, s32, u8 *, s32);
extern void func_004EF188(void);
extern void func_00474368(u8 *object, s32 state, s32 param);

/* Reject a shot when the thing at state+0x320 is a station moby of class 0x2689 or 0x2510. */
s32 func_L01_0050DA28(u8 *object) {
    u8 *state = *(u8 **)(object + 0xAC);
    u8 *other = *(u8 **)(state + 0x320);
    u128 pos;
    u128 aim;
    s32 hit;
    u8 *moby;
    u8 kind;
    s32 special;

    if (other == NULL) {
        return 1;
    }
    pos = *(u128 *)(object + 0x10);
    aim = *(u128 *)(other + 0x10);
    func_004EF038(-1);
    hit = func_004416B0(&pos, &aim, 0, object, 0);
    if (hit != 0) {
        moby = *(u8 **)(D_00242440 + 0x18);
        special = 0;
        if (moby != NULL) {
            kind = moby[0x20];
            if (kind != 0xFE && kind != 0xFD) {
                s16 classId = *(s16 *)(moby + 0xBC);
                if (classId == 0x186D || classId == 0x10A9) {
                    special = 1;
                }
            }
        }
        if (special != 0 && moby[0x20] == 3) {
            func_00474368(moby, 4, -1);
        }
    }
    func_004EF188();
    if (hit == 0) {
        return 1;
    }
    moby = *(u8 **)(D_00242440 + 0x18);
    if (moby == NULL) {
        return 1;
    }
    {
        s16 classId = *(s16 *)(moby + 0xBC);
        if (classId == 0x2689 || classId == 0x2510) {
            return 0;
        }
    }
    return 1;
}
