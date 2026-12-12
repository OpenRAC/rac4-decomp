/* Not matching yet: BYTES 16/112 (tools/try_func.py func_L41_004463A8 --diff). Not part of the build. */
extern s32 D_002204B0;
extern u8 D_003980C8[];

// Reset the object's state block: clear counters, copy two defaults from the table, set timers and the global value.
void func_L41_004463A8(u8 *arg0) {
    s32 v = D_002204B0;
    u8 *p = *(u8 **)(arg0 + 0xAC);
    u8 *tbl = D_003980C8;

    *(s32 *)(p + 0x0) = 0;
    *(s32 *)(p + 0x4) = 0;
    *(s32 *)(p + 0x8) = *(s32 *)(tbl + 0x50);
    *(s32 *)(p + 0xC) = *(s32 *)(tbl + 0x54);
    p[0x74] = 10;
    *(s32 *)(p + 0x78) = 30;
    *(s32 *)(p + 0x88) = 0;
    *(s32 *)(p + 0x10) = 0;
    *(s32 *)(p + 0x14) = 0;
    *(s32 *)(p + 0x18) = 0;
    *(s32 *)(p + 0x1C) = 0;
    *(s32 *)(p + 0x70) = -1;
    *(s32 *)(p + 0x80) = -1;
    *(s32 *)(p + 0x7C) = 0;
    *(s16 *)(p + 0x76) = 0;
    *(s32 *)(p + 0x84) = 0;
    *(s32 *)(p + 0x8C) = v;
}
