/* PAL SCES_532.85 near miss.
 * SIZE 164/168. The result of sltu is written directly to the argument register, omitting the result copy.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_004458E8 nonmatching/pal/l41_battledome_tower/func_L41_004458E8.c --diff
 */
#include "common.h"
#include "pal/profile_001721E0.h"

extern s32 D_0036D604[];
extern s32 func_00527668(void *);

/* Reports whether the profile clock and the object's mode still allow an update. */
s32 func_L41_004458E8(u8 *arg0)
{
    s32 result = 1;

    if (D_001721E0.f258 == 0 && D_001721E0.f1C >= 2) {
        s32 mark = (s32)D_001721E0.region20.words.f218;
        s32 other = *(s32 *)((u8 *)&D_001721E0 + 0x7F4);

        if (other < mark - 0xBB8) {
            s32 clock = D_0036D604[0];

            if (clock > 0 && clock + 0x61A8 < mark)
                result = 0;
        }
    }
    if (arg0 != NULL) {
        s32 flag = 0;

        if (*(s32 *)(arg0 + 0x25CC) != 0x9B) {
            s32 *child = *(s32 **)(arg0 + 0x2F28);

            if (child != NULL) {
                s32 bits = child[1] != 0;

                flag = bits;
            }
        }
        if (flag == 0)
            result = 0;
        if (func_00527668(arg0) == 0)
            result = 0;
    }
    return result;
}
