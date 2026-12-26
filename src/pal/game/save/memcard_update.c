/* PAL version of func_00466310: state 4 also writes the localized title over the one in the save icon header. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

/* The memory-card save/load state machine: checks both cards, reads the directory, creates, loads,
 * saves and deletes files. The same engine routine as OpenRAC/rac3-decomp src/frontbin/39C410.c and
 * OpenRAC/rac2-decomp src/game/00298F00.c (both used as reference), with eight more states (32-39)
 * for two extra files. Every error path repeats its reset stores; the compiler shares them. */
typedef struct {
    u8 pad[0x64C]; s32 f64C; u8 pad650[0x10]; s32 f660, f664;
} CardAssetSource;

extern CardAssetSource disc_file_table_pal;
extern s32 *save_data_work_buffer[];
extern u8 save_common_sections[], save_repeated_sections[];
extern s32 save_block_size(void *);
extern void func_004694B0(void);
extern void disc_read_wait_ntsc(s32);
extern u32 disc_read_blocking(s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    s32 port;  s32 slot;  s32 card_type;  s32 free_kb;
    s32 card_status;   s32 formatted;   s16 save_slot;   s16 f1A;   s32 f1C;
    s32 f20, file_size, bad_sections, common_size, repeated_size, f34;
    u8 pad38[0x1C]; s32 f54; u8 pad58[0x1C]; s32 f74;
    u8 pad78[0x1C]; s32 f94; u8 pad98[0x3C];
} CardSlot;

typedef struct {
    CardSlot c[2];
    s32 operation, status, unused1B0, slot, slotVariant, pending, descriptor;
    s32 state, step, queued_state, queued_port, error, errorSlot, transferBuffer;
    s32 transferLength, unused1E4, pollSlot, pollTicks, blocks;
} CardJob;

typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } CardFileEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } SaveChunk;
typedef struct { u8 pad[0x20]; u8 flags; } SaveMetadata;
extern CardJob memcard_state_pal;
extern SaveMetadata player_progress;
extern CardFileEntry memcard_dir_entries[];
extern u8 memcard_first_dir_entry_name[];
extern char str_net_bin[], str_ratchet_patch_bin[];
extern char memcard_dir_name[], memcard_save_search_pattern[], memcard_icon_sys_path[], str_icon_sys[], str_ratchet_static_ico[], str_static_ico[], memcard_game_file_path[];
extern char D_0017194D[], memcard_net_file_path[], str_patch_bin[], memcard_save_file_format[];
extern u32 current_level;
extern char str_save[], str_bin[], memcard_save_path_format[], str_bascus_97199_ratchet_save_bin[], str_besces_50916_ratchet_save_bin[], str_biscps_15037_ratchet_save_bin[];
extern char str_bascus_97268_ratchet_save_bin[], str_besces_51607_ratchet_save_bin[], str_biscps_15056_ratchet_save_bin[], str_bascka_20011_ratchet_save_bin[];
extern s32 save_common_write_sections[];
typedef struct { u8 pad[0xE4]; s16 title[1]; } SaveIcon;
extern s16 D_002069D4[];
extern s16 D_003D8330[];
extern u8 save_common_section_buffer[], save_loaded_section_buffer[], save_repeated_section_buffer[];
extern s32 mc_sync(s32, s32 *, s32 *);
extern s32 mc_get_info(s32, s32, s32 *, s32 *, s32 *);
extern s32 mc_format(s32, s32);
extern s32 mc_unformat(s32, s32);
extern s32 mc_get_dir(s32, s32, char *, s32, s32, void *);
extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(u8 *, char *);
extern s32 libc_strncmp(u8 *, char *, s32);
extern void libc_strcpy(void *, const char *);
extern s32 libc_sprintf(void *, const char *, ...);
extern s32 mc_open(s32, s32, char *, s32);
extern s32 mc_read(s32, void *, s32);
extern s32 mc_write(s32, void *, s32);
extern s32 mc_close(s32);
extern s32 mc_mkdir(s32, s32, char *);
extern s32 mc_delete(s32, s32, char *);
extern s32 mc_seek(s32, s32, s32);
extern s32 save_section_pack_ntsc(void *, s32, void *);
extern s32 save_checksum_ok(void *);
extern void save_slot_summary_load_ntsc(void *, s32, s32);
extern s32 save_section_unpack();

void memcard_update(void) {
    s32 name_buffer[5];
    char path[0x40];
    s32 t;

    if (memcard_state_pal.pending != 0) {
        memcard_state_pal.pending = mc_sync(1, &memcard_state_pal.operation, &memcard_state_pal.status) == 0;
        return;
    }
    memcard_state_pal.pending = 1;
    switch (memcard_state_pal.state) {
        case 0:
            if ((u32)memcard_state_pal.pollSlot >= 2) memcard_state_pal.pollSlot = 0;
            if (mc_get_info(memcard_state_pal.c[memcard_state_pal.pollSlot].port, memcard_state_pal.c[memcard_state_pal.pollSlot].slot, &memcard_state_pal.c[memcard_state_pal.pollSlot].card_type, &memcard_state_pal.c[memcard_state_pal.pollSlot].free_kb, &memcard_state_pal.c[memcard_state_pal.pollSlot].formatted) == 0) memcard_state_pal.state = 1;
            break;
        case 1:
            if (memcard_state_pal.status != 0) {
                memcard_state_pal.c[memcard_state_pal.pollSlot].save_slot = -4;
                memcard_state_pal.c[memcard_state_pal.pollSlot].card_status = memcard_state_pal.status;
                memcard_state_pal.c[memcard_state_pal.pollSlot].bad_sections = -1;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f20 = 0;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f34 = -1;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f54 = -1;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f74 = -1;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f94 = -1;
                memcard_state_pal.c[memcard_state_pal.pollSlot].f1C = 0;
            }
            memcard_state_pal.pollSlot++;
            if (memcard_state_pal.queued_port < memcard_state_pal.pollSlot && memcard_state_pal.queued_state >= 0) {
                memcard_state_pal.state = 2;
                if (memcard_state_pal.queued_port >= 0) {
                    if (memcard_state_pal.c[memcard_state_pal.queued_port].card_status == 0 || memcard_state_pal.queued_state == 0x18) {
                        memcard_state_pal.slot = memcard_state_pal.queued_port;
                        memcard_state_pal.state = memcard_state_pal.queued_state;
                        memcard_state_pal.error = 0;
                    } else {
                        memcard_state_pal.error = 0x271A;
                    }
                } else {
                    memcard_state_pal.error = 0x271A;
                }
                memcard_state_pal.queued_state = -1;
                memcard_state_pal.queued_port = -1;
            } else {
                if (memcard_state_pal.pollSlot < 2) memcard_state_pal.state = 0; else memcard_state_pal.state = 2;
                memcard_state_pal.pending = 0;
            }
            break;
        case 2:
            memcard_state_pal.pollTicks++;
            if (memcard_state_pal.queued_state >= 0 || memcard_state_pal.pollTicks > 10) {
                memcard_state_pal.pollTicks = 0;
                memcard_state_pal.pollSlot = 0;
                memcard_state_pal.state = 0;
            }
            memcard_state_pal.pending = 0;
            break;
        case 3:
            if (memcard_state_pal.c[memcard_state_pal.slot].formatted == 0) {
                if (mc_format(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot) == 0) memcard_state_pal.state = 4;
            } else {
                memcard_state_pal.pending = 0;
                memcard_state_pal.state = 2;
            }
            break;
        case 4:
            if (memcard_state_pal.status != 0) {
                memcard_state_pal.error = 1;
                memcard_state_pal.errorSlot = memcard_state_pal.slot;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.state = 0;
            memcard_state_pal.slot = 0;
            memcard_state_pal.pending = 0;
            break;
        case 5:
            if (memcard_state_pal.c[memcard_state_pal.slot].formatted == 0) {
                if (mc_unformat(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot) == 0) memcard_state_pal.state = 6;
            } else {
                memcard_state_pal.pending = 0;
                memcard_state_pal.state = 2;
            }
            break;
        case 6:
            if (memcard_state_pal.status != 0) {
                memcard_state_pal.error = 2;
                memcard_state_pal.errorSlot = memcard_state_pal.slot;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.state = 0;
            memcard_state_pal.slot = 0;
            memcard_state_pal.pending = 0;
            break;
        case 7:
            if (mc_get_dir(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_save_search_pattern, 0, 0xD, memcard_dir_entries) == 0) {
                memcard_state_pal.step = 0;
                memcard_state_pal.state = 8;
            }
            break;
        case 8:
            switch (memcard_state_pal.step) {
                case 0:
                    if (memcard_state_pal.status > 0) {
                        s32 i, total, fa, fb, fc, fd, n, total2, blocks;
                        fa = 0;
                        libc_memset(name_buffer, 0, sizeof(name_buffer));
                        fb = 0;
                        fc = 0;
                        fd = 0;
                        i = 0;
                        total = 0;
                        for (; i < memcard_state_pal.status; i++) {
                            CardFileEntry *de = &memcard_dir_entries[i];
                            blocks = (u32)(de->size + 0x3FF) >> 10;
                            if (libc_strcmp(memcard_dir_entries[i].name, str_icon_sys) == 0) fa = 1;
                            if (libc_strcmp(memcard_dir_entries[i].name, str_static_ico) == 0) fb = 1;
                            if (libc_strcmp(memcard_dir_entries[i].name, D_0017194D) == 0) fc = 1;
                            if (libc_strcmp(memcard_dir_entries[i].name, str_net_bin) == 0) fd = 1;
                            if (libc_strcmp(memcard_dir_entries[i].name, str_patch_bin) == 0) {
                                memcard_state_pal.c[memcard_state_pal.slot].file_size = de->size;
                                if ((u32)de->size > 0x10000) blocks = 0x40;
                            }
                            total += blocks;
                            if (libc_strncmp(memcard_dir_entries[i].name, str_save, 4) == 0 && libc_strncmp(memcard_dir_entries[i].name + 5, str_bin, 4) == 0) {
                                n = de->name[4] - '0';
                                if (n >= 0) {
                                    if (n < 5) name_buffer[n] = 1;
                                }
                            }
                        }
                        total2 = total + 1;
                        total = total2 + (memcard_state_pal.status + 1) / 2;
                        if ((u32)(total - 0x18F) < 2 && memcard_state_pal.status == 12 && fa && fb && fc && fd
                            && name_buffer[0] && name_buffer[1] && name_buffer[2] && name_buffer[3]) {
                            memcard_state_pal.c[memcard_state_pal.slot].f20 = 0;
                            memcard_state_pal.c[memcard_state_pal.slot].save_slot = -1;
                            memcard_state_pal.step = 1;
                            memcard_state_pal.pending = 0;
                            break;
                        }
                        memcard_state_pal.c[memcard_state_pal.slot].f20 = total;
                        memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
                    } else {
                        memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
                        if (memcard_state_pal.status == -2) {
                            memcard_state_pal.error = 3;
                            memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        } else if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
                        } else if (memcard_state_pal.status != -4) {
                            memcard_state_pal.error = 4;
                            memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        }
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 1:
                    libc_sprintf(path, memcard_save_file_format, 0);
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, path, 1) == 0) memcard_state_pal.step++;
                    break;
                case 2:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.step = 3;
                    } else {
                        memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -7) memcard_state_pal.error = 0x2710;
                        else if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x2711;
                        else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x2712;
                        else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x2713;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 3;
                        else memcard_state_pal.error = 4;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 3:
                    memcard_state_pal.transferLength = 8;
                    if (mc_read(memcard_state_pal.descriptor, &memcard_state_pal.c[memcard_state_pal.slot].common_size, 8) == 0) memcard_state_pal.step = 4;
                    break;
                case 4:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        memcard_state_pal.c[memcard_state_pal.slot].bad_sections = 0;
                        if (memcard_state_pal.c[memcard_state_pal.slot].common_size != save_block_size(save_common_sections)) memcard_state_pal.c[memcard_state_pal.slot].bad_sections++;
                        if (memcard_state_pal.c[memcard_state_pal.slot].repeated_size != save_block_size(save_repeated_sections)) memcard_state_pal.c[memcard_state_pal.slot].bad_sections++;
                        memcard_state_pal.pending = 0;
                        memcard_state_pal.step = 5;
                    } else {
                        memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x2716;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x2711;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x2714;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x2715;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 3;
                            else memcard_state_pal.error = 4;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 5:
                    if (mc_close(memcard_state_pal.descriptor) == 0) {
                        memcard_state_pal.pending = 0;
                        memcard_state_pal.state = 0x15;
                    }
                    break;
            }
            break;
        case 9:
            memcard_state_pal.state = 10;
            memcard_state_pal.blocks = 7;
            memcard_state_pal.step = 0;
            memcard_state_pal.c[memcard_state_pal.slot].save_slot = 0;
        case 10:
            switch (memcard_state_pal.step) {
                case 0:
                    if (memcard_state_pal.c[memcard_state_pal.slot].free_kb + memcard_state_pal.c[memcard_state_pal.slot].f20 >= 0x190) {
                        memcard_state_pal.step = 1;
                    } else {
                        memcard_state_pal.error = 7;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 1:
                    if (mc_mkdir(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_dir_name) == 0) memcard_state_pal.step = 2;
                    break;
                case 2:
                    if (memcard_state_pal.status == 0 || memcard_state_pal.status == -4) {
                        memcard_state_pal.step = 3;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -3) memcard_state_pal.error = 7;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 6;
                        else memcard_state_pal.error = 0xD;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                    }
                    break;
                case 3: {
                        s32 *ptr;
                        ptr = save_data_work_buffer[0];
                        disc_read_wait_ntsc(1);
                        disc_read_blocking(0, (s32)ptr, disc_file_table_pal.f660 + disc_file_table_pal.f64C, disc_file_table_pal.f664, 0, 0, 0);
                        memcard_state_pal.step = 4;
                        memcard_state_pal.pending = 0;
                        break;
                    }
                case 4:
                    if (D_002069D4[0] == 0) {
                        s32 i;
                        SaveIcon *icon;
                        memcard_state_pal.step = 5;
                        icon = (SaveIcon *)((u8 *)save_data_work_buffer[0] + save_data_work_buffer[0][0]);
                        for (i = 0; D_003D8330[i] != -1; i++) icon->title[i] = D_003D8330[i];
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 5: case 9: case 13: case 17: case 21: case 26:
                    switch (memcard_state_pal.step) {
                        case 5: libc_strcpy(name_buffer, memcard_icon_sys_path); break;
                        case 9: libc_strcpy(name_buffer, str_ratchet_static_ico); break;
                        case 26: libc_strcpy(name_buffer, memcard_game_file_path); break;
                        case 13: libc_strcpy(name_buffer, memcard_net_file_path); break;
                        case 17: libc_strcpy(name_buffer, str_ratchet_patch_bin); break;
                        case 21: libc_sprintf(name_buffer, memcard_save_file_format, memcard_state_pal.c[memcard_state_pal.slot].save_slot); break;
                    }
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 0x203) == 0) {
                        memcard_state_pal.descriptor = -1;
                        memcard_state_pal.step++;
                    }
                    break;
                case 6: case 10: case 14: case 18: case 22: case 27:
                    if (memcard_state_pal.status >= 0) {
                        s32 *ptr = save_data_work_buffer[0];
                        if (memcard_state_pal.descriptor < 0) memcard_state_pal.descriptor = memcard_state_pal.status;
                        switch (memcard_state_pal.step) {
                            case 6:
                                memcard_state_pal.transferLength = 0x3C4;
                                memcard_state_pal.transferBuffer = (s32)ptr + ptr[0];
                                memcard_state_pal.blocks++;
                                break;
                            case 10:
                                memcard_state_pal.transferLength = ptr[3];
                                memcard_state_pal.transferBuffer = (s32)ptr + ptr[2];
                                memcard_state_pal.blocks += (memcard_state_pal.transferLength + 0x3FF) >> 10;
                                break;
                            case 27:
                                memcard_state_pal.transferLength = (0x190 - memcard_state_pal.blocks) << 10;
                                memcard_state_pal.transferBuffer = (s32)&current_level;
                                break;
                            case 14: {
                                    s32 n = save_section_pack_ntsc(save_common_section_buffer, 0, save_common_write_sections);
                                    memcard_state_pal.transferBuffer = (s32)save_common_section_buffer;
                                    memcard_state_pal.transferLength = n;
                                    memcard_state_pal.blocks += (memcard_state_pal.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                            case 18:
                                ((s32 *)save_common_section_buffer)[0] = 0;
                                memcard_state_pal.transferLength = 0x10000;
                                memcard_state_pal.blocks += 0x40;
                                memcard_state_pal.transferBuffer = (s32)save_common_section_buffer;
                                ((s32 *)save_common_section_buffer)[1] = 0;
                                break;
                            case 22: {
                                    s32 n = save_block_size(save_common_sections);
                                    n += save_block_size(save_repeated_sections) * 15;
                                    memcard_state_pal.transferLength = n + 8;
                                    memcard_state_pal.transferBuffer = (s32)ptr + ptr[4];
                                    memcard_state_pal.blocks += (memcard_state_pal.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                        }
                        if (mc_write(memcard_state_pal.descriptor, (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0) memcard_state_pal.step++;
                    } else {
                        memcard_state_pal.error = 0xA;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                    }
                    break;
                case 7: case 11: case 15: case 19: case 23: case 28:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0) memcard_state_pal.step++;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0xB;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -4) memcard_state_pal.error = 8;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 7;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 6;
                            else memcard_state_pal.error = 0xD;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 8: case 12: case 16: case 20: case 24:
                    if (memcard_state_pal.status == 0) {
                        memcard_state_pal.step++;
                    } else {
                        memcard_state_pal.error = 0xC;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 25:
                    if (++memcard_state_pal.c[memcard_state_pal.slot].save_slot < 5) memcard_state_pal.step = 0x15;
                    else memcard_state_pal.step++;
                    memcard_state_pal.pending = 0;
                    break;
                case 29:
                    memcard_state_pal.c[memcard_state_pal.slot].common_size = save_block_size(save_common_sections);
                    memcard_state_pal.c[memcard_state_pal.slot].repeated_size = save_block_size(save_repeated_sections);
                    memcard_state_pal.c[memcard_state_pal.slot].save_slot = -1;
                    memcard_state_pal.c[memcard_state_pal.slot].bad_sections = 0;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    break;
            }
            break;
        case 11:
            memcard_state_pal.state = 12;
            memcard_state_pal.step = 0;
            memcard_state_pal.c[memcard_state_pal.slot].save_slot = -2;
        case 12:
            switch (memcard_state_pal.step) {
                case 0:
                    if (mc_get_dir(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_save_search_pattern, 0, 1, memcard_dir_entries) == 0) memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status == 1) {
                        libc_sprintf(name_buffer, memcard_save_path_format, memcard_dir_name, memcard_first_dir_entry_name);
                        if (mc_delete(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer) == 0) memcard_state_pal.step = 2;
                        break;
                    }
                    if (memcard_state_pal.status == 0) {
                        memcard_state_pal.step = 3;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x10;
                        else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0xF;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0xE;
                        else memcard_state_pal.error = 0x12;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    if (mc_get_dir(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_save_search_pattern, 1, 1, memcard_dir_entries) == 0) memcard_state_pal.step = 1;
                    break;
                case 3:
                    if (mc_delete(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_dir_name) == 0) memcard_state_pal.step = 4;
                    break;
                case 4:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -6) memcard_state_pal.error = 0x11;
                        else if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x10;
                        else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0xF;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0xE;
                        else memcard_state_pal.error = 0x12;
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
        case 21:
            memcard_state_pal.state = 0x16;
            memcard_state_pal.c[memcard_state_pal.slot].f1A = -1;
            memcard_state_pal.slotVariant = 0;
            break;
        case 22:
            memcard_state_pal.c[memcard_state_pal.slot].f1A++;
            if (memcard_state_pal.c[memcard_state_pal.slot].f1A < 5) {
                memcard_state_pal.step = 0;
                memcard_state_pal.state = 0x17;
            } else {
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
            }
            break;
        case 13:
            if (memcard_state_pal.c[memcard_state_pal.slot].save_slot < 0) {
                memcard_state_pal.error = 0x13;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.slotVariant = 0;
            memcard_state_pal.step = 0;
            memcard_state_pal.state = 14;
        case 14:
        case 23:
            switch (memcard_state_pal.step) {
                case 0:
                    if (memcard_state_pal.state == 0x17) libc_sprintf(name_buffer, memcard_save_file_format, memcard_state_pal.c[memcard_state_pal.slot].f1A);
                    else libc_sprintf(name_buffer, memcard_save_file_format, memcard_state_pal.c[memcard_state_pal.slot].save_slot);
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 1) == 0) memcard_state_pal.step++;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.step = 2;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -7) memcard_state_pal.error = 0x14;
                        else if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x15;
                        else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x16;
                        else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x17;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x18;
                        else memcard_state_pal.error = 0x1C;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    memcard_state_pal.transferLength = 8;
                    if (mc_read(memcard_state_pal.descriptor, &memcard_state_pal.c[memcard_state_pal.slot].common_size, 8) == 0) memcard_state_pal.step = 3;
                    break;
                case 3:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        memcard_state_pal.pending = 0;
                        memcard_state_pal.step = 4;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x1B;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x15;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x19;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x1A;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x18;
                            else memcard_state_pal.error = 0x1C;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 4:
                    memcard_state_pal.transferLength = memcard_state_pal.c[memcard_state_pal.slot].common_size;
                    if (mc_read(memcard_state_pal.descriptor, save_common_section_buffer, memcard_state_pal.transferLength) == 0) memcard_state_pal.step = 5;
                    break;
                case 5:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (memcard_state_pal.state == 0x17) {
                            save_slot_summary_load_ntsc(save_common_section_buffer, memcard_state_pal.slot, memcard_state_pal.c[memcard_state_pal.slot].f1A);
                            memcard_state_pal.step = 8;
                        } else {
                            memcard_state_pal.c[memcard_state_pal.slot].bad_sections = save_section_unpack(save_common_section_buffer, save_common_section_buffer + memcard_state_pal.status, 0, save_common_sections);
                            memcard_state_pal.step = 6;
                        }
                        memcard_state_pal.pending = 0;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x1B;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x15;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x19;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x1A;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x18;
                            else memcard_state_pal.error = 0x1C;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 6:
                    memcard_state_pal.transferLength = memcard_state_pal.c[memcard_state_pal.slot].repeated_size;
                    if (mc_read(memcard_state_pal.descriptor, save_repeated_section_buffer, memcard_state_pal.transferLength) == 0) memcard_state_pal.step = 7;
                    break;
                case 7:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        memcard_state_pal.c[memcard_state_pal.slot].bad_sections += save_section_unpack(save_repeated_section_buffer, save_repeated_section_buffer + memcard_state_pal.status, memcard_state_pal.slotVariant, save_repeated_sections);
                        memcard_state_pal.slotVariant++;
                        if (memcard_state_pal.slotVariant < 15) memcard_state_pal.step = 6;
                        else memcard_state_pal.step = 8;
                        memcard_state_pal.pending = 0;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x1B;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x15;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x19;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x1A;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x18;
                            else memcard_state_pal.error = 0x1C;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 8:
                    if (mc_close(memcard_state_pal.descriptor) == 0) {
                        if (memcard_state_pal.state == 0x17) {
                            memcard_state_pal.pending = 0;
                            memcard_state_pal.state = 0x16;
                        } else {
                            func_004694B0();
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                        }
                    }
                    break;
            }
            break;
        case 15:
            if (memcard_state_pal.c[memcard_state_pal.slot].bad_sections != 0) {
                memcard_state_pal.error = 0x2717;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            if (memcard_state_pal.c[memcard_state_pal.slot].save_slot < 0) {
                memcard_state_pal.error = 0x1D;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.step = 0;
            memcard_state_pal.state = 0x10;
        case 16:
            switch (memcard_state_pal.step) {
                case 0:
                    libc_sprintf(name_buffer, memcard_save_file_format, memcard_state_pal.c[memcard_state_pal.slot].save_slot);
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 2) == 0) memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.step = 2;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status == -7) memcard_state_pal.error = 0x1E;
                        else if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x1F;
                        else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x20;
                        else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x21;
                        else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x22;
                        else memcard_state_pal.error = 0x26;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    if (mc_seek(memcard_state_pal.descriptor, 8, 0) == 0) memcard_state_pal.step = 3;
                    break;
                case 3:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.step = 4;
                    } else if (mc_close(memcard_state_pal.descriptor) == 0) {
                        memcard_state_pal.error = 0x26;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                        break;
                    }
                    break;
                case 4:
                    if (mc_write(memcard_state_pal.descriptor, save_common_section_buffer, save_block_size(save_common_sections)) == 0) memcard_state_pal.step = 5;
                    break;
                case 5:
                    if (memcard_state_pal.status == save_block_size(save_common_sections)) {
                        memcard_state_pal.step = 6;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x25;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x1F;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x23;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x24;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x22;
                            else memcard_state_pal.error = 0x26;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 6:
                    if (mc_seek(memcard_state_pal.descriptor, memcard_state_pal.c[0].common_size + 8 + memcard_state_pal.slotVariant * memcard_state_pal.c[0].repeated_size, 0) == 0) memcard_state_pal.step = 7;
                    break;
                case 7:
                    if (memcard_state_pal.status == memcard_state_pal.c[0].common_size + 8 + memcard_state_pal.slotVariant * memcard_state_pal.c[0].repeated_size) memcard_state_pal.step = 8;
                    else if (mc_close(memcard_state_pal.descriptor) == 0) {
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                    }
                    break;
                case 8:
                    if (mc_write(memcard_state_pal.descriptor, save_repeated_section_buffer, save_block_size(save_repeated_sections)) == 0) memcard_state_pal.step = 9;
                    break;
                case 9:
                    if (memcard_state_pal.status == save_block_size(save_repeated_sections)) {
                        memcard_state_pal.step = 0xA;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0x25;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x1F;
                            else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x23;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x24;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x18;
                            else memcard_state_pal.error = 0x1C;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 10:
                    if (mc_close(memcard_state_pal.descriptor) == 0) {
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                    }
                    break;
            }
            break;
        case 17: {
                s32 *ptr;
                ptr = save_data_work_buffer[0];
                disc_read_wait_ntsc(1);
                disc_read_blocking(0, (s32)ptr, disc_file_table_pal.f660 + disc_file_table_pal.f64C, disc_file_table_pal.f664, 0, 0, 0);
                memcard_state_pal.step = 0x12;
                memcard_state_pal.pending = 0;
                break;
            }
        case 18:
            if (D_002069D4[0] == 0) {
                s32 *ptr;
                ptr = save_data_work_buffer[0];
                memcard_state_pal.step = 0x13;
                memcard_state_pal.transferBuffer = (s32)ptr + ptr[4];
            }
            memcard_state_pal.pending = 0;
            break;
        case 19:
            if (memcard_state_pal.c[memcard_state_pal.slot].bad_sections != 0) {
                memcard_state_pal.error = 0x2718;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            if (memcard_state_pal.c[memcard_state_pal.slot].save_slot < 0) {
                memcard_state_pal.error = 0x27;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.slotVariant = 0;
            memcard_state_pal.step = 0;
            memcard_state_pal.state = 0x14;
        case 20:
            switch (memcard_state_pal.step) {
                case 0:
                    libc_sprintf(name_buffer, memcard_save_file_format, memcard_state_pal.c[memcard_state_pal.slot].save_slot);
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 2) == 0) memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        t = save_block_size(save_common_sections);
                        t += save_block_size(save_repeated_sections) * 15;
                        memcard_state_pal.transferLength = t + 8;
                        if (mc_write(memcard_state_pal.descriptor, (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0) memcard_state_pal.step = 2;
                    } else {
                        memcard_state_pal.error = 0x2B;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                    }
                    break;
                case 2:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0) memcard_state_pal.step = 3;
                    } else {
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        if (memcard_state_pal.status >= 0) {
                            memcard_state_pal.error = 0xB;
                            if (mc_close(memcard_state_pal.descriptor) == 0) {
                                memcard_state_pal.state = 0;
                                memcard_state_pal.slot = 0;
                                memcard_state_pal.pending = 0;
                            }
                        } else {
                            if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x28;
                            else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x29;
                            else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x2A;
                            else memcard_state_pal.error = 0x2D;
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                    }
                    break;
                case 3:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.error = 0x2C;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
        case 32:
            memcard_state_pal.state = 33;
            memcard_state_pal.step = 0;
            memcard_state_pal.slotVariant = 0;
            /* fall through */
        case 33:
            switch (memcard_state_pal.step) {
                case 0:
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port,
                        memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_net_file_path, 1) == 0)
                        memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.transferBuffer = (s32)save_common_section_buffer;
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.transferLength = save_block_size(save_common_write_sections);
                        if (mc_read(memcard_state_pal.descriptor,
                            (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0)
                            memcard_state_pal.step = 2;
                        break;
                    }
                    memcard_state_pal.error = 0x2E;
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0) memcard_state_pal.step = 3;
                        break;
                    }
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.error = 0x2F;
                        if (mc_close(memcard_state_pal.descriptor) == 0) {
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                        break;
                    }
                    if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x30;
                    else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x31;
                    else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x32;
                    else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x33;
                    else memcard_state_pal.error = 0x34;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 3:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.error = 0x35;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    } else {
                        memcard_state_pal.c[memcard_state_pal.slot].bad_sections = save_section_unpack(save_common_section_buffer, save_common_section_buffer + memcard_state_pal.transferLength, 0, save_common_write_sections);
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
        case 34:
            memcard_state_pal.state = 35;
            memcard_state_pal.step = 0;
            memcard_state_pal.slotVariant = 0;
            /* fall through */
        case 35:
            switch (memcard_state_pal.step) {
                case 0:
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port,
                        memcard_state_pal.c[memcard_state_pal.slot].slot, memcard_net_file_path, 2) == 0)
                        memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.transferLength = save_block_size(save_common_write_sections) + 8;
                        if (mc_write(memcard_state_pal.descriptor,
                            (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0)
                            memcard_state_pal.step = 2;
                        break;
                    }
                    memcard_state_pal.error = 0x36;
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0) memcard_state_pal.step = 3;
                        break;
                    }
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.error = 0x37;
                        if (mc_close(memcard_state_pal.descriptor) == 0) {
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                        break;
                    }
                    if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x38;
                    else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x39;
                    else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x3A;
                    else memcard_state_pal.error = 0x3B;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 3:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.error = 0x3C;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                        break;
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
        case 24:
            memcard_state_pal.state = 0x19;
            memcard_state_pal.step = 0;
            memcard_state_pal.c[memcard_state_pal.slot].f1C = 1;
        case 25: {
                s32 q = memcard_state_pal.step / 5;
                s32 m = memcard_state_pal.step % 5;
                switch (q) {
                    case 0: libc_sprintf(name_buffer, str_bascus_97199_ratchet_save_bin, m); break;
                    case 1: libc_sprintf(name_buffer, str_besces_50916_ratchet_save_bin, m); break;
                    case 2: libc_sprintf(name_buffer, str_biscps_15037_ratchet_save_bin, m); break;
                    case 3: *(u8 *)name_buffer = 0; break;
                }
                if (*(u8 *)name_buffer == 0) {
                    memcard_state_pal.state = 0x1C;
                    memcard_state_pal.pending = 0;
                } else if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 1) == 0) {
                    memcard_state_pal.state = 0x1A;
                }
                break;
            }
        case 26:
            if (memcard_state_pal.status >= 0) {
                memcard_state_pal.descriptor = memcard_state_pal.status;
                if (mc_read(memcard_state_pal.descriptor, save_common_section_buffer, 0x2800) == 0) memcard_state_pal.state = 0x1B;
            } else {
                memcard_state_pal.pending = 0;
                memcard_state_pal.state = 0x19;
                memcard_state_pal.step = (memcard_state_pal.step / 5 + 1) * 5;
            }
            break;
        case 27:
            if (memcard_state_pal.status >= 0x2800) {
                SaveChunk *ent;
                if (mc_close(memcard_state_pal.descriptor) != 0) return;
                if (save_checksum_ok(save_loaded_section_buffer) != 0) {
                    ent = (SaveChunk *)(save_loaded_section_buffer + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            player_progress.flags |= 0x40;
                            if (ent->d[0x1F] != 0) {
                                player_progress.flags |= 1;
                                memcard_state_pal.c[memcard_state_pal.slot].f1C++;
                            }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                memcard_state_pal.step++;
            } else {
                memcard_state_pal.step = (memcard_state_pal.step / 5 + 1) * 5;
            }
            memcard_state_pal.state = 0x19;
            memcard_state_pal.pending = 0;
            break;
        case 28:
            memcard_state_pal.state = 0x1D;
            memcard_state_pal.step = 0;
            memcard_state_pal.c[memcard_state_pal.slot].f1C++;
        case 29:
            switch (memcard_state_pal.step / 5) {
                case 0: libc_sprintf(name_buffer, str_bascus_97268_ratchet_save_bin, memcard_state_pal.step % 4); break;
                case 1: libc_sprintf(name_buffer, str_besces_51607_ratchet_save_bin, memcard_state_pal.step % 4); break;
                case 2: libc_sprintf(name_buffer, str_biscps_15056_ratchet_save_bin, memcard_state_pal.step % 4); break;
                case 3: libc_sprintf(name_buffer, str_bascka_20011_ratchet_save_bin, memcard_state_pal.step % 4); break;
                case 4: *(u8 *)name_buffer = 0; break;
            }
            if (*(u8 *)name_buffer == 0) {
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port, memcard_state_pal.c[memcard_state_pal.slot].slot, (char *)name_buffer, 1) == 0) {
                memcard_state_pal.state = 0x1E;
            }
            break;
        case 30:
            if (memcard_state_pal.status >= 0) {
                memcard_state_pal.descriptor = memcard_state_pal.status;
                if (mc_read(memcard_state_pal.descriptor, save_common_section_buffer, 0x2800) == 0) memcard_state_pal.state = 0x1F;
            } else {
                memcard_state_pal.pending = 0;
                memcard_state_pal.state = 0x1D;
                memcard_state_pal.step = (memcard_state_pal.step / 5 + 1) * 5;
            }
            break;
        case 31:
            if (memcard_state_pal.status >= 0x2800) {
                SaveChunk *ent;
                if (mc_close(memcard_state_pal.descriptor) != 0) return;
                if (save_checksum_ok(save_loaded_section_buffer) != 0) {
                    ent = (SaveChunk *)(save_loaded_section_buffer + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            u8 *d = ent->d;
                            player_progress.flags |= 0x80;
                            if (d[0x29] != 0) { player_progress.flags |= 2; memcard_state_pal.c[memcard_state_pal.slot].f1C++; }
                            if (d[0x1D] != 0) { player_progress.flags |= 4; memcard_state_pal.c[memcard_state_pal.slot].f1C++; }
                            if (d[0x25] != 0) { player_progress.flags |= 8; memcard_state_pal.c[memcard_state_pal.slot].f1C++; }
                            if (d[0x2D] != 0) { player_progress.flags |= 0x10; memcard_state_pal.c[memcard_state_pal.slot].f1C++; }
                            if (d[0x1C] != 0) { player_progress.flags |= 0x20; memcard_state_pal.c[memcard_state_pal.slot].f1C++; }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                memcard_state_pal.step++;
            } else {
                memcard_state_pal.step = (memcard_state_pal.step / 5 + 1) * 5;
            }
            memcard_state_pal.state = 0x1D;
            memcard_state_pal.pending = 0;
            break;
        case 38:
            memcard_state_pal.state = 39;
            memcard_state_pal.step = 0;
            memcard_state_pal.slotVariant = 0;
            /* fall through */
        case 39:
            switch (memcard_state_pal.step) {
                case 0:
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port,
                        memcard_state_pal.c[memcard_state_pal.slot].slot, str_ratchet_patch_bin, 1) == 0)
                        memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.transferLength = memcard_state_pal.c[memcard_state_pal.slot].file_size;
                        if (mc_read(memcard_state_pal.descriptor,
                            (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0)
                            memcard_state_pal.step = 2;
                        break;
                    }
                    memcard_state_pal.error = 0x3D;
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 2:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0) memcard_state_pal.step = 3;
                        break;
                    }
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.error = 0x3E;
                        if (mc_close(memcard_state_pal.descriptor) == 0) {
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                        break;
                    }
                    if (memcard_state_pal.status == -5) memcard_state_pal.error = 0x3F;
                    else if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x40;
                    else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x41;
                    else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x42;
                    else memcard_state_pal.error = 0x43;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 3:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.error = 0x44;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                        break;
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
        case 36:
            if ((u32)((memcard_state_pal.c[memcard_state_pal.slot].free_kb << 10) + 0x10000)
                < (u32)memcard_state_pal.c[memcard_state_pal.slot].file_size) {
                memcard_state_pal.errorSlot = memcard_state_pal.slot;
                memcard_state_pal.error = 0x48;
                memcard_state_pal.state = 0;
                memcard_state_pal.slot = 0;
                memcard_state_pal.pending = 0;
                break;
            }
            memcard_state_pal.step = 0;
            memcard_state_pal.state = 37;
            memcard_state_pal.slotVariant = 0;
            /* fall through */
        case 37:
            switch (memcard_state_pal.step) {
                case 0:
                    if (mc_open(memcard_state_pal.c[memcard_state_pal.slot].port,
                        memcard_state_pal.c[memcard_state_pal.slot].slot, str_ratchet_patch_bin, 0x202) == 0)
                        memcard_state_pal.step = 1;
                    break;
                case 1:
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.descriptor = memcard_state_pal.status;
                        memcard_state_pal.transferLength = memcard_state_pal.c[memcard_state_pal.slot].file_size;
                        if (mc_write(memcard_state_pal.descriptor, (void *)memcard_state_pal.transferBuffer, memcard_state_pal.transferLength) == 0) memcard_state_pal.step = 2;
                    } else {
                        memcard_state_pal.error = 0x45;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                    }
                    break;
                case 2:
                    if (memcard_state_pal.status == memcard_state_pal.transferLength) {
                        if (mc_close(memcard_state_pal.descriptor) == 0)
                            memcard_state_pal.step = 3;
                        break;
                    }
                    memcard_state_pal.errorSlot = memcard_state_pal.slot;
                    if (memcard_state_pal.status >= 0) {
                        memcard_state_pal.error = 0x46;
                        if (mc_close(memcard_state_pal.descriptor) == 0) {
                            memcard_state_pal.state = 0;
                            memcard_state_pal.slot = 0;
                            memcard_state_pal.pending = 0;
                        }
                        break;
                    }
                    if (memcard_state_pal.status == -4) memcard_state_pal.error = 0x47;
                    else if (memcard_state_pal.status == -3) memcard_state_pal.error = 0x48;
                    else if (memcard_state_pal.status == -2) memcard_state_pal.error = 0x49;
                    else memcard_state_pal.error = 0x4A;
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
                case 3:
                    if (memcard_state_pal.status != 0) {
                        memcard_state_pal.error = 0x4B;
                        memcard_state_pal.errorSlot = memcard_state_pal.slot;
                        memcard_state_pal.state = 0;
                        memcard_state_pal.slot = 0;
                        memcard_state_pal.pending = 0;
                        break;
                    }
                    memcard_state_pal.state = 0;
                    memcard_state_pal.slot = 0;
                    memcard_state_pal.pending = 0;
                    break;
            }
            break;
    }
}
