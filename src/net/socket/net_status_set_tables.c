/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 net_status_error_rows[];
extern s32 net_status_detail_rows[];
extern s32 net_status_state_rows[];
extern s32 net_status_error_table[];
extern s32 net_status_detail_table[];
extern s32 net_status_state_table[];

/* Installs the three message tables used to format network status (errors, details, interface
   states), using the built-in table for each null argument. */
void net_status_set_tables(void *error_table, void *detail_table, void *state_table) {
    void **p0;
    void **p1;
    void **p2;

    p0 = (void **)&net_status_error_table[0];
    if (error_table == NULL) {
        error_table = net_status_error_rows;
    }
    *p0 = error_table;
    p1 = (void **)&net_status_detail_table[0];
    if (detail_table == NULL) {
        detail_table = net_status_detail_rows;
    }
    *p1 = detail_table;
    p2 = (void **)&net_status_state_table[0];
    if (state_table == NULL) {
        state_table = net_status_state_rows;
    }
    *p2 = state_table;
}
