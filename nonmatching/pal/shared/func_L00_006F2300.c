/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
/* PAL SCES_532.85 near miss.
 * SIZE ours 52 / disc 48. An extra por materializes zero before the 16-byte store. All 14 PAL overlays give
 * the same result and the reset call relocation matches in each.
 * A function table entry at 004B5AE8 on L00 corroborates the function start. The call clears common state,
 * then this wrapper clears the 16-byte field at +0x3A40 and status bytes +0x3A13 and +0x3A11.
 * Run python3 tools/check_func.py --version pal func_L00_006F2300
 * nonmatching/pal/shared/func_L00_006F2300.c --diff.
 */
#include "common.h"

typedef int Quadword __attribute__((mode(TI)));

typedef struct {
    u8 pad00[0x3A11];
    u8 f3A11;
    u8 pad3A12;
    u8 f3A13;
    u8 pad3A14[0x2C];
    Quadword f3A40;
} Type1;

extern void func_L00_006BED98(void *);

/* Call the common reset, then clear the extra bytes and the 16-byte field. */
void func_L00_006F2300(Type1 *obj) {
    func_L00_006BED98(obj);
    obj->f3A40 = 0;
    obj->f3A13 = 0;
    obj->f3A11 = 0;
}
