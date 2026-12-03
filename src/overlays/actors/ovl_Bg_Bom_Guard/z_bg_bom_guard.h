#ifndef Z_BG_BOM_GUARD_H
#define Z_BG_BOM_GUARD_H

#include "actor.h"

#include "ultra64.h"

struct BgBomGuard;

typedef void (*BgBomGuardActionFunc)(struct BgBomGuard*, struct PlayState*);

typedef struct BgBomGuard {
    /* 0x0000 */ DynaPolyActor dyna;
    /* 0x0164 */ BgBomGuardActionFunc actionFunc;
    /* 0x0168 */ u8 isActive;
    /* 0x016C */ Vec3f homePos;
} BgBomGuard; // size = 0x0178

#endif
