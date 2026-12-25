/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004DED48 (src/levels/39_multiplayer_menu/L39_004DEB90.c, GPL-3.0), the same code in both games. */

typedef struct { int count; int *items; } PtrStack;
extern PtrStack *sk_new(int);
extern void ERR_put_error(int, int, int, int, int);
extern int func_L00_005081E0(PtrStack *, int);
/* Stores value at index of an extra data list, creating and padding the list as needed. Returns 1 on
   success. */
int crypto_set_ex_data(PtrStack **list_ptr, int index, int value) {
    int i;
    if (*list_ptr == 0) {
        *list_ptr = sk_new(0);
        if (*list_ptr == 0) {
            ERR_put_error(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    if (index < 0) index = 0;
    for (i = (*list_ptr)->count; i <= index; i++) {
        if (!func_L00_005081E0(*list_ptr, 0)) {
            ERR_put_error(0x26, 0x65, 0x21, 0, 0);
            return 0;
        }
    }
    (*list_ptr)->items[index] = value;
    return 1;
}
