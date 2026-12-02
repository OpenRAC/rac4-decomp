/* PAL SCES_532.85 near miss.
 * BYTES 48/144. The kind 0xF branch uses the size load in its delay slot, shifting 19 words. The file-local PAL literal initializers still need verification.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004E2468 nonmatching/pal/l01_dreadzone_station/func_L01_004E2468.c --diff
 */
s32 D_00222460 = 0;
s32 D_00222468[2] = {0, 0};

extern u8 D_00223E38[];
extern u8 D_003AB7A0[];

// Selects a level record by kind and writes its byte size: 0xD, 0xE, 0xF or 0x14.
s32 func_L01_004E2468(s32 arg0, s32 kind, s32 *size) {
    switch (kind) {
    case 0xE:
        *size = 0x1C;
        return (s32)D_003AB7A0;
    case 0xD:
        *size = 4;
        return (s32)&D_00222460;
    case 0xF:
        *size = 0x10;
        return (s32)D_00223E38;
    case 0x14:
        *size = 8;
        return (s32)D_00222468;
    default:
        return 0;
    }
}
