/* C adapted from the rac3 decomp. */
/* rac3 twin: func_0013CD28 */
#include "common.h"

s32 D_21DCB4 = 0;
s32 D_21DCBC = 0;
s32 D_21DCC0 = 0;
extern volatile s32 D_1C1F80[];

extern s32 func_00137DD0(void);
extern s32 func_00159488(s32);
extern void func_00126E20(s32);
extern s32 func_00158C60(s32, s32, void *, s32, long);

/* Reads disc sectors: directly with the CD library when streaming is off, otherwise by queuing
   sound command 0x38. Returns 1 when the read is started, 0 if busy. */
int func_001593C8(int lba, int sectors, void *dest, unsigned char *mode) {
    int payload[4];

    if (D_21DCB4 == 0) {
        return ((s32 (*)(s32, s32, void *, u8 *))func_00137DD0)(lba, sectors, dest, mode);
    }
    if (func_00159488(1) == 1) {
        return 0;
    }
    D_1C1F80[0] = 1;
    D_1C1F80[4] = 0;
    func_00126E20(0);
    payload[0] = lba;
    payload[1] = sectors;
    payload[2] = (int)dest;
    D_21DCBC = 1;
    D_21DCC0 = 0;
    func_00158C60(0x38, 0xC, payload, 0, 0);
    return 1;
}
