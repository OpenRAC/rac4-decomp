/* PAL SCES_532.85 near miss.
 * SIZE 452/460. The two branch-likely instructions and the division remainder sequences differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L01_004E7850 nonmatching/pal/l01_dreadzone_station/func_L01_004E7850.c --diff
 */
extern s32 D_0021DE40;
extern u8 *D_003660F8[10];
extern char D_002224C8[];
extern char D_00223E58[];
extern char D_0039FCC8[];
extern char D_003B33F0[];

extern void func_00506B70(s32);
extern const char *func_0045E850(s32);
extern s32 func_L00_006A0AF8(s32, u8 *);
extern void func_L01_005DBFA0(s32, s32, s32);
extern s32 func_0011D920(char *, const char *, ...);

// For each occupied D_003660F8 slot, shows either a scaled value or a mm:ss:cc timer.
void func_L01_004E7850(u8 *obj) {
    u8 *vars = *(u8 **)(obj + 0xAC);
    f32 span = 200.0f;
    f32 gate = 0.5f;
    f32 scale = 100.0f;
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_003660F8[i] == NULL) {
            continue;
        }
        func_00506B70(i);
        if ((f32)(D_0021DE40 % 200) / span < gate) {
            func_L00_006A0AF8(0xE0007, (u8 *)func_0045E850(0x3510));
            func_0011D920(D_00223E58, D_002224C8, (s32)(*(f32 *)vars * scale));
            func_L00_006A0AF8(0xE0008, (u8 *)D_00223E58);
        } else {
            u8 *inner = *(u8 **)(vars + 0xC);
            u8 *mid = *(u8 **)(inner + 0xAC);
            s32 ticks = *(s32 *)(mid + 0xAC);
            s32 seconds = ticks / 50;

            func_L01_005DBFA0(0, (s32)func_0045E850(0x255D), ticks);
            func_0011D920(D_0039FCC8, D_003B33F0, seconds / 60, seconds % 60, (ticks % 50) * 2);
            func_L00_006A0AF8(0xE0008, (u8 *)D_0039FCC8);
        }
    }
}
