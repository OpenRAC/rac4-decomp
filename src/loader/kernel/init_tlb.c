#include "common.h"
#include "names/loader.h"

extern s32 loader_get_memory_size(void);
extern void loader_init_tlb(void);
extern s32 loader_init_tlb_entries(void);

/* Sets up the TLB: the loader's own table on a console with 32 MB, the kernel's otherwise. */
void loader_init_tlb_for_memory(void) {
    if (loader_get_memory_size() == 0x2000000) {
        loader_init_tlb_entries();
    } else {
        loader_init_tlb();
    }
}
