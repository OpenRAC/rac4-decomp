#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"
extern char D_00171830[], memcard_dir_name[], D_00171860[], D_00171878[], D_00171898[];
extern char D_001718B8[], D_001718E8[], D_00171908[], D_00171928[];
extern char *libc_strncpy(char *, const char *, u32);
/* Builds the memory card directory and file names from the disc's boot header: copies the
   21-byte title, fills the product code with its region letter and digits, and copies that code
   to the start of each file name. */
void func_00465F38(const u8 *header)
{
    s32 i;
    u8 region;
    libc_strncpy(D_00171830, (const char *)header + 8, 21);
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
    libc_strncpy(D_00171860, memcard_dir_name, 13);
    libc_strncpy(D_00171878, memcard_dir_name, 13);
    libc_strncpy(D_00171898, memcard_dir_name, 13);
    libc_strncpy(D_001718B8, memcard_dir_name, 13);
    libc_strncpy(D_001718B8 + 20, memcard_dir_name, 13);
    libc_strncpy(D_001718E8, memcard_dir_name, 13);
    libc_strncpy(D_00171928, memcard_dir_name, 13);
    libc_strncpy(D_00171908, memcard_dir_name, 13);
}
