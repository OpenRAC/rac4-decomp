#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

extern void nav_build_route_tables(void);
extern u8 *nav_graph;

// When the global object exists, run the setup and set its +0x304C flag.
void nav_graph_build_routes(void) {
    if (nav_graph != 0) {
        nav_build_route_tables();
        *(s32 *)(nav_graph + 0x304C) = 1;
    }
}
