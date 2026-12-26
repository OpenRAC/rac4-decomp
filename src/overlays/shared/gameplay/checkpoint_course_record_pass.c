#include "common.h"
#include "names/levels.h"

extern s32 checkpoint_is_required(s32);

// Bump the linked object's +0x89 counter and drop its +0x88 counter when the call succeeds.
void checkpoint_course_record_pass(void *arg0, s32 arg1) {
    u8 *linked = *(u8 **)((u8 *)arg0 + 0xAC);
    *(u8 *)(linked + 0x89) = (u8)(*(u8 *)(linked + 0x89) + 1);
    if (checkpoint_is_required(arg1) != 0) {
        *(u8 *)(linked + 0x88) = (u8)(*(u8 *)(linked + 0x88) - 1);
    }
}
