#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"
extern char D_001718B0[], memcard_dir_name[], D_001718E0[], D_001718F8[], D_00171918[];
extern char D_00171938[], D_00171968[], D_00171988[], D_001719A8[];
extern char *libc_strncpy(char *, const char *, u32);
/* Builds the memory card directory and file names from the disc's boot header: copies the
   21-byte title, fills the product code with its region letter and digits, and copies that code
   to the start of each file name. */
void func_00466780(const u8 *header)
{
    s32 i;
    u8 region;
    libc_strncpy(D_001718B0, (const char *)header + 8, 21);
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
    libc_strncpy(D_001718E0, memcard_dir_name, 13);
    libc_strncpy(D_001718F8, memcard_dir_name, 13);
    libc_strncpy(D_00171918, memcard_dir_name, 13);
    libc_strncpy(D_00171938, memcard_dir_name, 13);
    libc_strncpy(D_00171938 + 20, memcard_dir_name, 13);
    libc_strncpy(D_00171968, memcard_dir_name, 13);
    libc_strncpy(D_001719A8, memcard_dir_name, 13);
    libc_strncpy(D_00171988, memcard_dir_name, 13);
}
