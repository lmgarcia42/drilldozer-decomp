#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "input.h"
#include "charge_fx.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u16 Sub_08049680(const void *tiles, s32 size, s32 allocSize);                       // Load OBJ tiles, returns the tile number
extern u32 Sub_08012810(u32 paletteId);                                                    // OBJ palette slot lookup
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *, s32 x, s32 y, u32 paletteNum, u32 arg); // Create
extern void Sub_0807E4B4(struct Entity *entity);                                           // Destroy
extern u32 Sub_0807E618(struct Entity *entity);                                            // Get state
extern void Sub_0807E61C(struct Entity *entity, u32 state);                                // Set state
extern void *Sub_0807E634(struct Entity *entity);                                          // Get data
extern struct SpriteObj *Sub_0807E8E4(const struct EntitySpriteTemplate *, s32 x, s32 y, u32 priority); // Create sprite with its own tiles
extern void Sub_0807E98C(struct SpriteObj *sprite);                                        // Free sprite and its tiles
extern void Sub_0807EA14(struct Entity *entity, struct SpriteObj *sprite);                 // Copy position to sprite
extern bool32 Sub_0807EA20(struct SpriteObj *sprite);                                      // Is sprite on screen
extern void VBlankIntrWait(void);                                                          // 0x080F8748

#define CREATE_SPRITE(template, x, y) ((struct SpriteObj *)Sprite_CreateWithAnim(template, x, y, 0))
#define SET_TILE(sprite, tile) Sprite_SetTileNum((struct Sprite *)(sprite), tile)
#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))

const struct EntityTemplate gRingFxEntityTemplate =
{
    0, 0, sizeof(struct ChargeFx), 8, 0x7D,
    RingFx_Init,
    RingFx_Update,
    RingFx_Suspend,
    RingFx_Resume,
    RingFx_Destroy
};

extern const struct SpriteFrameTiles gRingFxFrameTiles[];

const struct EntitySpriteTemplate gRingFxSpriteTemplate =
{
    0x10,
    gRingFxFrameTiles,
    {2, 1, 3}
};

const struct SpriteFrameTiles gRingFxFrameTiles[] =
{
    {0x200, gRingFxGfx + 0x200 * 0},
    {0x200, gRingFxGfx + 0x200 * 1},
    {0x200, gRingFxGfx + 0x200 * 2},
    {0x200, gRingFxGfx + 0x200 * 3}
};

const struct AnimCmd gRingFxAnim[] =
{
    {0x00, 2, 0},
    {0x10, 2, 0},
    {0x20, 2, 0},
    {0x30, 2, 0},
    {0xFFFF, 0, 0}
};

const struct EntityTemplate gFireballFxEntityTemplate =
{
    0, 0, sizeof(struct ChargeFx), 8, 0x7E,
    FireballFx_Init,
    FireballFx_Update,
    FireballFx_Suspend,
    FireballFx_Resume,
    FireballFx_Destroy
};

extern const struct SpriteFrameTiles gFireballFxFrameTiles[];

const struct EntitySpriteTemplate gFireballFxSpriteTemplate =
{
    0x20,
    gFireballFxFrameTiles,
    {7, 1, 3}
};

const struct SpriteFrameTiles gFireballFxFrameTiles[] =
{
    {0x400, gFireballFxGfx + 0x400 * 0},
    {0x400, gFireballFxGfx + 0x400 * 1}
};

const struct AnimCmd gFireballFxAnim[] =
{
    {0x00, 1, 0},
    {0x20, 3, 0},
    {0xFFFF, 0, 0}
};

const struct EntityTemplate gSparkFxEntityTemplate =
{
    0, 0, sizeof(struct SparkFx), 8, 0x80,
    SparkFx_Init,
    SparkFx_Update,
    SparkFx_Suspend,
    SparkFx_Resume,
    SparkFx_Destroy
};

extern const struct SpriteFrameTiles gSparkFxFrameTiles[];

const struct EntitySpriteTemplate gSparkFxSpriteTemplate =
{
    8,
    gSparkFxFrameTiles,
    {6, 1, 3}
};

const struct SpriteFrameTiles gSparkFxFrameTiles[] =
{
    {0x100, gSparkFxGfx + 0x100 * 0},
    {0x100, gSparkFxGfx + 0x100 * 1},
    {0x100, gSparkFxGfx + 0x100 * 2}
};

const struct AnimCmd gSparkFxAnimLeft[] =
{
    {0x00, 2, 0},
    {0x08, 2, 0},
    {0x10, 2, 0},
    {0xFFFF, 0, 0}
};

const struct AnimCmd gSparkFxAnimRight[] =
{
    {0x00, 2, 1},
    {0x08, 2, 1},
    {0x10, 2, 1},
    {0xFFFF, 0, 0}
};

const struct EntityTemplate gSpinFxEntityTemplate =
{
    0, 0, sizeof(struct SpinFx), 8, 0x80,
    SpinFx_Init,
    SpinFx_Update,
    SpinFx_Suspend,
    SpinFx_Resume,
    SpinFx_Destroy
};

const struct EntitySpriteTemplate gSpinFxSpriteTemplate =
{
    0x10,
    NULL,
    {2, 1, 3}
};

const struct AnimCmd gSpinFxAnim[] =
{
    {0x00, 2, 0},
    {0xFFFF, 0, 0}
};

const struct AffineAnimCmd gSpinFxAffineAnimLeft[] =
{
    {0, 0, 18, 6},
    {0x7FFE, 0, 0, 0}
};

const struct AffineAnimCmd gSpinFxAffineAnimRight[] =
{
    {0, 0, -18 & 0xFF, 6},
    {0x7FFE, 0, 0, 0}
};

const struct AffineAnimCmd *const gSpinFxAffineAnims[] =
{
    gSpinFxAffineAnimRight,
    gSpinFxAffineAnimLeft
};

bool32 ChargeFx_AllocTiles(void)
{
    gChargeFxTiles = AllocZeroed(sizeof(struct ChargeFxTiles));
    gChargeFxTiles->ring = Sub_08049680(gRingFxGfx, 0x800, 0x800);
    gChargeFxTiles->fireball = Sub_08049680(gFireballFxGfx, 0x800, 0x800);
    return TRUE;
}

void ChargeFx_ReloadTiles(void)
{
    gChargeFxTiles->ring = Sub_08049680(gRingFxGfx, 0x800, 0x800);
    gChargeFxTiles->fireball = Sub_08049680(gFireballFxGfx, 0x800, 0x800);
}

bool32 ChargeFx_FreeTiles(void)
{
    if (gChargeFxTiles != NULL)
    {
        Sub_080066B8(gChargeFxTiles->fireball, 0x40);
        Sub_080066B8(gChargeFxTiles->ring, 0x40);
        Free(gChargeFxTiles);
        gChargeFxTiles = NULL;
    }
    return TRUE;
}

u16 ChargeFx_GetFireballTile(void)
{
    return gChargeFxTiles->fireball;
}

u16 ChargeFx_GetRingTile(void)
{
    return gChargeFxTiles->ring;
}

void RingFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum)
{
    struct Entity *entity = Sub_0807E46C(RingFx_GetTemplate(), (s16)x, (s16)y, paletteNum, 0);
    struct ChargeFx *fx = Sub_0807E634(entity);

    fx->owner = owner;
}

bool32 RingFx_Init(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;
    bool32 ret;

    fx->sprite = CREATE_SPRITE(&gRingFxSpriteTemplate.sprite, entity->x, entity->y);
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, ChargeFx_GetRingTile());
    fx->sprite->oam.bits.paletteNum = entity->paletteNum;
    fx->paletteNum = fx->sprite->oam.bits.paletteNum;
    if (fx->sprite != NULL)
    {
        SpriteAnim_Start(fx->sprite, 0, 0);
        SpriteAnim_ApplyFrame(fx->sprite, gRingFxAnim);
        ret = TRUE;
    }
    else
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        ret = FALSE;
    }
    return ret;
}

void RingFx_Update(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    fx->sprite->x = fx->owner->x + fx->owner->offsetX + 5;
    fx->sprite->y = fx->owner->y + fx->owner->offsetY;
    SpriteAnim_Update(fx->sprite, gRingFxAnim);
}

void RingFx_Suspend(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    CLEAR_SPRITE(fx->sprite);
}

void RingFx_Resume(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    fx->sprite = CREATE_SPRITE(&gRingFxSpriteTemplate.sprite, fx->x, fx->y);
    entity->x = fx->x;
    entity->y = fx->y;
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, ChargeFx_GetRingTile());
    fx->sprite->oam.bits.paletteNum = fx->paletteNum;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnim_ApplyFrame(fx->sprite, gRingFxAnim);
    Sub_0807EA14(entity, fx->sprite);
}

void RingFx_Destroy(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    if (fx->sprite != NULL)
        CLEAR_SPRITE(fx->sprite);
}

const struct EntityTemplate *RingFx_GetTemplate(void)
{
    return &gRingFxEntityTemplate;
}

void FireballFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum)
{
    struct Entity *entity = Sub_0807E46C(FireballFx_GetTemplate(), (s16)x, (s16)y, paletteNum, 0);
    struct ChargeFx *fx = Sub_0807E634(entity);

    fx->owner = owner;
}

bool32 FireballFx_Init(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;
    bool32 ret;

    fx->sprite = CREATE_SPRITE(&gFireballFxSpriteTemplate.sprite, entity->x, entity->y);
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, ChargeFx_GetFireballTile());
    fx->sprite->oam.bits.paletteNum = entity->paletteNum;
    fx->paletteNum = fx->sprite->oam.bits.paletteNum;
    if (fx->sprite != NULL)
    {
        SpriteAnim_Start(fx->sprite, 0, 0);
        SpriteAnim_ApplyFrame(fx->sprite, gFireballFxAnim);
        ret = TRUE;
    }
    else
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        ret = FALSE;
    }
    return ret;
}

void FireballFx_Update(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        fx->sprite->hidden = TRUE;
        Sub_0807E4B4(entity);
        return;
    }
    fx->sprite->x = fx->owner->x + fx->owner->offsetX + 5;
    fx->sprite->y = fx->owner->y + fx->owner->offsetY;
    SpriteAnim_Update(fx->sprite, gFireballFxAnim);
}

void FireballFx_Suspend(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    CLEAR_SPRITE(fx->sprite);
}

void FireballFx_Resume(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    fx->sprite->x = fx->owner->x + fx->owner->offsetX + 5;
    fx->sprite->y = fx->owner->y + fx->owner->offsetY;
    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    fx->sprite = CREATE_SPRITE(&gFireballFxSpriteTemplate.sprite, fx->x, fx->y);
    entity->x = fx->x;
    entity->y = fx->y;
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, ChargeFx_GetFireballTile());
    fx->sprite->oam.bits.paletteNum = fx->paletteNum;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnim_ApplyFrame(fx->sprite, gFireballFxAnim);
}

void FireballFx_Destroy(struct Entity *entity, void *data)
{
    struct ChargeFx *fx = data;

    if (fx->sprite != NULL)
        CLEAR_SPRITE(fx->sprite);
}

const struct EntityTemplate *FireballFx_GetTemplate(void)
{
    return &gFireballFxEntityTemplate;
}

bool32 SparkFx_AllocTiles(void)
{
    gSparkFxTiles = AllocZeroed(sizeof(struct SparkFxTiles));
    gSparkFxTiles->spark = Sub_08049680(gSparkFxGfx, 0x300, 0x300);
    return TRUE;
}

bool32 SparkFx_FreeTiles(void)
{
    if (gSparkFxTiles != NULL)
    {
        Sub_080066B8(gSparkFxTiles->spark, 0x18);
        Free(gSparkFxTiles);
        gSparkFxTiles = NULL;
    }
    return TRUE;
}

u16 SparkFx_GetTile(void)
{
    return gSparkFxTiles->spark;
}

void SparkFx_ReloadTiles(void)
{
    gSparkFxTiles->spark = Sub_08049680(gSparkFxGfx, 0x300, 0x300);
}

struct Entity *SparkFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum, u8 side)
{
    struct Entity *entity = Sub_0807E46C(SparkFx_GetTemplate(), (s16)x, (s16)y, paletteNum, 0);
    struct SparkFx *fx = Sub_0807E634(entity);

    fx->owner = owner;
    fx->side = side;
    fx->sprite->priority = owner->priority - 1;
    return entity;
}

bool32 SparkFx_Init(struct Entity *entity, void *data)
{
    struct SparkFx *fx = data;

    fx->sprite = CREATE_SPRITE(&gSparkFxSpriteTemplate.sprite, entity->x, entity->y);
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, SparkFx_GetTile());
    fx->sprite->oam.bits.paletteNum = entity->paletteNum;
    fx->paletteNum = fx->sprite->oam.bits.paletteNum;
    if (fx->sprite == NULL)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return FALSE;
    }
    SpriteAnim_Start(fx->sprite, 0, 0);
    if (fx->side == 1)
        SpriteAnim_ApplyFrame(fx->sprite, gSparkFxAnimRight);
    else
        SpriteAnim_ApplyFrame(fx->sprite, gSparkFxAnimLeft);
    return TRUE;
}

void SparkFx_Update(struct Entity *entity, void *data)
{
    struct SparkFx *fx = data;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    if (fx->side == 1)
    {
        fx->sprite->x = fx->owner->x + fx->owner->offsetX + 10;
        fx->sprite->y = fx->owner->y + fx->owner->offsetY + 3;
        SpriteAnim_Update(fx->sprite, gSparkFxAnimRight);
    }
    else
    {
        fx->sprite->x = fx->owner->x + fx->owner->offsetX - 10;
        fx->sprite->y = fx->owner->y + fx->owner->offsetY + 3;
        SpriteAnim_Update(fx->sprite, gSparkFxAnimLeft);
    }
}

void SparkFx_Suspend(struct Entity *entity, void *data)
{
    struct SparkFx *fx = data;

    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    CLEAR_SPRITE(fx->sprite);
}

void SparkFx_Resume(struct Entity *entity, void *data)
{
    struct SparkFx *fx = data;

    fx->sprite = CREATE_SPRITE(&gSparkFxSpriteTemplate.sprite, fx->x, fx->y);
    entity->x = fx->x;
    entity->y = fx->y;
    fx->sprite->useCamera = TRUE;
    SET_TILE(fx->sprite, SparkFx_GetTile());
    fx->sprite->oam.bits.paletteNum = fx->paletteNum;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    if (fx->side == 1)
        SpriteAnim_ApplyFrame(fx->sprite, gSparkFxAnimRight);
    else
        SpriteAnim_ApplyFrame(fx->sprite, gSparkFxAnimLeft);
    Sub_0807EA14(entity, fx->sprite);
}

void SparkFx_Destroy(struct Entity *entity, void *data)
{
    struct SparkFx *fx = data;

    if (fx->sprite != NULL)
        CLEAR_SPRITE(fx->sprite);
}

const struct EntityTemplate *SparkFx_GetTemplate(void)
{
    return &gSparkFxEntityTemplate;
}

struct Entity *SpinFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum, u8 direction, const struct SpriteFrameTiles *tiles)
{
    struct Entity *entity = Sub_0807E46C(SpinFx_GetTemplate(), (s16)x, (s16)y, paletteNum, 0);
    struct SpinFx *fx = Sub_0807E634(entity);

    fx->direction = direction;
    fx->owner = owner;
    fx->sprite->priority = owner->priority - 1;
    fx->sprite->tiles = tiles;
    SpriteAffine_Start(fx->sprite->oam.bits.matrixNum, 0, 0);
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAnim_ApplyFrame(fx->sprite, gSpinFxAnim);
    if (fx->direction == 2)
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[0]);
    else
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[1]);
    return entity;
}

bool32 SpinFx_Init(struct Entity *entity, void *data)
{
    struct SpinFx *fx = data;
    bool32 ret;

    fx->sprite = Sub_0807E8E4(&gSpinFxSpriteTemplate, entity->x - 16, entity->y - 16, 0);
    fx->sprite->oam.bits.paletteNum = entity->paletteNum;
    fx->paletteNum = fx->sprite->oam.bits.paletteNum;
    if (fx->sprite != NULL)
    {
        fx->sprite->oam.bits.affineMode = 3;
        fx->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        fx->sprite->centerX = -32;
        fx->sprite->centerY = -32;
        ret = TRUE;
    }
    else
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        ret = FALSE;
    }
    return ret;
}

void SpinFx_Update(struct Entity *entity, void *data)
{
    struct SpinFx *fx = data;
    struct ObjAffineSrcData *src = SpriteAffine_GetSrcPtr(fx->sprite->oam.bits.matrixNum);
    s16 dx = 0;
    s16 dy = 0;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (!Sub_0807EA20(fx->sprite))
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);

    if (fx->timer >= 1 && fx->timer <= 9)
    {
        dx = 6;
        dy = -1;
    }
    else if (fx->timer >= 10 && fx->timer <= 14)
    {
        dx = 4;
        dy = -1;
    }
    else if (fx->timer >= 15 && fx->timer <= 16)
    {
        dx = 4;
    }
    else if (fx->timer >= 17 && fx->timer <= 19)
    {
        dx = 4;
        dy = 1;
    }
    else if (fx->timer >= 20 && fx->timer <= 22)
    {
        dx = 4;
        dy = 2;
    }
    else if (fx->timer > 22)
    {
        dx = 4;
        dy = 3;
    }
    fx->timer++;

    if (fx->direction == 2)
    {
        fx->sprite->x += dx;
        fx->sprite->y += dy;
        src->xScale = -0x100;
        SpriteAffine_SetSrc(fx->sprite->oam.bits.matrixNum, src);
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[0]);
    }
    else
    {
        fx->sprite->x -= dx;
        fx->sprite->y += dy;
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[1]);
    }
}

void SpinFx_Suspend(struct Entity *entity, void *data)
{
    struct SpinFx *fx = data;

    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    fx->tiles = fx->sprite->tiles;
    fx->matrixNum = fx->sprite->oam.bits.matrixNum;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    SpriteAffine_SaveState(fx->sprite->oam.bits.matrixNum, &fx->affine);
    Sub_0807E98C(fx->sprite);
}

void SpinFx_Resume(struct Entity *entity, void *data)
{
    struct SpinFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gSpinFxSpriteTemplate, fx->x, fx->y, 0);
    entity->x = fx->x;
    entity->y = fx->y;
    if (fx->sprite == NULL)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return;
    }
    fx->sprite->oam.bits.paletteNum = Sub_08012810(0x2C);
    fx->sprite->tiles = fx->tiles;
    fx->sprite->oam.bits.matrixNum = fx->matrixNum;
    fx->sprite->oam.bits.affineMode = 3;
    fx->sprite->centerX = -32;
    fx->sprite->centerY = -32;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAffine_RestoreState(fx->sprite->oam.bits.matrixNum, &fx->affine);
    SpriteAnim_ApplyFrame(fx->sprite, gSpinFxAnim);
    SpriteAffine_Start(fx->sprite->oam.bits.matrixNum, 0, 0);
    if (fx->direction == 2)
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[0]);
    else
        SpriteAffine_Update(fx->sprite->oam.bits.matrixNum, gSpinFxAffineAnims[1]);
    Sub_0807EA14(entity, fx->sprite);
}

void SpinFx_Destroy(struct Entity *entity, void *data)
{
    struct SpinFx *fx = data;

    if (fx->sprite != NULL)
        Sub_0807E98C(fx->sprite);
}

const struct EntityTemplate *SpinFx_GetTemplate(void)
{
    return &gSpinFxEntityTemplate;
}

#define DMA3_COPY16(src, dest, size)                         \
{                                                            \
    vu32 *dmaRegs = (vu32 *)(REG_BASE + 0xD4);               \
    dmaRegs[0] = (vu32)(src);                                \
    dmaRegs[1] = (vu32)(dest);                               \
    dmaRegs[2] = (vu32)(0x80000000 | ((size) / 2));          \
    dmaRegs[2];                                              \
}

#define DISP_REG_DISPCNT  0x00
#define DISP_REG_BG0CNT   0x08
#define DISP_REG_BLDCNT   0x50
#define DISP_REG_BLDY     0x54

#define DPAD_MASK 0xF0

enum {
    LOGO_FADE_IN,
    LOGO_HOLD,
    LOGO_FADE_OUT
};

// Shows the Game Boy Player logo. While it is on screen the GBP presses all
// four D-pad directions at once, which is impossible on a real pad.
u32 Sub_080C2B94(void)
{
    s32 frame = 0;
    bool32 detected = FALSE;
    s32 lastPress = 0;
    s32 prevPress = 0;
    u16 fade = 32;
    s32 state = LOGO_FADE_IN;

    DMA3_COPY16(gGbpLogoTiles, VRAM + 0x8000, 0x4000);
    DMA3_COPY16(gGbpLogoPalette, PLTT, 0x200);
    DMA3_COPY16(gGbpLogoTilemap, VRAM, 0x500);
    Gfx_SetDispReg(DISP_REG_BG0CNT, 0x88);
    Gfx_SetDispReg(DISP_REG_BLDCNT, 0x81);
    Gfx_SetDispReg(DISP_REG_BLDY, 16);
    Gfx_SetDispReg(DISP_REG_DISPCNT, 0x1100);

    while (1)
    {
        VBlankIntrWait();
        frame++;
        switch (state)
        {
        case LOGO_FADE_IN:
            Gfx_SetDispReg(DISP_REG_BLDY, fade / 2);
            fade--;
            if (frame == 30)
            {
                state = LOGO_HOLD;
                frame = 0;
            }
            break;
        case LOGO_HOLD:
            Gfx_SetDispReg(DISP_REG_BLDY, 0);
            if (frame == 120)
            {
                state = LOGO_FADE_OUT;
                frame = 0;
            }
            break;
        case LOGO_FADE_OUT:
            Gfx_SetDispReg(DISP_REG_BLDY, fade / 2);
            fade++;
            if (frame > 30)
            {
                Gfx_SetDispReg(DISP_REG_DISPCNT, 0x80);
                Gfx_SetDispReg(DISP_REG_BLDCNT, 0);
                Gfx_SetDispReg(DISP_REG_BLDY, 0);
                if (detected)
                    return TRUE;
                return FALSE;
            }
            break;
        }

        Input_Update();
        if ((Input_GetKeyState()->rawHeld & DPAD_MASK) == DPAD_MASK)
        {
            prevPress = lastPress;
            lastPress = frame;
        }
        if (prevPress != 0 && lastPress - prevPress <= 4)
            detected = TRUE;
    }
}
