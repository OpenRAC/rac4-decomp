/* cflags: -G16 */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"
typedef struct { s32 f0; s32 f4; s32 f8; } BootArguments;
typedef struct { s32 f0; u16 f4; } Type4;
extern s32 boot_executable_path_short[];
extern s32 str_gooey_2[];
extern u8 str_bopt_3[];
extern s32 str_cdrom0_netgui_ntgui_elf_1[];
extern void boot_options_pack();
extern void func_L00_005CB638();
BootArguments mp_entry_alt_argv = {0};
s32 mp_entry_alt_argv_built = 0;
/* Builds a three-pointer argument block once and, with a six-byte prefix and more text written
   after it, passes it to func_L00_005CB638 to start another program. */
void mp_entry_alt(void) {
    char second_argument[0x20];
    BootArguments args;
    if (mp_entry_alt_argv_built == 0) {
        args.f0 = (s32)boot_executable_path_short;
        args.f4 = (s32)second_argument;
        args.f8 = (s32)str_gooey_2;
        mp_entry_alt_argv_built = 1;
        mp_entry_alt_argv = args;
    }
    *(s32 *)second_argument = *(s32 *)str_bopt_3;
    *(u16 *)(second_argument + 4) = *(u16 *)(str_bopt_3 + 4);
    boot_options_pack(second_argument + 5);
    func_L00_005CB638(str_cdrom0_netgui_ntgui_elf_1, 3, &mp_entry_alt_argv); }
