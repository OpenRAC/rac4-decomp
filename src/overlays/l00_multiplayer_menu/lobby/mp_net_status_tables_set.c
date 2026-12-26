#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/net.h"
/* Ported from rac3-decomp's func_L39_0067ED90 (src/levels/39_multiplayer_menu/L39_0067CE08.c, GPL-3.0), the same code in both games. */

typedef struct { int a, b, c; } NetStatusTableSet;
extern NetStatusTableSet mp_net_status_table_sets[];
extern void net_status_set_tables(int, int, int);
/* Sets the network status tables from entry i of a six-entry table; does nothing for i of 6 or
   more. */
void mp_net_status_tables_set(unsigned int index) {
    if (index < 6) net_status_set_tables(mp_net_status_table_sets[index].a, mp_net_status_table_sets[index].b, mp_net_status_table_sets[index].c);
}
