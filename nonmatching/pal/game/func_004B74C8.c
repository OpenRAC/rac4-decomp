/* Not matching yet. BYTES 26/356 (12 words differ).
 * Differing instruction offsets include 0x24, 0x2C, 0x44, 0x48 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004B74C8 nonmatching/pal/game/func_004B74C8.c --diff
 */
#include "common.h"
#include "pal/record_003099F0.h"

/* PAL reconstruction adapted from the retained 004B65D8 attempt. */
typedef void (*MenuCallback)();

extern s32 D_0021DE98;
extern const char *func_0045E850(s32 id);
extern void func_004A0F28(s32, s32);
extern void func_004B6CE8(s32);
extern void func_004B6D08(s32, const char *, MenuCallback, s32);
extern void func_004B6D60(s32, void (*)(s32), const char *);
extern void func_004B7AF0(s32);
extern void func_004B8180(void);
extern void func_004B8288(void);
extern void func_004B82E0(void);
extern void func_004B8338(void);
extern void func_004B8390(void);
extern void func_004B83E8(void);

void func_004B74C8(s32 menu)
{
    const char *text;
    const u8 *record = (const u8 *)&D_003099F0[menu];
    func_004A0F28(menu, *(const s32 *)(record + 8));
    func_004B6CE8(menu);
    text = func_0045E850(0x2383);
    func_004B6D08(menu, text, func_004B82E0, D_0021DE98 == 0xF ? 0 : (D_0021DE98 != 0x23));
    func_004B6D08(menu, func_0045E850(0x3469), func_004B8180, 1);
    func_004B6D08(menu, func_0045E850(0x31CE), func_004B8390, 1);
    func_004B6D08(menu, func_0045E850(0x1C1), func_004B8288, 1);
    func_004B6D08(menu, func_0045E850(0x139E), func_004B8338, 1);
    func_004B6D08(menu, func_0045E850(0x31CF), func_004B83E8, 1);
    func_004B6D08(menu, func_0045E850(0x362D), func_004B7AF0, 1);
    func_004B6D60(menu, func_004B7AF0, func_0045E850(0x237C));
}
