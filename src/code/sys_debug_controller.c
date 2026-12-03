#include "padmgr.h"
#include "stdbool.h"
#include "sys_debug_controller.h"

#include "ultra64/ultratypes.h"

u32 gIsCtrlr2Valid = false;

void func_800D31F0(void) {
    gIsCtrlr2Valid = (gPadMgr.validCtrlrsMask & 2) != 0;
}

void func_800D3210(void) {
    gIsCtrlr2Valid = false;
}
