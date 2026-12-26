#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef unsigned int u128 __attribute__((mode(TI)));
struct TraceResult {
    char pad0[0x18];
    unsigned char *hit_moby;
    char pad1C[4];
    u128 hit_position;
};
extern struct TraceResult trace_result;
extern void missile_update_target_point(unsigned char *unused, unsigned char *object);
extern void missile_explode(unsigned char *a, unsigned char *b, u128 v);

static inline unsigned char *root_of(unsigned char *p) {
    while (*(unsigned char **)(p + 0xB8) != 0) {
        p = *(unsigned char **)(p + 0xB8);
    }
    return p;
}

/* Explodes a missile on the traced hit, at the hit moby's aim point or the hit position. Returns
   0 without exploding when the hit moby shares the launcher's root parent. */
int missile_hit_impact(unsigned char *missile, unsigned char *vars) {
    if (trace_result.hit_moby != 0) {
        unsigned char *launcher = *(unsigned char **)(vars + 0x58);
        if (launcher != 0 && root_of(launcher) == root_of(trace_result.hit_moby)) {
            return 0;
        }
        *(unsigned char **)(vars + 0x3C) = trace_result.hit_moby;
        missile_update_target_point(missile, vars);
        *(u128 *)(missile + 0x10) = *(u128 *)(vars + 0x90);
    } else {
        *(u128 *)(missile + 0x10) = trace_result.hit_position;
    }
    missile_explode(missile, vars, *(u128 *)(missile + 0x10));
    *(float *)(vars + 0x14) = *(float *)(vars + 0x38);
    return 1;
}
