/* cflags: -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * SIZE 184/192. The loop matches. The profile base is formed in its saved register, omitting the copy in the branch delay slot and the pre-loop nop.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_00764088 nonmatching/pal/l00_multiplayer_menu/func_L00_00764088.c --diff
 */

typedef struct Profile {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x250 - 0xC];
    u8 f250;
    u8 pad251[0x258 - 0x251];
    s32 f258;
    u8 pad25C[0x644 - 0x25C];
    s32 f644[10];
    u8 pad66C[0x7F8 - 0x66C];
    u8 f7F8;
} Profile;

extern u8 *D_0021E070;
extern Profile D_001721E0;
extern s32 D_0021DC58;
extern void func_01E9E270(s32, s32, s32, s32, s32, void *);

/* While the session pointer is live and byte +0x250 is set, retire pending f644 slots 1..9. */
void func_L00_00764088(void) {
    u8 buf[0x18];
    Profile *profile;
    s32 *slot;
    s32 i;

    if (D_0021E070 == 0) {
        return;
    }
    profile = &D_001721E0;
    if (profile->f250 == 0) {
        return;
    }
    slot = &profile->f644[1];
    for (i = 1; i < 10; i++, slot++) {
        if (*slot != -1) {
            *(s32 *)buf = i;
            buf[5] = 0;
            buf[4] = 0;
            buf[6] = *((u8 *)slot + 0x28);
            if (profile->f258 == 0) {
                func_01E9E270(profile->f7F8 | 0x50, profile->f8, *slot, D_0021DC58, 0x20, buf);
            }
            *slot = -1;
        }
    }
}
