#include "common.h"

/* The memory-card save/load state machine: checks both cards, reads the directory, creates, loads,
 * saves and deletes files. The same engine routine as OpenRAC/rac3-decomp src/frontbin/39C410.c and
 * OpenRAC/rac2-decomp src/game/00298F00.c (both used as reference), with eight more states (32-39)
 * for two extra files. Every error path repeats its reset stores; the compiler shares them. */
typedef struct {
    u8 pad[0x64C]; s32 f64C; u8 pad650[0x10]; s32 f660, f664;
} CardAssetSource;
extern CardAssetSource D_001C2040;
extern s32 *D_0023AB18[];
extern u8 D_003D80F0[], D_003D82D0[];
extern s32 func_00468B40(void *);
extern void func_004694B0(void);
extern void func_001634A8(s32);
extern u32 func_00163808(s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    s32 port;  s32 slot;  s32 type;  s32 free;
    s32 f10;   s32 f14;   s16 f18;   s16 f1A;   s32 f1C;
    s32 f20, f24, f28, f2C, f30, f34;
    u8 pad38[0x1C]; s32 f54; u8 pad58[0x1C]; s32 f74;
    u8 pad78[0x1C]; s32 f94; u8 pad98[0x3C];
} CardSlot;
typedef struct {
    CardSlot c[2];
    s32 operation, status, unused1B0, slot, slotVariant, pending, descriptor;
    s32 state, step, pendingState, pollEnd, error, errorSlot, transferBuffer;
    s32 transferLength, unused1E4, pollSlot, pollTicks, blocks;
} CardJob;
typedef struct { u8 p0[0x10]; s32 size; u8 p14[0xC]; u8 name[0x20]; } CardFileEntry;
typedef struct { s32 type; s32 size; u8 d[0x40]; } SaveChunk;
typedef struct { u8 pad[0x20]; u8 flags; } SaveMetadata;
extern CardJob D_00171948;
extern SaveMetadata D_00171B40;
extern CardFileEntry D_00241D40[];
extern u8 D_00241D60[];
extern char D_001718FD[], D_00171928[];
extern char D_00171848[], D_00171860[], D_00171878[], D_0017188D[], D_00171898[], D_001718AD[], D_001718B8[];
extern char D_001718CD[], D_001718E8[], D_0017193D[], D_00171908[];
extern u32 D_0021DE10;
extern char D_0021F178[], D_0021F180[], D_0021F188[], D_003D09E0[], D_003D0A00[], D_003D0A20[];
extern char D_003D0A40[], D_003D0A60[], D_003D0A80[], D_003D0AA0[];
extern s32 D_003D80C0[];
extern s16 D_0020694C[];
extern u8 D_001FB530[], D_001FB538[], D_00205530[];
extern s32 func_0013A7A0(s32, s32 *, s32 *);
extern s32 func_0013A8C0(s32, s32, s32 *, s32 *, s32 *);
extern s32 func_0013AB98(s32, s32);
extern s32 func_0013AD98(s32, s32);
extern s32 func_0013AA40(s32, s32, char *, s32, s32, void *);
extern void func_0011A518(void *, s32, s32);
extern s32 func_0011A8A0(u8 *, char *);
extern s32 func_0011AE00(u8 *, char *, s32);
extern void func_0011A9EC(void *, const char *);
extern s32 func_0011D920(void *, const char *, ...);
extern s32 func_0013A160(s32, s32, char *, s32);
extern s32 func_0013A510(s32, void *, s32);
extern s32 func_0013A628(s32, void *, s32);
extern s32 func_0013A2C0(s32);
extern s32 func_0013A288(s32, s32, char *);
extern s32 func_0013AC68(s32, s32, char *);
extern s32 func_0013A380(s32, s32, s32);
extern s32 func_00468C78(void *, s32, void *);
extern s32 func_00468C38(void *);
extern void func_00468D90(void *, s32, s32);
extern s32 func_00468E58();

void func_00466310(void) {
    s32 found[5];
    char path[0x40];
    s32 t;

    if (D_00171948.pending != 0) {
        D_00171948.pending = func_0013A7A0(1, &D_00171948.operation, &D_00171948.status) == 0;
        return;
    }
    D_00171948.pending = 1;
    switch (D_00171948.state) {
        case 0:
            if ((u32)D_00171948.pollSlot >= 2) D_00171948.pollSlot = 0;
            if (func_0013A8C0(D_00171948.c[D_00171948.pollSlot].port, D_00171948.c[D_00171948.pollSlot].slot, &D_00171948.c[D_00171948.pollSlot].type, &D_00171948.c[D_00171948.pollSlot].free, &D_00171948.c[D_00171948.pollSlot].f14) == 0) D_00171948.state = 1;
            break;
        case 1:
            if (D_00171948.status != 0) {
                D_00171948.c[D_00171948.pollSlot].f18 = -4;
                D_00171948.c[D_00171948.pollSlot].f10 = D_00171948.status;
                D_00171948.c[D_00171948.pollSlot].f28 = -1;
                D_00171948.c[D_00171948.pollSlot].f20 = 0;
                D_00171948.c[D_00171948.pollSlot].f34 = -1;
                D_00171948.c[D_00171948.pollSlot].f54 = -1;
                D_00171948.c[D_00171948.pollSlot].f74 = -1;
                D_00171948.c[D_00171948.pollSlot].f94 = -1;
                D_00171948.c[D_00171948.pollSlot].f1C = 0;
            }
            D_00171948.pollSlot++;
            if (D_00171948.pollEnd < D_00171948.pollSlot && D_00171948.pendingState >= 0) {
                D_00171948.state = 2;
                if (D_00171948.pollEnd >= 0) {
                    if (D_00171948.c[D_00171948.pollEnd].f10 == 0 || D_00171948.pendingState == 0x18) {
                        D_00171948.slot = D_00171948.pollEnd;
                        D_00171948.state = D_00171948.pendingState;
                        D_00171948.error = 0;
                    } else {
                        D_00171948.error = 0x271A;
                    }
                } else {
                    D_00171948.error = 0x271A;
                }
                D_00171948.pendingState = -1;
                D_00171948.pollEnd = -1;
            } else {
                if (D_00171948.pollSlot < 2) D_00171948.state = 0; else D_00171948.state = 2;
                D_00171948.pending = 0;
            }
            break;
        case 2:
            D_00171948.pollTicks++;
            if (D_00171948.pendingState >= 0 || D_00171948.pollTicks > 10) {
                D_00171948.pollTicks = 0;
                D_00171948.pollSlot = 0;
                D_00171948.state = 0;
            }
            D_00171948.pending = 0;
            break;
        case 3:
            if (D_00171948.c[D_00171948.slot].f14 == 0) {
                if (func_0013AB98(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot) == 0) D_00171948.state = 4;
            } else {
                D_00171948.pending = 0;
                D_00171948.state = 2;
            }
            break;
        case 4:
            if (D_00171948.status != 0) {
                D_00171948.error = 1;
                D_00171948.errorSlot = D_00171948.slot;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.state = 0;
            D_00171948.slot = 0;
            D_00171948.pending = 0;
            break;
        case 5:
            if (D_00171948.c[D_00171948.slot].f14 == 0) {
                if (func_0013AD98(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot) == 0) D_00171948.state = 6;
            } else {
                D_00171948.pending = 0;
                D_00171948.state = 2;
            }
            break;
        case 6:
            if (D_00171948.status != 0) {
                D_00171948.error = 2;
                D_00171948.errorSlot = D_00171948.slot;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.state = 0;
            D_00171948.slot = 0;
            D_00171948.pending = 0;
            break;
        case 7:
            if (func_0013AA40(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, D_00171860, 0, 0xD, D_00241D40) == 0) {
                D_00171948.step = 0;
                D_00171948.state = 8;
            }
            break;
        case 8:
            switch (D_00171948.step) {
                case 0:
                    if (D_00171948.status > 0) {
                        s32 i, total, fa, fb, fc, fd, n, total2, blocks;
                        fa = 0;
                        func_0011A518(found, 0, sizeof(found));
                        fb = 0;
                        fc = 0;
                        fd = 0;
                        i = 0;
                        total = 0;
                        for (; i < D_00171948.status; i++) {
                            CardFileEntry *de = &D_00241D40[i];
                            blocks = (u32)(de->size + 0x3FF) >> 10;
                            if (func_0011A8A0(D_00241D40[i].name, D_0017188D) == 0) fa = 1;
                            if (func_0011A8A0(D_00241D40[i].name, D_001718AD) == 0) fb = 1;
                            if (func_0011A8A0(D_00241D40[i].name, D_001718CD) == 0) fc = 1;
                            if (func_0011A8A0(D_00241D40[i].name, D_001718FD) == 0) fd = 1;
                            if (func_0011A8A0(D_00241D40[i].name, D_0017193D) == 0) {
                                D_00171948.c[D_00171948.slot].f24 = de->size;
                                if ((u32)de->size > 0x10000) blocks = 0x40;
                            }
                            total += blocks;
                            if (func_0011AE00(D_00241D40[i].name, D_0021F178, 4) == 0 && func_0011AE00(D_00241D40[i].name + 5, D_0021F180, 4) == 0) {
                                n = de->name[4] - '0';
                                if (n >= 0) {
                                    if (n < 5) found[n] = 1;
                                }
                            }
                        }
                        total2 = total + 1;
                        total = total2 + (D_00171948.status + 1) / 2;
                        if ((u32)(total - 0x18F) < 2 && D_00171948.status == 12 && fa && fb && fc && fd
                            && found[0] && found[1] && found[2] && found[3]) {
                            D_00171948.c[D_00171948.slot].f20 = 0;
                            D_00171948.c[D_00171948.slot].f18 = -1;
                            D_00171948.step = 1;
                            D_00171948.pending = 0;
                            break;
                        }
                        D_00171948.c[D_00171948.slot].f20 = total;
                        D_00171948.c[D_00171948.slot].f18 = -2;
                    } else {
                        D_00171948.c[D_00171948.slot].f18 = -2;
                        if (D_00171948.status == -2) {
                            D_00171948.error = 3;
                            D_00171948.errorSlot = D_00171948.slot;
                        } else if (D_00171948.status >= 0) {
                            D_00171948.c[D_00171948.slot].f18 = -2;
                        } else if (D_00171948.status != -4) {
                            D_00171948.error = 4;
                            D_00171948.errorSlot = D_00171948.slot;
                        }
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 1:
                    func_0011D920(path, D_00171908, 0);
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, path, 1) == 0) D_00171948.step++;
                    break;
                case 2:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.step = 3;
                    } else {
                        D_00171948.c[D_00171948.slot].f18 = -2;
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -7) D_00171948.error = 0x2710;
                        else if (D_00171948.status == -5) D_00171948.error = 0x2711;
                        else if (D_00171948.status == -4) D_00171948.error = 0x2712;
                        else if (D_00171948.status == -3) D_00171948.error = 0x2713;
                        else if (D_00171948.status == -2) D_00171948.error = 3;
                        else D_00171948.error = 4;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 3:
                    D_00171948.transferLength = 8;
                    if (func_0013A510(D_00171948.descriptor, &D_00171948.c[D_00171948.slot].f2C, 8) == 0) D_00171948.step = 4;
                    break;
                case 4:
                    if (D_00171948.status == D_00171948.transferLength) {
                        D_00171948.c[D_00171948.slot].f28 = 0;
                        if (D_00171948.c[D_00171948.slot].f2C != func_00468B40(D_003D80F0)) D_00171948.c[D_00171948.slot].f28++;
                        if (D_00171948.c[D_00171948.slot].f30 != func_00468B40(D_003D82D0)) D_00171948.c[D_00171948.slot].f28++;
                        D_00171948.pending = 0;
                        D_00171948.step = 5;
                    } else {
                        D_00171948.c[D_00171948.slot].f18 = -2;
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x2716;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x2711;
                            else if (D_00171948.status == -4) D_00171948.error = 0x2714;
                            else if (D_00171948.status == -3) D_00171948.error = 0x2715;
                            else if (D_00171948.status == -2) D_00171948.error = 3;
                            else D_00171948.error = 4;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 5:
                    if (func_0013A2C0(D_00171948.descriptor) == 0) {
                        D_00171948.pending = 0;
                        D_00171948.state = 0x15;
                    }
                    break;
            }
            break;
        case 9:
            D_00171948.state = 10;
            D_00171948.blocks = 7;
            D_00171948.step = 0;
            D_00171948.c[D_00171948.slot].f18 = 0;
        case 10:
            switch (D_00171948.step) {
                case 0:
                    if (D_00171948.c[D_00171948.slot].free + D_00171948.c[D_00171948.slot].f20 >= 0x190) {
                        D_00171948.step = 1;
                    } else {
                        D_00171948.error = 7;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 1:
                    if (func_0013A288(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, D_00171848) == 0) D_00171948.step = 2;
                    break;
                case 2:
                    if (D_00171948.status == 0 || D_00171948.status == -4) {
                        D_00171948.step = 3;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -3) D_00171948.error = 7;
                        else if (D_00171948.status == -2) D_00171948.error = 6;
                        else D_00171948.error = 0xD;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                    }
                    break;
                case 3: {
                        s32 *ptr;
                        ptr = D_0023AB18[0];
                        func_001634A8(1);
                        func_00163808(0, (s32)ptr, D_001C2040.f660 + D_001C2040.f64C, D_001C2040.f664, 0, 0, 0);
                        D_00171948.step = 4;
                        D_00171948.pending = 0;
                        break;
                    }
                case 4:
                    if (D_0020694C[0] == 0) D_00171948.step = 5;
                    D_00171948.pending = 0;
                    break;
                case 5: case 9: case 13: case 17: case 21: case 26:
                    switch (D_00171948.step) {
                        case 5: func_0011A9EC(found, D_00171878); break;
                        case 9: func_0011A9EC(found, D_00171898); break;
                        case 26: func_0011A9EC(found, D_001718B8); break;
                        case 13: func_0011A9EC(found, D_001718E8); break;
                        case 17: func_0011A9EC(found, D_00171928); break;
                        case 21: func_0011D920(found, D_00171908, D_00171948.c[D_00171948.slot].f18); break;
                    }
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 0x203) == 0) {
                        D_00171948.descriptor = -1;
                        D_00171948.step++;
                    }
                    break;
                case 6: case 10: case 14: case 18: case 22: case 27:
                    if (D_00171948.status >= 0) {
                        s32 *ptr = D_0023AB18[0];
                        if (D_00171948.descriptor < 0) D_00171948.descriptor = D_00171948.status;
                        switch (D_00171948.step) {
                            case 6:
                                D_00171948.transferLength = 0x3C4;
                                D_00171948.transferBuffer = (s32)ptr + ptr[0];
                                D_00171948.blocks++;
                                break;
                            case 10:
                                D_00171948.transferLength = ptr[3];
                                D_00171948.transferBuffer = (s32)ptr + ptr[2];
                                D_00171948.blocks += (D_00171948.transferLength + 0x3FF) >> 10;
                                break;
                            case 27:
                                D_00171948.transferLength = (0x190 - D_00171948.blocks) << 10;
                                D_00171948.transferBuffer = (s32)&D_0021DE10;
                                break;
                            case 14: {
                                    s32 n = func_00468C78(D_001FB530, 0, D_003D80C0);
                                    D_00171948.transferBuffer = (s32)D_001FB530;
                                    D_00171948.transferLength = n;
                                    D_00171948.blocks += (D_00171948.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                            case 18:
                                ((s32 *)D_001FB530)[0] = 0;
                                D_00171948.transferLength = 0x10000;
                                D_00171948.blocks += 0x40;
                                D_00171948.transferBuffer = (s32)D_001FB530;
                                ((s32 *)D_001FB530)[1] = 0;
                                break;
                            case 22: {
                                    s32 n = func_00468B40(D_003D80F0);
                                    n += func_00468B40(D_003D82D0) * 15;
                                    D_00171948.transferLength = n + 8;
                                    D_00171948.transferBuffer = (s32)ptr + ptr[4];
                                    D_00171948.blocks += (D_00171948.transferLength + 0x3FF) >> 10;
                                    break;
                                }
                        }
                        if (func_0013A628(D_00171948.descriptor, (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0) D_00171948.step++;
                    } else {
                        D_00171948.error = 0xA;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                    }
                    break;
                case 7: case 11: case 15: case 19: case 23: case 28:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0) D_00171948.step++;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0xB;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -4) D_00171948.error = 8;
                            else if (D_00171948.status == -3) D_00171948.error = 7;
                            else if (D_00171948.status == -2) D_00171948.error = 6;
                            else D_00171948.error = 0xD;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 8: case 12: case 16: case 20: case 24:
                    if (D_00171948.status == 0) {
                        D_00171948.step++;
                    } else {
                        D_00171948.error = 0xC;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 25:
                    if (++D_00171948.c[D_00171948.slot].f18 < 5) D_00171948.step = 0x15;
                    else D_00171948.step++;
                    D_00171948.pending = 0;
                    break;
                case 29:
                    D_00171948.c[D_00171948.slot].f2C = func_00468B40(D_003D80F0);
                    D_00171948.c[D_00171948.slot].f30 = func_00468B40(D_003D82D0);
                    D_00171948.c[D_00171948.slot].f18 = -1;
                    D_00171948.c[D_00171948.slot].f28 = 0;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    break;
            }
            break;
        case 11:
            D_00171948.state = 12;
            D_00171948.step = 0;
            D_00171948.c[D_00171948.slot].f18 = -2;
        case 12:
            switch (D_00171948.step) {
                case 0:
                    if (func_0013AA40(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, D_00171860, 0, 1, D_00241D40) == 0) D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status == 1) {
                        func_0011D920(found, D_0021F188, D_00171848, D_00241D60);
                        if (func_0013AC68(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found) == 0) D_00171948.step = 2;
                        break;
                    }
                    if (D_00171948.status == 0) {
                        D_00171948.step = 3;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -5) D_00171948.error = 0x10;
                        else if (D_00171948.status == -4) D_00171948.error = 0xF;
                        else if (D_00171948.status == -2) D_00171948.error = 0xE;
                        else D_00171948.error = 0x12;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 2:
                    if (func_0013AA40(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, D_00171860, 1, 1, D_00241D40) == 0) D_00171948.step = 1;
                    break;
                case 3:
                    if (func_0013AC68(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, D_00171848) == 0) D_00171948.step = 4;
                    break;
                case 4:
                    if (D_00171948.status != 0) {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -6) D_00171948.error = 0x11;
                        else if (D_00171948.status == -5) D_00171948.error = 0x10;
                        else if (D_00171948.status == -4) D_00171948.error = 0xF;
                        else if (D_00171948.status == -2) D_00171948.error = 0xE;
                        else D_00171948.error = 0x12;
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
        case 21:
            D_00171948.state = 0x16;
            D_00171948.c[D_00171948.slot].f1A = -1;
            D_00171948.slotVariant = 0;
            break;
        case 22:
            D_00171948.c[D_00171948.slot].f1A++;
            if (D_00171948.c[D_00171948.slot].f1A < 5) {
                D_00171948.step = 0;
                D_00171948.state = 0x17;
            } else {
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
            }
            break;
        case 13:
            if (D_00171948.c[D_00171948.slot].f18 < 0) {
                D_00171948.error = 0x13;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.slotVariant = 0;
            D_00171948.step = 0;
            D_00171948.state = 14;
        case 14:
        case 23:
            switch (D_00171948.step) {
                case 0:
                    if (D_00171948.state == 0x17) func_0011D920(found, D_00171908, D_00171948.c[D_00171948.slot].f1A);
                    else func_0011D920(found, D_00171908, D_00171948.c[D_00171948.slot].f18);
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 1) == 0) D_00171948.step++;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.step = 2;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -7) D_00171948.error = 0x14;
                        else if (D_00171948.status == -5) D_00171948.error = 0x15;
                        else if (D_00171948.status == -4) D_00171948.error = 0x16;
                        else if (D_00171948.status == -3) D_00171948.error = 0x17;
                        else if (D_00171948.status == -2) D_00171948.error = 0x18;
                        else D_00171948.error = 0x1C;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 2:
                    D_00171948.transferLength = 8;
                    if (func_0013A510(D_00171948.descriptor, &D_00171948.c[D_00171948.slot].f2C, 8) == 0) D_00171948.step = 3;
                    break;
                case 3:
                    if (D_00171948.status == D_00171948.transferLength) {
                        D_00171948.pending = 0;
                        D_00171948.step = 4;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x1B;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x15;
                            else if (D_00171948.status == -4) D_00171948.error = 0x19;
                            else if (D_00171948.status == -3) D_00171948.error = 0x1A;
                            else if (D_00171948.status == -2) D_00171948.error = 0x18;
                            else D_00171948.error = 0x1C;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 4:
                    D_00171948.transferLength = D_00171948.c[D_00171948.slot].f2C;
                    if (func_0013A510(D_00171948.descriptor, D_001FB530, D_00171948.transferLength) == 0) D_00171948.step = 5;
                    break;
                case 5:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (D_00171948.state == 0x17) {
                            func_00468D90(D_001FB530, D_00171948.slot, D_00171948.c[D_00171948.slot].f1A);
                            D_00171948.step = 8;
                        } else {
                            D_00171948.c[D_00171948.slot].f28 = func_00468E58(D_001FB530, D_001FB530 + D_00171948.status, 0, D_003D80F0);
                            D_00171948.step = 6;
                        }
                        D_00171948.pending = 0;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x1B;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x15;
                            else if (D_00171948.status == -4) D_00171948.error = 0x19;
                            else if (D_00171948.status == -3) D_00171948.error = 0x1A;
                            else if (D_00171948.status == -2) D_00171948.error = 0x18;
                            else D_00171948.error = 0x1C;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 6:
                    D_00171948.transferLength = D_00171948.c[D_00171948.slot].f30;
                    if (func_0013A510(D_00171948.descriptor, D_00205530, D_00171948.transferLength) == 0) D_00171948.step = 7;
                    break;
                case 7:
                    if (D_00171948.status == D_00171948.transferLength) {
                        D_00171948.c[D_00171948.slot].f28 += func_00468E58(D_00205530, D_00205530 + D_00171948.status, D_00171948.slotVariant, D_003D82D0);
                        D_00171948.slotVariant++;
                        if (D_00171948.slotVariant < 15) D_00171948.step = 6;
                        else D_00171948.step = 8;
                        D_00171948.pending = 0;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x1B;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x15;
                            else if (D_00171948.status == -4) D_00171948.error = 0x19;
                            else if (D_00171948.status == -3) D_00171948.error = 0x1A;
                            else if (D_00171948.status == -2) D_00171948.error = 0x18;
                            else D_00171948.error = 0x1C;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 8:
                    if (func_0013A2C0(D_00171948.descriptor) == 0) {
                        if (D_00171948.state == 0x17) {
                            D_00171948.pending = 0;
                            D_00171948.state = 0x16;
                        } else {
                            func_004694B0();
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                        }
                    }
                    break;
            }
            break;
        case 15:
            if (D_00171948.c[D_00171948.slot].f28 != 0) {
                D_00171948.error = 0x2717;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            if (D_00171948.c[D_00171948.slot].f18 < 0) {
                D_00171948.error = 0x1D;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.step = 0;
            D_00171948.state = 0x10;
        case 16:
            switch (D_00171948.step) {
                case 0:
                    func_0011D920(found, D_00171908, D_00171948.c[D_00171948.slot].f18);
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 2) == 0) D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.step = 2;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status == -7) D_00171948.error = 0x1E;
                        else if (D_00171948.status == -5) D_00171948.error = 0x1F;
                        else if (D_00171948.status == -4) D_00171948.error = 0x20;
                        else if (D_00171948.status == -3) D_00171948.error = 0x21;
                        else if (D_00171948.status == -2) D_00171948.error = 0x22;
                        else D_00171948.error = 0x26;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    D_00171948.pending = 0;
                    break;
                case 2:
                    if (func_0013A380(D_00171948.descriptor, 8, 0) == 0) D_00171948.step = 3;
                    break;
                case 3:
                    if (D_00171948.status >= 0) {
                        D_00171948.step = 4;
                    } else if (func_0013A2C0(D_00171948.descriptor) == 0) {
                        D_00171948.error = 0x26;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                        break;
                    }
                    break;
                case 4:
                    if (func_0013A628(D_00171948.descriptor, D_001FB530, func_00468B40(D_003D80F0)) == 0) D_00171948.step = 5;
                    break;
                case 5:
                    if (D_00171948.status == func_00468B40(D_003D80F0)) {
                        D_00171948.step = 6;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x25;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x1F;
                            else if (D_00171948.status == -4) D_00171948.error = 0x23;
                            else if (D_00171948.status == -3) D_00171948.error = 0x24;
                            else if (D_00171948.status == -2) D_00171948.error = 0x22;
                            else D_00171948.error = 0x26;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 6:
                    if (func_0013A380(D_00171948.descriptor, D_00171948.c[0].f2C + 8 + D_00171948.slotVariant * D_00171948.c[0].f30, 0) == 0) D_00171948.step = 7;
                    break;
                case 7:
                    if (D_00171948.status == D_00171948.c[0].f2C + 8 + D_00171948.slotVariant * D_00171948.c[0].f30) D_00171948.step = 8;
                    else if (func_0013A2C0(D_00171948.descriptor) == 0) {
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                    }
                    break;
                case 8:
                    if (func_0013A628(D_00171948.descriptor, D_00205530, func_00468B40(D_003D82D0)) == 0) D_00171948.step = 9;
                    break;
                case 9:
                    if (D_00171948.status == func_00468B40(D_003D82D0)) {
                        D_00171948.step = 0xA;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0x25;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -5) D_00171948.error = 0x1F;
                            else if (D_00171948.status == -4) D_00171948.error = 0x23;
                            else if (D_00171948.status == -3) D_00171948.error = 0x24;
                            else if (D_00171948.status == -2) D_00171948.error = 0x18;
                            else D_00171948.error = 0x1C;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 10:
                    if (func_0013A2C0(D_00171948.descriptor) == 0) {
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                    }
                    break;
            }
            break;
        case 17: {
                s32 *ptr;
                ptr = D_0023AB18[0];
                func_001634A8(1);
                func_00163808(0, (s32)ptr, D_001C2040.f660 + D_001C2040.f64C, D_001C2040.f664, 0, 0, 0);
                D_00171948.step = 0x12;
                D_00171948.pending = 0;
                break;
            }
        case 18:
            if (D_0020694C[0] == 0) {
                s32 *ptr;
                ptr = D_0023AB18[0];
                D_00171948.step = 0x13;
                D_00171948.transferBuffer = (s32)ptr + ptr[4];
            }
            D_00171948.pending = 0;
            break;
        case 19:
            if (D_00171948.c[D_00171948.slot].f28 != 0) {
                D_00171948.error = 0x2718;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            if (D_00171948.c[D_00171948.slot].f18 < 0) {
                D_00171948.error = 0x27;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.slotVariant = 0;
            D_00171948.step = 0;
            D_00171948.state = 0x14;
        case 20:
            switch (D_00171948.step) {
                case 0:
                    func_0011D920(found, D_00171908, D_00171948.c[D_00171948.slot].f18);
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 2) == 0) D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        t = func_00468B40(D_003D80F0);
                        t += func_00468B40(D_003D82D0) * 15;
                        D_00171948.transferLength = t + 8;
                        if (func_0013A628(D_00171948.descriptor, (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0) D_00171948.step = 2;
                    } else {
                        D_00171948.error = 0x2B;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                    }
                    break;
                case 2:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0) D_00171948.step = 3;
                    } else {
                        D_00171948.errorSlot = D_00171948.slot;
                        if (D_00171948.status >= 0) {
                            D_00171948.error = 0xB;
                            if (func_0013A2C0(D_00171948.descriptor) == 0) {
                                D_00171948.state = 0;
                                D_00171948.slot = 0;
                                D_00171948.pending = 0;
                            }
                        } else {
                            if (D_00171948.status == -4) D_00171948.error = 0x28;
                            else if (D_00171948.status == -3) D_00171948.error = 0x29;
                            else if (D_00171948.status == -2) D_00171948.error = 0x2A;
                            else D_00171948.error = 0x2D;
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                    }
                    break;
                case 3:
                    if (D_00171948.status != 0) {
                        D_00171948.error = 0x2C;
                        D_00171948.errorSlot = D_00171948.slot;
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
        case 32:
            D_00171948.state = 33;
            D_00171948.step = 0;
            D_00171948.slotVariant = 0;
            /* fall through */
        case 33:
            switch (D_00171948.step) {
                case 0:
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port,
                        D_00171948.c[D_00171948.slot].slot, D_001718E8, 1) == 0)
                        D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.transferBuffer = (s32)D_001FB530;
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.transferLength = func_00468B40(D_003D80C0);
                        if (func_0013A510(D_00171948.descriptor,
                            (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0)
                            D_00171948.step = 2;
                        break;
                    }
                    D_00171948.error = 0x2E;
                    D_00171948.errorSlot = D_00171948.slot;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 2:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0) D_00171948.step = 3;
                        break;
                    }
                    D_00171948.errorSlot = D_00171948.slot;
                    if (D_00171948.status >= 0) {
                        D_00171948.error = 0x2F;
                        if (func_0013A2C0(D_00171948.descriptor) == 0) {
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                        break;
                    }
                    if (D_00171948.status == -5) D_00171948.error = 0x30;
                    else if (D_00171948.status == -4) D_00171948.error = 0x31;
                    else if (D_00171948.status == -3) D_00171948.error = 0x32;
                    else if (D_00171948.status == -2) D_00171948.error = 0x33;
                    else D_00171948.error = 0x34;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 3:
                    if (D_00171948.status != 0) {
                        D_00171948.error = 0x35;
                        D_00171948.errorSlot = D_00171948.slot;
                    } else {
                        D_00171948.c[D_00171948.slot].f28 = func_00468E58(D_001FB530, D_001FB530 + D_00171948.transferLength, 0, D_003D80C0);
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
        case 34:
            D_00171948.state = 35;
            D_00171948.step = 0;
            D_00171948.slotVariant = 0;
            /* fall through */
        case 35:
            switch (D_00171948.step) {
                case 0:
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port,
                        D_00171948.c[D_00171948.slot].slot, D_001718E8, 2) == 0)
                        D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.transferLength = func_00468B40(D_003D80C0) + 8;
                        if (func_0013A628(D_00171948.descriptor,
                            (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0)
                            D_00171948.step = 2;
                        break;
                    }
                    D_00171948.error = 0x36;
                    D_00171948.errorSlot = D_00171948.slot;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 2:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0) D_00171948.step = 3;
                        break;
                    }
                    D_00171948.errorSlot = D_00171948.slot;
                    if (D_00171948.status >= 0) {
                        D_00171948.error = 0x37;
                        if (func_0013A2C0(D_00171948.descriptor) == 0) {
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                        break;
                    }
                    if (D_00171948.status == -4) D_00171948.error = 0x38;
                    else if (D_00171948.status == -3) D_00171948.error = 0x39;
                    else if (D_00171948.status == -2) D_00171948.error = 0x3A;
                    else D_00171948.error = 0x3B;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 3:
                    if (D_00171948.status != 0) {
                        D_00171948.error = 0x3C;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                        break;
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
        case 24:
            D_00171948.state = 0x19;
            D_00171948.step = 0;
            D_00171948.c[D_00171948.slot].f1C = 1;
        case 25: {
                s32 q = D_00171948.step / 5;
                s32 m = D_00171948.step % 5;
                switch (q) {
                    case 0: func_0011D920(found, D_003D09E0, m); break;
                    case 1: func_0011D920(found, D_003D0A00, m); break;
                    case 2: func_0011D920(found, D_003D0A20, m); break;
                    case 3: *(u8 *)found = 0; break;
                }
                if (*(u8 *)found == 0) {
                    D_00171948.state = 0x1C;
                    D_00171948.pending = 0;
                } else if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 1) == 0) {
                    D_00171948.state = 0x1A;
                }
                break;
            }
        case 26:
            if (D_00171948.status >= 0) {
                D_00171948.descriptor = D_00171948.status;
                if (func_0013A510(D_00171948.descriptor, D_001FB530, 0x2800) == 0) D_00171948.state = 0x1B;
            } else {
                D_00171948.pending = 0;
                D_00171948.state = 0x19;
                D_00171948.step = (D_00171948.step / 5 + 1) * 5;
            }
            break;
        case 27:
            if (D_00171948.status >= 0x2800) {
                SaveChunk *ent;
                if (func_0013A2C0(D_00171948.descriptor) != 0) return;
                if (func_00468C38(D_001FB538) != 0) {
                    ent = (SaveChunk *)(D_001FB538 + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            D_00171B40.flags |= 0x40;
                            if (ent->d[0x1F] != 0) {
                                D_00171B40.flags |= 1;
                                D_00171948.c[D_00171948.slot].f1C++;
                            }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                D_00171948.step++;
            } else {
                D_00171948.step = (D_00171948.step / 5 + 1) * 5;
            }
            D_00171948.state = 0x19;
            D_00171948.pending = 0;
            break;
        case 28:
            D_00171948.state = 0x1D;
            D_00171948.step = 0;
            D_00171948.c[D_00171948.slot].f1C++;
        case 29:
            switch (D_00171948.step / 5) {
                case 0: func_0011D920(found, D_003D0A40, D_00171948.step % 4); break;
                case 1: func_0011D920(found, D_003D0A60, D_00171948.step % 4); break;
                case 2: func_0011D920(found, D_003D0A80, D_00171948.step % 4); break;
                case 3: func_0011D920(found, D_003D0AA0, D_00171948.step % 4); break;
                case 4: *(u8 *)found = 0; break;
            }
            if (*(u8 *)found == 0) {
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            if (func_0013A160(D_00171948.c[D_00171948.slot].port, D_00171948.c[D_00171948.slot].slot, (char *)found, 1) == 0) {
                D_00171948.state = 0x1E;
            }
            break;
        case 30:
            if (D_00171948.status >= 0) {
                D_00171948.descriptor = D_00171948.status;
                if (func_0013A510(D_00171948.descriptor, D_001FB530, 0x2800) == 0) D_00171948.state = 0x1F;
            } else {
                D_00171948.pending = 0;
                D_00171948.state = 0x1D;
                D_00171948.step = (D_00171948.step / 5 + 1) * 5;
            }
            break;
        case 31:
            if (D_00171948.status >= 0x2800) {
                SaveChunk *ent;
                if (func_0013A2C0(D_00171948.descriptor) != 0) return;
                if (func_00468C38(D_001FB538) != 0) {
                    ent = (SaveChunk *)(D_001FB538 + 8);
                    while (ent->type != -1) {
                        if (ent->type == 10) {
                            u8 *d = ent->d;
                            D_00171B40.flags |= 0x80;
                            if (d[0x29] != 0) { D_00171B40.flags |= 2; D_00171948.c[D_00171948.slot].f1C++; }
                            if (d[0x1D] != 0) { D_00171B40.flags |= 4; D_00171948.c[D_00171948.slot].f1C++; }
                            if (d[0x25] != 0) { D_00171B40.flags |= 8; D_00171948.c[D_00171948.slot].f1C++; }
                            if (d[0x2D] != 0) { D_00171B40.flags |= 0x10; D_00171948.c[D_00171948.slot].f1C++; }
                            if (d[0x1C] != 0) { D_00171B40.flags |= 0x20; D_00171948.c[D_00171948.slot].f1C++; }
                            break;
                        }
                        ent = (SaveChunk *)((u8 *)ent + ((ent->size + 3) / 4 * 4 + 8));
                    }
                }
                D_00171948.step++;
            } else {
                D_00171948.step = (D_00171948.step / 5 + 1) * 5;
            }
            D_00171948.state = 0x1D;
            D_00171948.pending = 0;
            break;
        case 38:
            D_00171948.state = 39;
            D_00171948.step = 0;
            D_00171948.slotVariant = 0;
            /* fall through */
        case 39:
            switch (D_00171948.step) {
                case 0:
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port,
                        D_00171948.c[D_00171948.slot].slot, D_00171928, 1) == 0)
                        D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.transferLength = D_00171948.c[D_00171948.slot].f24;
                        if (func_0013A510(D_00171948.descriptor,
                            (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0)
                            D_00171948.step = 2;
                        break;
                    }
                    D_00171948.error = 0x3D;
                    D_00171948.errorSlot = D_00171948.slot;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 2:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0) D_00171948.step = 3;
                        break;
                    }
                    D_00171948.errorSlot = D_00171948.slot;
                    if (D_00171948.status >= 0) {
                        D_00171948.error = 0x3E;
                        if (func_0013A2C0(D_00171948.descriptor) == 0) {
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                        break;
                    }
                    if (D_00171948.status == -5) D_00171948.error = 0x3F;
                    else if (D_00171948.status == -4) D_00171948.error = 0x40;
                    else if (D_00171948.status == -3) D_00171948.error = 0x41;
                    else if (D_00171948.status == -2) D_00171948.error = 0x42;
                    else D_00171948.error = 0x43;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 3:
                    if (D_00171948.status != 0) {
                        D_00171948.error = 0x44;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                        break;
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
        case 36:
            if ((u32)((D_00171948.c[D_00171948.slot].free << 10) + 0x10000)
                < (u32)D_00171948.c[D_00171948.slot].f24) {
                D_00171948.errorSlot = D_00171948.slot;
                D_00171948.error = 0x48;
                D_00171948.state = 0;
                D_00171948.slot = 0;
                D_00171948.pending = 0;
                break;
            }
            D_00171948.step = 0;
            D_00171948.state = 37;
            D_00171948.slotVariant = 0;
            /* fall through */
        case 37:
            switch (D_00171948.step) {
                case 0:
                    if (func_0013A160(D_00171948.c[D_00171948.slot].port,
                        D_00171948.c[D_00171948.slot].slot, D_00171928, 0x202) == 0)
                        D_00171948.step = 1;
                    break;
                case 1:
                    if (D_00171948.status >= 0) {
                        D_00171948.descriptor = D_00171948.status;
                        D_00171948.transferLength = D_00171948.c[D_00171948.slot].f24;
                        if (func_0013A628(D_00171948.descriptor, (void *)D_00171948.transferBuffer, D_00171948.transferLength) == 0) D_00171948.step = 2;
                    } else {
                        D_00171948.error = 0x45;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                    }
                    break;
                case 2:
                    if (D_00171948.status == D_00171948.transferLength) {
                        if (func_0013A2C0(D_00171948.descriptor) == 0)
                            D_00171948.step = 3;
                        break;
                    }
                    D_00171948.errorSlot = D_00171948.slot;
                    if (D_00171948.status >= 0) {
                        D_00171948.error = 0x46;
                        if (func_0013A2C0(D_00171948.descriptor) == 0) {
                            D_00171948.state = 0;
                            D_00171948.slot = 0;
                            D_00171948.pending = 0;
                        }
                        break;
                    }
                    if (D_00171948.status == -4) D_00171948.error = 0x47;
                    else if (D_00171948.status == -3) D_00171948.error = 0x48;
                    else if (D_00171948.status == -2) D_00171948.error = 0x49;
                    else D_00171948.error = 0x4A;
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
                case 3:
                    if (D_00171948.status != 0) {
                        D_00171948.error = 0x4B;
                        D_00171948.errorSlot = D_00171948.slot;
                        D_00171948.state = 0;
                        D_00171948.slot = 0;
                        D_00171948.pending = 0;
                        break;
                    }
                    D_00171948.state = 0;
                    D_00171948.slot = 0;
                    D_00171948.pending = 0;
                    break;
            }
            break;
    }
}
