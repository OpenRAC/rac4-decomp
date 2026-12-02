#include "pal/menu_session.h"
/* Ported from rac3-decomp's func_L39_004CBE68 (src/levels/39_multiplayer_menu/L39_004CA568.c, GPL-3.0), the same code in both games. */

void func_L00_00507C68(PalMenuSessionOwner *a0, PalMenuSession *a1)
{
    PalMenuSession *next = a1->fC8;
    PalMenuSession *prev;
    if (next != 0 && (prev = a1->fC4) != 0) {
        if (next == (PalMenuSession *)&a0->f2C) {
            if (prev == (PalMenuSession *)&a0->f28) {
                a0->f28 = 0;
                a0->f2C = 0;
            } else {
                a0->f2C = prev;
                a1->fC4->fC8 = next;
            }
        } else if (prev == (PalMenuSession *)&a0->f28) {
            a0->f28 = next;
            a1->fC8->fC4 = prev;
        } else {
            next->fC4 = prev;
            a1->fC4->fC8 = a1->fC8;
        }
        a1->fC8 = 0;
        a1->fC4 = 0;
    }
}
