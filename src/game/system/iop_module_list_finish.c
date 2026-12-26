#include "common.h"
#include "names/core.h"
#include "names/game.h"
extern int sif_query_total_free_memory_size(void);
extern void func_00460018(void);
extern void (*iop_module_find_finish(int))(void *);
typedef struct { char pad0[8]; int source; int elapsed; int remaining; char pad1[0x144]; unsigned char enabled; char pad2[0xb]; int key; } Entry;
static __inline__ unsigned int address_add(unsigned int offset, unsigned int base) { return offset + base; }
/* Runs the finish callback of every loaded module in a list, last first, and records how much
   free IOP memory each one gives back and how that differs from what its load took. */
/* Executes registered callbacks and measures their elapsed time. */
void iop_module_list_finish(int *list) {
    int i = *list - 1;
    if (i >= 0) {
        int offset = i * 0x168;
        unsigned int interior = address_add(offset + 0x20, (unsigned int)list);
        unsigned int module = address_add(offset + 0x10, (unsigned int)list);
        do {
            int free_before = sif_query_total_free_memory_size();
            void (*finish)(void *) = iop_module_find_finish(((Entry *)(interior - 0x10))->key);
            if (((Entry *)(interior - 0x10))->enabled && finish) {
                finish((void *)module);
                func_00460018();
            }
            module -= 0x168;
            ((Entry *)(interior - 0x10))->elapsed = sif_query_total_free_memory_size() - free_before;
            i--;
            ((Entry *)(interior - 0x10))->remaining = ((Entry *)(interior - 0x10))->source - ((Entry *)(interior - 0x10))->elapsed;
            interior -= 0x168;
        } while (i >= 0);
    }
}
