#include "engine_54070.h"

#define KEY_A              0x0001
#define KEY_B              0x0002

#define COLOR_WHITE        0xFFFF

#define ABS(x) ((x) < 0 ? -(x) : (x))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u32 Sub_0800D814(struct GameState *gs, s16 x, s16 y);                        // Block attribute
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);              // Camera position
extern void Sub_0800E05C(struct GameState *gs, const struct MapRect *rect, struct MapRect *out); // To screen coordinates
extern void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y);                      // Snap to a block
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);                // Visible area
extern void Sub_08010ED4(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);              // Player position
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017BB0(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);                                                       // Is a fade active
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_08047A20(struct Enemy *enemy);
extern struct Entity *Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern void Sub_080622EC(s32 arg0, s32 arg1, s32 arg2, void *window);               // Message window
extern bool32 Sub_080624F4(void);
extern bool32 Sub_08062684(u32 id, const u8 *text, u8 *dest, u32 *textPos);
extern bool32 Sub_08062700(void);
extern bool32 Sub_08062760(void);
extern void Sub_080627A0(const u8 *text);
extern void Sub_080627BC(void);
extern bool32 Sub_080627D4(void);
extern void Sub_08063B64(s32 x, s32 y, s32 arg2);                                   // Prompt arrow
extern void Sub_08063C80(s32 hidden);
extern void Sub_08063C9C(void);
extern void Sub_08063CE8(void);
extern const struct SceneMessage *Sub_0806F4D8(struct GameState *gs, u32 id);

#define IS_ENEMY_ACTIVE(e) ((e)->gs != NULL)

// ---------------------------------------------------------------- Boss arms

// 0x08054070 (state 5: sweep across the screen, turn around, and pin the player)
s32 Sub_08054070(struct Enemy *enemy, struct BossArm *arm)
{
    s32 i;
    s32 atWall;
    struct EnemyBoss *boss = ENEMY_WORK(arm->boss, EnemyBoss);
    struct MapOffset prevPos;
    struct MapRect screen;
    struct MapOffset playerPos;
    s32 targetX;
    s32 targetY;
    s32 offCount;
    s32 diff;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        arm->holding = 0;
        arm->recolor = FALSE;
        arm->angle = 0;
        arm->turned = FALSE;
        arm->turnX = 0;
        enemy->direction = arm->boss->direction;
        if (enemy->direction == DIR_RIGHT)
            enemy->speed.x.fixed = -0x70000;
        else
            enemy->speed.x.fixed = 0x70000;
        arm->handY = arm->pos[0].y;
        Sub_0805493C(enemy, arm, 2);
        ENEMY_STEP(enemy)++;
        for (i = 0; i < ARM_PART_COUNT; i++)
        {
            arm->phases[i] = ARM_PART_MOVING;
            arm->timers[i] = 0;
            arm->heights[i] = ENEMY_WAIT(enemy);
            arm->speed[i] = enemy->speed;
        }
        Sub_08055018(enemy, arm, arm->pos[1].x, arm->pos[1].y);
        for (i = 0; i < ARM_JOINT_COUNT; i++)
            arm->segments->angles[i] = 0;
        // fallthrough
    case 1:
        atWall = 0;
        for (i = 0; i < ARM_PART_COUNT; i++)
        {
            switch (arm->phases[i])
            {
            case ARM_PART_MOVING:
                if (i == 1 && !arm->recolor)
                {
                    diff = arm->pos[0].x - arm->pos[1].x;
                    if (diff < 0)
                        diff = -diff;
                    if (diff <= 63)
                        break;
                    arm->recolor = TRUE;
                    boss->noGlow = FALSE;
                    arm->sprites[1]->oam.bits.paletteNum = Sub_080128C8(0x4A);
                }
                prevPos = arm->pos[i];
                arm->pos[i].x += arm->speed[i].x.part.pixel;
                if (i == 1)
                {
                    if (arm->pos[i].y < arm->handY)
                        arm->pos[i].y++;
                    else if (arm->pos[i].y > arm->handY)
                        arm->pos[i].y--;
                }
                if (arm->holding == 1)
                {
                    if (!arm->turned)
                    {
                        if (i == 0)
                        {
                            if (arm->speed[0].x.fixed < 0)
                                targetX = arm->wallX[0] + 48;
                            else
                                targetX = arm->wallX[0] - 48;
                        }
                        else
                        {
                            targetX = arm->wallX[i];
                        }
                        if ((arm->speed[i].x.fixed < 0 && arm->pos[i].x <= targetX)
                         || (arm->speed[i].x.fixed > 0 && arm->pos[i].x >= targetX))
                        {
                            arm->pos[i].x = targetX;
                            atWall++;
                        }
                    }
                    if (i == 0)
                    {
                        GameState_SetLockFlags(enemy->gs, 3);
                        Sub_08030190(enemy->gs, arm->pos[0].x, arm->pos[0].y);
                        Sub_08010ED4(enemy->gs);
                    }
                    if (atWall == 2)
                        return 6;
                    if (!(i == 1 && arm->turned == 1))
                        break;
                }
                if (arm->heights[i] == 3)
                {
                    Sub_0801174C(enemy->gs, &playerPos.x, &playerPos.y);
                    if (i == 0 || arm->turnX == 0)
                        targetX = playerPos.x;
                    else
                        targetX = arm->turnX;
                    if ((enemy->direction == DIR_RIGHT && arm->pos[i].x < targetX)
                     || (enemy->direction == DIR_LEFT && arm->pos[i].x > targetX))
                    {
                        arm->fixedPos[i].x.part.pixel = arm->pos[i].x;
                        arm->fixedPos[i].y.part.pixel = arm->pos[i].y;
                        arm->fixedPos[i].x.part.frac = 0;
                        arm->fixedPos[i].y.part.frac = 0;
                        arm->turnPos[i] = arm->fixedPos[i];
                        arm->timers[i] = 0;
                        arm->phases[i]++;
                        if (i == 0)
                            arm->turnX = targetX;
                    }
                }
                break;
            case ARM_PART_TURNING:
                arm->turned = TRUE;
                Sub_08012BAC(&prevPos, arm->fixedPos[i].x.part.pixel, arm->fixedPos[i].y.part.pixel);
                if (enemy->direction == DIR_RIGHT)
                    arm->speed[i].x.fixed += 0x5999;
                else
                    arm->speed[i].x.fixed += -0x5999;
                arm->fixedPos[i].x.fixed += arm->speed[i].x.fixed;
                if (i == 0)
                {
                    arm->fixedPos[0].y.fixed += 0x3333;
                }
                else
                {
                    targetY = arm->turnPos[0].y.fixed + 0x7FFF8;
                    targetY -= arm->turnPos[i].y.fixed;
                    arm->fixedPos[i].y.fixed += targetY / 40;
                }
                arm->pos[i].x += arm->fixedPos[i].x.part.pixel - prevPos.x;
                arm->pos[i].y += arm->fixedPos[i].y.part.pixel - prevPos.y;
                if (++arm->timers[i] > 39)
                {
                    arm->timers[i] = 0;
                    arm->phases[i]--;
                    arm->heights[i] = 2;
                    if (enemy->direction == DIR_RIGHT)
                        arm->speed[i].x.fixed = 0x70000;
                    else
                        arm->speed[i].x.fixed = -0x70000;
                    if (i == 1)
                    {
                        arm->handY = arm->pos[0].y;
                        arm->turned = FALSE;
                    }
                    arm->wallX[i] = Sub_08054E74(enemy, arm);
                }
                if (arm->holding == 1 && i == 0)
                {
                    GameState_SetLockFlags(enemy->gs, 3);
                    Sub_08030190(enemy->gs, arm->pos[0].x, arm->pos[0].y);
                    Sub_08010ED4(enemy->gs);
                }
                break;
            }
        }
        Sub_080550B4(enemy, arm, &arm->pos[0], &arm->pos[1]);
        if (arm->holding == 0)
        {
            Sub_0800FCD8(enemy->gs, &screen);
            offCount = 0;
            for (i = 0; i < ARM_PART_COUNT; i++)
            {
                if (arm->pos[i].x < screen.left - 96 || arm->pos[i].x > screen.right + 96)
                    offCount++;
            }
            if (offCount == 2)
            {
                Sub_0805493C(enemy, arm, 0);
                return 0;
            }
        }
        break;
    }
    enemy->pos.x = arm->pos[0].x;
    enemy->pos.y = arm->pos[0].y;
    return ARM_STAY;
}

// 0x08054588 (state 6: hold the player against the wall)
s32 Sub_08054588(struct Enemy *enemy, struct BossArm *arm)
{
    if (ENEMY_STEP(enemy) == 0)
    {
        if (arm->speed[0].x.fixed < 0)
            enemy->pos.x = arm->wallX[0] + 16;
        else
            enemy->pos.x = arm->wallX[0] - 16;
        enemy->pos.y = arm->pos[0].y;
        Sub_08029E54(84);
        return 7;
    }
    Sub_080550B4(enemy, arm, &arm->pos[0], &arm->pos[1]);
    return ARM_STAY;
}

// 0x080545D4 (state 7: slide down the wall with the player)
s32 Sub_080545D4(struct Enemy *enemy, struct BossArm *arm)
{
    struct MapOffset playerPos;
    struct MapOffset probe;
    struct MapOffset ground;
    s32 delta;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080117BC(enemy->gs, &playerPos);
        arm->playerY = playerPos.y;
        GameState_ClearLockFlags(enemy->gs, 3);
        Sub_0802FF64(enemy->gs, 12);
        ENEMY_WORK(arm->boss, EnemyBoss)->armState = BOSS_ARM_LOST;
        Sub_0805493C(enemy, arm, 4);
        arm->fallSpeed = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_080117BC(enemy->gs, &playerPos);
        delta = playerPos.y - arm->playerY;
        if (delta != 0)
        {
            Sub_08012BAC(&probe, playerPos.x, arm->pos[1].y + delta + 2);
            if (Sub_0800CFC4(enemy->gs, &probe) == TRUE)
            {
                Sub_0800F7AC(&ground, probe.x, probe.y);
                ground.y -= 3;
            }
            else
            {
                Sub_08012BAC(&ground, probe.x, probe.y - 2);
            }
            arm->pos[0].y = ground.y;
            arm->pos[1].y = ground.y;
            arm->fallSpeed = delta;
        }
        else if (Sub_0802F478(enemy->gs) == TRUE)
        {
            delta = arm->fallSpeed;
            if (delta <= 2)
                delta = 3;
            Sub_08012BAC(&probe, playerPos.x, arm->pos[0].y + delta + 2);
            if (Sub_0800CFC4(enemy->gs, &probe) == TRUE)
            {
                Sub_0800F7AC(&ground, probe.x, probe.y);
                ground.y -= 3;
            }
            else
            {
                Sub_08012BAC(&ground, probe.x, probe.y - 2);
            }
            arm->pos[0].y = ground.y;
        }
        arm->playerY = playerPos.y;
        break;
    }
    Sub_080550B4(enemy, arm, &arm->pos[0], &arm->pos[1]);
    return ARM_STAY;
}

// 0x08054764 (state 8: release the player)
s32 Sub_08054764(struct Enemy *enemy, struct BossArm *arm)
{
    Sub_0802FF64(enemy->gs, 0);
    ENEMY_WORK(arm->boss, EnemyBoss)->armState = 0;
    return 0;
}

// 0x08054788 (state 9)
s32 Sub_08054788(struct Enemy *enemy, struct BossArm *arm)
{
    return ARM_REMOVE;
}

// 0x0805478C (update the rectangles)
void Sub_0805478C(struct Enemy *enemy, struct BossArm *arm)
{
    s16 x, y;

    Sub_08012B84(&enemy->body, enemy->pos.x - 12, enemy->pos.y - 2, enemy->pos.x + 12, enemy->pos.y + 2);
    enemy->drillRect = enemy->hitRect = enemy->body;
    switch (arm->state)
    {
    case 7:
        enemy->hitRect = enemy->body;
        Sub_0801174C(enemy->gs, &x, &y);
        Sub_08012B84(&enemy->drillRect, x - 32, y - 32, x + 32, y + 32);
        break;
    case 5:
        enemy->hitRect.right = enemy->hitRect.left = enemy->pos.x;
        break;
    case 3:
        Sub_08012C08(&enemy->hitRect, &arm->pos[0], 16, 16);
        break;
    case 2:
        Sub_08012B84(&enemy->hitRect, arm->pos[0].x - 16, arm->pos[0].y - 16, arm->pos[0].x + 16, arm->pos[0].y + 24);
        break;
    }
}

// 0x08054870 (create the sprites)
void Sub_08054870(struct Enemy *enemy, struct BossArm *arm, u32 start)
{
    u32 palette = Sub_08012810(0x1B);
    u32 lostPalette = Sub_08012810(0x4A);

    arm->sprites[0] = Sub_0801AF9C(enemy, 3);
    arm->sprites[0]->priority = gUnk_082F4524[5] - 1;
    arm->sprites[0]->oam.bits.paletteNum = palette;
    arm->sprites[1] = Sub_0801AF9C(enemy, 7);
    arm->sprites[1]->priority = gUnk_082F4524[5] - 1;
    if (!arm->recolor)
        arm->sprites[1]->oam.bits.paletteNum = palette;
    else
        arm->sprites[1]->oam.bits.paletteNum = lostPalette;
    if (start == TRUE)
    {
        Sub_0805493C(enemy, arm, 0);
        Sub_08054964(enemy, arm, FALSE);
    }
}

// 0x08054924 (destroy the sprites)
void Sub_08054924(struct Enemy *enemy, struct BossArm *arm)
{
    s32 i;

    for (i = 0; i < ARM_PART_COUNT; i++)
        Sub_0801B064(arm->sprites[i]);
}

// 0x0805493C (start an animation)
void Sub_0805493C(struct Enemy *enemy, struct BossArm *arm, s32 anim)
{
    s32 i;

    for (i = 0; i < ARM_PART_COUNT; i++)
        SpriteAnim_Start(arm->sprites[i], 0, 0);
    ENEMY_ANIM(enemy) = anim;
}

// 0x08054964 (animate)
void Sub_08054964(struct Enemy *enemy, struct BossArm *arm, s32 redraw)
{
    const struct AnimCmd *anims[ARM_PART_COUNT];
    struct Enemy *boss = arm->boss;
    struct EnemyBoss *work = ENEMY_WORK(boss, EnemyBoss);
    s16 x, y;
    u32 oldShape, oldSize;
    u32 shape, size;
    s32 i;

    if (!arm->recolor && !redraw)
    {
        SpriteAnimOffset_GetOffset(work->sprites[0], gUnk_083044F0[ENEMY_ANIM(boss)], 0, &x, &y);
        arm->pos[1].x = boss->pos.x + x;
        arm->pos[1].y = boss->pos.y + y;
    }

    oldShape = arm->sprites[0]->oam.bits.shape;
    oldSize = arm->sprites[0]->oam.bits.size;
    if (ENEMY_ANIM(enemy) == 5 || ENEMY_ANIM(enemy) == 6)
    {
        shape = 0;
        size = 3;
    }
    else
    {
        shape = 1;
        size = 3;
    }
    if (oldShape != shape || oldSize != size)
    {
        arm->sprites[0]->oam.bits.shape = shape;
        arm->sprites[0]->oam.bits.size = size;
        Sprite_UpdateCenter(arm->sprites[0]);
    }

    switch (ENEMY_ANIM(enemy))
    {
    default:
    case 0:
        anims[0] = gUnk_083046E8;
        anims[1] = gUnk_083046F8;
        break;
    case 1:
        anims[0] = gUnk_083046F0;
        anims[1] = gUnk_083046F8;
        break;
    case 2:
        anims[0] = gUnk_083046F0;
        anims[1] = gUnk_083046F0;
        break;
    case 3:
        anims[0] = gUnk_083046E8;
        anims[1] = gUnk_083046F0;
        break;
    case 4:
        anims[0] = gUnk_083046F8;
        anims[1] = gUnk_083046F8;
        break;
    case 5:
        anims[0] = gUnk_08304700;
        anims[1] = gUnk_083046F8;
        break;
    case 6:
        anims[0] = gUnk_08304708;
        anims[1] = gUnk_083046F8;
        break;
    }

    if (!redraw)
    {
        for (i = 0; i < ARM_PART_COUNT; i++)
        {
            if (arm->sprites[i]->anim.event != ANIM_EVENT_END)
                SpriteAnim_Update(arm->sprites[i], anims[i]);
        }
    }
    else
    {
        for (i = 0; i < ARM_PART_COUNT; i++)
            SpriteAnim_ApplyFrame(arm->sprites[i], anims[i]);
    }
}

// 0x08054AF0 (obey the boss)
bool32 Sub_08054AF0(struct Enemy *enemy, struct BossArm *arm)
{
    s32 state;

    switch (arm->command)
    {
    default:
    case 0:
        return FALSE;
    case 1:
        state = 1;
        break;
    case 2:
        state = 2;
        break;
    case 3:
        state = 3;
        break;
    case 4:
        ENEMY_WAIT(enemy) = 0;
        state = 4;
        break;
    case 5:
        ENEMY_WAIT(enemy) = 1;
        state = 4;
        break;
    case 6:
        ENEMY_WAIT(enemy) = 2;
        state = 4;
        break;
    case 7:
        ENEMY_WAIT(enemy) = 3;
        state = 4;
        break;
    case 8:
        state = 9;
        break;
    }
    arm->command = 0;
    Sub_08054EA4(enemy, state);
    return TRUE;
}

// 0x08054B84 (take the arm's signal)
u8 Sub_08054B84(struct Enemy *enemy, struct EnemyBoss *boss)
{
    u8 done = boss->armDone;

    boss->armDone = FALSE;
    return done;
}

// 0x08054B90 (signal the boss)
void Sub_08054B90(struct Enemy *enemy, struct BossArm *arm, s32 done)
{
    ENEMY_WORK(arm->boss, EnemyBoss)->armDone = done;
}

// 0x08054B98 (show or hide the sprites)
void Sub_08054B98(struct Enemy *enemy, struct BossArm *arm)
{
    struct MapRect screen;
    struct MapRect rect;
    s32 hideHand, hideJoint;
    s32 i;

    switch (arm->state)
    {
    default:
        hideHand = TRUE;
        hideJoint = TRUE;
        break;
    case 1:
        hideHand = TRUE;
        hideJoint = FALSE;
        break;
    case 2:
    case 3:
        hideHand = FALSE;
        hideJoint = FALSE;
        break;
    case 4:
        hideHand = FALSE;
        hideJoint = FALSE;
        break;
    case 5:
        hideHand = FALSE;
        hideJoint = FALSE;
        break;
    case 6:
    case 7:
        hideHand = FALSE;
        hideJoint = FALSE;
        break;
    }
    arm->sprites[0]->hidden = hideHand;
    arm->sprites[1]->hidden = hideJoint;
    Sub_0800E014(enemy->gs, &screen);
    for (i = 0; i < ARM_PART_COUNT; i++)
    {
        Sub_08012C08(&rect, &arm->pos[i], 32, 32);
        if (!Sub_08012D78(&rect, &screen))
            arm->sprites[i]->hidden = TRUE;
    }
}

// 0x08054C3C (place the sprites)
void Sub_08054C3C(struct Enemy *enemy, struct BossArm *arm, s32 redraw)
{
    s32 offset = 0;
    struct EnemyBoss *boss = ENEMY_WORK(arm->boss, EnemyBoss);
    s32 i;

    if (arm->state == 7 && enemy->drillHitting)
    {
        offset = arm->shake;
        if (!redraw)
            arm->shake ^= 1;
    }
    for (i = 0; i < ARM_PART_COUNT; i++)
    {
        arm->sprites[i]->x = arm->pos[i].x + offset;
        arm->sprites[i]->y = arm->pos[i].y;
    }
    switch (arm->state)
    {
    case 6:
    case 7:
        for (i = 0; i < ARM_PART_COUNT; i++)
            arm->sprites[i]->priority = 0x7F;
        break;
    case 3:
    case 4:
        arm->sprites[0]->priority = gUnk_082F4524[7] + 1;
        arm->sprites[1]->priority = gUnk_082F4524[5] - 1;
        break;
    default:
        arm->sprites[0]->priority = gUnk_082F4524[5] - 1;
        arm->sprites[1]->priority = gUnk_082F4524[5] - 1;
        break;
    }
    for (i = 0; i < ARM_PART_COUNT; i++)
    {
        if (boss->armPriorities[i])
            arm->sprites[i]->priority = boss->armPriorities[i];
    }
    Sub_08054D34(enemy, arm);
}

// 0x08054D34 (turn the sprites)
void Sub_08054D34(struct Enemy *enemy, struct BossArm *arm)
{
    s32 i;

    switch (arm->state)
    {
    case 0:
    case 1:
        enemy->direction = arm->boss->direction;
        break;
    }
    if (enemy->direction == DIR_RIGHT)
    {
        for (i = 0; i < ARM_PART_COUNT; i++)
            arm->sprites[i]->oam.bits.matrixNum &= 0x17;
    }
    else
    {
        for (i = 0; i < ARM_PART_COUNT; i++)
            arm->sprites[i]->oam.bits.matrixNum |= 8;
    }
}

// 0x08054DC4 (find the wall, starting from the middle of the screen)
void Sub_08054DC4(struct Enemy *enemy, s32 direction, s16 *out)
{
    struct MapRect screen;
    struct MapOffset pos;
    s32 step;

    Sub_0800FCD8(enemy->gs, &screen);
    pos.x = screen.right - (screen.right - screen.left) / 2;
    pos.y = screen.bottom - (screen.bottom - screen.top) / 2;
    step = 16;
    if (direction == DIR_RIGHT)
        step -= 32;
    while (Sub_0800CFC4(enemy->gs, &pos) != TRUE)
        pos.x += step;
    if (direction == DIR_RIGHT)
        pos.x += 16;
    *out = pos.x;
}

// 0x08054E74 (get the wall the arm moves to)
s32 Sub_08054E74(struct Enemy *enemy, struct BossArm *arm)
{
    s16 x;

    if (arm->speed[0].x.fixed < 0)
        Sub_08054DC4(enemy, DIR_RIGHT, &x);
    else
        Sub_08054DC4(enemy, DIR_LEFT, &x);
    return x;
}

// 0x08054EA4
void Sub_08054EA4(struct Enemy *enemy, s32 state)
{
    ENEMY_STEP(enemy) = ENEMY_COUNT2(enemy) = 0;
    ENEMY_PHASE(enemy) = state;
}

// 0x08054EB8 (create the segments)
void Sub_08054EB8(struct Enemy *enemy, struct BossArm *arm)
{
    struct ArmSegments *segments = arm->segments;
    struct SpriteTemplate tpl = {0, 1, 5};
    s32 i;

    segments->tileNum = Sub_08049700(gUnk_083009D0, 0x40);
    tpl.paletteNum = Sub_08012810(0x1B);
    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
    {
        segments->sprites[i] = Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, gUnk_082F4524[7] + 1);
        segments->sprites[i]->useCamera = TRUE;
        segments->sprites[i]->hidden = TRUE;
        SET_TILE(segments->sprites[i], segments->tileNum + (i & 1));
    }
}

// 0x08054F54 (destroy the segments)
void Sub_08054F54(struct Enemy *enemy, struct BossArm *arm)
{
    struct ArmSegments *segments = arm->segments;
    s32 i;

    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
        CLEAR_SPRITE(segments->sprites[i]);
}

// 0x08054F6C (place the segments)
void Sub_08054F6C(struct Enemy *enemy, struct BossArm *arm)
{
    struct ArmSegments *segments = arm->segments;
    s32 i;

    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
    {
        segments->sprites[i]->priority = arm->sprites[0]->priority + 1;
        segments->sprites[i]->x = segments->xs[i];
        segments->sprites[i]->y = segments->ys[i];
        if (gUnk_08304710[ENEMY_PHASE(enemy)].hidesSegments == TRUE || !segments->visible[i]
         || !Sub_08048AE8(enemy->gs, segments->sprites[i], 8, 8))
            segments->sprites[i]->hidden = TRUE;
        else
            segments->sprites[i]->hidden = FALSE;
    }
}

// 0x08055000 (show or hide all segments)
void Sub_08055000(struct Enemy *enemy, struct BossArm *arm, s32 visible)
{
    struct ArmSegments *segments = arm->segments;
    s32 i;

    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
        segments->visible[i] = visible;
}

// 0x08055018 (put all joints at one point)
void Sub_08055018(struct Enemy *enemy, struct BossArm *arm, s32 x, s32 y)
{
    struct ArmSegments *segments = arm->segments;
    s32 i;

    for (i = 0; i < ARM_JOINT_COUNT; i++)
    {
        segments->xs[i] = x;
        segments->ys[i] = y;
        segments->maxAngles[i] = ANGLE_UNLIMITED;
        segments->minAngles[i] = ANGLE_UNLIMITED;
    }
}

// 0x08055050 (reach for a point, unused)
u8 Sub_08055050(struct Enemy *enemy, struct BossArm *arm, s32 x, s32 y)
{
    struct ArmSegments *segments = arm->segments;
    u8 moves = 0;
    s32 i;

    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
        segments->visible[i] = TRUE;
    Sub_08048CE4(ARM_JOINT_COUNT, segments->xs, segments->ys, segments->angles, 2, segments->maxAngles, segments->minAngles, 6, x, y, &moves);
    return moves;
}

// 0x080550B4 (stretch the segments between two points)
void Sub_080550B4(struct Enemy *enemy, struct BossArm *arm, const struct MapOffset *from, const struct MapOffset *to)
{
    struct ArmSegments *segments = arm->segments;
    s32 dx = to->x - from->x;
    s32 dy = to->y - from->y;
    s32 distance = Sub_08048390(ABS(dx), ABS(dy));
    u16 rotation = Sub_080485E8(dx, dy);
    u8 angle;
    s32 i;

    rotation -= 0x4000;
    angle = rotation >> 8;

    for (i = 0; i < ARM_SEGMENT_COUNT; i++)
    {
        if (dx > 0)
            segments->xs[i] = from->x - Sin(angle, distance);
        else
            segments->xs[i] = from->x - Sin(angle, distance);
        if (dy > 0)
            segments->ys[i] = from->y + Cos(angle, distance);
        else
            segments->ys[i] = from->y + Cos(angle, distance);
        segments->visible[i] = TRUE;
        if (i & 1)
            distance -= 6;
        else
            distance -= 6;
        if (distance <= 3)
            break;
    }
    for (; i < ARM_SEGMENT_COUNT; i++)
        segments->visible[i] = FALSE;
}

// ---------------------------------------------------------------- Debris

// 0x080551B4 (init)
void Sub_080551B4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);

    Sub_0801AED0(enemy, 15);
    debris->kind = spawn->param;
    debris->priorityOffset = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 15);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_08055370(enemy, FALSE);
    Sub_0801AEF0(enemy, debris->sprite);
    if (debris->kind == 2)
        debris->active = TRUE;
}

// 0x08055208 (update)
void Sub_08055208(struct Enemy *enemy)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);
    struct MapRect screen;
    s32 speedX, speedY;

    if (debris->active == TRUE)
    {
        Sub_0800FCD8(enemy->gs, &screen);
        if (!Sub_08012D78(&enemy->body, &screen))
        {
            debris->offScreen = TRUE;
            Sub_0801B1C4(enemy);
            return;
        }
        switch (ENEMY_PHASE(enemy))
        {
        case 0:
            Sub_0801CECC(enemy);
            if (debris->kind == 2)
            {
                speedX = Mod(Random(), 0x400);
                speedY = Mod(Random(), 0x400);
                if (speedX > 0x200)
                    speedX -= 0x400;
                speedY += 0x400;
                enemy->speed.x.fixed = speedX << 8;
                enemy->speed.y.fixed = -(speedY << 8);
            }
            else
            {
                enemy->speed.x.fixed = gUnk_08304770[debris->index].x << 8;
                enemy->speed.y.fixed = gUnk_08304770[debris->index].y << 8;
            }
            ENEMY_PHASE(enemy)++;
            // fallthrough
        case 1:
            enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
            enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
            enemy->pos.x = enemy->fixedPos.x.part.pixel;
            enemy->pos.y = enemy->fixedPos.y.part.pixel;
            enemy->speed.y.fixed += 0x10000;
            break;
        }
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 15);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_08055478(enemy, FALSE);
    Sub_0801AEF0(enemy, debris->sprite);
}

// 0x08055328 (destroy)
void Sub_08055328(struct Enemy *enemy)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);

    Sub_08055400(enemy, debris->offScreen, FALSE);
}

// 0x0805533C (hide)
void Sub_0805533C(struct Enemy *enemy)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);

    Sub_08055400(enemy, debris->offScreen, TRUE);
}

// 0x08055350 (show)
void Sub_08055350(struct Enemy *enemy)
{
    Sub_08055370(enemy, TRUE);
    Sub_08055478(enemy, TRUE);
    Sub_0801AEF0(enemy, ENEMY_WORK(enemy, BossDebris)->sprite);
}

// 0x08055370 (create the sprite)
void Sub_08055370(struct Enemy *enemy, s32 restore)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);
    struct SpriteTemplate tpl = {2, 1, 5};
    s32 tileNum;

    tpl.paletteNum = Sub_08012810(0xB6);
    if (!restore)
    {
        if (Sub_08049624(gUnk_08300A10) == TILE_CACHE_NONE)
            debris->ownsTiles = TRUE;
        tileNum = Sub_08049700(gUnk_08300A10, 0x200);
    }
    else
    {
        tileNum = Sub_08049700(gUnk_08300A10, 0x200);
    }
    debris->sprite = Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, 111 - debris->priorityOffset);
    debris->sprite->useCamera = TRUE;
    SET_TILE(debris->sprite, tileNum);
}

// 0x08055400 (destroy the sprite, handing the shared tiles to another piece)
void Sub_08055400(struct Enemy *enemy, s32 offScreen, s32 hide)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);
    s32 pos = 0;
    struct Enemy *other;

    if (!offScreen)
    {
        if (!hide)
            Sub_080496DC(gUnk_08300A10);
    }
    else
    {
        do
        {
            other = Sub_0801BC0C(&pos, ENEMY_TYPE_DEBRIS);
        } while (other == enemy);
        if (other != NULL)
        {
            if (debris->ownsTiles == TRUE)
            {
                ENEMY_ANIM_STEP(other) = ENEMY_ANIM_STEP(enemy);
                ENEMY_ANIM(other) = ENEMY_ANIM(enemy);
                ENEMY_WORK(other, BossDebris)->ownsTiles = TRUE;
            }
        }
        else if (!hide)
        {
            Sub_080496DC(gUnk_08300A10);
        }
    }
    CLEAR_SPRITE(debris->sprite);
}

// 0x08055478 (animate the shared tiles)
void Sub_08055478(struct Enemy *enemy, s32 redraw)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);

    if (debris->ownsTiles)
    {
        if (!redraw)
        {
            ENEMY_ANIM_STEP(enemy)++;
            if (ENEMY_ANIM_STEP(enemy) > 2)
            {
                ENEMY_ANIM_STEP(enemy) = 0;
                ENEMY_ANIM(enemy)++;
                if (ENEMY_ANIM(enemy) > 3)
                    ENEMY_ANIM(enemy) = 0;
            }
        }
        Dma_RequestCopy(gUnk_08300A10[ENEMY_ANIM(enemy)], (void *)(0x06010000 + debris->sprite->oam.bits.tileNum * 32), 0x200, DMA_REQUEST_32BIT);
    }
}

// 0x080554DC (launch a piece)
void Sub_080554DC(struct Enemy *enemy, s32 index)
{
    struct BossDebris *debris = ENEMY_WORK(enemy, BossDebris);

    debris->active = TRUE;
    debris->index = index;
}

// 0x080554E8 (launch all pieces)
void Sub_080554E8(void)
{
    s32 pos = 0;
    struct Enemy *enemy;
    u32 i = 0;

    while ((enemy = Sub_0801BC0C(&pos, ENEMY_TYPE_DEBRIS)) != NULL)
    {
        Sub_080554DC(enemy, i);
        if (++i > 3)
            i = 0;
    }
}

// ---------------------------------------------------------------- Static sprite

// 0x08055514 (init)
void Sub_08055514(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    enemy->pos.y -= 16;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    ENEMY_WORK(enemy, BossDebris)->sprite = Sub_0801B3A8(enemy, 2, 77);
    SpriteAnim_Update(ENEMY_WORK(enemy, BossDebris)->sprite, gUnk_08304788);
    Sub_0801AEF0(enemy, ENEMY_WORK(enemy, BossDebris)->sprite);
}

// 0x08055554 (update)
void Sub_08055554(struct Enemy *enemy)
{
    Sub_0801AEF0(enemy, ENEMY_WORK(enemy, BossDebris)->sprite);
}

// 0x08055560 (destroy)
void Sub_08055560(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, BossDebris)->sprite);
}

// ---------------------------------------------------------------- Enemy spawner

// 0x0805556C (start)
struct Task *Sub_0805556C(struct Enemy *boss)
{
    struct BossSpawner *spawner = AllocZeroed(sizeof(struct BossSpawner));

    spawner->boss = boss;
    spawner->gs = boss->gs;
    spawner->side = -1;
    Sub_080484E4(boss->gs, 3, 2, &spawner->leftPos);
    Sub_080484E4(boss->gs, 4, 2, &spawner->rightPos);
    return Task_Create((TaskFunc)Sub_080555B8, spawner, 0x2300);
}

// 0x080555B8 (task)
void Sub_080555B8(struct Task *task, struct BossSpawner *spawner)
{
    s32 next;
    s32 i;
    u32 j;

    if (GameState_AreTasksStopped(spawner->gs) == TRUE || spawner->boss->gs == NULL || spawner->boss->typeId != ENEMY_TYPE_BOSS)
    {
        if (spawner->waveTask != NULL)
            Task_Destroy(spawner->waveTask);
        Free(spawner);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(spawner->gs, 8) == TRUE)
        return;
    if (ENEMY_WORK(spawner->boss, EnemyBoss)->spawnerState)
    {
        spawner->state = ENEMY_WORK(spawner->boss, EnemyBoss)->spawnerState;
        ENEMY_WORK(spawner->boss, EnemyBoss)->spawnerState = 0;
        spawner->step = 0;
        spawner->unk2C = 0;
        spawner->timer = 0;
    }
    next = gUnk_08304794[spawner->state](spawner);
    if (next != SPAWNER_STAY)
    {
        spawner->state = next;
        spawner->step = 0;
        spawner->unk2C = 0;
        spawner->timer = 0;
    }
    for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
    {
        if (spawner->enemies[i] == NULL)
            continue;
        if (spawner->enemies[i]->gs == NULL)
        {
            spawner->enemies[i] = NULL;
            continue;
        }
        for (j = 0; j < 2; j++)
        {
            if (spawner->enemies[i]->typeId == gUnk_08304790[j])
                break;
        }
        if (j == 2)
            spawner->enemies[i] = NULL;
    }
    spawner->count = 0;
    spawner->minionCount = 0;
    for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
    {
        if (spawner->enemies[i] != NULL)
        {
            if (spawner->enemies[i]->typeId == ENEMY_TYPE_MINION_A)
                spawner->minionCount++;
            spawner->count++;
        }
    }
}

// 0x080556F0 (idle)
s32 Sub_080556F0(struct BossSpawner *spawner)
{
    return SPAWNER_STAY;
}

// 0x080556F4 (drop up to 4 enemies on one side)
s32 Sub_080556F4(struct BossSpawner *spawner)
{
    struct Enemy *boss = spawner->boss;
    struct MapOffset pos;
    u32 type;
    s32 i;

    if (spawner->step == 0)
    {
        if (spawner->side == -1)
            spawner->side = ENEMY_WORK(boss, EnemyBoss)->side;
        spawner->step++;
    }
    if (spawner->count > 3)
        return SPAWNER_STAY;
    if (spawner->timer <= 0)
    {
        spawner->timer = 60;
        for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
        {
            if (spawner->enemies[i] == NULL)
            {
                if (spawner->minionCount < 2 && (Random() & 0xFF) < 64)
                    type = gUnk_08304790[0];
                else
                    type = gUnk_08304790[1];
                if (spawner->side == DIR_RIGHT)
                    pos = spawner->rightPos;
                else
                    pos = spawner->leftPos;
                spawner->enemies[i] = Sub_0801B298(spawner->gs, type, 0, pos.x, pos.y);
                Sub_0801B298(spawner->gs, ENEMY_TYPE_DEBRIS, 2, pos.x, pos.y);
                Sub_08029E54(49);
                break;
            }
        }
    }
    else
    {
        spawner->timer--;
    }
    return SPAWNER_STAY;
}

// 0x080557CC (drop up to 5 enemies on both sides)
s32 Sub_080557CC(struct BossSpawner *spawner)
{
    struct MapOffset pos;
    u32 type;
    s32 i;

    if (spawner->count > 4)
        return SPAWNER_STAY;
    if (spawner->timer <= 0)
    {
        spawner->timer = 60;
        for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
        {
            if (spawner->enemies[i] == NULL)
            {
                if (spawner->minionCount < 2 && (Random() & 0xFF) < 64)
                    type = gUnk_08304790[0];
                else
                    type = gUnk_08304790[1];
                if (Random() & 1)
                    pos = spawner->rightPos;
                else
                    pos = spawner->leftPos;
                /* FAKEMATCH: engine_1a004.h declares Sub_0801B298 with u32 typeId, whereas original header used u16 */
                spawner->enemies[i] = ((struct Enemy *(*)(struct GameState *, u16, u32, s16, s16))Sub_0801B298)(spawner->gs, type, 0, pos.x, pos.y);
                Sub_0801B298(spawner->gs, ENEMY_TYPE_DEBRIS, 2, pos.x, pos.y);
                Sub_08029E54(49);
                break;
            }
        }
    }
    else
    {
        spawner->timer--;
    }
    return SPAWNER_STAY;
}

// 0x08055874 (start the shockwave)
s32 Sub_08055874(struct BossSpawner *spawner)
{
    if (spawner->waveTask == NULL)
    {
        s32 zero = 0;

        CpuSet(&zero, &spawner->wave, CPU_SET_SRC_FIXED | CPU_SET_32BIT | (sizeof(struct BossShockwave) / 4));
        spawner->side = -1;
        spawner->waveTask = Task_Create(Sub_0805591C, spawner, 0x2301);
    }
    return 0;
}

// 0x080558B8 (blow the enemies away)
s32 Sub_080558B8(struct BossSpawner *spawner)
{
    struct MapRect screen;
    s32 i;

    Sub_0800E014(spawner->gs, &screen);
    for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
    {
        if (spawner->enemies[i] != NULL && IS_ENEMY_ACTIVE(spawner->enemies[i]) == TRUE)
        {
            if (spawner->enemies[i]->pos.y > screen.bottom + 32)
            {
                Sub_0801B1C4(spawner->enemies[i]);
                spawner->enemies[i] = NULL;
                spawner->side = -1;
            }
            else
            {
                Sub_08047A20(spawner->enemies[i]);
            }
        }
    }
    return 0;
}

// 0x0805591C (shockwave task)
void Sub_0805591C(struct Task *task, void *data)
{
    struct BossSpawner *spawner = data;
    struct BossShockwave *wave = &spawner->wave;
    struct MapRect screen;
    struct MapOffset pos;
    s32 count;
    s32 i;

    if (GameState_AreTasksStopped(spawner->gs) == TRUE)
        return;
    if (Sub_0800B234(spawner->gs, 8) == TRUE)
        return;
    count = 0;
    switch (wave->step)
    {
    case 0:
        wave->pos.x = spawner->boss->pos.x;
        wave->pos.y = ENEMY_WORK(spawner->boss, EnemyBoss)->floorY;
        wave->left.part.pixel = wave->pos.x;
        wave->right.part.pixel = wave->pos.x;
        wave->step++;
        // fallthrough
    case 1:
        Sub_0800FCD8(spawner->gs, &screen);
        wave->left.fixed -= 0x80000;
        wave->right.fixed += 0x80000;
        if (wave->timer <= 0)
        {
            wave->timer = 1;
            if (screen.left < wave->left.part.pixel)
            {
                pos.x = wave->left.part.pixel;
                pos.y = wave->pos.y - Mod(Random(), 16);
                Sub_0804CEDC(spawner->gs, &pos, 1, 0);
                count++;
            }
            if (screen.right > wave->right.part.pixel)
            {
                pos.x = wave->right.part.pixel;
                pos.y = wave->pos.y - Mod(Random(), 16);
                Sub_0804CEDC(spawner->gs, &pos, 1, 0);
                count++;
            }
            if (count > 0)
            {
                Sub_08029E54(290);
                for (i = 0; i < SPAWNER_ENEMY_COUNT; i++)
                {
                    if (spawner->enemies[i] != NULL && IS_ENEMY_ACTIVE(spawner->enemies[i]) == TRUE)
                    {
                        if (spawner->enemies[i]->pos.x > wave->left.part.pixel && spawner->enemies[i]->pos.x < wave->right.part.pixel)
                        {
                            Sub_0801B1C4(spawner->enemies[i]);
                            spawner->enemies[i] = NULL;
                        }
                    }
                }
            }
            else
            {
                wave->step++;
            }
        }
        else
        {
            wave->timer--;
        }
        break;
    case 2:
        spawner->waveTask = NULL;
        Task_Destroy(task);
        break;
    }
}

// 0x08055AA4 (tell the spawner what to do)
void Sub_08055AA4(struct Enemy *boss, s32 mode)
{
    struct EnemyBoss *work = ENEMY_WORK(boss, EnemyBoss);

    switch (mode)
    {
    case 0:
        work->spawnerState = 0;
        break;
    case 1:
        if (boss->hitPoints > 40)
            work->spawnerState = 1;
        else if (boss->hitPoints > 20)
            work->spawnerState = 2;
        else
            work->spawnerState = 3;
        break;
    case 2:
        work->spawnerState = 4;
        break;
    case 3:
        work->spawnerState = 5;
        break;
    }
}

// ---------------------------------------------------------------- Collision overlay

// 0x08055AF8 (draw one block: a frame and two hexadecimal digits)
void Sub_08055AF8(u16 *dest, u8 attribute)
{
    u32 palette = 0xD000;

    if (attribute == 1)
        palette = 0xE000;
    dest[0] = palette | 0x11;
    dest[1] = palette | 0x12;
    dest[32] = palette | ((attribute >> 4) + 1);
    dest[33] = palette | ((attribute & 0xF) + 1);
}

// 0x08055B3C (draw the visible blocks)
void Sub_08055B3C(struct GameState *gs, u16 *tilemap)
{
    struct MapOffset camera;
    s32 x, y;

    Sub_0800E044(gs, &camera);
    camera.x &= ~15;
    camera.y &= ~15;
    for (y = 0; y < 10; y++)
    {
        for (x = 0; x < 15; x++)
            Sub_08055AF8(&tilemap[y * 64 + x * 2], Sub_0800D814(gs, camera.x + x * 16, camera.y + y * 16));
    }
}

// 0x08055BC0 (fade out)
bool32 Sub_08055BC0(struct CollisionOverlay *overlay)
{
    switch (overlay->step)
    {
    case 0:
        Sub_08019084(0x1FFFFFFF, -8, 0, 4, COLOR_WHITE);
        overlay->step++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            overlay->step = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x08055C10 (fade in)
bool32 Sub_08055C10(struct CollisionOverlay *overlay)
{
    switch (overlay->step)
    {
    case 0:
        Sub_08019084(0x1FFFFFFF, -8, 4, 0, COLOR_WHITE);
        overlay->step++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            overlay->step = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x08055C60 (load the graphics and draw)
bool32 Sub_08055C60(struct CollisionOverlay *overlay)
{
    struct MapOffset camera;

    if (!Bg_IsDmaBusy())
    {
        switch (overlay->step)
        {
        case 0:
            Sub_08018E94(gUnk_08304A0C, 0xD0, 0x40);
            Bg_LoadTiles(1, gUnk_083047AC, 0x260, 0);
            overlay->step++;
            break;
        case 1:
            Sub_08055B3C(overlay->gs, overlay->tilemap);
            Sub_0800E044(overlay->gs, &camera);
            Bg_ChangeX(1, (s16)(camera.x % 16) << 8, 0);
            Bg_ChangeY(1, (s16)(camera.y % 16) << 8, 0);
            Bg_CopyToTilemapRect(1, overlay->tilemap, 0, 0, 32, 32);
            Bg_CopyTilemapBufferToVram(1);
            overlay->step++;
            break;
        case 2:
            overlay->step = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x08055D30 (task)
void Sub_08055D30(struct Task *task, struct CollisionOverlay *overlay)
{
    switch (overlay->state)
    {
    case 0:
        if (Sub_08055BC0(overlay))
            overlay->state++;
        break;
    case 1:
        if (Sub_08055C60(overlay))
            overlay->state++;
        break;
    case 2:
        if (Input_GetKeyState()->pressed & KEY_A)
        {
            Bg_FillTilemapRectRaw(1, 0, 0, 0, 32, 32);
            Bg_CopyTilemapBufferToVram(1);
            overlay->state++;
        }
        break;
    case 3:
        if (Sub_08055C10(overlay))
        {
            GameState_ClearLockFlags(overlay->gs, 0x7F);
            Sub_08017BB0(overlay->gs);
            Free(overlay);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x08055DC4 (start, unused)
void Sub_08055DC4(struct GameState *gs)
{
    struct CollisionOverlay *overlay = AllocZeroed(sizeof(struct CollisionOverlay));

    Task_Create((TaskFunc)Sub_08055D30, overlay, 0x1801);
    overlay->gs = gs;
    overlay->state = 0;
    overlay->step = 0;
}

// ---------------------------------------------------------------- Message scene

// 0x08055DF4 (task)
void Sub_08055DF4(struct Task *task, struct MessageScene *scene)
{
    gUnk_08304A4C[scene->state](task, scene);
    Sub_08063C9C();
}

// 0x08055E10 (state 0: open the window)
void Sub_08055E10(struct Task *task, struct MessageScene *scene)
{
    if (Sub_080624F4())
    {
        Sub_08063B64(206, 49, 2);
        Sub_08056098(task, scene, 1);
    }
}

// 0x08055E38 (state 1)
void Sub_08055E38(struct Task *task, struct MessageScene *scene)
{
    if (Sub_08062700())
        Sub_08056098(task, scene, 2);
}

// 0x08055E58 (state 2: show the pages)
void Sub_08055E58(struct Task *task, struct MessageScene *scene)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (scene->step)
    {
    case 0:
        if (++scene->delay > 4)
        {
            scene->delay = 0;
            scene->hasMore = Sub_08062684(scene->message->id, scene->message->text, scene->text, &scene->textPos);
            Sub_080627A0(scene->text);
            scene->step++;
        }
        break;
    case 1:
        scene->timer++;
        if ((keys->pressed & (KEY_A | KEY_B)) && scene->timer > 6)
        {
            scene->timer = 0;
            if (scene->hasMore)
            {
                Sub_080627BC();
                scene->step = 0;
                Sub_08029E54(296);
            }
            else
            {
                scene->step = 2;
            }
        }
        break;
    case 2:
        if (!scene->message->keepOpen)
        {
            Sub_08063CE8();
            Sub_080560A4(scene);
            Sub_08056098(task, scene, 3);
        }
        break;
    }
    if (Sub_080560A8(scene) == TRUE)
        Sub_08063C80(FALSE);
    else
        Sub_08063C80(TRUE);
}

// 0x08055F30 (state 3)
void Sub_08055F30(struct Task *task, struct MessageScene *scene)
{
    if (Sub_08062760())
        Sub_08056098(task, scene, 4);
}

// 0x08055F50 (state 4: close the window)
void Sub_08055F50(struct Task *task, struct MessageScene *scene)
{
    if (Sub_080627D4())
    {
        GameState_ClearLockFlags(scene->gs, 0x7F);
        Sub_08017BB0(scene->gs);
        Free(scene);
        gUnk_02036018 = NULL;
        Task_Destroy(task);
    }
}

// 0x08055F88 (state 5)
void Sub_08055F88(struct Task *task, struct MessageScene *scene)
{
    if (Input_GetKeyState()->pressed & (KEY_A | KEY_B))
    {
        Sub_08029E54(296);
        Sub_08056098(task, scene, 2);
    }
}

// 0x08055FB4 (state 6)
void Sub_08055FB4(struct Task *task, struct MessageScene *scene)
{
}

// 0x08055FB8 (start)
void Sub_08055FB8(struct GameState *gs, const struct EnemySpawn *spawn)
{
    struct MapRect rect;
    struct MessageScene *scene = AllocZeroed(sizeof(struct MessageScene));

    gUnk_02036018 = scene;
    GameState_SetLockFlags(gs, 0x7F);
    Sub_08017780(gs);
    Sub_08017C24(gs, 3);
    Sub_08017C24(gs, 0);
    Sub_0802FF64(gs, 0);
    if (Sub_080304C8(gs) == 2)
        Sub_0802140C(gs, 0);
    else
        Sub_0802140C(gs, 1);
    scene->gs = gs;
    scene->state = 0;
    scene->step = 0;
    scene->timer = 0;
    scene->delay = 5;
    scene->message = Sub_0806F4D8(gs, spawn->param);
    rect.top = spawn->y;
    rect.bottom = spawn->y;
    rect.left = spawn->x;
    rect.right = spawn->x;
    Sub_0800E05C(gs, &rect, &scene->screenRect);
    Sub_080622EC(0, 1, 0, scene->window);
    Task_Create((TaskFunc)Sub_08055DF4, scene, 50);
}

// 0x08056084 (is a message shown)
bool32 Sub_08056084(void)
{
    return gUnk_02036018 != NULL;
}

// 0x08056098
void Sub_08056098(struct Task *task, struct MessageScene *scene, u32 state)
{
    scene->state = state;
    scene->step = 0;
    scene->timer = 0;
}

// 0x080560A4
void Sub_080560A4(struct MessageScene *scene)
{
}

// 0x080560A8
u32 Sub_080560A8(struct MessageScene *scene)
{
    return scene->hasMore;
}
