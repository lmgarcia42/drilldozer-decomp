#include "engine_8a790.h"

#define SOUND_BOSS_PUNCH    0x13B
#define SOUND_BOSS_MISSILE  0x136
#define SOUND_MISSILE_DROP  0x12E
#define SOUND_EXPLODE       0x46

#define PALETTE_PUNCH       0x3B
#define PALETTE_MISSILE     0x2D

#define STORY_DONE          0x8000

struct MusicPlayerInfo;

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct MusicPlayerInfo gUnk_03006B50;                                // Drill sound
extern u16 ArcTan2(s16 x, s16 y);
extern void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern bool32 Sub_0800D20C(struct GameState *gs, const struct MapRect *rect);
extern bool32 Sub_0800D8EC(struct GameState *gs, u32 blockId, const struct MapRect *rect, struct MapRect *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019230(void);
extern void Sub_08019250(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08020E54(s32 paletteId);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029DF4(u8 speed);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern s32 Sub_080304C8(struct GameState *gs);                              // Direction the player faces
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern struct SpriteObj *Sub_080ABA30(struct Enemy *enemy, u8 shapeSize, u16 tile);

// 0x0808A790
void Sub_0808A790(struct Boss *boss)
{
    s32 i;

    switch (boss->pose)
    {
    case HAND_POSE_IDLE:
        for (i = 0; i < HAND_COUNT; i++)
        {
            u16 angle = 0x98 + i * 8;

            boss->offsetX[i] = Sin(angle, 0x68);
            boss->offsetY[i] = -Cos(angle, 0x68);
            boss->handAngle[i] += 4;
            boss->offsetY[i] -= Cos(boss->handAngle[i] & 0xFF, 8);
            boss->handSpeed[i] = 2;
        }
        break;
    case HAND_POSE_1:
        switch (boss->poseStep)
        {
        case 0:
            boss->offsetX[0] = -88;
            boss->offsetY[0] = 32;
            boss->offsetX[1] = -200;
            boss->offsetY[1] = 0;
            boss->arms->angle[1][1] = 15;
            boss->arms->targetAngle[1][1] = 0;
            boss->arms->angle[1][2] = 180;
            boss->arms->targetAngle[1][2] = 180;
            boss->handSpeed[0] = 4;
            boss->handSpeed[1] = 6;
            boss->poseStep++;
            break;
        case 1:
            if (boss->arms->swing >= 180)
            {
                boss->offsetY[1] = 16;
                boss->poseStep++;
            }
            else
            {
                boss->offsetY[1] -= 2;
            }
            break;
        case 2:
            break;
        }
        break;
    case HAND_POSE_2:
        break;
    case HAND_POSE_3:
        switch (boss->poseStep)
        {
        case 0:
            Sub_08029E54(0x4A);
            boss->offsetX[0] = -160;
            boss->offsetY[0] = 0;
            boss->offsetX[1] = -16;
            boss->offsetY[1] = 80;
            boss->arms->angle[0][1] = 15;
            boss->arms->targetAngle[0][1] = 15;
            boss->handSpeed[0] = 6;
            boss->poseStep++;
            break;
        case 1:
            if (boss->handMoving[0] == 0)
            {
                boss->offsetX[0] = -16;
                boss->offsetY[0] = -160;
                boss->arms->angle[0][1] = 45;
                boss->arms->targetAngle[0][1] = 45;
                boss->poseStep = 0;
                boss->pose = HAND_POSE_HOLD;
            }
            break;
        }
        break;
    case HAND_POSE_4:
        Sub_08029E54(0xB9);
        boss->offsetX[0] = -112;
        boss->offsetY[0] = 120;
        boss->handSpeed[0] = 16;
        boss->pose = HAND_POSE_HOLD;
        break;
    case HAND_POSE_5:
        switch (boss->poseStep)
        {
        case 0:
            Sub_08029E54(0xAF);
            boss->handAngle[0] = 0;
            boss->radius = 160;
            boss->arms->angle[0][1] = 120;
            boss->arms->targetAngle[0][1] = 0;
            boss->handSpeed[0] = 8;
            boss->poseStep++;
            // fallthrough
        case 1:
            boss->handAngle[0] += 8;
            if (boss->radius != 60)
                boss->radius -= 10;
            boss->offsetX[0] = Sin(boss->handAngle[0], boss->radius);
            boss->offsetY[0] = -Cos(boss->handAngle[0], boss->radius);
            if (boss->handAngle[0] < 0x80)
                break;
            boss->offsetX[0] = -160;
            boss->poseStep++;
            // fallthrough
        case 2:
            if (boss->handMoving[0] == 0)
            {
                boss->poseStep = 0;
                boss->pose = HAND_POSE_HOLD;
            }
            break;
        }
        break;
    case HAND_POSE_6:
        switch (boss->poseStep)
        {
        case 0:
            Sub_08029E54(0xAF);
            boss->offsetX[0] = -112;
            boss->offsetY[0] = 120;
            boss->handSpeed[0] = 16;
            boss->poseTimer = 2;
            boss->poseStep++;
            // fallthrough
        case 1:
            if (--boss->poseTimer == 0)
            {
                boss->offsetX[0] = 0;
                boss->offsetY[0] = 80;
                boss->arms->angle[0][1] = 120;
                boss->arms->targetAngle[0][1] = 0;
                boss->poseStep++;
                boss->poseTimer = 16;
            }
            break;
        case 2:
            if (boss->handMoving[0] == 0 && --boss->poseTimer == 0)
            {
                boss->offsetX[0] = -160;
                boss->handSpeed[0] = 12;
                boss->poseStep++;
            }
            break;
        case 3:
            if (boss->handMoving[0] == 0)
            {
                boss->pose = HAND_POSE_HOLD;
                boss->poseStep++;
            }
            break;
        }
        break;
    case HAND_POSE_7:
        boss->offsetX[0] = -16;
        boss->offsetY[0] = -40;
        boss->arms->angle[0][1] = 118;
        boss->arms->targetAngle[0][1] = 118;
        boss->pose = HAND_POSE_HOLD;
        break;
    case HAND_POSE_8:
        boss->offsetX[0] = -200;
        boss->offsetY[0] = 0;
        boss->arms->angle[0][1] = 0;
        boss->arms->targetAngle[0][1] = 0;
        boss->arms->angle[0][2] = 180;
        boss->arms->targetAngle[0][2] = 180;
        boss->handSpeed[0] = 8;
        boss->pose = HAND_POSE_HOLD;
        break;
    case HAND_POSE_9:
        switch (boss->poseStep)
        {
        case 0:
            boss->offsetX[0] = -160;
            boss->offsetY[0] = 0;
            boss->offsetX[1] = -16;
            boss->offsetY[1] = 80;
            boss->arms->angle[0][1] = 15;
            boss->arms->targetAngle[0][1] = 15;
            boss->handSpeed[0] = 6;
            boss->handSpeed[1] = 2;
            boss->poseStep++;
            break;
        case 1:
            if (boss->handMoving[0] != 0)
                boss->poseStep++;
            break;
        case 2:
            if (boss->handMoving[0] == 0)
            {
                boss->offsetX[0] = -16;
                boss->offsetY[0] = -160;
                boss->arms->angle[0][1] = 45;
                boss->arms->targetAngle[0][1] = 45;
                boss->poseStep++;
            }
            break;
        case 3:
            if (boss->handMoving[0] == 0)
            {
                boss->offsetX[0] = -112;
                boss->offsetY[0] = 80;
                boss->handSpeed[0] = 16;
                boss->poseStep++;
            }
            break;
        case 4:
            if (boss->handMoving[0] == 0)
            {
                boss->offsetX[0] = -32;
                boss->offsetY[0] = 160;
                boss->handSpeed[0] = 16;
                boss->poseStep++;
            }
            break;
        case 5:
            break;
        }
        break;
    case HAND_POSE_RESET:
        for (i = 0; i < HAND_COUNT; i++)
        {
            u16 angle;

            boss->arms->angle[i][0] = 360;
            boss->arms->targetAngle[i][0] = 360;
            boss->arms->angle[i][1] = 120;
            boss->arms->targetAngle[i][1] = 0;
            boss->arms->angle[i][2] = 360;
            boss->arms->targetAngle[i][2] = 360;
            angle = 0x98 + i * 4;
            boss->offsetX[i] = Sin(angle, 0x60);
            boss->offsetY[i] = -Cos(angle, 0x60);
            boss->handSpeed[i] = 4;
        }
        boss->handAngle[0] = 0;
        boss->handAngle[1] = 0x80;
        boss->poseStep = 0;
        boss->pose = HAND_POSE_WAIT;
        break;
    case HAND_POSE_WAIT:
        if (boss->handMoving[0] == 0 && boss->handMoving[1] == 0)
            boss->pose = HAND_POSE_IDLE;
        break;
    case HAND_POSE_HOLD:
        break;
    }
    for (i = 0; i < HAND_COUNT; i++)
    {
        boss->handX[i] = boss->arms->x[i][0] + boss->offsetX[i];
        boss->handY[i] = boss->arms->y[i][0] + boss->offsetY[i];
    }
}

// 0x0808AC64
void Sub_0808AC64(struct Enemy *enemy, s16 x, s16 y)
{
    struct BossPunch *punch;

    Sub_08029E54(SOUND_BOSS_PUNCH);
    punch = ENEMY_WORK(Sub_0801B358(&gUnk_08233590, enemy->gs, 0x122, 0, x, y, PALETTE_PUNCH), BossPunch);
    punch->boss = enemy;
}

// 0x0808ACB0
void Sub_0808ACB0(struct Enemy *enemy, s16 x, s16 y, u8 clockwise, u8 index)
{
    u16 param = index << 8 | clockwise;

    Sub_08029E54(SOUND_BOSS_MISSILE);
    Sub_0801B358(&gUnk_082335CC, enemy->gs, 0x123, param, x, y, PALETTE_MISSILE);
}

// 0x0808AD10
void Sub_0808AD10(struct Enemy *enemy)
{
    struct Boss *boss = ENEMY_WORK(enemy, Boss);

    Bg_LoadTiles(2, gUnk_083A1528[boss->face], 0x800, 0);
    boss->shownFace = boss->face;
}

// 0x0808AD3C
void Sub_0808AD3C(struct Enemy *enemy)
{
    struct Boss *boss = ENEMY_WORK(enemy, Boss);

    if (!GameState_IsPlaying(enemy->gs) || Sub_08019B88())
        return;
    if (boss->pulseTimer != 0)
    {
        boss->pulseTimer--;
        return;
    }
    switch (boss->pulseDown)
    {
    case 0:
        boss->pulseTimer = gUnk_083ADA08[boss->pulseIndex];
        if (++boss->pulseIndex == 5)
            boss->pulseDown = 1;
        break;
    case 1:
        if (--boss->pulseIndex == 0)
            boss->pulseDown = 0;
        boss->pulseTimer = gUnk_083ADA08[boss->pulseIndex];
        break;
    }
    Sub_08018E94(&gUnk_083AD994[boss->pulseIndex], 0xAC, 2);
}

// 0x0808ADE8
void Sub_0808ADE8(struct GameState *gs, u8 parts)
{
    if (GameVar_Get(gs, 4) != 0)
        return;
    if (parts & 1)
    {
        if (GameFlag_Get(gs, 100) == TRUE)
        {
            Bg_LoadTiles(2, gUnk_083A1528, 0x4000, 0);
            if (GameVar_Get(gs, 0) == STORY_DONE)
                Bg_LoadTiles(2, gUnk_083A1528[2], 0x800, 0);
            Bg_LoadTilemap(2, gUnk_083A5588, 0x400, 0);
            Sub_08018E94(gUnk_083A5528, 0xA0, 0x60);
        }
        else
        {
            Bg_LoadTiles(2, gUnk_083A5988, 0x4000, 0);
            Bg_LoadTilemap(2, gUnk_083A9988, 0x260, 0);
        }
        Bg_ShowAndSync(2);
    }
    if (parts & 2)
    {
        if (GameFlag_Get(gs, 100) == TRUE)
        {
            Dma_RequestCopy(gUnk_0839ED28, (void *)0x06015800, 0x2800, 1);
            Sub_080065D0(0x2C0, 0x3FF, 0x140);
        }
        else
        {
            Dma_RequestCopy(gUnk_083A9D88, (void *)0x06015800, 0x1A00, 1);
            Sub_080065D0(0x2C0, 0x3FF, 0x40);
        }
    }
}

// 0x0808AEFC
s32 Sub_0808AEFC(struct BossScene *scene)
{
    s32 done = 0;

    switch (scene->step)
    {
    case 0:
        scene->gs->keys.held = 0x10;
        scene->gs->keys.pressed = 0;
        if (--scene->timer == 0)
        {
            Sub_08029DF4(4);
            Sub_08019250(-1, -1, 0, 0x10, 0);
            Sub_08019230();
            scene->step++;
        }
        break;
    case 1:
        scene->gs->keys.held = 0;
        scene->gs->keys.pressed = 0;
        if (!Sub_08019B88())
        {
            Sub_0800CCA4(scene->gs, 0x4D, 2, NULL, NULL);
            done = 1;
        }
        break;
    }
    return done;
}

// 0x0808AF74
s32 Sub_0808AF74(struct BossScene *scene)
{
    struct MapOffset pos;
    struct MapRect view;

    Sub_080117BC(scene->gs, &pos);
    Sub_0800E014(scene->gs, &view);
    switch (scene->step)
    {
    case 0:
        Sub_080215FC(scene->gs, 3);
        scene->step++;
        // fallthrough
    case 1:
        if (GameState_IsPlaying(scene->gs) == TRUE)
        {
            Sub_08029E54(0x4F);
            GameState_SetLockFlags(scene->gs, 1);
            Sub_0800C0F4(scene->gs, (struct Vec2s *)&pos);
            Sub_0800C16C(scene->gs);
            Sub_08020E54(0);
            if (Sub_080304C8(scene->gs) == 2)
                Sub_0802140C(scene->gs, 0x21);
            else
                Sub_0802140C(scene->gs, 0x23);
            scene->step++;
        }
        break;
    case 2:
        if (view.right + 32 < pos.x)
        {
            m4aMPlayStop(&gUnk_03006B50);
            return 1;
        }
        Sub_0803044C(scene->gs, 8, 0);
        break;
    }
    return 0;
}

// 0x0808B034
void Sub_0808B034(struct Task *task, struct BossScene *scene)
{
    if (gUnk_083B22A0[scene->scene](scene))
    {
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x0808B064
void Sub_0808B064(void)
{
}

// 0x0808B068
void Sub_0808B068(struct Enemy *enemy)
{
    struct BossPunch *punch = ENEMY_WORK(enemy, BossPunch);
    struct Boss *boss = ENEMY_WORK(punch->boss, Boss);
    s32 i;

    switch (punch->step)
    {
    case 0:
        SpriteAnim_Start(boss->sprites->arm, 0, 0);
        boss->armState = 1;
        punch->fist = Sub_080ABA30(enemy, 2, 0x380);
        punch->fist->oam.bits.paletteNum = Sub_080128C8(PALETTE_PUNCH);
        punch->fist->x = enemy->pos.x + 7;
        punch->fist->y = enemy->pos.y;
        punch->timer = 16;
        punch->step++;
        // fallthrough
    case 1:
        if (--punch->timer != 0)
            break;
        CLEAR_SPRITE(punch->fist);
        SpriteAnim_Start(boss->sprites->arm, 0, 0);
        boss->armState = 2;
        punch->fist = Sub_080ABA30(enemy, 1, 0x380);
        punch->fist->oam.bits.paletteNum = Sub_080128C8(PALETTE_PUNCH);
        punch->fist->x = enemy->pos.x + 17;
        punch->fist->y = enemy->pos.y;
        punch->step++;
        // fallthrough
    case 2:
        punch->blocks[punch->blockCount] = Sub_080ABA30(enemy, 1, 0x380);
        punch->blocks[punch->blockCount]->oam.bits.paletteNum = Sub_080128C8(PALETTE_PUNCH);
        punch->blocks[punch->blockCount]->x = enemy->pos.x - (s16)(punch->blockCount * 16 + 8) + 9;
        punch->blocks[punch->blockCount]->y = enemy->pos.y;
        punch->blockTimers[punch->blockCount] = 28;
        punch->blockCount++;
        punch->step++;
        Sub_08012B84(&enemy->hitRect, enemy->pos.x - punch->blockCount * 16 + 24, boss->y - 2,
                     enemy->pos.x, boss->y + 2);
        break;
    case 3:
        if (punch->blockCount < PUNCH_BLOCK_COUNT)
        {
            punch->step = 2;
            break;
        }
        punch->step++;
        // fallthrough
    case 4:
        for (i = 0; i < PUNCH_BLOCK_COUNT && punch->blockTimers[i] == 0; i++)
            ;
        if (i == PUNCH_BLOCK_COUNT)
        {
            Sub_0801B1C4(enemy);
            return;
        }
        break;
    }
    for (i = 0; i < punch->blockCount; i++)
    {
        if (punch->blockTimers[i] == 0 || --punch->blockTimers[i] == 0)
        {
            if (punch->blocks[i] != NULL)
            {
                CLEAR_SPRITE(punch->blocks[i]);
                punch->blocks[i] = NULL;
                Sub_08012B84(&enemy->hitRect, enemy->hitRect.left, enemy->hitRect.top,
                             enemy->hitRect.right - 16, enemy->hitRect.bottom);
            }
        }
        else if (punch->blocks[i] != NULL)
        {
            if (punch->fist != NULL)
            {
                struct SpriteAnimState anim;

                Sub_0801BF48(&anim, punch->fist);
                Sub_0801BF58(&anim, punch->blocks[i]);
            }
            if ((i == PUNCH_BLOCK_COUNT - 1 && punch->blockTimers[PUNCH_BLOCK_COUNT - 1] == 27)
                || (i == punch->blockCount - 1 && punch->blockCount < PUNCH_BLOCK_COUNT))
            {
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[3]);
            }
            else if (punch->blockTimers[i] <= 2)
            {
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[4]);
                if (punch->fist != NULL)
                {
                    SpriteAnim_Start(boss->sprites->arm, 0, 0);
                    boss->armState = 3;
                    CLEAR_SPRITE(punch->fist);
                    punch->fist = NULL;
                }
            }
            else
            {
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[2]);
            }
            if (punch->fist != NULL)
            {
                punch->blocks[i]->offsetX = boss->shakeX;
                punch->blocks[i]->y = boss->y;
            }
        }
    }
    if (punch->fist != NULL)
    {
        if (punch->step < 2)
            SpriteAnim_Update(punch->fist, gUnk_083B22E8[0]);
        else
            SpriteAnim_Update(punch->fist, gUnk_083B22E8[1]);
        punch->fist->offsetX = boss->shakeX;
        punch->fist->y = boss->y;
    }
}

// 0x0808B3F0
void Sub_0808B3F0(struct Enemy *enemy)
{
    Sub_0808B3FC(enemy);
}

// 0x0808B3FC
void Sub_0808B3FC(struct Enemy *enemy)
{
    struct BossPunch *punch = ENEMY_WORK(enemy, BossPunch);
    s32 i;

    if (punch->fist != NULL)
    {
        CLEAR_SPRITE(punch->fist);
        punch->fist = NULL;
    }
    for (i = 0; i < punch->blockCount; i++)
    {
        if (punch->blocks[i] != NULL)
        {
            CLEAR_SPRITE(punch->blocks[i]);
            punch->blocks[i] = NULL;
        }
    }
}

// 0x0808B440
void Sub_0808B440(struct Enemy *enemy)
{
    struct BossPunch *punch = ENEMY_WORK(enemy, BossPunch);

    if (punch->fist != NULL)
        punch->fistHidden = TRUE;
    Sub_0808B3FC(enemy);
}

// 0x0808B45C
void Sub_0808B45C(struct Enemy *enemy)
{
    struct BossPunch *punch = ENEMY_WORK(enemy, BossPunch);
    struct Boss *boss = ENEMY_WORK(punch->boss, Boss);
    s32 i;

    Sub_08012B84(&enemy->hitRect, enemy->pos.x + 24, enemy->pos.y - 2, enemy->pos.x, enemy->pos.y + 2);
    if (punch->fistHidden)
    {
        if (punch->step == 1)
        {
            punch->fist = Sub_080ABA30(enemy, 2, 0x380);
            punch->fist->x = enemy->pos.x + 7;
            SpriteAnim_Update(punch->fist, gUnk_083B22E8[0]);
        }
        else
        {
            punch->fist = Sub_080ABA30(enemy, 1, 0x380);
            punch->fist->x = enemy->pos.x + 17;
            SpriteAnim_Update(punch->fist, gUnk_083B22E8[1]);
        }
        punch->fist->oam.bits.paletteNum = Sub_08012810(PALETTE_PUNCH);
        punch->fist->offsetX = boss->shakeX;
        punch->fist->y = boss->y;
    }
    for (i = 0; i < punch->blockCount; i++)
    {
        if (punch->blockTimers[i] != 0)
        {
            punch->blocks[i] = Sub_080ABA30(enemy, 1, 0x380);
            punch->blocks[i]->oam.bits.paletteNum = Sub_08012810(PALETTE_PUNCH);
            punch->blocks[i]->x = enemy->pos.x - (s16)(i * 16 + 8) + 9;
            if (punch->fistHidden)
            {
                punch->blocks[i]->offsetX = boss->shakeX;
                punch->blocks[i]->y = boss->y;
            }
            else
            {
                punch->blocks[i]->y = enemy->pos.y;
            }
            Sub_08012B84(&enemy->hitRect, enemy->hitRect.left - 16, enemy->hitRect.top,
                         enemy->hitRect.right, enemy->hitRect.bottom);
            if ((i == PUNCH_BLOCK_COUNT - 1 && punch->blockTimers[PUNCH_BLOCK_COUNT - 1] == 27)
                || (i == punch->blockCount - 1 && punch->blockCount < PUNCH_BLOCK_COUNT))
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[3]);
            else if (punch->blockTimers[i] <= 2)
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[4]);
            else
                SpriteAnim_Update(punch->blocks[i], gUnk_083B22E8[2]);
        }
        else
        {
            Sub_08012B84(&enemy->hitRect, enemy->hitRect.left - 16, enemy->hitRect.top,
                         enemy->hitRect.right - 16, enemy->hitRect.bottom);
        }
    }
    punch->fistHidden = FALSE;
}

// 0x0808B678
u32 Sub_0808B678(struct Enemy *enemy, struct EnemyHit *hit)
{
    hit->damage = 15;
    return 1;
}

// 0x0808B680
u32 Sub_0808B680(struct Enemy *enemy)
{
    Sub_08048450(enemy->gs, -15, &enemy->hitRect, 0);
    return 0;
}

// 0x0808B698
void Sub_0808B698(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossMissile *missile = ENEMY_WORK(enemy, BossMissile);
    struct MapOffset pos;

    Sub_08012BAC(&pos, enemy->pos.x, enemy->pos.y + 16);
    Sub_0804CEDC(enemy->gs, &pos, 2, 0);
    missile->sprite = Sub_080ABA30(enemy, 2, 0x3D0);
    missile->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_MISSILE);
    missile->index = spawn->param >> 8;
    missile->angle = 0x80;
    if (spawn->param & 0xFF)
        missile->rotation = 0xC000;
    else
        missile->rotation = 0x4000;
    missile->sprite->oam.bits.affineMode = 1;
    missile->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    Sub_08012C08(&enemy->body, &enemy->pos, 4, 5);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 4, 5);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 4, 5);
}

// 0x0808B770
void Sub_0808B770(struct Enemy *enemy)
{
    s16 dx = 0;
    s16 dy = 0;
    struct BossMissile *missile = ENEMY_WORK(enemy, BossMissile);
    struct MapRect rect;
    struct MapOffset player;
    struct MapOffset pos;
    struct GameState *gs;
    u16 rotation;

    switch (missile->step)
    {
    case 0:
        dx = Sin(missile->angle, 16);
        dy = -Cos(missile->angle, 16);
        if (missile->rotation <= 0x4000)
        {
            missile->angle += 8;
            missile->rotation -= 0x800;
        }
        else
        {
            missile->angle -= 8;
            missile->rotation += 0x800;
        }
        SpriteAffine_SetAndApply(missile->sprite->oam.bits.matrixNum, 0x100, 0x100, missile->rotation);
        if (missile->angle == 0x40 || missile->angle == 0xC0)
        {
            missile->step++;
            Sub_0801C258(enemy, dx, dy);
            dx = 0;
            dy = 0;
            enemy->speed.y.fixed = -0x40000;
        }
        break;
    case 1:
        if (enemy->pos.y <= 56)
        {
            enemy->speed.y.fixed = 0;
            missile->step++;
            if (GameVar_Get(enemy->gs, 1) == STORY_DONE)
                missile->timer = missile->index * 8 + 24;
            else
                missile->timer = 24;
        }
        break;
    case 2:
        if (missile->timer == 0)
        {
            Sub_0800E014(enemy->gs, &rect);
            Sub_080117BC(enemy->gs, &player);
            switch (Random() % 6)
            {
            case 0:
            case 1:
                Sub_0801C258(enemy, player.x - enemy->pos.x, 0);
                break;
            case 2:
            case 3:
                Sub_0801C258(enemy, player.x - enemy->pos.x + 16, 0);
                break;
            case 4:
            case 5:
                if (player.x - 16 >= 0)
                    Sub_0801C258(enemy, player.x - enemy->pos.x - 16, 0);
                else
                    Sub_0801C258(enemy, player.x - enemy->pos.x, 0);
                break;
            }
            if (enemy->pos.x < rect.left + 8)
                Sub_0801C258(enemy, rect.left - (s16)(enemy->pos.x - 8), 0);
            enemy->speed.y.fixed = 0x40000;
            missile->rotation = 0x8000;
            SpriteAffine_SetAndApply(missile->sprite->oam.bits.matrixNum, 0x100, 0x100, 0x8000);
            Sub_08029E54(SOUND_MISSILE_DROP);
            missile->step = 3;
            if (GameVar_Get(enemy->gs, 1) == STORY_DONE)
                missile->step = 4;
        }
        else
        {
            missile->timer--;
        }
        break;
    case 4:
        // Aim at the player
        Sub_080117BC(enemy->gs, &player);
        rotation = 0x4000 - ArcTan2(enemy->pos.x - player.x, enemy->pos.y - player.y);
        if (rotation < 0x6800)
            rotation = 0x6800;
        if (rotation > 0x9800)
            rotation = 0x9800;
        enemy->speed.x.fixed = -(Sin(rotation >> 8, 0x1000) << 6);
        enemy->speed.y.fixed = -(Cos(rotation >> 8, 0x1000) << 6);
        SpriteAffine_SetAndApply(missile->sprite->oam.bits.matrixNum, 0x100, 0x100, rotation);
        break;
    case 5:
        Sub_0808BBD8(enemy, missile->sprite);
        return;
    }
    SpriteAnim_Update(missile->sprite, gUnk_083B2308[0]);
    Sub_0801C1C8(enemy);
    while (TRUE)
    {
        if (Sub_0800D8EC(enemy->gs, 0xB1, &enemy->body, &rect) == TRUE)
        {
            pos.x = rect.left + (rect.right - rect.left) / 2;
            pos.y = rect.top + (rect.bottom - rect.top) / 2;
            Sub_0800FA88(enemy->gs, &pos, 0);
            missile->step = 5;
        }
        else
        {
            gs = enemy->gs;     // FAKEMATCH: only read by the call below
            break;
        }
    }
    if (Sub_0800D20C(gs, &enemy->body) == TRUE)
        missile->step = 5;
    missile->sprite->x = enemy->pos.x + dx;
    missile->sprite->y = enemy->pos.y + dy;
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        missile->sprite->hidden = FALSE;
    else
        missile->sprite->hidden = TRUE;
}

// 0x0808BAF0
void Sub_0808BAF0(struct Enemy *enemy)
{
    struct BossMissile *missile = ENEMY_WORK(enemy, BossMissile);

    SpriteMatrix_Free(missile->sprite->oam.bits.matrixNum);
    CLEAR_SPRITE(missile->sprite);
}

// 0x0808BB10
void Sub_0808BB10(struct Enemy *enemy)
{
    Sub_0808BAF0(enemy);
}

// 0x0808BB1C
void Sub_0808BB1C(struct Enemy *enemy)
{
    struct BossMissile *missile = ENEMY_WORK(enemy, BossMissile);

    missile->sprite = Sub_080ABA30(enemy, 2, 0x3D0);
    missile->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_MISSILE);
    missile->sprite->oam.bits.affineMode = 1;
    missile->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    SpriteAffine_SetAndApply(missile->sprite->oam.bits.matrixNum, 0x100, 0x100, missile->rotation);
    if (missile->step == 0)
        Sub_0808B770(enemy);
}

// 0x0808BBA4
u32 Sub_0808BBA4(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct BossMissile *missile;

    hit->damage = 15;
    missile = ENEMY_WORK(enemy, BossMissile);
    missile->step = 5;
    return 1;
}

// 0x0808BBB4
u32 Sub_0808BBB4(struct Enemy *enemy)
{
    struct BossMissile *missile = ENEMY_WORK(enemy, BossMissile);

    Sub_08048450(enemy->gs, -15, &enemy->hitRect, 0);
    Sub_0808BBD8(enemy, missile->sprite);
    return 0;
}

// 0x0808BBD8
void Sub_0808BBD8(struct Enemy *enemy, struct SpriteObj *sprite)
{
    Sub_0804CEDC(enemy->gs, &enemy->pos, 1, 0);
    Sub_08029E54(SOUND_EXPLODE);
    Sub_0801B1C4(enemy);
}
