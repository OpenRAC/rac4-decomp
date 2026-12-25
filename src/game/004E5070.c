/* cflags: -mvu0-use-vf0-vf8 */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct {
    s32 first;
    s32 second;
} Extent;

typedef struct {
    s32 f0;
    s32 base;
    Extent entries[1];
} DiscTable;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x40];
    s32 fB8;
} DisplayState;

typedef struct {
    s32 f0;
    u8 pad4[0x5C];
    s32 count;
    u8 f64;
} MovieQueue;

typedef struct {
    u64 key;
    s32 f8;
    s32 fC;
} CacheEntry;

extern s32 D_00171FC8[];
extern s32 D_00221E00;
extern s32 D_00221E04;
extern Extent *D_00221E08;
extern s32 D_00221E0C;
extern s32 D_00221E10;
extern s32 D_00221E28;
extern s32 D_0021DAD8;
extern s32 pending_game_state;
extern u8 D_0021DD84;
extern s32 D_0023AB00[];
extern MovieQueue D_0023A800;
extern s32 memcard_state[];
extern u8 D_00171D38[];
extern DiscTable D_001C2040;
extern DisplayState level_load_state;
extern CacheEntry D_00237D40[];

extern void fill_words(void *, s32, s32);
extern void popup_queue_flush(MovieQueue *);
extern s32 func_0047F768(s32, s32);
extern void func_004E7830(s32);
extern void func_004577B0(void);
extern void func_004E7708(void);
extern void func_00126E20(s32);
extern void func_004E4C50(s32);
extern void memcard_update(void);
extern s32 func_00159488(s32);
extern s32 func_001593C8(s32, s32, s32, void *);
extern void func_004E4CD8(s32, s32, s32, s32, s32, s32);
extern s32 func_004E4D38(s32, s32);
extern s32 func_004EEEB0(s32, s32, s32 (*)(s32, s32), s32, s32);
extern s32 func_004E2AF8(s32);
extern s32 popup_queue_pop(MovieQueue *, s32 *, s32 *);
extern void sceGsSyncVCallback(void (*)(void));
extern void func_001599A8(void);
extern void func_00131A08(s32, s32);
extern void func_004E49D0(void);
extern void joint_pool_update_poses(void);
extern void func_004E7638(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern void func_00499D30(void);

/* Plays the movie that is set up and every one that should follow it. The three pairs replace the
 * play, stream and work buffers and their sizes when they are given. */
void func_004E5070(s32 playBuffer, s32 playSize, s32 streamBuffer, s32 streamSize, s32 workBuffer, s32 workSize) {
    u8 readMode[16];
    s32 nextMovie;
    s32 nextFlag;
    s32 buffer;
    s32 size;
    s32 stream;
    s32 streamLength;
    s32 work;
    s32 workLength;
    s32 subtitles;
    s32 result;
    s32 quit;
    s32 index;
    u8 *options;

    fill_words(D_00171FC8, 0x400, 0x18);
    if (D_00221E04 == 0) {
        popup_queue_flush(&D_0023A800);
        func_0047F768(0, 0);
        return;
    }
    buffer = D_0023AB00[5];
    size = 0xF8000;
    stream = D_0023AB00[6];
    streamLength = 0xC0000;
    work = D_0023AB00[3];
    workLength = D_00221E28 << 1;
    if (playBuffer != 0) {
        buffer = playBuffer;
        size = playSize;
    }
    if (streamBuffer != 0) {
        stream = streamBuffer;
        streamLength = streamSize;
    }
    if (workBuffer != 0) {
        work = workBuffer;
        workLength = workSize;
    }
    subtitles = D_0023AB00[5] + 0xF8000;
    func_004E7830(1);
    func_004577B0();
    func_004E7708();
    func_004E7830(1);
    func_00126E20(0);
    func_004E4C50(1);
    while (memcard_state[0x1C4 / 4] >= 3 || memcard_state[0x1CC / 4] >= 0) {
        memcard_update();
    }
    nextFlag = -1;
    nextMovie = 0;
    quit = 0;
    do {
        if (D_00221E08 != 0 && D_00221E08->first != 0) {
            readMode[0] = 100;
            readMode[1] = D_0021DD84;
            readMode[2] = 0;
            func_00159488(0);
            func_001593C8(D_00221E08->first + D_001C2040.base, 16, subtitles, readMode);
            func_00159488(0);
            level_load_state.fB8 = subtitles;
        } else {
            level_load_state.fB8 = 0;
        }
        level_load_state.f74 = 0;
        func_004E4CD8(buffer, size, stream, streamLength, work, workLength);
        result = func_004EEEB0(D_00221E00, D_00221E04, func_004E4D38, D_00221E0C, D_00221E10);
        {
            MovieQueue *queue = &D_0023A800;

            s32 cancelled = result == 1;

            if (cancelled) {
                queue->f64 = 1;
            }
            if (result != 0 && !(D_0021DAD8 & 0x40)) {
                queue->f64 = 1;
                popup_queue_flush(queue);
            }
        }
        if (D_0023A800.f0 != 0) {
            switch (++D_0023A800.f0) {
            case 2:
                D_00221E10 = 0;
                D_0021DAD8 = 1;
                index = func_004E2AF8(0);
                break;
            case 3:
                options = D_00171D38;
                if (options[0xB3] == 0) {
                    D_00221E10 = 1;
                    D_0021DAD8 = 0;
                    index = func_004E2AF8(1);
                } else {
                    D_00221E10 = 0;
                    D_0021DAD8 = 1;
                    index = func_004E2AF8(0);
                }
                D_0023A800.f0 = 1;
                break;
            default:
                D_00221E10 = 0;
                D_0021DAD8 = 1;
                index = func_004E2AF8(0);
                D_0023A800.f0 = 1;
                break;
            }
            D_00221E08 = &D_001C2040.entries[index * 2];
            D_00221E00 = D_001C2040.entries[index * 2 + 1].first + D_001C2040.base;
            D_00221E04 = D_001C2040.entries[index * 2 + 1].second;
        } else if (D_0023A800.count == 0) {
            quit = 1;
        } else {
            popup_queue_pop(&D_0023A800, &nextMovie, &nextFlag);
            if (nextFlag == 0) {
                D_00221E10 = nextMovie == 0x18;
                index = func_004E2AF8(nextMovie);
                D_00221E08 = &D_001C2040.entries[index * 2];
                D_00221E00 = D_001C2040.entries[index * 2 + 1].first + D_001C2040.base;
                D_00221E04 = D_001C2040.entries[index * 2 + 1].second;
            } else if (nextFlag == 1) {
                quit = 1;
            }
        }
    } while (!quit);
    func_00159488(0);
    sceGsSyncVCallback(func_001599A8);
    func_00131A08(0, 0);
    func_004E49D0();
    D_00237D40[1].key = 0;
    joint_pool_update_poses();
    func_004E7638();
    if (result == 0 && nextFlag == 1) {
        func_0047F568(2, 2, nextMovie, 0, 0);
    } else {
        func_0047F768(0, 0);
        if (pending_game_state == 3) {
            func_00499D30();
        }
    }
}
