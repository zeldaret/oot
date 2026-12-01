#ifndef Z_EN_LIGHT_H
#define Z_EN_LIGHT_H

#include "ultra64.h"
#include "actor.h"
#include "light.h"

struct EnLight;

#define ENLIGHT_GET_TYPE(thisx) PARAMS_GET_S((thisx)->params, 0, 4)
#define ENLIGHT_IS_DRAWN_MIRRORED(thisx) PARAMS_GET_S((thisx)->params, 0, 1)
#define ENLIGHT_GET_SWITCH_FLAG(thisx) PARAMS_GET_S((thisx)->params, 4, 6)
#define ENLIGHT_SWITCHFLAG_TOGGLES_FLAME(thisx) PARAMS_GET_NOSHIFT((thisx)->params, 10, 1)
#define ENLIGHT_SWITCH_SET_LIGHTS_FLAME(thisx) PARAMS_GET_NOSHIFT((thisx)->params, 11, 1)
#define ENLIGHT_IS_CANDLE_FLAME(thisx) ((thisx)->params < 0)

typedef struct EnLight {
    /* 0x0000 */ Actor actor;
    /* 0x014C */ u8 timer;
    /* 0x0150 */ LightNode* lightNode;
    /* 0x0154 */ LightInfo lightInfo;
} EnLight; // size = 0x0164

#endif
