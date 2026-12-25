#include "common.h"
#include "names/levels.h"

extern u8 func_001633D0(void);
extern s32 func_L01_004E7F28(const u8 *object, const u8 *owner);
extern void func_L01_004E97E0(void *arg0, void *arg1);
extern void func_L01_004EFDB0(u8 *arg0);
extern void walker_sink_wreck(void *arg0);
extern s32 func_L01_006B1D68(s32 a0, void *a1, s32 a2, void *a3);
extern u8 D_003AB940[];

/* Per-tick update of a walker: sinks a wreck, fires the legs effect while it is in the state 9
   and then runs the common vehicle step. */
void func_L01_004ECC98(u8 *moby) {
    u8 *vars;
    s32 vehicle;
    s32 v;

    vars = *(u8 **)(moby + 0xAC);
    vehicle = *(s32 *)(vars + 0x2E0);
    if (func_L01_004E7F28(moby, vars)) {
        walker_sink_wreck(*(void **)(vars + 0x2F4));
    }
    if (moby[0x67] == 9) {
        if (*(u8 **)(vars + 0x2F4) != 0) {
            v = func_001633D0();
            if (v == v / 4 * 4) {
                func_L01_004EFDB0(*(u8 **)(vars + 0x2F4));
            } else {
                func_L01_006B1D68(vehicle, moby, 9, D_003AB940);
            }
        } else {
            func_L01_006B1D68(vehicle, moby, 9, D_003AB940);
        }
    }
    func_L01_004E97E0(moby, vars);
}
