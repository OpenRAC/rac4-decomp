/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct WebManager WebManager;
struct WebManager {
    char _p0[0x30D0];
    s32 f30D0;
};

s32 func_01F04CEC(s32, s32, s32);

/* Passes an event code and value to the object at 0x30D0 of the manager. */
void func_01EEF814(WebManager *manager, s32 event, s32 value) {
    func_01F04CEC(manager->f30D0, value, event);
}
