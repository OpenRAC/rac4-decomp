/* cflags: -O2 -G0 -Wa,-G0 -fno-expensive-optimizations -fno-regmove -mno-split-addresses */
/* PAL SCES_532.85 near miss.
 * BYTES 9/108 (9 words differ). Only temporary register allocation differs. All five relocations match.
 * Clears the menu word and either copies the counted buffer or stores a default count of 8. The earlier PAL
 * archive built at 104 bytes. The mapped US draft differs by 23 out of 108 bytes. Scalar globals and the file
 * flags recover the source reread and the byte mask in the copy call's delay slot.
 * Run python3 tools/check_func.py --version pal func_L00_007367A8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_007367A8.c --diff.
 */
#include "common.h"
extern s32 D_0021DE98;
extern u8 *D_0021DC04;
extern u8 *D_0021DC08;
extern void *func_0011A370(void *dst, const void *src, unsigned int len);

/* Clear the menu word at +0x28, then copy a counted string or store 8. */
void func_L00_007367A8(u8 *obj)
{
    *(s32 *)(obj + 0x28) = 0;
    if (D_0021DE98 == 0 && D_0021DC04 != 0) {
        unsigned count = *D_0021DC08;
        obj[0x2C] = (u8)count;
        count &= 0xFF;
        func_0011A370(obj + 0x2D, D_0021DC04, count);
    } else {
        obj[0x2C] = 8;
    }
}
