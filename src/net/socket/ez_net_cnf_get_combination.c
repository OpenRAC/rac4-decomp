/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct { char _p[200]; } E_c8;
typedef struct { s32 n; char _p4[0x2C]; E_c8 items[1]; } CombinationList;
extern void kprintf(char *, ...);
extern char net_config_log_prefix_format[];
extern char str_ez_net_cnf_get_combination[];
extern char str_p_list_is_empty[];
extern char str_invalid_combination_number[];
/* Returns the entry at the one-based index in the combination list, or null with a log message
   when the list is empty or the index is out of range. */
E_c8 *ez_net_cnf_get_combination(CombinationList *list, s32 index) {
    if (list == 0 || list->n == 0) {
        kprintf(net_config_log_prefix_format, str_ez_net_cnf_get_combination);
        kprintf(str_p_list_is_empty);
        return 0;
    }
    if (index <= 0 || list->n < index) {
        kprintf(net_config_log_prefix_format, str_ez_net_cnf_get_combination);
        kprintf(str_invalid_combination_number, index);
        return 0;
    }
    return &list->items[index - 1];
}
