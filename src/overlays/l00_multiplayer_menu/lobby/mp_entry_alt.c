/* cflags: -G16 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
typedef struct { s32 f0; s32 f4; s32 f8; } Type3;
typedef struct { s32 f0; u16 f4; } Type4;
extern s32 D_171830[];
extern s32 D_00221020[];
extern u8 D_00221028[];
extern s32 D_004BC538[];
extern void func_001579F0();
extern void func_L00_005CB638();
Type3 mp_entry_alt_argv = {0};
s32 mp_entry_alt_argv_built = 0;
/* Builds a three-pointer argument block once and, with a six-byte prefix and more text written
   after it, passes it to func_L00_005CB638 to start another program. */
void mp_entry_alt(void) {
    char second_argument[0x20];
    Type3 args;
    if (mp_entry_alt_argv_built == 0) {
        args.f0 = (s32)D_171830;
        args.f4 = (s32)second_argument;
        args.f8 = (s32)D_00221020;
        mp_entry_alt_argv_built = 1;
        mp_entry_alt_argv = args;
    }
    *(s32 *)second_argument = *(s32 *)D_00221028;
    *(u16 *)(second_argument + 4) = *(u16 *)(D_00221028 + 4);
    func_001579F0(second_argument + 5);
    func_L00_005CB638(D_004BC538, 3, &mp_entry_alt_argv); }
