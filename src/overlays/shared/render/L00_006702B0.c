#include "common.h"
#include "names/resident_data.h"

extern void func_L00_006735D8(s32);
extern void func_00679408(void);
extern s32 vram_alloc_ptr;

// Run the global-parameter call, then the follow-up.
void func_L00_006702B0(void) {
    func_L00_006735D8(vram_alloc_ptr);
    func_00679408();
}
