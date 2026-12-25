#include "common.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 held;
    s32 pressed;
} Pad;

typedef struct {
    u8 pad0000[0x2F00];
    Pad *pad;
} Player;

extern Player *D_003367B8[];
extern Pad *D_0021DDCC;
extern volatile s32 D_00221EEC; /* volatile: the vertical blank handler counts it */
extern s32 D_0021DAD8;
extern s32 D_00221ED4;
extern s32 D_00221ED8;
extern s32 D_00221EA8;

extern s32 func_004F1CA0(void *);
extern void func_00490878(void);
extern void func_004EF790(s32);
extern void func_004F1C90(s32);
extern s32 func_004F0998(u8 *, void **);
extern s32 func_004F0AB0(s32 *, void *, s32);
extern void func_004F09C8(u8 *, s32);
extern void func_004EF3E0(void);
extern s32 func_004F0A08(u8 *, u8 **);
extern s32 func_00145FB0(void *, u8 *, s32, u8 *, s32);
extern void func_004F0A48(u8 *, s32);
extern void func_004EF6A8(void);
extern s32 func_004F22D8(s32);
extern s32 func_004EF408(void);
extern void func_004F0600(s32);
extern s32 func_004F1D20(void *);
extern s32 func_004F1DF0(void *);
extern void func_004F0650(void);
extern void func_004EF830(s32);

/* Plays a movie: feeds the file to the decoders and handles skipping; returns whether it was skipped. */
s32 func_004EF078(void *videoDecoder, u8 *readBuffer, s32 *movieFile)
{
    void *putPtr;
    u8 *getPtr;
    s32 displayStarted = 0;
    s32 skipped = 0;
    u8 *bp = readBuffer + 0x50000;
    s32 audioStarted = 0;
    s32 canSkip = 0;
    s32 bytesLeft = *movieFile;
    s32 bytesToRead = bytesLeft;
    s32 skipRequested;
    s32 putSpace;
    s32 getSize;
    s32 count;
    s32 held;
    s32 pressed;
    s32 i;
    s32 *buffer;

    D_00221EEC = 0;
    while (bytesLeft >= 5 && func_004F1CA0(videoDecoder) != 3) {
        func_00490878();
        /* FAKEMATCH: the address is taken here only because its insn moves `skipRequested = 0` behind it in sched1: that shortens
         * skipRequested's life, and global-alloc gives it $s2 before videoDecoder, as on the disc. */
        buffer = &D_00221EA8;
        held = 0;
        pressed = 0;
        skipRequested = 0;
        {
            Player *player = D_003367B8[0];

            for (i = 0; i < 10; player = D_003367B8[++i]) {
                if (player != 0) {
                    Pad *pad = player->pad;

                    if (pad != 0) {
                        held |= pad->held;
                        pressed |= pad->pressed;
                    }
                }
            }
        }
        held |= D_0021DDCC->held;
        pressed |= D_0021DDCC->pressed;
        if (held == 0) {
            if (audioStarted) {
                if (displayStarted)
                    canSkip = 1;
            }
        }
        if (canSkip) {
            skipRequested = !(D_0021DAD8 & 0x80) && (D_0021DAD8 & ~0xC0) != 2 && (pressed & 0x800);
        }
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            func_004EF790(D_00221ED8);
        }
        if (skipRequested && !skipped) {
            skipped = 1;
            func_004F1C90(D_00221ED4);
        }
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            func_004EF790(D_00221ED8);
        }
        putSpace = func_004F0998(readBuffer, &putPtr);
        if (bytesToRead > 0 && putSpace > 0xFFFF) {
            count = func_004F0AB0(movieFile, putPtr, 0x10000);
            bytesToRead -= count;
            func_004F09C8(readBuffer, count);
        }
        func_004EF3E0();
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            func_004EF790(D_00221ED8);
        }
        getSize = func_004F0A08(readBuffer, &getPtr);
        if (getSize > 0) {
            count = func_00145FB0(videoDecoder, getPtr, getSize, readBuffer, *(s32 *)(bp + 8));
            bytesLeft -= count;
            func_004F0A48(readBuffer, count);
        }
        func_004EF6A8();
        if (!audioStarted && D_00221EEC >= 10) {
            audioStarted = 1;
            func_004EF790(D_00221ED8);
        }
        if (!displayStarted && func_004F22D8(*buffer) && func_004EF408()) {
            func_004F0600(1);
            displayStarted = 1;
        }
    }
    while (func_004F1D20(videoDecoder) == 0) {
        func_004EF6A8();
        func_004EF3E0();
    }
    while (func_004F1DF0(videoDecoder) == 0 && func_004F1CA0(videoDecoder) != 3) {
        func_004EF6A8();
        func_004EF3E0();
    }
    func_004F0650();
    func_004EF830(D_00221ED8);
    return skipped;
}
