#include "engine_aefc0.h"

struct Player
{
    u8 filler000[0x162];
    /* 0x162 */ s16 speedX;
};

extern bool32 Sub_0800D20C(struct GameState *gs, const struct MapRect *rect);   // Is the area blocked
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);          // Get camera position
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);          // Get player position
extern void Sub_0801199C(struct GameState *gs, s32 direction);                  // Set player direction
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern u8 Sub_08019B88(void);                                                   // Is a fade active
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);                               // Is the player on the ground
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);                   // Move the player
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3); // Change energy
extern void Sub_0806B810(struct GameState *gs, s32 id);                         // Start a scene
extern s32 Sub_0806B850(void);
extern void Sub_08073284(struct GameState *gs);

// ---------------------------------------------------------------- Shot

// 0x080AEFC0
void Sub_080AEFC0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    enemy->direction = spawn->param;
    SHOT_IS_SLOW(enemy) = spawn->param >> 15;
    ENEMY_TIMER(enemy) = 0;
    if (enemy->direction == 0 || enemy->direction == 2)
    {
        if (enemy->direction != 0)
            ENEMY_ANIM(enemy) = 1;
        else
            ENEMY_ANIM(enemy) = 0;
        Sub_08012C08(&enemy->body, &enemy->pos, 8, 16);
        shot->sprite = Sub_0801AF20(enemy, 10);
    }
    else
    {
        if (enemy->direction == 3)
            ENEMY_ANIM(enemy) = 2;
        else
            ENEMY_ANIM(enemy) = 3;
        Sub_08012C08(&enemy->body, &enemy->pos, 16, 8);
        shot->sprite = Sub_0801AF20(enemy, 6);
    }
    if (shot->sprite != NULL)
    {
        enemy->hitRect = enemy->body;
        SpriteAnim_ApplyFrame(shot->sprite, gUnk_08416FBC[ENEMY_ANIM(enemy)]);
        SpriteAnim_Start(shot->sprite, 0, 0);
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
        if (!SHOT_IS_SLOW(enemy))
        {
            switch (enemy->direction)
            {
            case 0:
                enemy->speed.y.fixed = SHOT_SPEED;
                break;
            case 1:
                enemy->speed.x.fixed = SHOT_SPEED;
                break;
            case 2:
                enemy->speed.y.fixed = -SHOT_SPEED;
                break;
            case 3:
                enemy->speed.x.fixed = -SHOT_SPEED;
                break;
            }
        }
        else
        {
            switch (enemy->direction)
            {
            case 0:
                enemy->speed.y.fixed = SHOT_SLOW_SPEED;
                break;
            case 1:
                enemy->speed.x.fixed = SHOT_SLOW_SPEED;
                break;
            case 2:
                enemy->speed.y.fixed = -SHOT_SLOW_SPEED;
                break;
            case 3:
                enemy->speed.x.fixed = -SHOT_SLOW_SPEED;
                break;
            }
        }
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080AF120
void Sub_080AF120(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    Sub_0801C1C8(enemy);
    SpriteAnim_Update(shot->sprite, gUnk_08416FBC[ENEMY_ANIM(enemy)]);
    if (Sub_0800D20C(enemy->gs, &enemy->body) == TRUE || Sub_080AF1FC(enemy) == TRUE)
        Sub_0801B1C4(enemy);
    else
        Sub_0801AEF0(enemy, shot->sprite);
}

// 0x080AF170
void Sub_080AF170(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    Sub_0801B064(shot->sprite);
}

// 0x080AF17C
void Sub_080AF17C(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    if (enemy->direction == 0 || enemy->direction == 2)
        shot->sprite = Sub_0801AF20(enemy, 10);
    else
        shot->sprite = Sub_0801AF20(enemy, 6);
    if (shot->sprite != NULL)
    {
        SpriteAnim_ApplyFrame(shot->sprite, gUnk_08416FBC[ENEMY_ANIM(enemy)]);
        SpriteAnim_Start(shot->sprite, 0, 0);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080AF1DC
void Sub_080AF1DC(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    if (shot->sprite != NULL)
        Sub_0801B064(shot->sprite);
}

// 0x080AF1EC
u32 Sub_080AF1EC(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x080AF1FC
// Counts down a slow shot, TRUE at the end
bool32 Sub_080AF1FC(struct Enemy *enemy)
{
    if (SHOT_IS_SLOW(enemy))
    {
        if (ENEMY_TIMER(enemy) >= SHOT_SLOW_LIFETIME)
            return TRUE;
        ENEMY_TIMER(enemy)++;
    }
    return FALSE;
}

// ---------------------------------------------------------------- Splash

// 0x080AF220
void Sub_080AF220(s16 x, s16 y, u32 paletteNum)
{
    Sub_0807E46C(Sub_080AF254(), x, y, paletteNum, 0);
}

// 0x080AF254
const struct EntityTemplate *Sub_080AF254(void)
{
    return &gUnk_08417FCC;
}

// 0x080AF25C
bool32 Sub_080AF25C(struct Entity *entity, struct SplashFx *fx)
{
    struct SpriteObj *sprite;

    sprite = Sub_0807E8E4(&gUnk_08417FF4, entity->x, entity->y, 0);
    fx->sprite = sprite;
    if (sprite == NULL)
        return FALSE;
    sprite->priority = 0;
    sprite->useCamera = TRUE;
    sprite->oam.bits.paletteNum = entity->paletteNum;
    sprite->oam.bits.priority = 1;
    sprite->oam.bits.affineMode = 3;
    sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    sprite->centerX = -64;
    sprite->centerY = -32;
    SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_08418034[0]);
    return TRUE;
}

// 0x080AF30C
void Sub_080AF30C(struct Entity *entity, struct SplashFx *fx)
{
    struct SpriteObj *sprite = fx->sprite;

    if (sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_0807E4B4(entity);
    }
    else
    {
        // The first frames are drawn at half height
        if (sprite->anim.index <= 1)
        {
            SpriteAffine_SetParams(sprite->oam.bits.matrixNum, 0x100, 0x80, 0);
            SpriteAffine_Apply(sprite->oam.bits.matrixNum);
            sprite->offsetY = -16;
        }
        else
        {
            SpriteAffine_SetParams(sprite->oam.bits.matrixNum, 0x100, 0x100, 0);
            SpriteAffine_Apply(sprite->oam.bits.matrixNum);
            sprite->offsetY = 0;
        }
        SpriteAnim_Update(sprite, gUnk_08418034[0]);
    }
}

// 0x080AF388
void Sub_080AF388(struct Entity *entity, struct SplashFx *fx)
{
    fx->x = fx->sprite->x;
    fx->y = fx->sprite->y;
    fx->paletteNum = fx->sprite->oam.bits.paletteNum;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0801BF68(&fx->affine, fx->sprite->oam.bits.matrixNum);
    Sub_0807E98C(fx->sprite);
}

// 0x080AF3C8
void Sub_080AF3C8(struct Entity *entity, struct SplashFx *fx)
{
    struct SpriteObj *sprite;

    sprite = Sub_0807E8E4(&gUnk_08417FF4, fx->x, fx->y, 0);
    fx->sprite = sprite;
    sprite->oam.bits.paletteNum = fx->paletteNum;
    if (sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    sprite->useCamera = TRUE;
    SpriteAnim_RestoreState(sprite, &fx->anim);
    SpriteAnim_ApplyFrame(sprite, gUnk_08418034[0]);
    sprite->oam.bits.affineMode = 3;
    sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    sprite->centerX = -64;
    sprite->centerY = -32;
    SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
    Sub_0807EA14(entity, sprite);
}

// 0x080AF478
void Sub_080AF478(struct Entity *entity, struct SplashFx *fx)
{
    struct SpriteObj *sprite = fx->sprite;

    if (sprite != NULL)
    {
        SpriteMatrix_Free(sprite->oam.bits.matrixNum);
        Sub_0807E98C(sprite);
    }
}

// ---------------------------------------------------------------- Coin

// 0x080AF49C
void Sub_080AF49C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    coin->kind = spawn->param;
    if (Sub_0800B434(enemy->gs) == TRUE)
        ENEMY_PHASE(enemy) = COIN_TAKEN;
    else if (spawn->param == 0)
        ENEMY_PHASE(enemy) = COIN_REST;
    else
        ENEMY_PHASE(enemy) = COIN_THROWN;
    ENEMY_ANIM(enemy) = 0;
    Sub_0801AED0(enemy, 8);
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    enemy->drillRect = enemy->hitRect = enemy->body;
    coin->sprite = Sub_0801AF20(enemy, 2);
    coin->sprite->oam.bits.shape = 0;
    coin->sprite->oam.bits.size = 1;
    coin->sprite->centerX = -8;
    coin->sprite->centerY = -8;
    SpriteAnim_Start(coin->sprite, 0, 0);
    if (enemy->direction == 2)
        SpriteAnimOffset_ApplyFrame(coin->sprite, gUnk_084183FC[0], OFFSET_MODE_FLIP_XY);
    else
        SpriteAnimOffset_ApplyFrame(coin->sprite, gUnk_084183FC[1], OFFSET_MODE_FLIP_XY);
}

// 0x080AF574
void Sub_080AF574(struct Enemy *enemy)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    enemy->prevPos = enemy->pos;
    if (Sub_0801C030(enemy, 8, 8))
        coin->sprite->hidden = FALSE;
    else
        coin->sprite->hidden = TRUE;
    switch (ENEMY_PHASE(enemy))
    {
    case COIN_THROWN:
        if (!Sub_08019B88())
        {
            enemy->fixedPos.x.part.pixel = enemy->pos.x;
            enemy->fixedPos.y.part.pixel = enemy->pos.y;
            if (enemy->direction == 2)
                enemy->speed.x.fixed = -(gUnk_08418038[coin->step] << 16);
            else
                enemy->speed.x.fixed = gUnk_08418038[coin->step] << 16;
            enemy->speed.y.fixed = (gUnk_0841805A[coin->step] >> 1) << 16;
            Sub_0801C1C8(enemy);
            if (++coin->step >= COIN_ARC_LENGTH)
                ENEMY_PHASE(enemy)++;
        }
        break;
    case COIN_DROP:
        if (enemy->direction == 2)
            enemy->speed.x.fixed = 0;
        else
            enemy->speed.x.fixed = 0;
        enemy->fallSpeed = COIN_FALL_SPEED;
        Sub_0801CE04(enemy);
        ENEMY_PHASE(enemy)++;
        break;
    case COIN_FALL:
        if (Sub_0801CE10(enemy))
            ENEMY_PHASE(enemy)++;
        break;
    case COIN_REST:
        break;
    case COIN_TAKEN:
    default:
        Sub_0801B1C4(enemy);
        return;
    }
    coin->sprite->x = enemy->pos.x;
    coin->sprite->y = enemy->pos.y;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    ENEMY_SYNC_RECTS(enemy);
    if (enemy->direction == 2)
        SpriteAnimOffset_Update(coin->sprite, gUnk_084183FC[0], OFFSET_MODE_FLIP_XY);
    else
        SpriteAnimOffset_Update(coin->sprite, gUnk_084183FC[1], OFFSET_MODE_FLIP_XY);
}

// 0x080AF6DC
void Sub_080AF6DC(struct Enemy *enemy)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    Sub_0801B064(coin->sprite);
}

// 0x080AF6EC
u32 Sub_080AF6EC(struct Enemy *enemy)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    if (Sub_0800B434(enemy->gs) == TRUE)
        return 0;
    ENEMY_PHASE(enemy) = COIN_TAKEN;
    coin->sprite->hidden = TRUE;
    if (!Sub_0800B6CC(enemy->gs, 1, 2))
        Sub_0800B6CC(enemy->gs, 1, 0);
    return 10;
}

// 0x080AF730
u32 Sub_080AF730(struct Enemy *enemy)
{
    return 0;
}

// 0x080AF734
void Sub_080AF734(struct Enemy *enemy)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    Sub_0801BF48(&coin->saved, coin->sprite);
    Sub_0801B064(coin->sprite);
}

// 0x080AF750
void Sub_080AF750(struct Enemy *enemy)
{
    struct Coin *coin = ENEMY_WORK(enemy, Coin);

    coin->sprite = Sub_0801AF20(enemy, 2);
    coin->sprite->oam.bits.shape = 0;
    coin->sprite->oam.bits.size = 1;
    coin->sprite->centerX = -8;
    coin->sprite->centerY = -8;
    Sub_0801BF58(&coin->saved, coin->sprite);
    if (enemy->direction == 2)
        SpriteAnimOffset_ApplyFrame(coin->sprite, gUnk_084183FC[0], OFFSET_MODE_FLIP_XY);
    else
        SpriteAnimOffset_ApplyFrame(coin->sprite, gUnk_084183FC[1], OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, coin->sprite);
}

// ---------------------------------------------------------------- Walkway

// 0x080AF7D4
void Sub_080AF7D4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Walkway *walkway = ENEMY_WORK(enemy, Walkway);

    switch ((u8)spawn->param)
    {
    case 0:
        enemy->direction = 2;
        break;
    case 1:
        enemy->direction = 3;
        break;
    default:
        enemy->direction = 2;
        break;
    }
    walkway->height = spawn->param >> 8;
    if (walkway->height == 0)
        walkway->height = 0xFF;
    ENEMY_PHASE(enemy) = WALKWAY_WAIT;
}

// 0x080AF81C
void Sub_080AF81C(struct Enemy *enemy)
{
    struct Walkway *walkway = ENEMY_WORK(enemy, Walkway);
    struct Player *player = Sub_08011720(enemy->gs);
    struct MapOffset pos;
    union SpriteCenter camera;
    bool32 hasClearedRoom;

    Sub_080117BC(enemy->gs, &pos);
    if (walkway->blockKeys == TRUE)
        Sub_080AFA10(enemy->gs, 0x0C);
    switch (ENEMY_PHASE(enemy))
    {
    case WALKWAY_WAIT:
        walkway->blockKeys = FALSE;
        walkway->timer = 0;
        if (walkway->isDone == TRUE)
            break;
        if (pos.y > enemy->pos.y + 8)
            break;
        if (pos.y < enemy->pos.y - walkway->height)
            break;
        if (enemy->direction == 2)
        {
            if (pos.x < enemy->pos.x)
                break;
        }
        else
        {
            if (pos.x > enemy->pos.x)
                break;
        }
        ENEMY_PHASE(enemy) = WALKWAY_ENTER;
        break;
    case WALKWAY_ENTER:
        hasClearedRoom = Sub_0800B434(enemy->gs);
        if (!hasClearedRoom)
        {
            walkway->blockKeys = TRUE;
            Sub_080AFA10(enemy->gs, 0x0C);
            player->speedX = 0;
            Sub_0800E044(enemy->gs, (struct MapOffset *)&walkway->camera);
            if (!GameState_GetUnk11(enemy->gs))
                Sub_0802FF64(enemy->gs, 0);
            ENEMY_PHASE(enemy) = WALKWAY_STOP;
        }
        else
        {
            walkway->isDone = TRUE;
            ENEMY_PHASE(enemy) = WALKWAY_WAIT;
        }
        break;
    case WALKWAY_STOP:
        if (Sub_0802F478(enemy->gs))
        {
            // Wait for the camera
            Sub_0800E044(enemy->gs, (struct MapOffset *)&camera);
            if (camera.packed == walkway->camera.packed)
            {
                Sub_08017780(enemy->gs);
                Sub_08017C24(enemy->gs, 3);
                Sub_08017C24(enemy->gs, 0);
                Sub_0806B810(enemy->gs, 1);
                ENEMY_PHASE(enemy) = WALKWAY_SCENE;
            }
            else
            {
                walkway->camera = camera;
            }
        }
        break;
    case WALKWAY_SCENE:
        if (!Sub_0806B850())
        {
            GameState_InitLockFlags(enemy->gs, 1);
            if (enemy->direction == 2)
                Sub_0802140C(enemy->gs, 6);
            else
                Sub_0802140C(enemy->gs, 7);
            walkway->timer = 0;
            ENEMY_PHASE(enemy) = WALKWAY_LEAVE;
        }
        break;
    case WALKWAY_LEAVE:
        if (++walkway->timer > 8)
        {
            if (enemy->direction == 2)
                Sub_0801199C(enemy->gs, 2);
            else
                Sub_0801199C(enemy->gs, 3);
            GameState_ResetLockFlags(enemy->gs);
            ENEMY_PHASE(enemy) = WALKWAY_WAIT;
        }
        else if (enemy->direction == 2)
        {
            Sub_0803044C(enemy->gs, -2, 0);
        }
        else
        {
            Sub_0803044C(enemy->gs, 2, 0);
        }
        break;
    }
}

// 0x080AFA0C
void Sub_080AFA0C(struct Enemy *enemy)
{
}

// 0x080AFA10
// Ignores every other key this frame
void Sub_080AFA10(struct GameState *gs, u16 mask)
{
    gs->keys.held &= mask;
    gs->keys.pressed &= mask;
}

// ---------------------------------------------------------------- Pit

// 0x080AFA24
void Sub_080AFA24(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Pit *pit = ENEMY_WORK(enemy, Pit);

    pit->x = spawn->x;
    pit->y = spawn->y;
    pit->damage = -(u8)spawn->param;
    ENEMY_PHASE(enemy) = PIT_WAIT;
}

// 0x080AFA44
void Sub_080AFA44(struct Enemy *enemy)
{
    struct Pit *pit = ENEMY_WORK(enemy, Pit);
    struct MapOffset pos;
    bool32 isDead;

    Sub_080117BC(enemy->gs, &pos);
    switch (ENEMY_PHASE(enemy))
    {
    case PIT_WAIT:
        if (pos.y > pit->y && !Sub_0800B434(enemy->gs))
            ENEMY_PHASE(enemy) = PIT_HURT;
        break;
    case PIT_HURT:
        isDead = Sub_08048450(enemy->gs, pit->damage, NULL, 0);
        Sub_08017780(enemy->gs);
        Sub_08017C24(enemy->gs, 3);
        Sub_08017C24(enemy->gs, 0);
        if (isDead == TRUE)
            ENEMY_PHASE(enemy) = PIT_DONE;
        else
            ENEMY_PHASE(enemy) = PIT_RESTART;
        break;
    case PIT_RESTART:
        Sub_08073284(enemy->gs);
        ENEMY_PHASE(enemy) = PIT_DONE;
        GameState_InitLockFlags(enemy->gs, 0x59);
        break;
    }
}

// 0x080AFAE0
void Sub_080AFAE0(struct Enemy *enemy)
{
}
