#include "common.h"
#include "names/net.h"

/* Appends entry `entry` to the list of key node `node`, keeping the head, tail and links. Does
   nothing for a NULL node. */
void rt_append_key_entry(void *node, void *entry) {
    if (node != NULL) {
        *(s32 *)((u8 *)entry + 4) = 0;
        if (*(void **)((u8 *)node + 8) != NULL) {
            void *tail = *(void **)((u8 *)node + 0xC);
            *(void **)entry = tail;
            *(void **)((u8 *)tail + 4) = entry;
        } else {
            *(void **)((u8 *)node + 8) = entry;
            *(void **)entry = NULL;
        }
        *(void **)((u8 *)node + 0xC) = entry;
    }
}
