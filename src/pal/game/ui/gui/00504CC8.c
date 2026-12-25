#include "common.h"
#include "names/pal/game_data.h"

typedef struct Allocator Allocator;
typedef struct AllocatorMethods {
    void *reserved[3];
    void (*release)(Allocator *allocator, void *allocation);
} AllocatorMethods;
struct Allocator {
    AllocatorMethods *methods;
};
typedef struct Manager {
    void *reserved;
    u8 *state;
} Manager;

extern Manager gui_manager[];
extern Manager *func_00502150(void);
extern void *func_00502218(Manager *manager, s32 service);
extern void func_0015DB98(void *allocation);

static inline Manager *ensureManager(Manager *manager)
{
    if (manager->state)
        return manager;
    return func_00502150();
}

/* Returns every event list of a 48-entry table to the manager's second pool, and frees the table
   itself when bit 0 of arg1 is set. */
void func_00504CC8(void **blocks, u32 flags)
{
    s32 i;
    void **slot;
    Manager *manager;
    Allocator *allocator;

    if (blocks != 0) {
        i = 0;
        if (blocks[0] != 0) {
            slot = blocks;
            manager = gui_manager;
            do {
                Manager *current = ensureManager(manager);
                allocator = func_00502218(current, 2);
                i++;
                allocator->methods->release(allocator, *slot);
                *slot++ = 0;
                if (i >= 48)
                    break;
            } while (*slot != 0);
        }
    }
    if (flags & 1)
        func_0015DB98(blocks);
}
