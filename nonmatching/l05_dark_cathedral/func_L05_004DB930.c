/* SIZE ours 12 / disc 20. The getter matches at the entry referenced by
 * the overlay data, 004DB938, eight bytes after the catalogue start.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_L05_004DB930 nonmatching/l05_dark_cathedral/func_L05_004DB930.c --diff
 */
#include "common.h"

u8 *func_L05_004DB930(u8 *object)
{
    return *(u8 **)(object + 0xAC) + 0x458;
}
