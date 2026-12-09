/* cflags: -mno-split-addresses */
/* SIZE ours 848 / disc 984.
 * The event and removal paths are present; table reloads and record-copy code generation differ.
 * venv/Scripts/python.exe -B tools/check_func.py --version us func_0015C2D8 nonmatching/core/func_0015C2D8.c --diff
 */
#include "common.h"

typedef struct {
    s32 kind;
    s32 f4;
    s32 id;
} Event;

typedef struct {
    s32 id;
    s32 info;
} Record;

extern u8 D_00172160[];
u8 *D_0021DFE8 = 0;
extern void func_00160A70(s32);
extern u8 func_0015C770(void);
extern s32 func_0015C748(void);
extern void func_0011A9EC(void *, const void *);
extern void func_0015B960(void);

void func_0015C2D8(const Event *event)
{
    Record filtered[12];
    u8 *state = D_00172160;
    u8 *table;
    s32 i, id, first, count, kept, *active;
    Record *records;

    if (!event)
        return;
    if (event->kind == 0) {
        ((s32 *)(state + 0x228))[*(s32 *)(state + 0x1C)] = event->id;
        state[0x6C9 + event->id] = state[0x1C];
        ++*(s32 *)(state + 0x1C);
        if (state[0x250])
            func_00160A70(event->id);
    }
    if (event->kind != 1)
        return;
    if (func_0015C770() && event->id == func_0015C748())
        return;

    if (D_0021DFE8) {
        first = -1;
        for (i = 0; i < 10; ++i) {
            table = D_0021DFE8;
            if (table[0x104 + i] != event->id)
                continue;
            if (first == -1)
                first = i;
            if (table[0x10E] >= 7 && !state[0x7F9 + i]) {
                func_0011A9EC(state + 0x803 + i * 16, table + i * 16);
                table = D_0021DFE8;
                state[0x8A3 + i] = table[0xFA + i];
                ((s32 *)(state + 0x8B0))[i] = ((s32 *)(table + 0x174))[i];
                state[0x7F9 + i] = 1;
            }
            --D_0021DFE8[0x1A6];
            *(s32 *)(state + 0x20) = D_0021DFE8[0x1A6];
            D_0021DFE8[i * 16] = 0;
            if (i != 0)
                D_0021DFE8[0x10E + i] = 0;
            else if (state[0x250] && D_0021DFE8[0x10E] < 7)
                D_0021DFE8[0x10E] = 7;

            D_0021DFE8[0x104 + i] = 0xFF;
            D_0021DFE8[0xFA + i] = 0xFF;
            ((s32 *)(D_0021DFE8 + 0x174))[i] = -1;
            D_0021DFE8[0xA0 + i * 8] = 0;
            D_0021DFE8[0x118 + i] = 0;
        }

        if (first != -1) {
            id = ((s32 *)(state + 0x90))[first];
            if (id != -1) {
                kept = 0;
                records = (Record *)(state + 0x40);
                for (i = 0; i < *(s32 *)(state + 0x3C); ++i) {
                    if (records[i].id != id)
                        filtered[kept++] = records[i];
                }
                for (i = 0; i < kept; ++i)
                    records[i] = filtered[i];
                *(s32 *)(state + 0x3C) = kept;
                ((s32 *)(state + 0x90))[first] = -1;
            }
        }
        func_0015B960();
    }

    active = (s32 *)(state + 0x228);
    for (i = 0; i < *(s32 *)(state + 0x1C); ++i) {
        if (active[i] == event->id) {
            count = *(s32 *)(state + 0x1C);
            id = active[count - 1];
            active[i] = id;
            state[0x6C9 + id] = i;
            break;
        }
    }
    --*(s32 *)(state + 0x1C);
}
