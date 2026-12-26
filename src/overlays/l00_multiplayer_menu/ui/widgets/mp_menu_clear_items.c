#include "common.h"
#include "names/levels.h"

// Call method +0x12C of the table at +0x58 with (0, 0).

typedef struct MpMenu MpMenu;

typedef struct MpMenuVtable {
    char _p0[0x12C];
    void (*set_items)(MpMenu *arg0, s32 arg1, s32 arg2);
} MpMenuVtable;

struct MpMenu {
    char _p0[0x58];
    MpMenuVtable *vtable;
};

/* Calls the vtable method at +0x12C with two zero arguments. */
void mp_menu_clear_items(MpMenu *arg0) {
    arg0->vtable->set_items(arg0, 0, 0);
}
