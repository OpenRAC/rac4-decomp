#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Descriptor {
    u32 unknown0;
    s32 limit;
} Descriptor;
extern u32 iop_boot_module_list[];
extern const char str_sio2_man[];
extern const char str_multitap_manager[];
extern const char str_mcman[];
extern const char str_mcserv[];
extern const char str_padman[];
extern const char str_sound_device_library[];
extern const char str_989snd_library[];
extern const char str_astrm[];
extern const char str_loading_core_modules[];
extern void iop_module_lists_init(u32 *registry, s32 count);
extern void iop_module_list_add(u32 *registry, const char *name, void *owner,
                          Descriptor *descriptor, u32 cost, u32 bytes,
                          const void *data, s32 id);
extern void iop_module_lists_load(u32 *registry, s32 count, const char *label);

/* Builds the first module list from the archive at `owner` (eight entries, each with an id and
   an IOP size estimate) and loads it. */
void iop_boot_modules_load(u8 *archive)
{
    u32 *list = iop_boot_module_list;

    iop_module_lists_init(list, 1);
    iop_module_list_add(list, str_sio2_man, archive, (Descriptor *)(archive + 8),
                  0x1A00, 0, 0, 1);
    iop_module_list_add(list, str_multitap_manager, archive, (Descriptor *)(archive + 0x28),
                  0x3100, 0, 0, 2);
    iop_module_list_add(list, str_mcman, archive, (Descriptor *)(archive + 0x10),
                  0x27500, 0, 0, 3);
    iop_module_list_add(list, str_mcserv, archive, (Descriptor *)(archive + 0x18),
                  0x4800, 0, 0, 4);
    iop_module_list_add(list, str_padman, archive, (Descriptor *)(archive + 0x20),
                  0x1C200, 0, 0, 5);
    iop_module_list_add(list, str_sound_device_library, archive, (Descriptor *)(archive + 0x30),
                  0x5E00, 0, 0, 6);
    iop_module_list_add(list, str_989snd_library, archive, (Descriptor *)(archive + 0x38),
                  0x2B200, 0, 0, 7);
    iop_module_list_add(list, str_astrm, archive, (Descriptor *)(archive + 0xC0),
                  0x1400, 0, 0, 9);
    iop_module_lists_load(list, 1, str_loading_core_modules);
}
