/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"

extern s32 D_00165D80[];
extern s32 D_00165E20[];
extern s32 D_00165F00[];
extern s32 D_00165F80[];
extern s32 D_00165F84[];
extern s32 D_00165F88[];

/* Installs the three message tables used to format network status (errors, details, interface
   states), using the built-in table for each null argument. */
void net_status_set_tables(void *error_table, void *detail_table, void *state_table) {
    void **p0;
    void **p1;
    void **p2;

    p0 = (void **)&D_00165F80[0];
    if (error_table == NULL) {
        error_table = D_00165D80;
    }
    *p0 = error_table;
    p1 = (void **)&D_00165F84[0];
    if (detail_table == NULL) {
        detail_table = D_00165E20;
    }
    *p1 = detail_table;
    p2 = (void **)&D_00165F88[0];
    if (state_table == NULL) {
        state_table = D_00165F00;
    }
    *p2 = state_table;
}
