#include "engine_abc2c.h"

#define SOUND_STEP          0x20
#define SOUND_JUMP          0x22
#define SOUND_WALK          0x5C

#define GAME_FLAG_BOSS_BEATEN   0x65
#define GAME_FLAG_SCENE_SEEN    0x66
#define GAME_FLAG_BOSS_SEEN     0x69

#define ENEMY_TYPE_NPC      0xD2
#define MAP_NPC_LEAVES      0x90
#define PALETTE_NPC         0xB0
#define NPC_DARK            8

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern bool32 Sub_08012884(u32 paletteId);                                  // Release palette
extern void Sub_08019DC8(u32 mask, u8 level, u32 color);                    // Fade palettes
extern void Sub_08062284(struct GameState *gs, u16 scene);

// 0x080ABC2C
void Sub_080ABC2C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    npc->isHidden = FALSE;
    enemy->spawnPos.y -= 8;
    enemy->pos = enemy->spawnPos;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    Sub_080ABDC0(enemy, npc);
    if (spawn->param == 1)
        Sub_080ABDF0(enemy, npc);
    Sub_080ABE64(npc->darkness);
    Sub_080ABEC4(npc, 0);
    Sub_0801AEF0(enemy, npc->sprite);
    if (GameState_GetMap(enemy->gs) == MAP_NPC_LEAVES && GameFlag_Get(enemy->gs, GAME_FLAG_SCENE_SEEN) == TRUE)
    {
        npc->sprite->hidden = TRUE;
        npc->isGone = TRUE;
    }
}

// 0x080ABCA4
void Sub_080ABCA4(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    Sub_08012884(PALETTE_NPC);
    Sub_0801B064(npc->sprite);
}

// 0x080ABCBC
void Sub_080ABCBC(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    SpriteAnim_SaveState(npc->sprite, &npc->savedAnim);
    Sub_0801B064(npc->sprite);
}

// 0x080ABCD8
void Sub_080ABCD8(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    Sub_080ABDC0(enemy, npc);
    Sub_080ABE64(npc->darkness);
    SpriteAnim_RestoreState(npc->sprite, &npc->savedAnim);
    SpriteAnimOffset_ApplyFrame(npc->sprite, npc->script, OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, npc->sprite);
}

// 0x080ABD10
void Sub_080ABD10(struct Enemy *enemy, s32 isHidden)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    npc->isHidden = isHidden;
    npc->sprite->hidden = isHidden;
}

// 0x080ABD1C
void Sub_080ABD1C(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    if (npc->isGone == TRUE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_080ABEA4(npc);
    switch (npc->anim)
    {
    case 3:
    case 4:
    case 5:
    case 6:
        if (npc->sprite->anim.event != ANIM_EVENT_NONE
         && (npc->sprite->anim.index == 1 || npc->sprite->anim.index == 4))
            Sub_08029E54(SOUND_STEP);
        break;
    case 1:
        if (npc->sprite->anim.event == ANIM_EVENT_NEXT && npc->sprite->anim.index <= 3)
            Sub_08029E54(SOUND_WALK);
        break;
    case 9:
        enemy->pos.x = enemy->spawnPos.x + gUnk_0833DE00[npc->sprite->anim.index].x;
        enemy->pos.y = enemy->spawnPos.y + gUnk_0833DE00[npc->sprite->anim.index].y;
        break;
    }
    Sub_0801AEF0(enemy, npc->sprite);
    if (npc->isHidden)
        npc->sprite->hidden = TRUE;
}

// 0x080ABDC0
// Creates the sprite
void Sub_080ABDC0(struct Enemy *enemy, struct SceneNpc *npc)
{
    npc->sprite = Sub_0801AF20(enemy, 2);
    npc->sprite->tiles = (const struct SpriteFrameTiles *)gUnk_0827B0F8;
    npc->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_NPC);
}

// 0x080ABDF0
// Dark after the boss was seen, until the player is next to the character
void Sub_080ABDF0(struct Enemy *enemy, struct SceneNpc *npc)
{
    struct MapRect player;

    npc->darkness = NPC_DARK;
    if (!GameFlag_Get(enemy->gs, GAME_FLAG_BOSS_SEEN))
    {
        npc->darkness = 0;
    }
    else if (GameFlag_Get(enemy->gs, GAME_FLAG_BOSS_BEATEN) == TRUE)
    {
        Sub_0802E57C(enemy->gs, &player);
        player.top -= 16;
        player.bottom += 16;
        if (player.top <= enemy->spawnPos.y && player.bottom >= enemy->spawnPos.y)
            npc->darkness = 0;
    }
}

// 0x080ABE54
s32 Sub_080ABE54(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    return npc->darkness;
}

// 0x080ABE5C
void Sub_080ABE5C(struct Enemy *enemy, s32 darkness)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    npc->darkness = darkness;
}

// 0x080ABE64
void Sub_080ABE64(s32 darkness)
{
    register u32 offset asm("r1") = Sub_08012810(PALETTE_NPC) * 16; /* FAKEMATCH: r0/r1 swapped without it */
    u32 mask;

    offset += 0x100;
    offset /= 16;
    mask = 1 << offset;
    Sub_08019DC8(mask, darkness, 0);
}

// 0x080ABE90
void Sub_080ABE90(struct Enemy *enemy, s32 darkness)
{
    Sub_080ABE5C(enemy, darkness);
    Sub_080ABE64(darkness);
}

// 0x080ABEA4
void Sub_080ABEA4(struct SceneNpc *npc)
{
    npc->script = gUnk_08414440[npc->anim];
    SpriteAnimOffset_Update(npc->sprite, npc->script, OFFSET_MODE_FLIP_XY);
}

// 0x080ABEC4
void Sub_080ABEC4(struct SceneNpc *npc, s32 anim)
{
    if (anim == 9)
        Sub_08029E54(SOUND_JUMP);
    npc->anim = anim;
    SpriteAnim_Start(npc->sprite, 0, 0);
    npc->script = gUnk_08414440[npc->anim];
    SpriteAnimOffset_ApplyFrame(npc->sprite, npc->script, OFFSET_MODE_FLIP_XY);
}

// 0x080ABF00
void Sub_080ABF00(struct Enemy *enemy, s32 anim)
{
    Sub_080ABEC4(ENEMY_WORK(enemy, SceneNpc), anim);
}

// 0x080ABF0C
void Sub_080ABF0C(struct Enemy *enemy, s32 anim)
{
    Sub_080ABEC4(ENEMY_WORK(enemy, SceneNpc), anim);
}

// 0x080ABF18
bool32 Sub_080ABF18(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    if (npc->sprite->anim.event == ANIM_EVENT_END)
        return TRUE;
    return FALSE;
}

// 0x080ABF30
u32 Sub_080ABF30(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    return npc->sprite->anim.index;
}

// 0x080ABF38
struct SpriteObj *Sub_080ABF38(struct Enemy *enemy)
{
    struct SceneNpc *npc = ENEMY_WORK(enemy, SceneNpc);

    return npc->sprite;
}

// ---------------------------------------------------------------- Trigger

// 0x080ABF40
void Sub_080ABF40(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct SceneTrigger *trigger = ENEMY_WORK(enemy, SceneTrigger);
    struct MapOffset center;

    enemy->spawnPos.y -= 16;
    enemy->pos = enemy->spawnPos;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 16);
    center = enemy->pos;
    center.x -= 8;
    Sub_08012C08(&enemy->drillRect, &center, 16, 16);
    trigger->isDone = FALSE;
    trigger->npcAnim = 0;
    if (GameFlag_Get(enemy->gs, GAME_FLAG_SCENE_SEEN) == TRUE)
        trigger->isDone = TRUE;
}

// 0x080ABFB8
void Sub_080ABFB8(struct Enemy *enemy)
{
}

// 0x080ABFBC
void Sub_080ABFBC(struct Enemy *enemy)
{
}

// 0x080ABFC0
void Sub_080ABFC0(struct Enemy *enemy)
{
}

// 0x080ABFC4
u32 Sub_080ABFC4(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct SceneTrigger *trigger = ENEMY_WORK(enemy, SceneTrigger);

    if (!trigger->isDone)
    {
        trigger->isDone = TRUE;
        Sub_08062284(enemy->gs, 1);
    }
    return 0;
}

// 0x080ABFE0
u32 Sub_080ABFE0(struct Enemy *enemy, struct DrillHit *hit)
{
    struct SceneTrigger *trigger = ENEMY_WORK(enemy, SceneTrigger);

    trigger->timer = 60;
    return 0;
}

// 0x080ABFEC
void Sub_080ABFEC(struct Enemy *enemy)
{
    struct SceneTrigger *trigger = ENEMY_WORK(enemy, SceneTrigger);
    struct MapOffset pos;
    s32 value;

    if (trigger->isDone == TRUE || GameFlag_Get(enemy->gs, GAME_FLAG_SCENE_SEEN) == TRUE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    value = 0;
    trigger->npc = Sub_0801BC0C(&value, ENEMY_TYPE_NPC);
    if (trigger->npc == NULL)
        return;
    if (trigger->timer != 0)
        trigger->timer--;
    value = 2;
    if (trigger->timer == 0)
    {
        pos = enemy->pos;
        pos.x -= 16;
        pos.y -= 8;
        if (Sub_0800CFC4(enemy->gs, &pos) == TRUE)
            value = 0;
    }
    if (value != trigger->npcAnim)
    {
        trigger->npcAnim = value;
        Sub_080ABF0C(trigger->npc, value);
    }
}
