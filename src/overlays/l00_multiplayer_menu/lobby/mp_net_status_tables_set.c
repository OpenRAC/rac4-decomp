#include "common.h"
#include "names/levels.h"
#include "names/net.h"
/* Ported from rac3-decomp's func_L39_0067ED90 (src/levels/39_multiplayer_menu/L39_0067CE08.c, GPL-3.0), the same code in both games. */

typedef struct { int a, b, c; } T;
extern T D_004D7540[];
extern void net_status_set_tables(int, int, int);
/* Sets the network status tables from entry i of a six-entry table; does nothing for i of 6 or
   more. */
void mp_net_status_tables_set(unsigned int index) {
    if (index < 6) net_status_set_tables(D_004D7540[index].a, D_004D7540[index].b, D_004D7540[index].c);
}
