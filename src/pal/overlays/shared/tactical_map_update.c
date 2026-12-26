#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct Obj {
    char pad0[0x20];
    u8 f20;
} Obj;

typedef struct PalObjectCallbackNode PalObjectCallbackNode;

extern s32 tactical_map_ready_full;
extern PalObjectCallbackNode *draw_callbacks;
extern s32 tactical_map_init(void);
extern s32 tactical_free_expired_cells(void);
extern void moby_set_state(Obj *o, u8 state, s32 type);
extern void callback_list_append(PalObjectCallbackNode **a, void (*b)(void *), void *c);
extern void func_L01_003CF890(void *);

/* State step: in state 0 waits for `tactical_map_init` then moves to state 1; otherwise prunes the
   list and queues func_L01_003CF890 for this object. */
void tactical_map_update(Obj *o) {
    switch (o->f20) {
    case 0:
        if (tactical_map_ready_full == 0) {
            if (tactical_map_init()) {
                moby_set_state(o, 1, -1);
            }
            break;
        }
    case 1:
        tactical_free_expired_cells();
        callback_list_append(&draw_callbacks, func_L01_003CF890, o);
        break;
    }
}
