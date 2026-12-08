/* cflags: @ee296 -Os -G0 -mno-split-addresses -falign-jumps=1 -fno-gcse -fno-optimize-sibling-calls */
/*
 * PAL SCES_532.85 near miss.
 * Stock verdict: SIZE ours 916 / disc 920.
 *
 * Stopped after the stock 16-run budget. Best structural candidate p13.c is SIZE 916/920. p7.c has retail's size but differs in 110 words (327/920 bytes). The shared diagnostic filename symbol D_0019DC20 binds to PAL 0019DCA0, and the localized calls use the range helper 01F02AE0 and record-selection helper 01F0316C with the arguments visible at each retail branch. Native callers 01F00F78 and 01F01120 supply directions and do not consume a return value. The row definitions model a 0x18-byte group subrecord and a 0x20-byte top-level record with selection value at offset +4. The list prefix agrees with 01F02AE0 and 01F02B38; integration should put that common layout in a shared header.
 *
 * The -Os file profile with no GCSE or sibling calls recovers the -1 group-scan block almost in full. Caching group_count around the +1 scan recovers retail's held limit register and avoids a redundant load. In the remaining record scan, the compiler merges the +4 reads from the two table paths before testing the selection value, while retail tests them separately and branches back from the top-level record to the same selection call. Separating calls in C yielded 928 bytes and a different CFG. Other residuals are direction/step allocation, the modulo branch slot, and loop/exit scheduling. Future work needs a source form that keeps one selection call with distinct pointer-load tests and the retail loop prologue. No relocation audit was run because no body matched.
 *
 * Reproduce from the clone root.
 * python3 tools/check_func.py --version pal func_01F02C18 nonmatching/pal/net/func_01F02C18.c --diff
 */
#include "network_diagnostic.h"

typedef struct {
    u8 pad00[4];
    void *selectable;
    u8 pad08[0x10];
} NetworkSubrecord;

typedef struct {
    u8 pad00[4];
    void *selectable;
    u8 pad08[0x18];
} NetworkTopRecord;

typedef struct {
    u8 pad00[0xB8];
    s32 record_count;
    s32 visible_groups;
    u8 padC0[4];
    s32 group_count;
    s32 first_visible;
    NetworkSubrecord **groups;
    NetworkTopRecord *top_records;
    u8 padD4[0x10];
    s32 group;

    s32 record;
    u8 padEC[0x10];
    s32 top_selected;
    u8 pad100[0x70];
    s32 wrap_records;
    s32 wrap_groups;
} NetworkGroupList;

extern char D_0019DC20[];
extern void func_01F02AE0(void *, s32, s32);
extern void func_01F0316C(NetworkGroupList *, s32);

/* Move to the next selectable group or record in the requested direction. */
void func_01F02C18(NetworkGroupList *list, s32 direction)
{
    s32 group;
    s32 group_count;
    s32 next;
    s32 step = 0;

    switch (direction) {
    case -1:
        list->top_selected = 0;
        if (list->wrap_groups && list->group == -1) {
            func_01F02AE0(list, 1, list->group_count - list->visible_groups);
            list->group = list->group_count;
        }
        group = list->group;
        for (next = group - 1; next >= 0; next--) {
            if (list->groups[next][list->record].selectable != NULL) {
                if (next < list->first_visible) {
                    func_01F02AE0(list, -1, list->first_visible - next);
                }
                list->group = next;
                return;
            }
        }
        if (list->top_records[list->record].selectable != NULL) {
            list->top_selected = 1;
            if (list->visible_groups < group + 1) {
                func_01F02AE0(list, -1, list->first_visible);
            }
            list->group = -1;
        } else if (list->wrap_groups) {
            func_01F02AE0(list, 1, list->group_count - list->visible_groups);
            list->group = list->group_count - 1;
        }
        return;
    case 1:
        group = list->group;
        group_count = list->group_count;
        for (next = group + 1; next < group_count; next++) {
            if (list->groups[next][list->record].selectable != NULL) {
                if (next >= list->first_visible + list->visible_groups) {
                    func_01F02AE0(list, 1, next - list->first_visible - list->visible_groups + 1);
                }
                list->group = next;
                list->top_selected = 0;
                return;
            }
        }
        if (list->wrap_groups) {
            for (next = 0; next < group; next++) {
                if (list->groups[next][list->record].selectable != NULL) {
                    if (next < list->first_visible) {
                        func_01F02AE0(list, -1, list->first_visible - next);
                    }
                    list->group = next;
                    list->top_selected = 0;
                    return;
                }
            }
        }
        return;
    case -2:
        step = -1;
        /* Continue with the same scan in the opposite direction. */
    case 2:
        if (list->record_count > 1) {
            s32 distance;
            s32 visited = 1;
            s32 count;

            if (step == 0) {
                step = 1;
            }
            distance = step;
            do {
                s32 record;
                s32 next_record;

                count = list->record_count;
                record = list->record;
                next_record = (record + count + distance) % count;
                distance += step;
                if (!list->wrap_records) {
                    if (direction == -2 && record < next_record) {
                        return;
                    }
                    if (direction == 2 && next_record < record) {
                        return;
                    }
                }
                group = list->group;
                if (group != -1) {
                    if (list->groups[group][next_record].selectable != NULL) {
                        goto select_record;
                    }
                } else if (list->top_records[next_record].selectable != NULL) {
select_record:
                    func_01F0316C(list, next_record);
                    return;
                }
                visited++;
            } while (visited < count);
        }
        return;
    default:
        func_01F0C090(D_0019DC20, 0x62C);
        return;
    }
}
