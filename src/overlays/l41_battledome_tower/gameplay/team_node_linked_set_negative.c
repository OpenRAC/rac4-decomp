#include "common.h"
#include "names/levels.h"
void *team_node_find_by_team();                          /* extern */

/* Looks up a team node with `team_node_find_by_team` and, if it has a linked moby, sets the float at
   +0x1C of that moby's private data to -1.0. */
void team_node_linked_set_negative(void) {
    void *node;
    void *node_vars;
    void *linked;
    void *linked_vars;

    node = team_node_find_by_team();
    if (node != NULL) {
        node_vars = (*(void **)((u8 *)(node) + 0xAC));
        if (node_vars != NULL) {
            linked = (*(void **)((u8 *)(node_vars) + 0x10));
            if (linked != NULL) {
                linked_vars = (*(void **)((u8 *)(linked) + 0xAC));
                if (linked_vars != NULL) {
                    (*(f32 *)((u8 *)(linked_vars) + 0x1C)) = -1.0f;
                }
            }
        }
    }
}
