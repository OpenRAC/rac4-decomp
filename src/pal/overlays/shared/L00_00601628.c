#include "common.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Moby Moby;
struct Moby {
    u8 pad00[0x20];
    s8 state;
    u8 pad21[0x28 - 0x21];
    Moby *next;
    u8 pad2C[0x31 - 0x2C];
    u8 f31;
    u8 pad32[0x34 - 0x32];
    u16 flags;
    u8 pad36[0x50 - 0x36];
    u64 f50;
    u8 pad58[0xA8 - 0x58];
    void (*update)(Moby *);
};

extern s32 D_001170D0[];
extern s32 current_level;
extern Moby *D_00222574;
extern s32 D_00222578;
extern void func_004E8378(const void *packet);
extern void func_L00_006A9E98(void);
extern void func_004FF510(void);
extern void func_004FF548(void);
extern Moby *func_L00_005E62E0(void *);
extern void func_0046F008(void *);
extern void moby_update_pose(void *);
extern void moby_update_bounds(void *);

// 1 when the level number `current_level` is 0 or at least 0x28.
static inline u8 level_out_of_range(void) {
    u8 result = 0;
    if (current_level == 0 || current_level >= 0x28) {
        result = 1;
    }
    return result;
}

// Per-frame update of the moby list D_00222574 (rebuilt by func_L00_005E62E0 from D_00222578):
// first pass calls func_0046F008 and, for mobys with bit 45 of +0x50 set and bit 47 clear (and
// +0x31 nonzero or bit 46 clear), `moby_update_pose`; second pass calls each live moby's +0xA8
// callback (unless flag 2) and `moby_update_bounds` (unless flag 4).
void func_L00_00601628(void) {
    Moby *m;

    func_004E8378(D_001170D0);
    if (!level_out_of_range()) {
        func_L00_006A9E98();
    }
    func_004FF510();
    D_00222574 = func_L00_005E62E0(&D_00222578);
    func_004FF548();
    for (m = D_00222574; m != NULL; m = m->next) {
        if (m->flags & 0x40) {
            continue;
        }
        func_0046F008(m);
        if ((m->f50 & 0xA00000000000ULL) != 0x200000000000ULL) {
            continue;
        }
        if (m->f31 == 0 && (((u8 *)m)[0x55] & 0x40)) {
            continue;
        }
        moby_update_pose(m);
    }
    for (m = D_00222574; m != NULL; m = m->next) {
        if (m->state < 0) {
            continue;
        }
        if (m->update != NULL && !(m->flags & 2)) {
            m->update(m);
        }
        if (!(m->flags & 4)) {
            moby_update_bounds(m);
        }
    }
}
