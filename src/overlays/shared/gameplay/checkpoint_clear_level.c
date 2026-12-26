#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

s32 func_005BCAE0(void *, s32, s32);
extern s32 saved_checkpoint[];
extern s32 working_checkpoint[];
#define D_307B30 (D_003294F0[0])
#define D_307B58 (D_00329080[0])

/* Clears both the saved checkpoint and its working copy. */
void checkpoint_clear_level(void) {
    func_005BCAE0(&checkpoint_working_storage, 0, 0x470);
    func_005BCAE0(&D_307B30, 0, 0x470);
}
