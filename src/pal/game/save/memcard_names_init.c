#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"
extern char boot_executable_path[], memcard_dir_name[], memcard_save_search_pattern[], memcard_icon_sys_path[], str_ratchet_static_ico[];
extern char memcard_game_file_path[], memcard_net_file_path[], memcard_save_file_format[], str_ratchet_patch_bin[];
extern char *libc_strncpy(char *, const char *, u32);
/* Builds the memory card directory and file names from the disc's boot header: copies the
   21-byte title, fills the product code with its region letter and digits, and copies that code
   to the start of each file name. */
void memcard_names_init(const u8 *header)
{
    s32 i;
    u8 region;
    libc_strncpy(boot_executable_path, (const char *)header + 8, 21);
    region = header[0x12];
    if (region == 'E')
        memcard_dir_name[2] = region;
    else if (region == 'P')
        memcard_dir_name[2] = 'I';
    else if (region == 'K')
        memcard_dir_name[2] = region;
    for (i = 3; i < 7; ++i)
        memcard_dir_name[i] = header[i + 0xD];
    for (i = 8; i < 11; ++i)
        memcard_dir_name[i] = header[i + 0xD];
    for (i = 11; i < 13; ++i)
        memcard_dir_name[i] = header[i + 0xE];
    libc_strncpy(memcard_save_search_pattern, memcard_dir_name, 13);
    libc_strncpy(memcard_icon_sys_path, memcard_dir_name, 13);
    libc_strncpy(str_ratchet_static_ico, memcard_dir_name, 13);
    libc_strncpy(memcard_game_file_path, memcard_dir_name, 13);
    libc_strncpy(memcard_game_file_path + 20, memcard_dir_name, 13);
    libc_strncpy(memcard_net_file_path, memcard_dir_name, 13);
    libc_strncpy(str_ratchet_patch_bin, memcard_dir_name, 13);
    libc_strncpy(memcard_save_file_format, memcard_dir_name, 13);
}
