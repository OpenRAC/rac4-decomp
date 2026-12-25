#include "common.h"

/* Writes up to two words into the 0x40-byte entry entry_index of every member of the set; a value of -1
   is skipped. */
void func_L01_00558718(s32 a0, char *set, s32 entry_index, s32 second_word, s32 first_word)
{
    s32 i;

    if (*(s32 *)(set + 0xA4) > 0) {
        i = 0;
        entry_index <<= 6;
        do {
            s32 base = *(s32 *)(set + 0x10 + i * 4);
            if (second_word != -1) {
                *(s32 *)(entry_index + base + 4) = second_word;
            }
            if (first_word != -1) {
                *(s32 *)(entry_index + base) = first_word;
            }
            i++;
        } while (i < *(s32 *)(set + 0xA4));
    }
}
