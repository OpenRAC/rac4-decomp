/* cflags: -O2 -G8 */
#include "dreadzone_station_target.h"
#include "names/pal/game.h"

extern int func_L01_004E6A70(void *);
extern int func_L01_004E6AD8(void *);
extern void func_L00_0061E5D0(void *, int, int);
extern void func_00474368(void *, int, int);
extern void func_004E2EF0(int, int, void *);
extern void moby_set_tint(void *, int, int, int);
extern void func_L01_004E6BF0(void *);

/* Update the object according to its current state. */
void func_L01_004E6990(unsigned char *moby)
{
    int first_time;
    if (func_L01_004E6A70(moby)) return;
    if (func_L01_004E6AD8(moby)) return;
    switch (moby[0x20]) {
    case 2: {
        func_L00_0061E5D0(moby, 17, -1);
        if (func_L01_004E4E50((DreadzoneTarget *)moby)) func_00474368(moby, 3, -1);
    break; }
    case 3: {
        if ((moby[0xbe] ^ 1) & 1) {
            moby[0xbe] |= 1;
            first_time = 1;
        } else first_time = 0;
        if (first_time) {
            func_004E2EF0(0, 0, moby);
            moby_set_tint(moby, 4, 0, 0);
        }
    }
    }
    func_L01_004E6BF0(moby);
}
