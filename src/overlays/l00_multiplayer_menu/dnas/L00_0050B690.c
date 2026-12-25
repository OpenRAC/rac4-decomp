/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004CF890 (src/levels/39_multiplayer_menu/L39_004CCE58.c, GPL-3.0), the same code in both games. */
#include "common.h"
#include "dnas.h"
#include "names/levels.h"

/* the library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver_mp_menu(s32, s32, s32, u32);

typedef struct {
    u8 ident[4];
    u16 class_data;
    u8 pad6[10];
    u16 type;
    u16 machine;
    u32 version;
    u32 entry;
    u32 phoff;
    u32 shoff;
    u32 flags;
    u16 ehsize;
    u16 phentsize;
    u16 phnum;
} DnasCheckModuleView;
typedef struct {
    u32 type;
    u32 offset;
} DnasCheckModuleView2;

/* Check the ELF header, IOP module segment and version of elf. Return zero if
 * accepted or -1. */
s32 func_L00_0050B690(u8 *elf) {
    DnasCheckModuleView *header = (DnasCheckModuleView *)elf;
    DnasCheckModuleView2 *program;
    s32 ret = -1;

    DNAS_BEGIN(func_L00_0050B690, 0, func_L00_005336A0);
    program = (DnasCheckModuleView2 *)(elf + header->phoff);
    if (header->class_data == 0x101 && header->machine == 8 && header->phentsize == 0x20 && header->phnum == 2
        && program->type == 0x70000080 && (header->type == 0xFF80 || header->type == 2)) {
        ret = *(u16 *)(elf + program->offset + 0x18) == 0x203 ? 0 : -1;
    } else {
        ret = -1;
    }
    DNAS_END(func_L00_0050B690, 0, func_L00_005336A0);
    return ret;
}
