#include "common.h"
#include "names/levels.h"

// For a class 0x2682 moby: count (pvar+0x4) other when its class matches pvar+0x58 (or any class when -1).

typedef struct ObjectiveTrackerVars {
    char _p0[0x4];
    s32 count;
    char _p8[0x50 - 0x8];
    s32 counts_class;
    char _p54[0x58 - 0x54];
    s32 required_class;
} ObjectiveTrackerVars;

typedef struct Moby {
    char _p0[0x20];
    u8 state;
    char _p21[0xAC - 0x21];
    ObjectiveTrackerVars *vars;
    char _pB0[0xBC - 0xB0];
    s16 class_id;
} Moby;

extern void objective_tracker_init(Moby *arg0);

/* For a class 0x2682 objective tracker that counts this kind of event, adds one when the other
   moby's class matches the pvar class (-1 accepts any). */
void objective_tracker_count_class(Moby *tracker, Moby *other) {
    ObjectiveTrackerVars *vars;
    s32 ok;

    if (tracker->class_id == 0x2682) {
        vars = tracker->vars;
        if (tracker->state == 0) {
            objective_tracker_init(tracker);
        }
        if (vars->counts_class != 0) {
            ok = 1;
            if (vars->required_class != -1) {
                if (other->class_id != vars->required_class) {
                    ok = 0;
                }
            }
            if (ok) {
                vars->count++;
            }
        }
    }
}
