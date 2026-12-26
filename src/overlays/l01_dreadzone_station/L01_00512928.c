#include "common.h"
#include "names/level_01.h"

extern void func_L01_00568380(void);
s32 station_dialog_answer = -1;

/* Stores the value in `station_dialog_answer` and calls func_L01_00568380. */
void func_L01_00512928(s32 value) {
    station_dialog_answer = value;
    func_L01_00568380();
}

/* Stores the value in `station_dialog_answer` and calls func_L01_00568380; the same code as
   func_L01_00512928. */
void func_L01_00512948(s32 value) {
    station_dialog_answer = value;
    func_L01_00568380();
}
