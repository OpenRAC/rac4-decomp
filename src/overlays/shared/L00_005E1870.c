#include "common.h"
#include "names/level_00.h"

typedef struct {
    u32 id;
    u8 active;
    u8 pad[3];
} SlotFlags;
extern SlotFlags block_nodes[];

// Clear the active byte of the slot indexed by the owner.
void func_L00_005E1870(u8 *owner) {
    block_nodes[*(s16 *)(owner + 0xE)].active = 0;
}
