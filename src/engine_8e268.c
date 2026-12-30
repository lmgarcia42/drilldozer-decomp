#include "engine_8e268.h"
#include "engine_8f364.h"

#define SOUND_SHAKE         0x2E
#define SOUND_WARP          0x9F
#define SOUND_EXPLODE       0x117
#define SONG_ORBS           0x30

#define ENEMY_TYPE_12C      0x12C
#define ENEMY_TYPE_12D      0x12D
#define ENEMY_TYPE_SHOT     0x12E

#define BOSS_REST_X         192                 // body and orbs are off screen
#define SHOT_HEIGHT_COUNT   12

#define PALETTES_ALL        -1
#define PALETTES_ALL_16     0xFFFF
#define COLOR_FADE          0xFFFF
#define COLOR_FLASH         0x77BD

#define SHOT_IS_GONE(boss)  ((boss)->shot->gs == NULL || (boss)->shot->typeId != ENEMY_TYPE_SHOT)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_08019084(u32 mask, s8 speed, u8 from, u8 to, u16 color);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern struct Enemy *Sub_080903AC(struct Enemy *enemy, s16 x, s16 y);
extern struct Enemy *Sub_080909D0(struct Enemy *enemy, s16 x, s16 y);
extern struct Enemy *Sub_08090E64(struct Enemy *enemy, s32 kind, s16 x, s16 y, s32 delay);
extern void Sub_08091330(struct Enemy *side, s32 anim);
extern void Sub_08091554(s16 x, s16 y);

// 0x0808E268
void Sub_0808E268(struct Enemy *enemy, struct BgBoss *boss)
{
    ENEMY_PHASE(enemy)++;
    boss->step = 0;
    boss->subStep = 0;
}

// 0x0808E278
bool32 Sub_0808E278(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        Sub_0808DA48(enemy, boss);
        Sub_0808F924(boss->core, CORE_CMD_SHOW);
        Sub_0808D7E8(boss->view, BG_VIEW_3);
        Sub_0808E1DC(enemy, ORBS_FRONT);
        boss->rounds = 0;
        boss->timer = 0;
        Sub_0802A0B0(SONG_ORBS);
        boss->step++;
    case 1:
        if (boss->timer < 10)
        {
            boss->timer++;
            boss->bodyPos.x -= 4;
            if (boss->bodyPos.x <= 0)
                boss->bodyPos.x = 0;
        }
        else
        {
            boss->bodyPos.x -= 4;
            if (boss->bodyPos.x <= 0)
                boss->bodyPos.x = 0;
            boss->orbsPos.x -= 4;
            if (boss->orbsPos.x <= 0)
                boss->orbsPos.x = 0;
        }
        if (boss->orbsPos.x == 0 && boss->bodyPos.x == 0)
            boss->step++;
        break;
    case 2:
        Sub_0808D464(enemy->gs, 0);
        Sub_0808E268(enemy, boss);
        break;
    }
    return FALSE;
}

// 0x0808E330
bool32 Sub_0808E330(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;

    switch (boss->step)
    {
    case 0:
        Sub_0808D7E8(boss->view, BG_VIEW_4);
        Sub_0808E1DC(enemy, ORBS_BACK_START);
        boss->timer = 0;
        Sub_08029E54(SOUND_SHAKE);
        boss->step++;
    case 1:
        if (boss->timer < 10)
        {
            boss->timer++;
            boss->orbsPos.x += 4;
        }
        else
        {
            Sub_0808F924(boss->core, CORE_CMD_DISABLE);
            Sub_0808F924(boss->core, CORE_CMD_HIDE);
            boss->orbsPos.x += 4;
            boss->bodyPos.x += 4;
        }
        if (boss->orbsPos.x >= BOSS_REST_X && boss->bodyPos.x >= BOSS_REST_X)
        {
            boss->orbsPos.x = BOSS_REST_X;
            boss->bodyPos.x = BOSS_REST_X;
            boss->step++;
        }
        break;
    case 2:
        for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
            boss->orbs->sprites[i]->anim.hFlip = FALSE;
        Sub_0808E268(enemy, boss);
        break;
    }
    return FALSE;
}

// 0x0808E3DC
bool32 Sub_0808E3DC(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        Sub_0808F924(boss->core, CORE_CMD_WARP);
        boss->step++;
        break;
    case 1:
        if (Sub_0808FA98(boss->core) == TRUE)
            boss->step++;
        break;
    case 2:
        if (!Sub_0808FA98(boss->core))
        {
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 3:
        if (++boss->timer >= 16)
        {
            boss->timer = 0;
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808E444
bool32 Sub_0808E444(struct Enemy *enemy, struct BgBoss *boss)
{
    if (boss->step == 0)
    {
        boss->pose = BG_BOSS_POSE_2;
        Sub_0808DA48(enemy, boss);
        Sub_0808D7E8(boss->view, BG_VIEW_2);
        Sub_0808E1DC(enemy, ORBS_HIDDEN);
        Sub_0808DD98(boss->arm, 1);
        Sub_08091330(boss->sides[0], 2);
        Sub_08091330(boss->sides[1], 2);
    }
    if (++boss->step > 30)
        Sub_0808E268(enemy, boss);
    return FALSE;
}

// 0x0808E49C
bool32 Sub_0808E49C(struct Enemy *enemy, struct BgBoss *boss)
{
    struct MapOffset pos;

    switch (boss->step)
    {
    case 0:
        Sub_08029E54(SOUND_SHAKE);
        Sub_0808D3F0(enemy, &pos);
        Sub_0808E24C(enemy, 3);
        boss->count = 0;
        boss->step++;
        break;
    case 1:
        boss->bodyPos.x += 4;
        if (++boss->count >= 24)
        {
            boss->count = 0;
            boss->step = 2;
        }
        break;
    case 2:
        boss->bodyPos.x -= 12;
        if (++boss->count >= 2)
            Sub_0808D354(enemy, BG_BOSS_MODE_6);
        break;
    }
    return FALSE;
}

// 0x0808E520
bool32 Sub_0808E520(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->subStep)
    {
    case 0:
        Sub_0808DD98(boss->arm, 1);
        boss->subStep++;
        boss->count = 0;
    case 1:
        boss->bodyPos.x++;
        if (++boss->count >= 8)
            boss->subStep++;
        break;
    case 2:
        boss->bodyPos.x -= 8;
        if (++boss->count != 0)
        {
            boss->subStep = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0808E588
bool32 Sub_0808E588(struct Enemy *enemy, struct BgBoss *boss)
{
    s16 x;
    s16 y;

    switch (boss->step)
    {
    case 0:
        boss->pose = BG_BOSS_POSE_2;
        Sub_0808D7E8(boss->view, BG_VIEW_2);
        Sub_0808E1DC(enemy, ORBS_HIDDEN);
        boss->shotKind = 0;
        boss->sameShots = 0;
        boss->step = 1;
    case 1:
        Sub_0808DD98(boss->arm, 2);
        boss->timer = 0;
        Sub_0808D418(enemy, &x, &y);
        // Never the same kind more than five times in a row
        if ((Random() >> 8) & 1)
        {
            if (boss->shotKind == 1)
            {
                if (++boss->sameShots > 4)
                {
                    boss->shotKind = 2;
                    boss->sameShots = 0;
                }
                else
                {
                    boss->shotKind = 1;
                }
            }
            else
            {
                boss->shotKind = 1;
                boss->sameShots = 0;
            }
        }
        else
        {
            if (boss->shotKind == 2)
            {
                if (++boss->sameShots > 4)
                {
                    boss->shotKind = 1;
                    boss->sameShots = 0;
                }
                else
                {
                    boss->shotKind = 2;
                }
            }
            else
            {
                boss->shotKind = 2;
                boss->sameShots = 0;
            }
        }
        if (boss->shotKind == 2)
            boss->shot = Sub_080903AC(enemy, x, y - 8);
        else if (boss->shotKind == 1)
            boss->shot = Sub_080909D0(enemy, x, y - 8);
        boss->step = 2;
        break;
    case 2:
        if (Sub_0808DD84(enemy, boss->arm))
        {
            Sub_0808DD98(boss->arm, 1);
            boss->step = 3;
        }
        break;
    case 3:
        if (++boss->timer >= 60)
            boss->step = 4;
        break;
    case 4:
        if (Sub_0808E520(enemy, boss))
            boss->step = 1;
        break;
    case 5:
        if (boss->shot->gs == NULL || boss->shot->typeId != ENEMY_TYPE_12C)
        {
            Sub_0808E24C(enemy, 2);
            boss->timer = 0;
            boss->step = 6;
        }
        break;
    case 6:
        boss->bodyPos.x -= 4;
        boss->timer++;
        if (boss->bodyPos.x <= 0)
        {
            boss->bodyPos.x = 0;
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808E718
bool32 Sub_0808E718(struct Enemy *enemy, struct BgBoss *boss, s32 kind)
{
    struct MapOffset pos;
    u8 delay;

    switch (boss->subStep)
    {
    case 0:
        boss->count = 0;
        boss->timer = 58;
        boss->subStep = 1;
        Sub_080117BC(enemy->gs, &pos);
        boss->targetY = pos.y;
        delay = boss->count + 10;
        boss->shot = Sub_08090E64(enemy, kind + 1, enemy->pos.x + 96, boss->targetY, delay);
    case 1:
        if (SHOT_IS_GONE(boss))
            boss->subStep = 2;
    case 2:
        if ((boss->timer & 7) == 0)
            Sub_08029E54(SOUND_SHAKE);
        if (--boss->timer <= 0)
        {
            Sub_080117BC(enemy->gs, &pos);
            // Follow the player, 16 pixels at a time
            if (abs(pos.y - boss->targetY) < 16)
                boss->targetY = pos.y;
            else if (pos.y > boss->targetY)
                boss->targetY += 16;
            else
                boss->targetY -= 16;

            if (!(boss->count & 1))
                delay = boss->count + 10;
            else
                delay = 0;
            boss->shot = Sub_08090E64(enemy, kind, enemy->pos.x + 96, boss->targetY, delay);
            boss->timer = 10;
            if (++boss->count >= 5)
                boss->subStep = 3;
        }
        break;
    case 3:
        if ((boss->timer & 7) == 0)
            Sub_08029E54(SOUND_SHAKE);
        boss->timer--;
        if (SHOT_IS_GONE(boss))
        {
            boss->subStep = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0808E864
bool32 Sub_0808E864(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        boss->glow = 1;
        Sub_0808DD98(boss->arm, 0);
        Sub_08091330(boss->sides[0], 0);
        Sub_08091330(boss->sides[1], 0);
        boss->pose = BG_BOSS_POSE_0;
        Sub_0808DA48(enemy, boss);
        Sub_0808D7E8(boss->view, BG_VIEW_HIDDEN);
        Sub_0808E1DC(enemy, ORBS_HIDDEN);
        switch (Sub_0808D3B4(enemy, boss))
        {
        case 1:
            boss->step = 1;
            break;
        case 2:
            boss->step = 2;
            break;
        case 3:
            boss->step = 3;
            break;
        case 4:
            boss->step = 5;
            break;
        }
        break;
    case 1:
        if (Sub_0808E718(enemy, boss, 0))
            Sub_0808E268(enemy, boss);
        break;
    case 3:
        if (Sub_0808E718(enemy, boss, 0))
            boss->step = 4;
        break;
    case 2:
    case 4:
        if (Sub_0808E718(enemy, boss, 2))
            Sub_0808E268(enemy, boss);
        break;
    case 5:
        if (Sub_0808E718(enemy, boss, 2))
            boss->step = 6;
        break;
    case 6:
        if (Sub_0808E718(enemy, boss, 2))
            boss->step = 7;
        break;
    case 7:
        if (Sub_0808E718(enemy, boss, 2))
            Sub_0808E268(enemy, boss);
        break;
    }
    return FALSE;
}

// 0x0808E970
bool32 Sub_0808E970(struct Enemy *enemy, struct BgBoss *boss)
{
    struct MapOffset pos;
    s32 percent;
    s32 blockId;

    switch (boss->step)
    {
    case 0:
        boss->glow = 1;
        percent = Sub_0808F850(boss->core);
        if (percent >= 50)
        {
            blockId = 0xC9;
            boss->shotCount = 17;
            boss->moveDelay = 50;
        }
        else if (percent >= 20)
        {
            blockId = 0xC9;
            boss->shotCount = 15;
            boss->moveDelay = 30;
        }
        else
        {
            blockId = 0xC9;
            boss->shotCount = 12;
            boss->moveDelay = 0;
        }
        Sub_0808D464(enemy->gs, blockId);
        Sub_0808E1DC(enemy, ORBS_SPIN_START);
        boss->orbsHurt = TRUE;
        Bg_SetAttribute(BG_BOSS_BG, 7, 0);
        boss->touched = FALSE;
        boss->count = 0;
        boss->timer = 0;
        boss->step++;
    case 1:
        if (boss->moveDelay == 0)
        {
            if (boss->orbsPos.x > 48)
                boss->orbsPos.x--;
        }
        else
        {
            boss->moveDelay--;
        }
        if (++boss->timer > 10)
        {
            boss->timer = 0;
            Sub_0800E044(enemy->gs, &pos);
            boss->shot = Sub_08090E64(enemy, 4, pos.x - 32, pos.y + gUnk_083C0D30[boss->count % SHOT_HEIGHT_COUNT], 0);
            if (boss->count == 0)
                Sub_0808D7E8(boss->view, BG_VIEW_WIPE_IN);
            boss->count++;
            if (boss->touched || boss->count >= boss->shotCount)
            {
                Sub_0808D7E8(boss->view, BG_VIEW_WIPE_OUT);
                boss->step++;
            }
        }
        break;
    case 2:
        if (boss->touched)
        {
            boss->orbsPos.x += 3;
            if (boss->orbsPos.x >= BOSS_REST_X)
                boss->orbsPos.x = BOSS_REST_X;
        }
        if (SHOT_IS_GONE(boss))
        {
            Sub_0808D464(enemy->gs, 0);
            Bg_SetAttribute(BG_BOSS_BG, 7, 1);
            boss->step++;
        }
        break;
    case 3:
        boss->orbsPos.x += 3;
        if (boss->orbsPos.x >= BOSS_REST_X)
        {
            boss->orbsHurt = FALSE;
            boss->orbsPos.x = BOSS_REST_X;
            boss->glow = 2;
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808EB10
bool32 Sub_0808EB10(struct Enemy *enemy, struct BgBoss *boss)
{
    struct MapOffset pos;

    switch (boss->step)
    {
    case 0:
        Sub_0808D464(enemy->gs, 0xCD);
        Sub_0808E1DC(enemy, ORBS_HIDDEN);
        Bg_SetAttribute(BG_BOSS_BG, 7, 0);
        boss->count = 0;
        boss->timer = 0;
        boss->step++;
    case 1:
        if (++boss->timer > 10)
        {
            Sub_0800E044(enemy->gs, &pos);
            boss->shot = Sub_08090E64(enemy, 5, pos.x - 32, pos.y + gUnk_083C0D30[boss->count], 30);
            boss->timer = 0;
            if (boss->count == 0)
                Sub_0808D7E8(boss->view, BG_VIEW_WIPE_IN);
            if (++boss->count >= SHOT_HEIGHT_COUNT)
            {
                Sub_0808D7E8(boss->view, BG_VIEW_WIPE_OUT);
                boss->step++;
            }
        }
        break;
    case 2:
        if (SHOT_IS_GONE(boss))
        {
            Sub_0808D464(enemy->gs, 0);
            Bg_SetAttribute(BG_BOSS_BG, 7, 1);
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808EBFC
bool32 Sub_0808EBFC(struct Enemy *enemy, struct BgBoss *boss)
{
    return FALSE;
}

// 0x0808EC00
bool32 Sub_0808EC00(struct Enemy *enemy, struct BgBoss *boss)
{
    if (++boss->step > 30)
    {
        Sub_0808DD98(boss->arm, 0);
        Sub_08091330(boss->sides[0], 0);
        Sub_08091330(boss->sides[1], 0);
        boss->pose = BG_BOSS_POSE_1;
        Sub_0808D7E8(boss->view, BG_VIEW_1);
        Sub_0808E1DC(enemy, ORBS_HIDDEN);
        Sub_0808E268(enemy, boss);
    }
    return FALSE;
}

// 0x0808EC4C
bool32 Sub_0808EC4C(struct Enemy *enemy, struct BgBoss *boss)
{
    if (++boss->step > 90)
        Sub_0808E268(enemy, boss);
    return FALSE;
}

// 0x0808EC68
bool32 Sub_0808EC68(struct Enemy *enemy, struct BgBoss *boss)
{
    Sub_0808D354(enemy, BG_BOSS_MODE_FIGHT);
    return FALSE;
}

// 0x0808EC78
bool32 Sub_0808EC78(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->subStep)
    {
    case 0:
        boss->timer = 0;
        boss->subStep = 1;
        break;
    case 1:
        Sub_08019D9C(boss->gfx->palette58 * 16 + 0x100, 16, boss->timer, COLOR_FADE);
        Sub_08019D9C(0x70, 16, boss->timer, COLOR_FADE);
        Sub_08019D9C(0x80, 16, boss->timer, COLOR_FADE);
        if (boss->timer >= 16)
        {
            boss->timer = 0;
            boss->subStep = 0;
            return TRUE;
        }
        boss->timer += 2;
        break;
    }
    return FALSE;
}

// 0x0808ECE4
bool32 Sub_0808ECE4(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->subStep)
    {
    case 0:
        boss->timer = 16;
        boss->subStep = 1;
        break;
    case 1:
        Sub_08019D9C(boss->gfx->palette58 * 16 + 0x100, 16, boss->timer, COLOR_FADE);
        Sub_08019D9C(0x70, 16, boss->timer, COLOR_FADE);
        Sub_08019D9C(0x80, 16, boss->timer, COLOR_FADE);
        if (boss->timer <= 0)
        {
            boss->timer = 0;
            boss->subStep = 0;
            return TRUE;
        }
        boss->timer -= 2;
        break;
    }
    return FALSE;
}

// 0x0808ED50
bool32 Sub_0808ED50(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        Sub_0800B380(enemy->gs, 1);
        boss->step++;
    case 1:
        if (Sub_0808EC78(enemy, boss))
        {
            Sub_08029E54(SOUND_WARP);
            Sub_08019084(PALETTES_ALL, 0, 0, 16, COLOR_FADE);
            boss->step++;
        }
        break;
    case 2:
        if (!Sub_08019B88())
        {
            Sub_0808DD98(boss->arm, 0);
            Sub_08091330(boss->sides[0], 0);
            Sub_08091330(boss->sides[1], 0);
            switch (boss->pose)
            {
            case BG_BOSS_POSE_0:
            case BG_BOSS_POSE_3:
                boss->pose = BG_BOSS_POSE_1;
                Sub_0808D7E8(boss->view, BG_VIEW_1);
                Sub_0808E1DC(enemy, ORBS_HIDDEN);
                Sub_0808F924(boss->core, CORE_CMD_HIDE);
                Sub_0808F924(boss->core, CORE_CMD_DISABLE);
                Sub_0808DA48(enemy, boss);
                break;
            case BG_BOSS_POSE_1:
            case BG_BOSS_POSE_2:
                boss->pose = BG_BOSS_POSE_3;
                Sub_0808D7E8(boss->view, BG_VIEW_3);
                Sub_0808E1DC(enemy, ORBS_FRONT);
                Sub_0808F924(boss->core, CORE_CMD_SHOW);
                Sub_0808DA48(enemy, boss);
                break;
            case BG_BOSS_POSE_4:
                break;
            }
            Sub_08019084(PALETTES_ALL, 0, 16, 0, COLOR_FADE);
            boss->step++;
        }
        break;
    case 3:
        if (!Sub_08019B88())
        {
            if (boss->pose == BG_BOSS_POSE_3)
                Sub_0808F924(boss->core, CORE_CMD_FLASH);
            boss->step++;
        }
        break;
    case 4:
        if (Sub_0808ECE4(enemy, boss))
        {
            Sub_0800B380(enemy->gs, 0);
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808EEC0
bool32 Sub_0808EEC0(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        boss->count = 0;
        boss->step = 1;
    case 1:
        Sub_08029E54(SOUND_EXPLODE);
        boss->timer = 0;
        boss->step++;
        break;
    case 2:
        if (++boss->timer >= 5)
        {
            Sub_08091554(enemy->pos.x + gUnk_083C0CF8[boss->count].x,
                         enemy->pos.y + gUnk_083C0CF8[boss->count].y);
            if (++boss->count < 4)
                boss->step--;
            else
                Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808EF4C
bool32 Sub_0808EF4C(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        boss->rounds++;
        boss->count = 0;
        boss->step = 1;
    case 1:
        boss->timer = 0;
        boss->step++;
        break;
    case 2:
        if (boss->timer & 1)
            enemy->pos.x += 2;
        else
            enemy->pos.x -= 2;
        if (++boss->timer >= 6)
        {
            Sub_08091554(enemy->pos.x + boss->bodyPos.x + gUnk_083C0CF8[boss->count % 3].x,
                         enemy->pos.y + boss->bodyPos.y + gUnk_083C0CF8[boss->count % 3].y);
            if (++boss->count < 12)
                boss->step--;
            else if (boss->rounds < 2)
                Sub_0808D354(enemy, BG_BOSS_MODE_6);
            else
                Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808F00C
bool32 Sub_0808F00C(struct Enemy *enemy, struct BgBoss *boss)
{
    boss->bodyPos.x -= 4;
    if (boss->bodyPos.x <= 0)
        boss->bodyPos.x = 0;

    switch (boss->step)
    {
    case 0:
        boss->count = 0;
        boss->step = 1;
    case 1:
        boss->timer = 0;
        boss->step++;
        break;
    case 2:
        if (++boss->timer >= 5)
        {
            Sub_08091554(enemy->pos.x + boss->bodyPos.x + gUnk_083C0CF8[boss->count].x,
                         enemy->pos.y + boss->bodyPos.y + gUnk_083C0CF8[boss->count].y);
            if (++boss->count >= 4)
            {
                if (boss->bodyPos.x == 0)
                {
                    Sub_0808E268(enemy, boss);
                    break;
                }
                boss->count = 0;
            }
            boss->step--;
        }
        break;
    }
    return FALSE;
}

// 0x0808F0B0
bool32 Sub_0808F0B0(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        Sub_0808D464(enemy->gs, 0xCC);
        boss->timer = 0;
        boss->step++;
    case 1:
        if (++boss->timer >= 20)
        {
            boss->timer = 0;
            Sub_0808FA7C(boss->core, enemy->pos.x, enemy->pos.y);
            Sub_0808F924(boss->core, CORE_CMD_SHOW);
            Sub_0808F924(boss->core, CORE_CMD_DISABLE);
            Sub_0808E268(enemy, boss);
        }
        break;
    }
    return FALSE;
}

// 0x0808F110
bool32 Sub_0808F110(struct Enemy *enemy, struct BgBoss *boss)
{
    Sub_0808D354(enemy, BG_BOSS_MODE_WAIT);
    return FALSE;
}

// 0x0808F120
bool32 Sub_0808F120(struct BgBoss *boss, u32 paletteMask, u16 color, s32 speed)
{
    switch (boss->subStep)
    {
    case 0:
        Sub_0808F924(boss->core, CORE_CMD_FLASH);
        Sub_08019084(paletteMask, speed, 0, 16, color);
        boss->subStep++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08019084(paletteMask, speed, 16, 0, color);
            boss->subStep = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0808F190
bool32 Sub_0808F190(struct Enemy *enemy, struct BgBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        Sub_080673E0(1);
        GameState_SetLockFlags(enemy->gs, 0x43);
        boss->timer = 0;
        boss->subStep = 0;
        boss->step++;
    case 1:
        if (++boss->timer > 75)
            boss->step++;
        break;
    case 2:
        Sub_0808F924(boss->core, CORE_CMD_FLASH);
        Sub_08019084(PALETTES_ALL_16, 0, 0, 16, COLOR_FADE);
        boss->step++;
        break;
    case 3:
        if (!Sub_08019B88())
        {
            Sub_0808D464(enemy->gs, 0);
            Sub_0808D4A0(ENEMY_TYPE_SHOT);
            Sub_0808D4A0(ENEMY_TYPE_12C);
            Sub_0808D4A0(ENEMY_TYPE_12D);
            Sub_0808D7E8(boss->view, BG_VIEW_HIDDEN);
            boss->pose = BG_BOSS_POSE_4;
            Sub_08019084(PALETTES_ALL_16, 0, 16, 0, COLOR_FADE);
            boss->step++;
        }
        break;
    case 4:
        if (!Sub_08019B88())
        {
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 5:
        if (++boss->timer >= 16)
        {
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 6:
        if (Sub_0808F120(boss, PALETTES_ALL_16, COLOR_FLASH, -2))
        {
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 7:
        if (Sub_0808F120(boss, PALETTES_ALL_16, COLOR_FLASH, -2))
        {
            Sub_08010A64(3, 1, 10, 1);
            Sub_0808F924(boss->core, CORE_CMD_DESTROY);
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 8:
        if (++boss->timer >= 6)
        {
            Sub_08019084(PALETTES_ALL, 2, 0, 16, COLOR_FADE);
            boss->step++;
        }
        break;
    case 9:
        if (!Sub_08019B88())
        {
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 10:
        if (++boss->timer >= 16)
        {
            Sub_08019084(PALETTES_ALL, 2, 16, 0, COLOR_FADE);
            boss->step++;
        }
        break;
    case 11:
        if (!Sub_08019B88())
            boss->step++;
        break;
    case 12:
        return TRUE;
    }
    return FALSE;
}
