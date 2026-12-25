#include "common.h"

extern s32 D_0022339C;

void func_L00_006AA5F8();                             /* extern */
void func_L00_006AA710();                             /* extern */
void func_L00_006AA828();                             /* extern */
void func_L00_006AA940();                             /* extern */
void func_L00_006AAA58();                             /* extern */
void func_L00_006AABA8();                              /* extern */
extern s32 D_002233A0;

/* Resets D_002233A0 and D_0022339C to -1, then calls six setup routines, five of them with the
   ids 2 to 6. */
void func_L00_006AA088(void) {
    D_002233A0 = -1;
    D_0022339C = -1;
    func_L00_006AABA8();
    func_L00_006AA5F8(2);
    func_L00_006AA710(3);
    func_L00_006AA828(4);
    func_L00_006AA940(5);
    func_L00_006AAA58(6);
}
