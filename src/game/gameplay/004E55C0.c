#include "common.h"
#include "names/game_data.h"
typedef struct {
    char p0[32];
    u8 state;
    char p21[19];
    u16 mode_bits;
    char p36[134];
    s16 class_id;
    char pBE[66];
} Moby;
extern Moby *moby_list_start;

/* Sets bit128 on eligible records until the byte sentinel. */
void func_004E55C0(s32 enabled)
{
    Moby *p = moby_list_start;
    while (p->state != 255) {
        if (!(p->state & 128) && (p->class_id == 0x183A || p->class_id == 0x183C)) {
            if (enabled)
                p->mode_bits |= 128;
            else
                p->mode_bits &= 0xFF7F;
        }
        p++;
    }
}
