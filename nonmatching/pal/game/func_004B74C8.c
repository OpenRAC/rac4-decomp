/* PAL SCES_532.85 near miss. SIZE ours 352 / disc 356.
 * The first enabled flag is computed directly in a3, omitting the retail transfer at +0x68 and shifting subsequent instructions by four bytes.
 * Reproduce: python tools/check_func.py --version pal func_004B74C8 nonmatching/pal/game/func_004B74C8.c --diff
 */
#include "common.h"
#include "pal/record_003099F0.h"

extern s32 D_0021DE98;
extern const char *func_0045E850(s32 id);
extern void func_004A01F0(s32, s32);
extern void func_004B5DF8(s32);
extern void func_004B5E18(s32, s32 text, s32 callback, s32 enabled);
extern void func_004B6D60(s32, void (*)(s32), const char *);
extern void func_004B6C00(s32);
extern void func_004B7290(void);
extern void func_004B7398(void);
extern void func_004B73F0(void);
extern void func_004B7448(void);
extern void func_004B74A0(void);
extern void func_004B74F8(void);

void func_004B74C8(s32 menu)
{
    const char *text;
    s32 mode;
    s32 enabled;
    void (*handler)(void);
    u32 record = (u32)D_003099F0;

    record -= 0u - (u32)menu * sizeof(PalRecord003099F0);
    func_004A01F0(menu, *(s32 *)(record + 8));
    func_004B5DF8(menu);
    text = func_0045E850(0x2383);
    handler = func_004B73F0;
    mode = D_0021DE98;
    enabled = 0;
    if (mode != 0xF)
        enabled = mode != 0x23;
    func_004B5E18(menu, (s32)(u32)text, (s32)(u32)handler, enabled);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x3469), (s32)(u32)func_004B7290, 1);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x31CE), (s32)(u32)func_004B74A0, 1);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x1C1), (s32)(u32)func_004B7398, 1);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x139E), (s32)(u32)func_004B7448, 1);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x31CF), (s32)(u32)func_004B74F8, 1);
    func_004B5E18(menu, (s32)(u32)func_0045E850(0x362D), (s32)(u32)func_004B6C00, 1);
    func_004B6D60(menu, func_004B6C00, func_0045E850(0x237C));
}
