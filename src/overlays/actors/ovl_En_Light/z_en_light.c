/*
 * File: z_en_light.c
 * Overlay: ovl_En_Light
 * Description: Crackling burning flame or candle flame, with point light and no collision.
 */

#include "z_en_light.h"

#include "libc64/qrand.h"
#include "gfx.h"
#include "gfx_setupdl.h"
#include "sfx.h"
#include "stack_pad.h"
#include "sys_matrix.h"
#include "z_lib.h"
#include "light.h"
#include "play_state.h"
#include "save.h"

#include "assets/objects/gameplay_keep/eff_fire.h"
#include "assets/objects/gameplay_dangeon_keep/gameplay_dangeon_keep.h"

#define FLAGS 0

void EnLight_Init(Actor* thisx, PlayState* play);
void EnLight_Destroy(Actor* thisx, PlayState* play);
void EnLight_Update(Actor* thisx, PlayState* play);
void EnLight_Draw(Actor* thisx, PlayState* play);
void EnLight_Update_ToggleFlame(Actor* thisx, PlayState* play);

ActorProfile En_Light_Profile = {
    /**/ ACTOR_EN_LIGHT,
    /**/ ACTORCAT_ITEMACTION,
    /**/ FLAGS,
    /**/ OBJECT_GAMEPLAY_KEEP,
    /**/ sizeof(EnLight),
    /**/ EnLight_Init,
    /**/ EnLight_Destroy,
    /**/ EnLight_Update,
    /**/ EnLight_Draw,
};

typedef struct FlameParams {
    /* 0x00 */ Color_RGBA8 primColor;
    /* 0x04 */ Color_RGB8 envColor;
    /* 0x07 */ u8 scale;
} FlameParams;

static FlameParams sFlameParams[] = {
    { { 255, 200, 0, 255 }, { 255, 0, 0 }, 75 },     //
    { { 255, 200, 0, 255 }, { 255, 0, 0 }, 75 },     // mirrored
    { { 0, 170, 255, 255 }, { 0, 0, 255 }, 75 },     //
    { { 170, 255, 0, 255 }, { 0, 150, 0 }, 75 },     // mirrored
    { { 255, 200, 0, 255 }, { 255, 0, 0 }, 40 },     //
    { { 255, 200, 0, 255 }, { 255, 0, 0 }, 75 },     // mirrored
    { { 170, 255, 0, 255 }, { 0, 150, 0 }, 75 },     //
    { { 0, 170, 255, 255 }, { 0, 0, 255 }, 75 },     // mirrored
    { { 255, 0, 170, 255 }, { 200, 0, 0 }, 75 },     //
    { { 255, 255, 170, 255 }, { 255, 50, 0 }, 75 },  // mirrored
    { { 255, 255, 170, 255 }, { 255, 255, 0 }, 75 }, //
    { { 255, 255, 170, 255 }, { 100, 255, 0 }, 75 }, // mirrored
    { { 255, 170, 255, 255 }, { 255, 0, 100 }, 75 }, //
    { { 255, 170, 255, 255 }, { 100, 0, 255 }, 75 }, // mirrored
    { { 170, 255, 255, 255 }, { 0, 0, 255 }, 75 },   //
    { { 170, 255, 255, 255 }, { 0, 150, 255 }, 75 }, // mirrored
};

void EnLight_Init(Actor* thisx, PlayState* play) {
    EnLight* this = (EnLight*)thisx;

    if (gSaveContext.gameMode == GAMEMODE_END_CREDITS) {
        // For the Lon Lon Ranch portion of the credits sequence, the light point glow is disabled for the circle of
        // flames
        Lights_PointNoGlowSetInfo(&this->lightInfo, this->actor.world.pos.x,
                                  (ENLIGHT_IS_CANDLE_FLAME(&this->actor) ? 1 : 40) + (s16)this->actor.world.pos.y,
                                  this->actor.world.pos.z, 255, 255, 180, -1);
    } else {
        Lights_PointGlowSetInfo(&this->lightInfo, this->actor.world.pos.x,
                                (ENLIGHT_IS_CANDLE_FLAME(&this->actor) ? 1 : 40) + (s16)this->actor.world.pos.y,
                                this->actor.world.pos.z, 255, 255, 180, -1);
    }

    this->lightNode = LightContext_InsertLight(play, &play->lightCtx, &this->lightInfo);
    Actor_SetScale(&this->actor, sFlameParams[ENLIGHT_GET_TYPE(&this->actor)].scale * 0.0001f);
    this->timer = (s32)(Rand_ZeroOne() * 255.0f);

    if (ENLIGHT_SWITCHFLAG_TOGGLES_FLAME(&this->actor)) {
        this->actor.update = EnLight_Update_ToggleFlame;
    }
}

void EnLight_Destroy(Actor* thisx, PlayState* play) {
    EnLight* this = (EnLight*)thisx;

    LightContext_RemoveLight(play, &play->lightCtx, this->lightNode);
}

/**
 * Updates location and flame animation timer.
 */
void EnLight_UpdatePosRot(EnLight* this, PlayState* play) {
    // update yaw for billboard effect
    this->actor.shape.rot.y = Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) + 0x8000;

    if (this->actor.parent != NULL) {
        Math_Vec3f_Copy(&this->actor.world.pos, &(this->actor.parent)->world.pos);
        this->actor.world.pos.y += 17.0f;
    }

    this->timer++;
}

void EnLight_Update(Actor* thisx, PlayState* play) {
    f32 intensity;
    FlameParams* flameParams;
    s16 radius;
    EnLight* this = (EnLight*)thisx;

    flameParams = &sFlameParams[ENLIGHT_GET_TYPE(&this->actor)];
    intensity = (Rand_ZeroOne() * 0.5f) + 0.5f;
    radius = ENLIGHT_IS_CANDLE_FLAME(&this->actor) ? 100 : 300;
    Lights_PointSetColorAndRadius(&this->lightInfo, (flameParams->primColor.r * intensity),
                                  (flameParams->primColor.g * intensity), (flameParams->primColor.b * intensity),
                                  radius);
    EnLight_UpdatePosRot(this, play);

    if (!ENLIGHT_IS_CANDLE_FLAME(&this->actor)) {
        Actor_PlaySfx(&this->actor, NA_SE_EV_TORCH - SFX_FLAG);
    }
}

/**
 * Actor.update function for instances with flames that can be toggled by a bound switch flag state.
 */
void EnLight_Update_ToggleFlame(Actor* thisx, PlayState* play) {
    f32 intensity;
    FlameParams* flameParams;
    EnLight* this = (EnLight*)thisx;
    f32 normScale; // Scale normalized to 0 to 1 range

    flameParams = &sFlameParams[ENLIGHT_GET_TYPE(&this->actor)];
    normScale = this->actor.scale.x / ((f32)flameParams->scale * 0.0001);

    if (ENLIGHT_SWITCH_SET_LIGHTS_FLAME(&this->actor)) {
        if (Flags_GetSwitch(play, ENLIGHT_GET_SWITCH_FLAG(&this->actor))) {
            // Grow Flame
            Math_StepToF(&normScale, 1.0f, 0.05f);
        } else {
            // Shrink Flame
            if (normScale < 0.1f) {
                Actor_SetScale(&this->actor, 0.0f);
                return;
            }
            Math_StepToF(&normScale, 0.0f, 0.05f);
        }
    } else /* Switch Flag set puts flame out */ {
        if (Flags_GetSwitch(play, ENLIGHT_GET_SWITCH_FLAG(&this->actor))) {
            // Shrink Flame
            if (normScale < 0.1f) {
                Actor_SetScale(&this->actor, 0.0f);
                return;
            }
            Math_StepToF(&normScale, 0.0f, 0.05f);
        } else {
            // Grow Flame
            Math_StepToF(&normScale, 1.0f, 0.05f);
        }
    }

    Actor_SetScale(&this->actor, ((f32)flameParams->scale * 0.0001) * normScale);
    intensity = (Rand_ZeroOne() * 0.5f) + 0.5f;
    // The radius parameter may be too large to look nice for candle flames
    Lights_PointSetColorAndRadius(&this->lightInfo, (flameParams->primColor.r * intensity),
                                  (flameParams->primColor.g * intensity),
                                  (flameParams->primColor.b * intensity), 300.0f * normScale);
    EnLight_UpdatePosRot(this, play);

    //! @bug: The torch crackling sound effect will still play even when the flame has disappeared
    if (!ENLIGHT_IS_CANDLE_FLAME(&this->actor)) {
        Actor_PlaySfx(&this->actor, NA_SE_EV_TORCH - SFX_FLAG);
    }
}

/**
 * Draws a billboarded flame sprite.
 */
void EnLight_Draw(Actor* thisx, PlayState* play) {
    EnLight* this = (EnLight*)thisx;
    STACK_PAD(s32);
    FlameParams* flameParams;
    Gfx* dList;

    flameParams = &sFlameParams[ENLIGHT_GET_TYPE(&this->actor)];

    OPEN_DISPS(play->state.gfxCtx, "../z_en_light.c", 441);

    Gfx_SetupDL_25Xlu(play->state.gfxCtx);

    if (!ENLIGHT_IS_CANDLE_FLAME(&this->actor)) {
        // Burning flame
        gSPSegment(POLY_XLU_DISP++, 0x08,
                   Gfx_TwoTexScroll(play->state.gfxCtx, G_TX_RENDERTILE, 0, 0, 32, 64, 1, 0,
                                    (this->timer * -20) & 0x1FF, 32, 128));

        dList = gEffFire1DL;
        gDPSetPrimColor(POLY_XLU_DISP++, 0x80, 0x80, flameParams->primColor.r, flameParams->primColor.g,
                        flameParams->primColor.b, flameParams->primColor.a);
        gDPSetEnvColor(POLY_XLU_DISP++, flameParams->envColor.r, flameParams->envColor.g, flameParams->envColor.b, 0);
    } else {
        // Candle flame
        gSPSegment(POLY_XLU_DISP++, 0x08,
                   Gfx_TwoTexScroll(play->state.gfxCtx, G_TX_RENDERTILE, 0, 0, 16, 32, 1, (this->timer * 2) & 0x3F,
                                    (this->timer * -6) & 0x7F, 16, 32));

        dList = gCandleFlameDL;
        gDPSetPrimColor(POLY_XLU_DISP++, 0xC0, 0xC0, 255, 200, 0, 0);
        gDPSetEnvColor(POLY_XLU_DISP++, 255, 0, 0, 0);
    }

    Matrix_RotateY(BINANG_TO_RAD((s16)((Camera_GetCamDirYaw(GET_ACTIVE_CAM(play)) - this->actor.shape.rot.y) + 0x8000)),
                   MTXMODE_APPLY);

    if (ENLIGHT_IS_DRAWN_MIRRORED(&this->actor)) {
        Matrix_RotateY(M_PI, MTXMODE_APPLY);
    }

    Matrix_Scale(1.0f, 1.0f, 1.0f, MTXMODE_APPLY);
    MATRIX_FINALIZE_AND_LOAD(POLY_XLU_DISP++, play->state.gfxCtx, "../z_en_light.c", 488);
    gSPDisplayList(POLY_XLU_DISP++, dList);

    CLOSE_DISPS(play->state.gfxCtx, "../z_en_light.c", 491);
}
