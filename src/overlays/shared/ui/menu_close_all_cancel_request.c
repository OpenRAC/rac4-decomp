#include "common.h"
#include "names/levels.h"

extern s8 D_0021EEBF;

/* Clears the flag byte D_0021EEBF. */
void menu_close_all_cancel_request(void) {
    D_0021EEBF = 0;
}
