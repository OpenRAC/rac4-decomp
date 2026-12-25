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

extern CardAssetSource D_001C20C0;
extern s32 *D_0023AC18[];
extern u8 save_common_sections[], save_repeated_sections[];
extern s32 save_block_size(void *);
extern void func_004694B0(void);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    s32 port;  s32 slot;  s32 card_type;  s32 free_kb;
    s32 card_status;   s32 formatted;   s16 save_slot;   s16 f1A;   s32 f1C;
    s32 f20, f24, f28, f2C, f30, f34;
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
extern CardJob D_001719C8;
extern SaveMetadata D_00171BC0;
extern CardFileEntry D_00241E40[];
extern u8 D_00241E60[];
extern char D_0017197D[], D_001719A8[];
extern char memcard_dir_name[], D_001718E0[], D_001718F8[], D_0017190D[], D_00171918[], D_0017192D[], D_00171938[];
extern char D_0017194D[], D_00171968[], D_001719BD[], D_00171988[];
extern u32 current_level;
extern char D_0021F1F8[], D_0021F200[], D_0021F208[], D_003D0A40[], D_003D0A60[], D_003D0A80[];
extern char D_003D0AA0[], D_003D0AC0[], D_003D0AE0[], D_003D0B00[];
extern s32 D_003D8100[];
typedef struct { u8 pad[0xE4]; s16 title[1]; } SaveIcon;
extern s16 D_002069D4[];
extern s16 D_003D8330[];
extern u8 D_001FB5B8[], D_001FB5C0[], D_002055B8[];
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
extern s32 func_0013A160(s32, s32, char *, s32);
extern s32 mc_read(s32, void *, s32);
extern s32 mc_write(s32, void *, s32);
extern s32 mc_close(s32);
extern s32 mc_mkdir(s32, s32, char *);
extern s32 mc_delete(s32, s32, char *);
extern s32 mc_seek(s32, s32, s32);
extern s32 save_section_pack(void *, s32, void *);
extern s32 save_checksum_ok(void *);
extern void func_00468D90(void *, s32, s32);
extern s32 save_section_unpack();

void memcard_update(void) {
    s32 name_buffer[5];
    char path[0x40];
    s32 t;

    if (D_001719C8.pending != 0) {
        D_001719C8.pending = mc_sync(1, &D_001719C8.operation, &D_001719C8.status) == 0;
        return;
    }
    D_001719C8.pending = 1;
    switch (D_001719C8.state) {
        case 0:
            if ((u32)D_001719C8.pollSlot >= 2) D_001719C8.pollSlot = 0;
            if (mc_get_info(D_001719C8.c[D_001719C8.pollSlot].port, D_001719C8.c[D_001719C8.pollSlot].slot, &D_001719C8.c[D_001719C8.pollSlot].card_type, &D_001719C8.c[D_001719C8.pollSlot].free_kb, &D_001719C8.c[D_001719C8.pollSlot].formatted) == 0) D_001719C8.state = 1;
            break;
        case 1:
            if (D_001719C8.status != 0) {
                D_001719C8.c[D_001719C8.pollSlot].save_slot = -4;
                D_001719C8.c[D_001719C8.pollSlot].card_status = D_001719C8.status;
                D_001719C8.c[D_001719C8.pollSlot].f28 = -1;
                D_001719C8.c[D_001719C8.pollSlot].f20 = 0;
                D_001719C8.c[D_001719C8.pollSlot].f34 = -1;
                D_001719C8.c[D_001719C8.pollSlot].f54 = -1;
                D_001719C8.c[D_001719C8.pollSlot].f74 = -1;
                D_001719C8.c[D_001719C8.pollSlot].f94 = -1;
                D_001719C8.c[D_001719C8.pollSlot].f1C = 0;
            }
            D_001719C8.pollSlot++;
            if (D_001719C8.queued_port < D_001719C8.pollSlot && D_001719C8.queued_state >= 0) {
                D_001719C8.state = 2;
                if (D_001719C8.queued_port >= 0) {
                    if (D_001719C8.c[D_001719C8.queued_port].card_status == 0 || D_001719C8.queued_state == 0x18) {
                        D_001719C8.slot = D_001719C8.queued_port;
                        D_001719C8.state = D_001719C8.queued_state;
                        D_001719C8.error = 0;
                    } else {
                        D_001719C8.error = 0x271A;
                    }
                } else {
                    D_001719C8.error = 0x271A;
                }
                D_001719C8.queued_state = -1;
                D_001719C8.queued_port = -1;
            } else {
                if (D_001719C8.pollSlot < 2) D_001719C8.state = 0; else D_001719C8.state = 2;
                D_001719C8.pending = 0;
            }
            break;
        case 2:
            D_001719C8.pollTicks++;
            if (D_001719C8.queued_state >= 0 || D_001719C8.pollTicks > 10) {
                D_001719C8.pollTicks = 0;
                D_001719C8.pollSlot = 0;
                D_001719C8.state = 0;
            }
            D_001719C8.pending = 0;
            break;
        case 3:
            if (D_001719C8.c[D_001719C8.slot].formatted == 0) {
                if (mc_format(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot) == 0) D_001719C8.state = 4;
            } else {
                D_001719C8.pending = 0;
                D_001719C8.state = 2;
            }
            break;
        case 4:
            if (D_001719C8.status != 0) {
                D_001719C8.error = 1;
                D_001719C8.errorSlot = D_001719C8.slot;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.state = 0;
            D_001719C8.slot = 0;
            D_001719C8.pending = 0;
            break;
        case 5:
            if (D_001719C8.c[D_001719C8.slot].formatted == 0) {
                if (mc_unformat(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot) == 0) D_001719C8.state = 6;
            } else {
                D_001719C8.pending = 0;
                D_001719C8.state = 2;
            }
            break;
        case 6:
            if (D_001719C8.status != 0) {
                D_001719C8.error = 2;
                D_001719C8.errorSlot = D_001719C8.slot;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.state = 0;
            D_001719C8.slot = 0;
            D_001719C8.pending = 0;
            break;
        case 7:
            if (mc_get_dir(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, D_001718E0, 0, 0xD, D_00241E40) == 0) {
                D_001719C8.step = 0;
                D_001719C8.state = 8;
            }
            break;
        case 8:
            switch (D_001719C8.step) {
                case 0:
                    if (D_001719C8.status > 0) {
                        s32 i, total, fa, fb, fc, fd, n, total2, blocks;
                        fa = 0;
                        libc_memset(name_buffer, 0, sizeof(name_buffer));
                        fb = 0;
                        fc = 0;
                        fd = 0;
                        i = 0;
                        total = 0;
                        for (; i < D_001719C8.status; i++) {
                            CardFileEntry *de = &D_00241E40[i];
                            blocks = (u32)(de->size + 0x3FF) >> 10;
                            if (libc_strcmp(D_00241E40[i].name, D_0017190D) == 0) fa = 1;
                            if (libc_strcmp(D_00241E40[i].name, D_0017192D) == 0) fb = 1;
                            if (libc_strcmp(D_00241E40[i].name, D_0017194D) == 0) fc = 1;
                            if (libc_strcmp(D_00241E40[i].name, D_0017197D) == 0) fd = 1;
                            if (libc_strcmp(D_00241E40[i].name, D_001719BD) == 0) {
                                D_001719C8.c[D_001719C8.slot].f24 = de->size;
                                if ((u32)de->size > 0x10000) blocks = 0x40;
                            }
                            total += blocks;
                            if (libc_strncmp(D_00241E40[i].name, D_0021F1F8, 4) == 0 && libc_strncmp(D_00241E40[i].name + 5, D_0021F200, 4) == 0) {
                                n = de->name[4] - '0';
                                if (n >= 0) {
                                    if (n < 5) name_buffer[n] = 1;
                                }
                            }
                        }
                        total2 = total + 1;
                        total = total2 + (D_001719C8.status + 1) / 2;
                        if ((u32)(total - 0x18F) < 2 && D_001719C8.status == 12 && fa && fb && fc && fd
                            && name_buffer[0] && name_buffer[1] && name_buffer[2] && name_buffer[3]) {
                            D_001719C8.c[D_001719C8.slot].f20 = 0;
                            D_001719C8.c[D_001719C8.slot].save_slot = -1;
                            D_001719C8.step = 1;
                            D_001719C8.pending = 0;
                            break;
                        }
                        D_001719C8.c[D_001719C8.slot].f20 = total;
                        D_001719C8.c[D_001719C8.slot].save_slot = -2;
                    } else {
                        D_001719C8.c[D_001719C8.slot].save_slot = -2;
                        if (D_001719C8.status == -2) {
                            D_001719C8.error = 3;
                            D_001719C8.errorSlot = D_001719C8.slot;
                        } else if (D_001719C8.status >= 0) {
                            D_001719C8.c[D_001719C8.slot].save_slot = -2;
                        } else if (D_001719C8.status != -4) {
                            D_001719C8.error = 4;
                            D_001719C8.errorSlot = D_001719C8.slot;
                        }
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 1:
                    libc_sprintf(path, D_00171988, 0);
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, path, 1) == 0) D_001719C8.step++;
                    break;
                case 2:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.step = 3;
                    } else {
                        D_001719C8.c[D_001719C8.slot].save_slot = -2;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -7) D_001719C8.error = 0x2710;
                        else if (D_001719C8.status == -5) D_001719C8.error = 0x2711;
                        else if (D_001719C8.status == -4) D_001719C8.error = 0x2712;
                        else if (D_001719C8.status == -3) D_001719C8.error = 0x2713;
                        else if (D_001719C8.status == -2) D_001719C8.error = 3;
                        else D_001719C8.error = 4;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 3:
                    D_001719C8.transferLength = 8;
                    if (mc_read(D_001719C8.descriptor, &D_001719C8.c[D_001719C8.slot].f2C, 8) == 0) D_001719C8.step = 4;
                    break;
                case 4:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        D_001719C8.c[D_001719C8.slot].f28 = 0;
                        if (D_001719C8.c[D_001719C8.slot].f2C != save_block_size(save_common_sections)) D_001719C8.c[D_001719C8.slot].f28++;
                        if (D_001719C8.c[D_001719C8.slot].f30 != save_block_size(save_repeated_sections)) D_001719C8.c[D_001719C8.slot].f28++;
                        D_001719C8.pending = 0;
                        D_001719C8.step = 5;
                    } else {
                        D_001719C8.c[D_001719C8.slot].save_slot = -2;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x2716;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x2711;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x2714;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x2715;
                            else if (D_001719C8.status == -2) D_001719C8.error = 3;
                            else D_001719C8.error = 4;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 5:
                    if (mc_close(D_001719C8.descriptor) == 0) {
                        D_001719C8.pending = 0;
                        D_001719C8.state = 0x15;
                    }
                    break;
            }
            break;
        case 9:
            D_001719C8.state = 10;
            D_001719C8.blocks = 7;
            D_001719C8.step = 0;
            D_001719C8.c[D_001719C8.slot].save_slot = 0;
        case 10:
            switch (D_001719C8.step) {
                case 0:
                    if (D_001719C8.c[D_001719C8.slot].free_kb + D_001719C8.c[D_001719C8.slot].f20 >= 0x190) {
                        D_001719C8.step = 1;
                    } else {
                        D_001719C8.error = 7;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 1:
                    if (mc_mkdir(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, memcard_dir_name) == 0) D_001719C8.step = 2;
                    break;
                case 2:
                    if (D_001719C8.status == 0 || D_001719C8.status == -4) {
                        D_001719C8.step = 3;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -3) D_001719C8.error = 7;
                        else if (D_001719C8.status == -2) D_001719C8.error = 6;
                        else D_001719C8.error = 0xD;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                    }
                    break;
                case 3: {
                        s32 *ptr;
                        ptr = D_0023AC18[0];
                        func_001634A8(1);
                        func_00163808(0, (s32)ptr, D_001C20C0.f660 + D_001C20C0.f64C, D_001C20C0.f664, 0, 0, 0);
                        D_001719C8.step = 4;
                        D_001719C8.pending = 0;
                        break;
                    }
                case 4:
                    if (D_002069D4[0] == 0) {
                        s32 i;
                        SaveIcon *icon;
                        D_001719C8.step = 5;
                        icon = (SaveIcon *)((u8 *)D_0023AC18[0] + D_0023AC18[0][0]);
                        for (i = 0; D_003D8330[i] != -1; i++) icon->title[i] = D_003D8330[i];
                    }
                    D_001719C8.pending = 0;
                    break;
                case 5: case 9: case 13: case 17: case 21: case 26:
                    switch (D_001719C8.step) {
                        case 5: libc_strcpy(name_buffer, D_001718F8); break;
                        case 9: libc_strcpy(name_buffer, D_00171918); break;
                        case 26: libc_strcpy(name_buffer, D_00171938); break;
                        case 13: libc_strcpy(name_buffer, D_00171968); break;
                        case 17: libc_strcpy(name_buffer, D_001719A8); break;
                        case 21: libc_sprintf(name_buffer, D_00171988, D_001719C8.c[D_001719C8.slot].save_slot); break;
                    }
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 0x203) == 0) {
                        D_001719C8.descriptor = -1;
                        D_001719C8.step++;
                    }
                    break;
                case 6: case 10: case 14: case 18: case 22: case 27:
                    if (D_001719C8.status >= 0) {
                        s32 *ptr = D_0023AC18[0];
                        if (D_001719C8.descriptor < 0) D_001719C8.descriptor = D_001719C8.status;
                        switch (D_001719C8.step) {
                            case 6:
                                D_001719C8.transferLength = 0x3C4;
                                D_001719C8.transferBuffer = (s32)ptr + ptr[0];
                                D_001719C8.blocks++;
                                break;
                            case 10:
                                D_001719C8.transferLength = ptr[3];
                                D_001719C8.transferBuffer = (s32)ptr + ptr[2];
                                D_001719C8.blocks += (D_001719C8.transferLength + 0x3FF) >> 10;
                                break;
                            case 27:
                                D_001719C8.transferLength = (0x190 - D_001719C8.blocks) << 10;
                                D_001719C8.transferBuffer = (s32)&current_level;
                                break;
                            case 14: {
                                    s32 n = save_section_pack(D_001FB5B8, 0, D_003D8100);
                                    D_001719C8.transferBuffer = (s32)D_001FB5B8;
                                    D_001719C8.transferLength = n;
                                    D_001719C8.blocks += (D_001719C8.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                            case 18:
                                ((s32 *)D_001FB5B8)[0] = 0;
                                D_001719C8.transferLength = 0x10000;
                                D_001719C8.blocks += 0x40;
                                D_001719C8.transferBuffer = (s32)D_001FB5B8;
                                ((s32 *)D_001FB5B8)[1] = 0;
                                break;
                            case 22: {
                                    s32 n = save_block_size(save_common_sections);
                                    n += save_block_size(save_repeated_sections) * 15;
                                    D_001719C8.transferLength = n + 8;
                                    D_001719C8.transferBuffer = (s32)ptr + ptr[4];
                                    D_001719C8.blocks += (D_001719C8.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                        }
                        if (mc_write(D_001719C8.descriptor, (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0) D_001719C8.step++;
                    } else {
                        D_001719C8.error = 0xA;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                    }
                    break;
                case 7: case 11: case 15: case 19: case 23: case 28:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0) D_001719C8.step++;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0xB;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -4) D_001719C8.error = 8;
                            else if (D_001719C8.status == -3) D_001719C8.error = 7;
                            else if (D_001719C8.status == -2) D_001719C8.error = 6;
                            else D_001719C8.error = 0xD;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 8: case 12: case 16: case 20: case 24:
                    if (D_001719C8.status == 0) {
                        D_001719C8.step++;
                    } else {
                        D_001719C8.error = 0xC;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 25:
                    if (++D_001719C8.c[D_001719C8.slot].save_slot < 5) D_001719C8.step = 0x15;
                    else D_001719C8.step++;
                    D_001719C8.pending = 0;
                    break;
                case 29:
                    D_001719C8.c[D_001719C8.slot].f2C = save_block_size(save_common_sections);
                    D_001719C8.c[D_001719C8.slot].f30 = save_block_size(save_repeated_sections);
                    D_001719C8.c[D_001719C8.slot].save_slot = -1;
                    D_001719C8.c[D_001719C8.slot].f28 = 0;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    break;
            }
            break;
        case 11:
            D_001719C8.state = 12;
            D_001719C8.step = 0;
            D_001719C8.c[D_001719C8.slot].save_slot = -2;
        case 12:
            switch (D_001719C8.step) {
                case 0:
                    if (mc_get_dir(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, D_001718E0, 0, 1, D_00241E40) == 0) D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status == 1) {
                        libc_sprintf(name_buffer, D_0021F208, memcard_dir_name, D_00241E60);
                        if (mc_delete(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer) == 0) D_001719C8.step = 2;
                        break;
                    }
                    if (D_001719C8.status == 0) {
                        D_001719C8.step = 3;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -5) D_001719C8.error = 0x10;
                        else if (D_001719C8.status == -4) D_001719C8.error = 0xF;
                        else if (D_001719C8.status == -2) D_001719C8.error = 0xE;
                        else D_001719C8.error = 0x12;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    if (mc_get_dir(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, D_001718E0, 1, 1, D_00241E40) == 0) D_001719C8.step = 1;
                    break;
                case 3:
                    if (mc_delete(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, memcard_dir_name) == 0) D_001719C8.step = 4;
                    break;
                case 4:
                    if (D_001719C8.status != 0) {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -6) D_001719C8.error = 0x11;
                        else if (D_001719C8.status == -5) D_001719C8.error = 0x10;
                        else if (D_001719C8.status == -4) D_001719C8.error = 0xF;
                        else if (D_001719C8.status == -2) D_001719C8.error = 0xE;
                        else D_001719C8.error = 0x12;
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
        case 21:
            D_001719C8.state = 0x16;
            D_001719C8.c[D_001719C8.slot].f1A = -1;
            D_001719C8.slotVariant = 0;
            break;
        case 22:
            D_001719C8.c[D_001719C8.slot].f1A++;
            if (D_001719C8.c[D_001719C8.slot].f1A < 5) {
                D_001719C8.step = 0;
                D_001719C8.state = 0x17;
            } else {
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
            }
            break;
        case 13:
            if (D_001719C8.c[D_001719C8.slot].save_slot < 0) {
                D_001719C8.error = 0x13;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.slotVariant = 0;
            D_001719C8.step = 0;
            D_001719C8.state = 14;
        case 14:
        case 23:
            switch (D_001719C8.step) {
                case 0:
                    if (D_001719C8.state == 0x17) libc_sprintf(name_buffer, D_00171988, D_001719C8.c[D_001719C8.slot].f1A);
                    else libc_sprintf(name_buffer, D_00171988, D_001719C8.c[D_001719C8.slot].save_slot);
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 1) == 0) D_001719C8.step++;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.step = 2;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -7) D_001719C8.error = 0x14;
                        else if (D_001719C8.status == -5) D_001719C8.error = 0x15;
                        else if (D_001719C8.status == -4) D_001719C8.error = 0x16;
                        else if (D_001719C8.status == -3) D_001719C8.error = 0x17;
                        else if (D_001719C8.status == -2) D_001719C8.error = 0x18;
                        else D_001719C8.error = 0x1C;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    D_001719C8.transferLength = 8;
                    if (mc_read(D_001719C8.descriptor, &D_001719C8.c[D_001719C8.slot].f2C, 8) == 0) D_001719C8.step = 3;
                    break;
                case 3:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        D_001719C8.pending = 0;
                        D_001719C8.step = 4;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x1B;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x15;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x19;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x1A;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x18;
                            else D_001719C8.error = 0x1C;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 4:
                    D_001719C8.transferLength = D_001719C8.c[D_001719C8.slot].f2C;
                    if (mc_read(D_001719C8.descriptor, D_001FB5B8, D_001719C8.transferLength) == 0) D_001719C8.step = 5;
                    break;
                case 5:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (D_001719C8.state == 0x17) {
                            func_00468D90(D_001FB5B8, D_001719C8.slot, D_001719C8.c[D_001719C8.slot].f1A);
                            D_001719C8.step = 8;
                        } else {
                            D_001719C8.c[D_001719C8.slot].f28 = save_section_unpack(D_001FB5B8, D_001FB5B8 + D_001719C8.status, 0, save_common_sections);
                            D_001719C8.step = 6;
                        }
                        D_001719C8.pending = 0;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x1B;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x15;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x19;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x1A;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x18;
                            else D_001719C8.error = 0x1C;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 6:
                    D_001719C8.transferLength = D_001719C8.c[D_001719C8.slot].f30;
                    if (mc_read(D_001719C8.descriptor, D_002055B8, D_001719C8.transferLength) == 0) D_001719C8.step = 7;
                    break;
                case 7:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        D_001719C8.c[D_001719C8.slot].f28 += save_section_unpack(D_002055B8, D_002055B8 + D_001719C8.status, D_001719C8.slotVariant, save_repeated_sections);
                        D_001719C8.slotVariant++;
                        if (D_001719C8.slotVariant < 15) D_001719C8.step = 6;
                        else D_001719C8.step = 8;
                        D_001719C8.pending = 0;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x1B;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x15;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x19;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x1A;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x18;
                            else D_001719C8.error = 0x1C;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 8:
                    if (mc_close(D_001719C8.descriptor) == 0) {
                        if (D_001719C8.state == 0x17) {
                            D_001719C8.pending = 0;
                            D_001719C8.state = 0x16;
                        } else {
                            func_004694B0();
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                        }
                    }
                    break;
            }
            break;
        case 15:
            if (D_001719C8.c[D_001719C8.slot].f28 != 0) {
                D_001719C8.error = 0x2717;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            if (D_001719C8.c[D_001719C8.slot].save_slot < 0) {
                D_001719C8.error = 0x1D;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.step = 0;
            D_001719C8.state = 0x10;
        case 16:
            switch (D_001719C8.step) {
                case 0:
                    libc_sprintf(name_buffer, D_00171988, D_001719C8.c[D_001719C8.slot].save_slot);
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 2) == 0) D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.step = 2;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status == -7) D_001719C8.error = 0x1E;
                        else if (D_001719C8.status == -5) D_001719C8.error = 0x1F;
                        else if (D_001719C8.status == -4) D_001719C8.error = 0x20;
                        else if (D_001719C8.status == -3) D_001719C8.error = 0x21;
                        else if (D_001719C8.status == -2) D_001719C8.error = 0x22;
                        else D_001719C8.error = 0x26;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    if (mc_seek(D_001719C8.descriptor, 8, 0) == 0) D_001719C8.step = 3;
                    break;
                case 3:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.step = 4;
                    } else if (mc_close(D_001719C8.descriptor) == 0) {
                        D_001719C8.error = 0x26;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                        break;
                    }
                    break;
                case 4:
                    if (mc_write(D_001719C8.descriptor, D_001FB5B8, save_block_size(save_common_sections)) == 0) D_001719C8.step = 5;
                    break;
                case 5:
                    if (D_001719C8.status == save_block_size(save_common_sections)) {
                        D_001719C8.step = 6;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x25;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x1F;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x23;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x24;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x22;
                            else D_001719C8.error = 0x26;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 6:
                    if (mc_seek(D_001719C8.descriptor, D_001719C8.c[0].f2C + 8 + D_001719C8.slotVariant * D_001719C8.c[0].f30, 0) == 0) D_001719C8.step = 7;
                    break;
                case 7:
                    if (D_001719C8.status == D_001719C8.c[0].f2C + 8 + D_001719C8.slotVariant * D_001719C8.c[0].f30) D_001719C8.step = 8;
                    else if (mc_close(D_001719C8.descriptor) == 0) {
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                    }
                    break;
                case 8:
                    if (mc_write(D_001719C8.descriptor, D_002055B8, save_block_size(save_repeated_sections)) == 0) D_001719C8.step = 9;
                    break;
                case 9:
                    if (D_001719C8.status == save_block_size(save_repeated_sections)) {
                        D_001719C8.step = 0xA;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0x25;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -5) D_001719C8.error = 0x1F;
                            else if (D_001719C8.status == -4) D_001719C8.error = 0x23;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x24;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x18;
                            else D_001719C8.error = 0x1C;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 10:
                    if (mc_close(D_001719C8.descriptor) == 0) {
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                    }
                    break;
            }
            break;
        case 17: {
                s32 *ptr;
                ptr = D_0023AC18[0];
                func_001634A8(1);
                func_00163808(0, (s32)ptr, D_001C20C0.f660 + D_001C20C0.f64C, D_001C20C0.f664, 0, 0, 0);
                D_001719C8.step = 0x12;
                D_001719C8.pending = 0;
                break;
            }
        case 18:
            if (D_002069D4[0] == 0) {
                s32 *ptr;
                ptr = D_0023AC18[0];
                D_001719C8.step = 0x13;
                D_001719C8.transferBuffer = (s32)ptr + ptr[4];
            }
            D_001719C8.pending = 0;
            break;
        case 19:
            if (D_001719C8.c[D_001719C8.slot].f28 != 0) {
                D_001719C8.error = 0x2718;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            if (D_001719C8.c[D_001719C8.slot].save_slot < 0) {
                D_001719C8.error = 0x27;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.slotVariant = 0;
            D_001719C8.step = 0;
            D_001719C8.state = 0x14;
        case 20:
            switch (D_001719C8.step) {
                case 0:
                    libc_sprintf(name_buffer, D_00171988, D_001719C8.c[D_001719C8.slot].save_slot);
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 2) == 0) D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        t = save_block_size(save_common_sections);
                        t += save_block_size(save_repeated_sections) * 15;
                        D_001719C8.transferLength = t + 8;
                        if (mc_write(D_001719C8.descriptor, (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0) D_001719C8.step = 2;
                    } else {
                        D_001719C8.error = 0x2B;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                    }
                    break;
                case 2:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0) D_001719C8.step = 3;
                    } else {
                        D_001719C8.errorSlot = D_001719C8.slot;
                        if (D_001719C8.status >= 0) {
                            D_001719C8.error = 0xB;
                            if (mc_close(D_001719C8.descriptor) == 0) {
                                D_001719C8.state = 0;
                                D_001719C8.slot = 0;
                                D_001719C8.pending = 0;
                            }
                        } else {
                            if (D_001719C8.status == -4) D_001719C8.error = 0x28;
                            else if (D_001719C8.status == -3) D_001719C8.error = 0x29;
                            else if (D_001719C8.status == -2) D_001719C8.error = 0x2A;
                            else D_001719C8.error = 0x2D;
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                    }
                    break;
                case 3:
                    if (D_001719C8.status != 0) {
                        D_001719C8.error = 0x2C;
                        D_001719C8.errorSlot = D_001719C8.slot;
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
        case 32:
            D_001719C8.state = 33;
            D_001719C8.step = 0;
            D_001719C8.slotVariant = 0;
            /* fall through */
        case 33:
            switch (D_001719C8.step) {
                case 0:
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port,
                        D_001719C8.c[D_001719C8.slot].slot, D_00171968, 1) == 0)
                        D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.transferBuffer = (s32)D_001FB5B8;
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.transferLength = save_block_size(D_003D8100);
                        if (mc_read(D_001719C8.descriptor,
                            (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0)
                            D_001719C8.step = 2;
                        break;
                    }
                    D_001719C8.error = 0x2E;
                    D_001719C8.errorSlot = D_001719C8.slot;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0) D_001719C8.step = 3;
                        break;
                    }
                    D_001719C8.errorSlot = D_001719C8.slot;
                    if (D_001719C8.status >= 0) {
                        D_001719C8.error = 0x2F;
                        if (mc_close(D_001719C8.descriptor) == 0) {
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                        break;
                    }
                    if (D_001719C8.status == -5) D_001719C8.error = 0x30;
                    else if (D_001719C8.status == -4) D_001719C8.error = 0x31;
                    else if (D_001719C8.status == -3) D_001719C8.error = 0x32;
                    else if (D_001719C8.status == -2) D_001719C8.error = 0x33;
                    else D_001719C8.error = 0x34;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 3:
                    if (D_001719C8.status != 0) {
                        D_001719C8.error = 0x35;
                        D_001719C8.errorSlot = D_001719C8.slot;
                    } else {
                        D_001719C8.c[D_001719C8.slot].f28 = save_section_unpack(D_001FB5B8, D_001FB5B8 + D_001719C8.transferLength, 0, D_003D8100);
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
        case 34:
            D_001719C8.state = 35;
            D_001719C8.step = 0;
            D_001719C8.slotVariant = 0;
            /* fall through */
        case 35:
            switch (D_001719C8.step) {
                case 0:
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port,
                        D_001719C8.c[D_001719C8.slot].slot, D_00171968, 2) == 0)
                        D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.transferLength = save_block_size(D_003D8100) + 8;
                        if (mc_write(D_001719C8.descriptor,
                            (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0)
                            D_001719C8.step = 2;
                        break;
                    }
                    D_001719C8.error = 0x36;
                    D_001719C8.errorSlot = D_001719C8.slot;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0) D_001719C8.step = 3;
                        break;
                    }
                    D_001719C8.errorSlot = D_001719C8.slot;
                    if (D_001719C8.status >= 0) {
                        D_001719C8.error = 0x37;
                        if (mc_close(D_001719C8.descriptor) == 0) {
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                        break;
                    }
                    if (D_001719C8.status == -4) D_001719C8.error = 0x38;
                    else if (D_001719C8.status == -3) D_001719C8.error = 0x39;
                    else if (D_001719C8.status == -2) D_001719C8.error = 0x3A;
                    else D_001719C8.error = 0x3B;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 3:
                    if (D_001719C8.status != 0) {
                        D_001719C8.error = 0x3C;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                        break;
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
        case 24:
            D_001719C8.state = 0x19;
            D_001719C8.step = 0;
            D_001719C8.c[D_001719C8.slot].f1C = 1;
        case 25: {
                s32 q = D_001719C8.step / 5;
                s32 m = D_001719C8.step % 5;
                switch (q) {
                    case 0: libc_sprintf(name_buffer, D_003D0A40, m); break;
                    case 1: libc_sprintf(name_buffer, D_003D0A60, m); break;
                    case 2: libc_sprintf(name_buffer, D_003D0A80, m); break;
                    case 3: *(u8 *)name_buffer = 0; break;
                }
                if (*(u8 *)name_buffer == 0) {
                    D_001719C8.state = 0x1C;
                    D_001719C8.pending = 0;
                } else if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 1) == 0) {
                    D_001719C8.state = 0x1A;
                }
                break;
            }
        case 26:
            if (D_001719C8.status >= 0) {
                D_001719C8.descriptor = D_001719C8.status;
                if (mc_read(D_001719C8.descriptor, D_001FB5B8, 0x2800) == 0) D_001719C8.state = 0x1B;
            } else {
                D_001719C8.pending = 0;
                D_001719C8.state = 0x19;
                D_001719C8.step = (D_001719C8.step / 5 + 1) * 5;
            }
            break;
        case 27:
            if (D_001719C8.status >= 0x2800) {
                SaveChunk *ent;
                if (mc_close(D_001719C8.descriptor) != 0) return;
                if (save_checksum_ok(D_001FB5C0) != 0) {
                    ent = (SaveChunk *)(D_001FB5C0 + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            D_00171BC0.flags |= 0x40;
                            if (ent->d[0x1F] != 0) {
                                D_00171BC0.flags |= 1;
                                D_001719C8.c[D_001719C8.slot].f1C++;
                            }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                D_001719C8.step++;
            } else {
                D_001719C8.step = (D_001719C8.step / 5 + 1) * 5;
            }
            D_001719C8.state = 0x19;
            D_001719C8.pending = 0;
            break;
        case 28:
            D_001719C8.state = 0x1D;
            D_001719C8.step = 0;
            D_001719C8.c[D_001719C8.slot].f1C++;
        case 29:
            switch (D_001719C8.step / 5) {
                case 0: libc_sprintf(name_buffer, D_003D0AA0, D_001719C8.step % 4); break;
                case 1: libc_sprintf(name_buffer, D_003D0AC0, D_001719C8.step % 4); break;
                case 2: libc_sprintf(name_buffer, D_003D0AE0, D_001719C8.step % 4); break;
                case 3: libc_sprintf(name_buffer, D_003D0B00, D_001719C8.step % 4); break;
                case 4: *(u8 *)name_buffer = 0; break;
            }
            if (*(u8 *)name_buffer == 0) {
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            if (func_0013A160(D_001719C8.c[D_001719C8.slot].port, D_001719C8.c[D_001719C8.slot].slot, (char *)name_buffer, 1) == 0) {
                D_001719C8.state = 0x1E;
            }
            break;
        case 30:
            if (D_001719C8.status >= 0) {
                D_001719C8.descriptor = D_001719C8.status;
                if (mc_read(D_001719C8.descriptor, D_001FB5B8, 0x2800) == 0) D_001719C8.state = 0x1F;
            } else {
                D_001719C8.pending = 0;
                D_001719C8.state = 0x1D;
                D_001719C8.step = (D_001719C8.step / 5 + 1) * 5;
            }
            break;
        case 31:
            if (D_001719C8.status >= 0x2800) {
                SaveChunk *ent;
                if (mc_close(D_001719C8.descriptor) != 0) return;
                if (save_checksum_ok(D_001FB5C0) != 0) {
                    ent = (SaveChunk *)(D_001FB5C0 + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            u8 *d = ent->d;
                            D_00171BC0.flags |= 0x80;
                            if (d[0x29] != 0) { D_00171BC0.flags |= 2; D_001719C8.c[D_001719C8.slot].f1C++; }
                            if (d[0x1D] != 0) { D_00171BC0.flags |= 4; D_001719C8.c[D_001719C8.slot].f1C++; }
                            if (d[0x25] != 0) { D_00171BC0.flags |= 8; D_001719C8.c[D_001719C8.slot].f1C++; }
                            if (d[0x2D] != 0) { D_00171BC0.flags |= 0x10; D_001719C8.c[D_001719C8.slot].f1C++; }
                            if (d[0x1C] != 0) { D_00171BC0.flags |= 0x20; D_001719C8.c[D_001719C8.slot].f1C++; }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                D_001719C8.step++;
            } else {
                D_001719C8.step = (D_001719C8.step / 5 + 1) * 5;
            }
            D_001719C8.state = 0x1D;
            D_001719C8.pending = 0;
            break;
        case 38:
            D_001719C8.state = 39;
            D_001719C8.step = 0;
            D_001719C8.slotVariant = 0;
            /* fall through */
        case 39:
            switch (D_001719C8.step) {
                case 0:
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port,
                        D_001719C8.c[D_001719C8.slot].slot, D_001719A8, 1) == 0)
                        D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.transferLength = D_001719C8.c[D_001719C8.slot].f24;
                        if (mc_read(D_001719C8.descriptor,
                            (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0)
                            D_001719C8.step = 2;
                        break;
                    }
                    D_001719C8.error = 0x3D;
                    D_001719C8.errorSlot = D_001719C8.slot;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 2:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0) D_001719C8.step = 3;
                        break;
                    }
                    D_001719C8.errorSlot = D_001719C8.slot;
                    if (D_001719C8.status >= 0) {
                        D_001719C8.error = 0x3E;
                        if (mc_close(D_001719C8.descriptor) == 0) {
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                        break;
                    }
                    if (D_001719C8.status == -5) D_001719C8.error = 0x3F;
                    else if (D_001719C8.status == -4) D_001719C8.error = 0x40;
                    else if (D_001719C8.status == -3) D_001719C8.error = 0x41;
                    else if (D_001719C8.status == -2) D_001719C8.error = 0x42;
                    else D_001719C8.error = 0x43;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 3:
                    if (D_001719C8.status != 0) {
                        D_001719C8.error = 0x44;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                        break;
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
        case 36:
            if ((u32)((D_001719C8.c[D_001719C8.slot].free_kb << 10) + 0x10000)
                < (u32)D_001719C8.c[D_001719C8.slot].f24) {
                D_001719C8.errorSlot = D_001719C8.slot;
                D_001719C8.error = 0x48;
                D_001719C8.state = 0;
                D_001719C8.slot = 0;
                D_001719C8.pending = 0;
                break;
            }
            D_001719C8.step = 0;
            D_001719C8.state = 37;
            D_001719C8.slotVariant = 0;
            /* fall through */
        case 37:
            switch (D_001719C8.step) {
                case 0:
                    if (func_0013A160(D_001719C8.c[D_001719C8.slot].port,
                        D_001719C8.c[D_001719C8.slot].slot, D_001719A8, 0x202) == 0)
                        D_001719C8.step = 1;
                    break;
                case 1:
                    if (D_001719C8.status >= 0) {
                        D_001719C8.descriptor = D_001719C8.status;
                        D_001719C8.transferLength = D_001719C8.c[D_001719C8.slot].f24;
                        if (mc_write(D_001719C8.descriptor, (void *)D_001719C8.transferBuffer, D_001719C8.transferLength) == 0) D_001719C8.step = 2;
                    } else {
                        D_001719C8.error = 0x45;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                    }
                    break;
                case 2:
                    if (D_001719C8.status == D_001719C8.transferLength) {
                        if (mc_close(D_001719C8.descriptor) == 0)
                            D_001719C8.step = 3;
                        break;
                    }
                    D_001719C8.errorSlot = D_001719C8.slot;
                    if (D_001719C8.status >= 0) {
                        D_001719C8.error = 0x46;
                        if (mc_close(D_001719C8.descriptor) == 0) {
                            D_001719C8.state = 0;
                            D_001719C8.slot = 0;
                            D_001719C8.pending = 0;
                        }
                        break;
                    }
                    if (D_001719C8.status == -4) D_001719C8.error = 0x47;
                    else if (D_001719C8.status == -3) D_001719C8.error = 0x48;
                    else if (D_001719C8.status == -2) D_001719C8.error = 0x49;
                    else D_001719C8.error = 0x4A;
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
                case 3:
                    if (D_001719C8.status != 0) {
                        D_001719C8.error = 0x4B;
                        D_001719C8.errorSlot = D_001719C8.slot;
                        D_001719C8.state = 0;
                        D_001719C8.slot = 0;
                        D_001719C8.pending = 0;
                        break;
                    }
                    D_001719C8.state = 0;
                    D_001719C8.slot = 0;
                    D_001719C8.pending = 0;
                    break;
            }
            break;
    }
}
