#include "common.h"
#include "names/levels.h"

typedef struct CallbackVars CallbackVars;
typedef struct {
    char pad[0x14];
    void (*fn)(char *, CallbackVars *);
} CallbackTable;
struct CallbackVars {
    s32 unk0;
    CallbackTable *callbacks;
};

extern s32 func_L00_005BC9B8(void *);
extern void func_L00_00607960(void *);

/* Frees the particle when its timer ends, otherwise calls the callback held in its data block at
   +0x30. */
void particle_update_callback(char *particle) {
    CallbackVars *vars = (CallbackVars *)(particle + 0x30);
    if (vars != NULL) {
        if (func_L00_005BC9B8(particle + 0xA) != 0) {
            func_L00_00607960(particle);
        } else {
            vars->callbacks->fn(particle, vars);
        }
    }
}
