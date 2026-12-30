#include "player_anim.h"

s32 Sub_080118A4(struct Player *player);                                    // Get the player's state
bool32 Sub_08011978(struct Player *player, s32 arg);
u32 Sub_08011A48(struct Player *player, u32 flags);
s32 Sub_0801758C(struct Player *player);
s32 Sub_080175A8(struct Room *room);                                        // Drill kind
s32 Player_GetDrillGear(struct Room *room);
s32 Sub_08017800(struct Player *player);
void Sub_08020CB8(struct Player *player, u8 affineMode);
void Sub_08020D08(struct Player *player);
void Sub_08020D2C(struct Player *player);
void Sub_08020D54(struct Player *player);
s32 Sub_080214A0(struct Player *player);                                    // Drill gear
s32 Sub_080214BC(struct Player *player);                                    // Drill kind
void Sub_080215A4(struct Player *player, u32 flags);                        // Hide
void Sub_080215B4(struct Player *player, u32 flags);                        // Show
void Sub_08021A78(struct Player *player);
void Sub_08021AC4(struct Player *player, u32 mode, const void *anim);       // Set sprite 0's animation
void Sub_08021AE0(struct Player *player, u32 mode, const void *anim);       // Sprite 1
void Sub_08021AFC(struct Player *player, u32 mode, const void *anim);       // Sprite 2
const struct PlayerAnim *Sub_08031138(s32 anim);

#define HIDE_SPRITE_0    0x40
#define HIDE_SPRITE_1    0x80
#define HIDE_SPRITE_2    0x100

void Sub_08030684(struct Player *player)
{
    Sub_080306A0(player);
    Sub_08030708(player);
    Sub_080306F0(player);
}

void Sub_080306A0(struct Player *player)
{
    if (player->script == PLAYER_ANIM_NONE)
    {
        player->script = player->nextScript;
        player->nextScript = PLAYER_ANIM_NONE;
        player->scriptStep = 0;
    }
    Sub_08020CB8(player, 0);
    Sub_080215B4(player, HIDE_SPRITE_0 | HIDE_SPRITE_1 | HIDE_SPRITE_2);
    if (Sub_08011A48(player, 1))
        Sub_080215A4(player, HIDE_SPRITE_0);
}

void Sub_080306F0(struct Player *player)
{
    player->nextScript = PLAYER_ANIM_NONE;
    player->hideFlags = 0;
}

// Runs the current script; a step returns 1 to run the next step right away
// and 2 when it has changed the script
void Sub_08030708(struct Player *player)
{
    const PlayerScriptStep *steps;
    const void *arg;
    s32 result;

    if (player->script == PLAYER_ANIM_NONE)
        return;

    do
    {
        steps = gPlayerAnimScripts[player->script].steps;
        arg = gPlayerAnimScripts[player->script].arg;
        do
        {
            result = steps[player->scriptStep](player, arg);
        } while (result == 1);
    } while (result == 2);
}

void Sub_08030768(struct Player *player)
{
    const struct PlayerAnim *anim = Sub_08031138(player->anim);

    player->animEnded = Sub_08030E5C(player, anim->endCheck);
    Sub_08030E1C(player, anim);
    anim = Sub_08031138(player->anim);
    Sub_080307DC(player, anim);
    Sub_08030A4C(player, anim);
    Sub_08030C34(player, anim);
    player->animEnded = Sub_08030E5C(player, anim->endCheck);
    player->unk214 = Sub_08030ED0(player, anim->unk08);
}

// ---------------------------------------------------------------- Sprite 0

void Sub_080307DC(struct Player *player, const struct PlayerAnim *anim)
{
    const struct PlayerAnimAffine *affine = anim->affine;

    if (affine != NULL && affine->anims[0] != NULL)
    {
        Sub_08020D08(player);
        SpriteAffine_Update(player->sprites[0]->oam.bits.matrixNum, affine->anims[0]);
    }

    if (anim->data[0].ptr == NULL)
    {
        Sub_080215A4(player, HIDE_SPRITE_0);
        Sub_08021AC4(player, 0, NULL);
    }
    else
    {
        gPlayerAnimHandlers0[anim->handlers[0]](player, anim);
    }
}

void Sub_08030840(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_08021AC4(player, 0, NULL);
}

void Sub_08030850(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnimOffset_Update(player->sprites[0], anim->data[0].offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AC4(player, 3, anim->data[0].ptr);
}

void Sub_08030878(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnim_Update(player->sprites[0], anim->data[0].anim);
    Sub_08021AC4(player, 1, anim->data[0].ptr);
}

// By drill gear
void Sub_0803089C(struct Player *player, const struct PlayerAnim *anim)
{
    s32 gear = Sub_080214A0(player);
    const struct AnimOffsetCmd *offsetAnim;

    if (gear == 3)
        gear = 0;
    offsetAnim = anim->data[0].offsetAnims[gear];
    if (player->drillGearChanged == 1)
        SpriteAnim_Start(player->sprites[0], 0, 0);
    SpriteAnimOffset_Update(player->sprites[0], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AC4(player, 3, offsetAnim);
}

void Sub_080308F4(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_080215A4(player, HIDE_SPRITE_0);
    Sub_08021AC4(player, 0, NULL);
}

void Sub_08030910(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnimOffset_Update(player->sprites[0], anim->data[0].offsetAnim, 0);
    Sub_08021AC4(player, 2, anim->data[0].ptr);
}

void Sub_08030938(struct Player *player, const struct PlayerAnim *anim)
{
    s32 set;
    const struct AnimOffsetCmd *offsetAnim;

    switch (anim->flags & PLAYER_ANIM_SET_MASK)
    {
    case 0x40:
        set = 0;
        break;
    case 0x80:
        set = 1;
        break;
    case 0x100:
        set = 2;
        break;
    case 0x200:
        set = 3;
        break;
    default:
        set = 3;
        break;
    }

    if (Sub_0801758C(player) == 0)
        set = gUnk_0827C7F8[set][player->unk21C];
    else
        set = gUnk_0827C838[set][player->unk21C];
    offsetAnim = anim->data[0].offsetAnims[set];
    SpriteAnimOffset_Update(player->sprites[0], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AC4(player, 3, offsetAnim);
}

// By speed: standing or slow, rising or fast, falling
void Sub_080309C4(struct Player *player, const struct PlayerAnim *anim)
{
    const struct AnimOffsetCmd *const *offsetAnims = anim->data[0].offsetAnims;
    s32 x = player->deltaX;
    s32 y = player->deltaY;
    s32 speedY;
    const struct AnimOffsetCmd *offsetAnim;

    if (x < 0)
        x = -x;
    x = (u32)x >> 16;
    offsetAnim = offsetAnims[0];
    speedY = y >> 16;
    if (speedY < 0 || x > 1 || Sub_08011978(player, 155) || Sub_080118A4(player) == 39)
        offsetAnim = offsetAnims[1];
    else if (speedY > 1)
        offsetAnim = offsetAnims[2];

    if (offsetAnim != player->currentAnims[0])
        SpriteAnim_Start(player->sprites[0], 0, 0);
    SpriteAnimOffset_Update(player->sprites[0], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AC4(player, 3, offsetAnim);
}

// ---------------------------------------------------------------- Sprite 1

void Sub_08030A4C(struct Player *player, const struct PlayerAnim *anim)
{
    const struct PlayerAnimAffine *affine = anim->affine;

    if (affine != NULL && affine->anims[1] != NULL)
    {
        Sub_08020D2C(player);
        SpriteAffine_Update(player->sprites[1]->oam.bits.matrixNum, affine->anims[1]);
    }

    if (anim->data[1].ptr == NULL)
    {
        Sub_080215A4(player, HIDE_SPRITE_1);
        Sub_08021AE0(player, 0, NULL);
    }
    else
    {
        gPlayerAnimHandlers1[anim->handlers[1]](player, anim);
    }
}

void Sub_08030AB0(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_08021AE0(player, 0, NULL);
}

void Sub_08030AC0(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnimOffset_Update(player->sprites[1], anim->data[1].offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AE0(player, 3, anim->data[1].ptr);
}

void Sub_08030AE8(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnim_Update(player->sprites[1], anim->data[1].anim);
    Sub_08021AE0(player, 1, anim->data[1].ptr);
}

// By drill gear
void Sub_08030B0C(struct Player *player, const struct PlayerAnim *anim)
{
    s16 gear = Sub_080214A0(player);
    const struct AnimOffsetCmd *offsetAnim;

    if (gear == 3)
        gear = 0;
    offsetAnim = anim->data[1].offsetAnims[gear];
    if (player->drillGearChanged == 1)
        SpriteAnim_Start(player->sprites[1], 0, 0);
    SpriteAnimOffset_Update(player->sprites[1], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AE0(player, 3, offsetAnim);
}

void Sub_08030B6C(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_080215A4(player, HIDE_SPRITE_1);
    Sub_08021AE0(player, 0, NULL);
}

void Sub_08030B88(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnimOffset_Update(player->sprites[1], anim->data[1].offsetAnim, 0);
    Sub_08021AE0(player, 2, anim->data[1].ptr);
}

// By speed: standing or slow, rising or fast, falling
void Sub_08030BB0(struct Player *player, const struct PlayerAnim *anim)
{
    const struct AnimOffsetCmd *const *offsetAnims = anim->data[1].offsetAnims;
    s32 x = player->deltaX;
    s32 y = player->deltaY;
    s32 speedY;
    const struct AnimOffsetCmd *offsetAnim;

    if (x < 0)
        x = -x;
    x = (u32)x >> 16;
    offsetAnim = offsetAnims[0];
    speedY = y >> 16;
    if (speedY < 0 || x > 1 || Sub_08017800(player) == 3 || Sub_080118A4(player) == 39)
        offsetAnim = offsetAnims[1];
    else if (speedY > 1)
        offsetAnim = offsetAnims[2];

    if (offsetAnim != player->currentAnims[1])
        SpriteAnim_Start(player->sprites[1], 0, 0);
    SpriteAnimOffset_Update(player->sprites[1], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AE0(player, 3, offsetAnim);
}

// ---------------------------------------------------------------- Sprite 2

void Sub_08030C34(struct Player *player, const struct PlayerAnim *anim)
{
    const struct PlayerAnimAffine *affine = anim->affine;

    if (affine != NULL && affine->anims[2] != NULL)
    {
        Sub_08020D54(player);
        SpriteAffine_Update(player->sprites[2]->oam.bits.matrixNum, affine->anims[2]);
    }

    if (anim->data[2].ptr == NULL)
    {
        Sub_080215A4(player, HIDE_SPRITE_2);
        Sub_08021AFC(player, 0, NULL);
    }
    else
    {
        gPlayerAnimHandlers2[anim->handlers[2]](player, anim);
    }
}

void Sub_08030C9C(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_08021AFC(player, 0, NULL);
}

void Sub_08030CAC(struct Player *player, const struct PlayerAnim *anim)
{
    SpriteAnimOffset_Update(player->sprites[2], anim->data[2].offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AFC(player, 3, anim->data[2].ptr);
}

// By drill kind and gear
void Sub_08030CD4(struct Player *player, const struct PlayerAnim *anim)
{
    s16 gear = Sub_080214A0(player);
    u8 kind = Sub_080214BC(player);
    const struct AnimOffsetCmd *const *const *drillAnims = anim->data[2].drillAnims;
    const struct AnimOffsetCmd *offsetAnim;
    s32 index = gear;

    if (index == 3 || kind == 2)
    {
        Sub_080215A4(player, HIDE_SPRITE_2);
        Sub_08021AFC(player, 0, NULL);
        return;
    }

    if (kind == 0)
        offsetAnim = drillAnims[0][index];
    else
        offsetAnim = drillAnims[1][index];
    SpriteAnimOffset_Update(player->sprites[2], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AFC(player, 3, offsetAnim);
}

void Sub_08030D44(struct Player *player, const struct PlayerAnim *anim)
{
    s32 gear = Sub_080214A0(player);
    s32 kind = Sub_080214BC(player);
    const struct AnimOffsetCmd *const *const *drillAnims = anim->data[2].drillAnims;
    const struct AnimOffsetCmd *offsetAnim;

    if (gear == 3)
        gear = 0;
    if (kind == 2)
        kind = 0;
    if (kind == 0)
        offsetAnim = drillAnims[0][gear];
    else
        offsetAnim = drillAnims[1][gear];
    SpriteAnimOffset_Update(player->sprites[2], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AFC(player, 3, offsetAnim);
}

void Sub_08030D94(struct Player *player, const struct PlayerAnim *anim)
{
    Sub_080215A4(player, HIDE_SPRITE_2);
    Sub_08021AFC(player, 0, NULL);
}

// Like Sub_08030D44, but the drill doesn't turn without a gear or kind
void Sub_08030DB0(struct Player *player, const struct PlayerAnim *anim)
{
    s32 gear = Player_GetDrillGear(player->room);
    s32 kind = Sub_080175A8(player->room);
    const struct AnimOffsetCmd *const *const *drillAnims = anim->data[2].drillAnims;
    const struct AnimOffsetCmd *offsetAnim;
    u8 paused = player->sprites[2]->anim.paused;

    if (gear == 3)
    {
        gear = 0;
        player->sprites[2]->anim.paused = TRUE;
    }
    if (kind == 2)
    {
        kind = 0;
        player->sprites[2]->anim.paused = TRUE;
    }
    if (kind == 0)
        offsetAnim = drillAnims[0][gear];
    else
        offsetAnim = drillAnims[1][gear];
    SpriteAnimOffset_Update(player->sprites[2], offsetAnim, ANIM_OFFSET_BOTH);
    Sub_08021AFC(player, 3, offsetAnim);
    player->sprites[2]->anim.paused = paused;
}

// ---------------------------------------------------------------- End of the animation

void Sub_08030E1C(struct Player *player, const struct PlayerAnim *anim)
{
    if (player->animEnded != 0 && anim->next != PLAYER_ANIM_STAY)
    {
        if (anim->next == PLAYER_ANIM_PREVIOUS)
            player->anim = player->prevAnim;
        else
            player->anim = anim->next;
        Sub_08021A78(player);
    }
}

u8 Sub_08030E5C(struct Player *player, s32 endCheck)
{
    return gPlayerAnimEndChecks[endCheck](player);
}

u8 Sub_08030E78(struct Player *player)
{
    return FALSE;
}

u8 Sub_08030E7C(struct Player *player)
{
    if (player->sprites[0]->anim.event == 1)
        return TRUE;
    return FALSE;
}

u8 Sub_08030E98(struct Player *player)
{
    if (player->sprites[1]->anim.event == 1)
        return TRUE;
    return FALSE;
}

u8 Sub_08030EB4(struct Player *player)
{
    if (player->sprites[2]->anim.event == 1)
        return TRUE;
    return FALSE;
}

u32 Sub_08030ED0(struct Player *player, u32 arg1)
{
    if (arg1 == 1)
        return TRUE;
    return FALSE;
}

void Sub_08030EE0(struct SpriteObj *sprite, s32 index, const void *anim)
{
    gPlayerFrameFuncs[index](sprite, anim);
}

void Sub_08030EF8(struct SpriteObj *sprite, const void *anim)
{
}

void Sub_08030EFC(struct SpriteObj *sprite, const void *anim)
{
    SpriteAnim_ApplyFrame(sprite, anim);
}

void Sub_08030F08(struct SpriteObj *sprite, const void *anim)
{
    SpriteAnimOffset_ApplyFrame(sprite, anim, 0);
}

void Sub_08030F14(struct SpriteObj *sprite, const void *anim)
{
    SpriteAnimOffset_ApplyFrame(sprite, anim, ANIM_OFFSET_BOTH);
}

// Changes the animation
void Sub_08030F20(struct Player *player, s32 anim, s32 restart)
{
    const struct PlayerAnimAffine *affine;

    player->prevAnim = player->anim;
    player->anim = anim;
    if (restart == 1)
        Sub_08021A78(player);

    affine = Sub_08031138(player->anim)->affine;
    if (affine != NULL)
    {
        if (affine->keepIndex == 0)
        {
            if (affine->anims[0] != NULL)
                SpriteAffine_Start(0, 0, 0);
            if (affine->anims[1] != NULL)
                SpriteAffine_Start(1, 0, 0);
            if (affine->anims[2] != NULL)
                SpriteAffine_Start(2, 0, 0);
        }
        else if (affine->keepIndex == 1)
        {
            if (affine->anims[0] != NULL)
                SpriteAffine_Restart(0, 0, 0);
            if (affine->anims[1] != NULL)
                SpriteAffine_Restart(1, 0, 0);
            if (affine->anims[2] != NULL)
                SpriteAffine_Restart(2, 0, 0);
        }
    }
}

// Same, but the caller chooses how the affine animations start
void Sub_08030FBC(struct Player *player, s32 anim, s32 restart, s32 restartAffine)
{
    const struct PlayerAnimAffine *affine;

    player->prevAnim = player->anim;
    player->anim = anim;
    if (restart == 1)
        Sub_08021A78(player);

    affine = Sub_08031138(player->anim)->affine;
    if (affine != NULL)
    {
        if (restartAffine == 1)
        {
            if (affine->anims[0] != NULL)
                SpriteAffine_Start(0, 0, 0);
            if (affine->anims[1] != NULL)
                SpriteAffine_Start(1, 0, 0);
            if (affine->anims[2] != NULL)
                SpriteAffine_Start(2, 0, 0);
        }
        else
        {
            if (affine->anims[0] != NULL)
                SpriteAffine_Restart(0, 0, 0);
            if (affine->anims[1] != NULL)
                SpriteAffine_Restart(1, 0, 0);
            if (affine->anims[2] != NULL)
                SpriteAffine_Restart(2, 0, 0);
        }
    }
}
