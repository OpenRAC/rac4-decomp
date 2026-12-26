/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division @divpad */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} MobyClass;
typedef struct {
    u8 pad0[0x4B4];
    s32 fuse_frames;
} TrooperVars;
typedef struct {
    u8 pad0[0x24];
    MobyClass *class_data;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    TrooperVars *pVar;
} Moby;
extern s32 func_L01_0055D148(s32 *);
extern void func_L01_005AC748(Moby *, s32, void *, s32, s32, s32, f32);
extern f32 func_L01_005949D8(f32, f32, f32);
extern void trooper_detonate_action(void);

/* Action handler for the self-destruct fuse: after 45 frames starts the action that detonates,
   swelling the moby over the last 20. */
s32 trooper_fuse_action(Moby *moby, s32 event) {
    TrooperVars *pvars = moby->pVar;
    switch (event) {
    case 0:
        pvars->fuse_frames = 45;
        break;
    case 2:
        break;
    case 1:
        if (func_L01_0055D148(&pvars->fuse_frames)) {
            func_L01_005AC748(moby, 4, trooper_detonate_action, 0, 0, 0, 0.0f);
        }
        if (pvars->fuse_frames < 20) {
            f32 time_left = pvars->fuse_frames;
            time_left = time_left / 20.0f;
            moby->scale = moby->class_data->scale * func_L01_005949D8(1.0f, 1.5f, 1.0f - time_left);
        }
        break;
    }
    return 1;
}
