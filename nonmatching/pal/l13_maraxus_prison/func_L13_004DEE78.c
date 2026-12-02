/* PAL SCES_532.85 near miss.
 * BYTES 5/252. Two words differ. A branch-likely uses the index increment in its delay slot, where retail has a regular branch and nop.
 * Reproduce: python3 tools/check_func.py --version pal func_L13_004DEE78 nonmatching/pal/l13_maraxus_prison/func_L13_004DEE78.c --diff
 */
extern s32 func_004426C8(u8 *, s32, u8 *, f32);
extern void *D_00362DB8[];
extern u8 *D_0023F118[];

// Returns 1 if a D_00362DB8 slot already tracks arg0 at count >= 2, else if the scaled
// range check passes and the actor at D_0023F118 has flag 0x20 and one of seven ids.
s32 func_L13_004DEE78(u8 *arg0) {
    void **slot;
    void *obj;
    s32 i;
    u8 *actor;
    s16 id;
    f32 scaled;

    slot = D_00362DB8;
    obj = *slot;
    i = 0;
    do {
        slot += 1;
        if (obj != NULL && *(void **)((u8 *)obj + 0x2EC) == (void *)arg0 && *(s32 *)((u8 *)obj + 0x2F0) >= 2) {
            return 1;
        }
        i += 1;
        obj = *slot;
    } while (i < 10);
    scaled = *(f32 *)(arg0 + 0x70) * 1.1f;
    if (func_004426C8(arg0 + 0x10, 5, arg0, scaled / *(f32 *)(*(u8 **)(arg0 + 0x24) + 0x24)) == 0) {
        return 0;
    }
    actor = D_0023F118[0];
    if (actor == NULL) {
        return 0;
    }
    if ((*(u16 *)(actor + 0x34) & 0x20) == 0) {
        return 0;
    }
    id = *(s16 *)(actor + 0xBC);
    if (id == 0x1A4E || id == 0x1AA0 || id == 0x1BD3 || id == 0x16BE || id == 0x1BA0 || id == 0xC5D || id == 0x268B) {
        return 1;
    }
    return 0;
}
