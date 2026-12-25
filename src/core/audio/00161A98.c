#include "common.h"
#include "names/core.h"

extern void voice_buffers_reset(void);
extern s32 sceGsSyncVCallback(void (*callback)(void));
extern void func_001617B0(void);

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s32 f10;
} Unk_002173B8;

extern Unk_002173B8 D_00173BB8;

s32 D_0021E070 = 0;

/* Stores the argument into a global table (with a flag), then notifies two subsystems. */
void func_00161A98(s32 arg0) {
    voice_buffers_reset();
    if (arg0 != 0) {
        D_00173BB8.f8 = arg0;
        D_00173BB8.f10 = 1;
    }
    sceGsSyncVCallback(func_001617B0);
    D_0021E070 = 1;
}
