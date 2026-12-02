/* SCES_532.85 near miss.
 * BYTES 24/140 (12 words differ). Retail uses two address forms for the length store and reloads the length
 * for the copy. The compiled relocation offsets shift.
 * The L00 PAL disassembly supplies the length at D_0021DE00, the destination
 * pointer at D_0021DDFC and the direct copy target at 0x0011A370.
 * Reproduce:
 * python3 tools/check_func.py --version pal func_L00_00783430 nonmatching/pal/l00_multiplayer_menu/func_L00_00783430.c --diff
 */
#include "pal/multiplayer_menu.h"

typedef struct {
    u8 pad00[8];
    void *data;
    s32 size;
    s32 status;
} Response;

extern s32 D_0021DE00;
extern void *D_0021DDFC;
extern void *func_0011A370(void *destination, const void *source, u32 size);

void func_L00_00783430(void *unused, const Response *response)
{
    u8 *menu;

    if (response != 0 && response->status == 0) {
        menu = (u8 *)D_00220DD4;
        menu[0x5C] = 1;
        menu[0x5D] = 0;
        if (response->size > 0x10000) {
            D_0021DE00 = 0;
        } else {
            D_0021DE00 = response->size;
            func_0011A370(D_0021DDFC, response->data, response->size);
        }
    } else if (response == 0 || response->status == 2) {
        menu = (u8 *)D_00220DD4;
        menu[0x5D] = 1;
        menu[0x5C] = 0;
    }
}
