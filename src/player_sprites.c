#include "player_sprites.h"

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define ALLOC_TILES(sprite, tiles, count, arg3, arg4) Sprite_AllocTiles((struct Sprite *)(sprite), tiles, count, arg3, arg4)
#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void *memset(void *dst, int value, unsigned int size);
void *memcpy(void *dst, const void *src, unsigned int size);
struct Room *GameState_Get(void);
bool32 Sub_0800B234(struct Room *room, u32 mask);
s32 Sub_0800B468(struct Room *room);
void Sub_0800E014(struct Room *room, struct MapRect *out);
void Sub_0800E278(struct Room *room, struct MapOffset *out);
struct Player *Sub_08011720(struct Room *room);
void Sub_08011728(struct Room *room, s16 *outX, s16 *outY);
void Sub_08011834(struct Player *player, struct MapOffset *out);
s32 Sub_08011AC4(struct Player *player);
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
s32 Sub_0801758C(struct Player *player);
s32 Sub_080177BC(struct Player *player);
bool32 Sub_08017BF0(struct Player *player);
void Sub_08019D60(const void *palette, u32 offset, u32 size);
s32 Sub_0802FE7C(struct Room *room);
void Sub_08030684(struct Player *player);
void Sub_08030EE0(struct SpriteObj *sprite, u32 arg1, u32 arg2);
s32 Sub_08031120(struct Player *player);
const struct PlayerAnim *Sub_08031138(u32 anim);
u8 Sub_0803235C(u8 arg0, s16 arg1);
void Sub_08075CB8(struct Player *player);
void Sub_0807EB3C(struct Player *player);
void Sub_0807F71C(struct Player *player);
void Sub_0807FB64(struct Player *player);
void Sub_08080A74(struct Player *player);

void Sub_08020700(struct Player *player)
{
    Sub_08020720(player);
    Sub_08021610(player);
    Sub_0802193C(player);
    Sub_08020F08(player);
}

void Sub_08020720(struct Player *player)
{
    memset(&player->unk1F4, 0, 0x180);
    player->spritePriorities[0] = 1;
    player->spritePriorities[1] = 1;
    player->spritePriorities[2] = 1;
    player->unk1F8 = 189;
    player->unk1FC = 189;
    player->anim = 189;
    player->prevAnim = 342;
    player->unk230 = 3;
    player->unk234 = 2;
}

void Sub_08020784(struct Player *player)
{
    s32 form;

    Sub_08020BBC(player);
    Sub_08030684(player);
    Sub_0802084C(player);
    Sub_08020A08(player);
    Sub_08020B48(player);
    Sub_08020824(player);
    if (Sub_0800B234(player->room, 1))
        return;

    form = Sub_08011AC4(player);
    if (form == 1)
    {
        Sub_08075CB8(player);
        Sub_0807FB64(player);
    }
    if (Sub_08017BF0(player))
    {
        if (form == 1)
            Sub_0807F71C(player);
        else if (form == 2)
            Sub_08080A74(player);
        else
            Sub_0807EB3C(player);
    }
    else if (form == 0)
    {
        s32 value = Sub_080177BC(player);

        if (value == 1 || value == 2)
            Sub_0807EB3C(player);
    }
}

void Sub_08020814(struct Room *room)
{
}

void Sub_08020818(struct Player *player)
{
    Sub_08020BBC(player);
}

void Sub_08020824(struct Player *player)
{
    if (player->spriteCallback != NULL)
        player->spriteCallback(player);
}

void Sub_08020840(struct Player *player, PlayerSpriteFunc callback)
{
    player->spriteCallback = callback;
}

void Sub_0802084C(struct Player *player)
{
    const struct MapOffset *offsets = Sub_08031138(player->prevAnim)->spriteOffsets;

    player->spriteOffsets[0].base = offsets[0];
    player->spriteOffsets[1].base = offsets[1];
    player->spriteOffsets[2].base = offsets[2];
    player->spriteOffsets[0].center.x = 0;
    player->spriteOffsets[0].center.y = 0;
    player->spriteOffsets[1].center.x = 0;
    player->spriteOffsets[1].center.y = 0;
    player->spriteOffsets[2].center.x = 0;
    player->spriteOffsets[2].center.y = 0;
    if (player->sprites[0]->oam.bits.affineMode == 3)
    {
        player->spriteOffsets[0].center.x = player->sprites[0]->centerX;
        player->spriteOffsets[0].center.y = player->sprites[0]->centerY;
    }
    if (player->sprites[1]->oam.bits.affineMode == 3)
    {
        player->spriteOffsets[1].center.x = player->sprites[1]->centerX;
        player->spriteOffsets[1].center.y = player->sprites[1]->centerY;
    }
    if (player->sprites[2]->oam.bits.affineMode == 3)
    {
        player->spriteOffsets[2].center.x = player->sprites[2]->centerX;
        player->spriteOffsets[2].center.y = player->sprites[2]->centerY;
    }
}

// Hides the player while it is outside of the screen
void Sub_08020920(struct Player *player)
{
    struct MapRect view;
    struct MapOffset pos;
    struct MapRect rect;

    Sub_0800E014(player->room, &view);
    Sub_0800E278(player->room, &pos);
    view.left += pos.x;
    view.right += pos.x;
    view.top += pos.y;
    view.bottom += pos.y;
    Sub_08011834(player, &pos);
    rect.left = pos.x;
    rect.right = rect.left;
    rect.left -= 32;
    rect.right += 31;
    rect.top = pos.y;
    rect.bottom = rect.top;
    rect.top -= 64;
    rect.bottom += 8;
    if (!Sub_08012D78(&view, &rect))
        Sub_080215A4(player, 2);
    else
        Sub_080215B4(player, 2);
}

#define SET_SPRITE_POS(player, i, posX, posY)                                          \
{                                                                                      \
    struct SpriteObj *sprite = (player)->sprites[i];                                   \
    sprite->x = (posX) + (player)->spriteOffsets[i].base.x                             \
        + (player)->spriteOffsets[i].unk4.x + (player)->spriteOffsets[i].center.x      \
        + (player)->spriteOffsets[i].unkC.x;                                           \
    sprite->y = (player)->spriteOffsets[i].base.y + (posY)                             \
        + (player)->spriteOffsets[i].unk4.y + (player)->spriteOffsets[i].center.y      \
        + (player)->spriteOffsets[i].unkC.y;                                           \
}

void Sub_08020A08(struct Player *player)
{
    s16 x, y;

    Sub_08011728(player->room, &x, &y);
    x += player->unk148.x;
    y += player->unk148.y;
    SET_SPRITE_POS(player, 0, x, y);
    SET_SPRITE_POS(player, 1, x, y);
    SET_SPRITE_POS(player, 2, x, y);
}

void Sub_08020B48(struct Player *player)
{
    player->sprites[0]->oam.bits.priority = player->spritePriorities[0];
    player->sprites[1]->oam.bits.priority = player->spritePriorities[1];
    player->sprites[2]->oam.bits.priority = player->spritePriorities[2];
}

void Sub_08020BBC(struct Player *player)
{
    if (player->sprites[0] != NULL)
        player->sprites[0]->hidden = FALSE;
    if (player->sprites[1] != NULL)
        player->sprites[1]->hidden = FALSE;
    if (player->sprites[2] != NULL)
        player->sprites[2]->hidden = FALSE;
}

void Sub_08020BF4(struct Player *player)
{
    u32 flags = player->hideFlags;

    if ((flags & 0x24F) && player->sprites[0] != NULL)
        player->sprites[0]->hidden = TRUE;
    if ((flags & 0x497) && player->sprites[1] != NULL)
        player->sprites[1]->hidden = TRUE;
    if ((flags & 0x927) && player->sprites[2] != NULL)
        player->sprites[2]->hidden = TRUE;
}

void Sub_08020C58(struct Player *player, u8 affineMode)
{
    player->sprites[0]->oam.bits.affineMode = affineMode;
}

void Sub_08020C78(struct Player *player, u8 affineMode)
{
    player->sprites[1]->oam.bits.affineMode = affineMode;
}

void Sub_08020C98(struct Player *player, u8 affineMode)
{
    player->sprites[2]->oam.bits.affineMode = affineMode;
}

void Sub_08020CB8(struct Player *player, u8 affineMode)
{
    player->sprites[0]->oam.bits.affineMode = affineMode;
    player->sprites[1]->oam.bits.affineMode = affineMode;
    player->sprites[2]->oam.bits.affineMode = affineMode;
}

void Sub_08020D08(struct Player *player)
{
    player->sprites[0]->oam.bits.affineMode = 3;
    player->sprites[0]->oam.bits.matrixNum = 0;
}

void Sub_08020D2C(struct Player *player)
{
    player->sprites[1]->oam.bits.affineMode = 3;
    player->sprites[1]->oam.bits.matrixNum = 1;
}

void Sub_08020D54(struct Player *player)
{
    player->sprites[2]->oam.bits.affineMode = 3;
    player->sprites[2]->oam.bits.matrixNum = 2;
}

s32 Sub_08020D7C(struct Player *player)
{
    return player->spritePriorities[0];
}

s32 Sub_08020D88(struct Player *player)
{
    return player->spritePriorities[1];
}

s32 Sub_08020D94(struct Player *player)
{
    return player->spritePriorities[2];
}

s32 Sub_08020DA0(struct Room *room)
{
    return Sub_08020D7C(Sub_08011720(room));
}

s32 Sub_08020DB0(struct Room *room)
{
    return Sub_08020D88(Sub_08011720(room));
}

void Sub_08020DC0(struct Room *room, struct SpriteObj *sprite)
{
    sprite->oam.bits.priority = Sub_08020D88(Sub_08011720(room));
}

s32 Sub_08020DE8(struct Room *room)
{
    return Sub_08020D94(Sub_08011720(room));
}

void Sub_08020DF8(struct Room *room, u32 priority0, u32 priority1, u32 priority2)
{
    struct Player *player = Sub_08011720(room);

    Sub_080214D8(player)->priority = priority0;
    Sub_080214E4(player)->priority = priority1;
    Sub_080214F0(player)->priority = priority2;
}

void Sub_08020E2C(struct Player *player, s32 paletteId)
{
    player->paletteId = paletteId;
}

s32 Sub_08020E38(struct Player *player)
{
    return player->paletteId;
}

s32 Sub_08020E44(struct Room *room)
{
    return Sub_08020E38(Sub_08011720(room));
}

// Loads the player palettes
void Sub_08020E54(s32 paletteId)
{
    const struct PlayerPalette *palette = &gPlayerPalettes[paletteId];
    s32 variant = Sub_0800B468(GameState_Get());

    if (palette->common != NULL)
        Sub_08019D60(palette->common, 0x110, 32);
    if (palette->variants != NULL)
        Sub_08019D60(palette->variants[variant], 0x100, 32);
}

const void *Sub_08020E9C(s32 paletteId, s32 isCommon)
{
    const struct PlayerPalette *palette = &gPlayerPalettes[paletteId];

    if (isCommon == TRUE)
        return palette->common;
    return palette->variants[Sub_0800B468(GameState_Get())];
}

void Sub_08020ECC(void)
{
    Sub_08020E54(Sub_08020E38(Sub_08011720(GameState_Get())));
}

void Sub_08020EE4(struct Player *player)
{
    s32 paletteId = Sub_08011AC4(player);

    paletteId = gUnk_0823E1F0[paletteId];
    Sub_08020E2C(player, paletteId);
}

void Sub_08020F08(struct Player *player)
{
    Sub_08020EE4(player);
    Sub_08020E54(Sub_08020E38(player));
    memset(player->unk39C, 0, sizeof(player->unk39C));
}

void Sub_08020F30(struct Player *player, s32 paletteId)
{
    Sub_08020E2C(player, paletteId);
    Sub_08020E54(paletteId);
}

void Sub_08020F44(struct Player *player)
{
    Sub_08020EE4(player);
    Sub_08020E54(Sub_08020E38(player));
}

u8 Sub_08020F5C(s8 index)
{
    return gUnk_0823E1FC[index];
}

u8 Sub_08020F6C(s8 index)
{
    return gUnk_0823E200[index];
}

u8 Sub_08020F7C(s8 index)
{
    return gUnk_0823E204[index];
}

u8 Sub_08020F8C(s8 index)
{
    return gUnk_0823E208[index];
}

u8 Sub_08020F9C(s8 index)
{
    return gUnk_0823E210[index];
}

u8 Sub_08020FAC(s8 index)
{
    return gUnk_0823E218[index];
}

u32 Sub_08020FBC(s32 row, s32 column)
{
    return gUnk_0823E230[row][column];
}

u8 Sub_08020FD0(s8 direction, s8 facing, u8 *outFacing)
{
    if (direction == -1)
        direction = facing;
    if (direction == 0)
    {
        *outFacing = facing;
        if (facing == 2)
            return 18;
        return 19;
    }
    if (direction == 1)
    {
        *outFacing = facing;
        if (facing == 2)
            return 30;
        return 31;
    }
    direction -= 2;
    *outFacing = gUnk_0823E220[direction][0];
    return gUnk_0823E220[direction][1];
}

u8 Sub_08021030(s8 index)
{
    return gUnk_0823E290[index];
}

u8 Sub_08021040(s8 index)
{
    return gUnk_0823E294[index];
}

u8 Sub_08021050(struct Room *room, s8 index)
{
    if (Sub_0802FE7C(room) <= 2)
        return Sub_08021030(index);
    return Sub_08021040(index);
}

u8 Sub_0802107C(s8 direction, s8 facing, u8 *outFacing)
{
    if (direction == -1)
        direction = facing;
    if (direction == 0)
    {
        *outFacing = facing;
        if (facing == 2)
            return 18;
        return 19;
    }
    if (direction == 1)
    {
        *outFacing = facing;
        if (facing == 2)
            return 20;
        return 21;
    }
    direction -= 2;
    *outFacing = gUnk_0823E298[direction][0];
    return gUnk_0823E298[direction][1];
}

u32 Sub_080210DC(s32 row, s32 column)
{
    if (row == 4)
        row = 2;
    else if (row == 5)
        row = 3;
    if (column > 3)
        column = 0;
    return gUnk_0823E2A4[row][column];
}

u8 Sub_08021108(s8 index)
{
    return gUnk_0823E2E4[index];
}

u8 Sub_08021118(s8 index)
{
    return gUnk_0823E2E8[index];
}

u8 Sub_08021128(s8 index)
{
    return gUnk_0823E2EC[index];
}

u8 Sub_08021138(u8 arg0, s16 arg1, s8 index)
{
    u8 kind = Sub_0803235C(arg0, arg1);

    if (kind == 0)
        return Sub_08021108(index);
    if (kind == 1)
        return Sub_08021118(index);
    return Sub_08021128(index);
}

u8 Sub_08021180(s16 index)
{
    const u8 table[] = {56, 57, 58};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_080211AC(s16 index)
{
    const u8 table[] = {59, 60, 61};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_080211D8(s16 index)
{
    const u8 table[] = {62, 63, 64};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_08021204(s16 index)
{
    const u8 table[] = {65, 66, 67};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_08021230(s16 index)
{
    const u8 table[] = {68, 69, 70};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_0802125C(s16 index)
{
    const u8 table[] = {168, 169, 170};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_08021288(s16 index)
{
    const u8 table[] = {71, 72, 73};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_080212B4(s16 index)
{
    const u8 table[] = {171, 172, 173};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_080212E0(s16 index)
{
    const u8 table[] = {74, 75, 76};

    if (index == 3)
        index = 0;
    return table[index];
}

u8 Sub_0802130C(s16 index)
{
    const u8 table[] = {77, 78, 79};

    if (index == 3)
        index = 0;
    return table[index];
}

s32 Sub_08021338(s32 facing, s32 direction)
{
    if (direction == 2 || direction == 4)
        return 0;
    if (direction == 3 || direction == 7)
        return 1;
    if (direction == 0)
    {
        if (facing == 2)
            return 2;
        return 3;
    }
    if (facing == 2)
        return 4;
    return 5;
}

s32 Sub_08021370(s32 index)
{
    const s32 table[] = {32, 34};

    return table[index];
}

s32 Sub_0802138C(s32 index)
{
    const s32 table[] = {33, 35};

    return table[index];
}

u32 Sub_080213A8(s32 index)
{
    return gUnk_0823E320[index];
}

u32 Sub_080213B8(s32 index)
{
    return gUnk_0823E340[index];
}

u8 Sub_080213C8(struct Player *player)
{
    return player->unk210;
}

u8 Sub_080213D4(struct Room *room)
{
    return Sub_080213C8(Sub_08011720(room));
}

u8 Sub_080213E8(struct Player *player)
{
    return player->unk214;
}

void Sub_080213F4(struct Player *player, s32 anim)
{
    player->unk210 = 0;
    player->anim = anim;
}

void Sub_0802140C(struct Room *room, s32 anim)
{
    Sub_080213F4(Sub_08011720(room), anim);
}

s32 Sub_08021420(struct Room *room)
{
    return Sub_08031120(Sub_08011720(room));
}

u32 Sub_08021430(struct Player *player, u32 mask)
{
    return Sub_08031138(player->prevAnim)->flags & mask;
}

void Sub_0802144C(struct Player *player, u32 value)
{
    player->unk21C = value;
}

void Sub_08021458(struct Room *room, u32 value)
{
    Sub_0802144C(Sub_08011720(room), value);
}

void Sub_0802146C(struct Player *player, s32 arg1, s32 arg2)
{
    player->unk230 = arg1;
    player->unk234 = arg2;
}

void Sub_08021488(struct Room *room, s32 arg1, s32 arg2)
{
    Sub_0802146C(Sub_08011720(room), arg1, arg2);
}

s32 Sub_080214A0(struct Player *player)
{
    if (player->unk230 == 3)
        return Sub_080177BC(player);
    return player->unk230;
}

s32 Sub_080214BC(struct Player *player)
{
    if (player->unk234 == 2)
        return Sub_0801758C(player);
    return player->unk234;
}

struct SpriteObj *Sub_080214D8(struct Player *player)
{
    return player->sprites[0];
}

struct SpriteObj *Sub_080214E4(struct Player *player)
{
    return player->sprites[1];
}

struct SpriteObj *Sub_080214F0(struct Player *player)
{
    return player->sprites[2];
}

void Sub_080214FC(struct Player *player, u32 index, u32 delay)
{
    SpriteAnim_Start(player->sprites[0], index, delay);
}

void Sub_08021518(struct Player *player, s32 x, s32 y)
{
    struct SpriteObj *sprite = Sub_080214D8(player);

    sprite->x = x;
    sprite->y = y;
}

void Sub_0802152C(struct Player *player, u32 hidden)
{
    Sub_080214D8(player)->hidden = hidden;
}

void Sub_0802153C(struct Player *player, u32 affineMode)
{
    player->sprites[0]->oam.bits.affineMode = (u8)affineMode;
}

void Sub_0802155C(struct Player *player)
{
    player->sprites[0]->oam.bits.affineMode = 3;
    player->sprites[0]->oam.bits.matrixNum = 0;
}

void Sub_08021580(void)
{
    SpriteMatrix_Reserve(0);
}

void Sub_0802158C(void)
{
    SpriteMatrix_Free(0);
}

void Sub_08021598(struct Player *player, u32 flags)
{
    player->hideFlags = flags;
}

void Sub_080215A4(struct Player *player, u32 flags)
{
    player->hideFlags |= flags;
}

void Sub_080215B4(struct Player *player, u32 flags)
{
    player->hideFlags &= ~flags;
}

void Sub_080215C4(struct Player *player, u32 flags)
{
    player->hideFlags ^= flags;
}

u32 Sub_080215D4(struct Player *player, u32 flags)
{
    return player->hideFlags & flags;
}

void Sub_080215E0(struct Player *player, s32 priority)
{
    player->spritePriorities[0] = priority;
    player->spritePriorities[1] = priority;
    player->spritePriorities[2] = priority;
}

void Sub_080215FC(struct Room *room, s32 priority)
{
    Sub_080215E0(Sub_08011720(room), priority);
}

void Sub_08021610(struct Player *player)
{
    Sub_080216A0(player);
    Sub_08021758(player);
    Sub_08021810(player);
    Sub_08021A78(player);
    Sub_08021B5C(player);
}

void Sub_08021638(struct Player *player)
{
    Sub_080216E0(player);
    Sub_08021798(player);
    Sub_08021850(player);
    Sub_08021AB4();
    Sub_08021954();
}

// Saves and frees the sprites (Sub_08021680 brings them back)
void Sub_0802165C(struct Player *player)
{
    Sub_080216FC(player);
    Sub_080217B4(player);
    Sub_08021874(player);
    Sub_080219E4(player);
    Sub_08021AB4();
}

void Sub_08021680(struct Player *player)
{
    Sub_08021728(player);
    Sub_080217E0(player);
    Sub_080218A0(player);
    Sub_08021A24(player);
}

void Sub_080216A0(struct Player *player)
{
    struct SpriteObj *sprite = CREATE_SPRITE(&gUnk_0827B0F4, 0, 0, 130);

    ALLOC_TILES(sprite, gUnk_0827B0F8, 16, 0, PLAYER_TILE_COUNT);
    sprite->useCamera = TRUE;
    player->sprites[0] = sprite;
}

void Sub_080216E0(struct Player *player)
{
    CLEAR_SPRITE(player->sprites[0]);
    player->sprites[0] = NULL;
}

void Sub_080216FC(struct Player *player)
{
    player->savedSprites[0] = *player->sprites[0];
    Sub_080216E0(player);
}

void Sub_08021728(struct Player *player)
{
    Sub_080216A0(player);
    Sub_080218D0(player->sprites[0], &player->savedSprites[0], player->unk294[0], player->unk2A0[0]);
}

void Sub_08021758(struct Player *player)
{
    struct SpriteObj *sprite = CREATE_SPRITE(&gUnk_0827B680, 0, 0, 129);

    ALLOC_TILES(sprite, gUnk_0827B684, 16, 0, PLAYER_TILE_COUNT);
    sprite->useCamera = TRUE;
    player->sprites[1] = sprite;
}

void Sub_08021798(struct Player *player)
{
    CLEAR_SPRITE(player->sprites[1]);
    player->sprites[1] = NULL;
}

void Sub_080217B4(struct Player *player)
{
    player->savedSprites[1] = *player->sprites[1];
    Sub_08021798(player);
}

void Sub_080217E0(struct Player *player)
{
    Sub_08021758(player);
    Sub_080218D0(player->sprites[1], &player->savedSprites[1], player->unk294[1], player->unk2A0[1]);
}

void Sub_08021810(struct Player *player)
{
    struct SpriteObj *sprite = CREATE_SPRITE(&gUnk_0827BA9C, 0, 0, 128);

    ALLOC_TILES(sprite, gUnk_0827BAA0, 16, 0, PLAYER_TILE_COUNT);
    sprite->useCamera = TRUE;
    player->sprites[2] = sprite;
}

void Sub_08021850(struct Player *player)
{
    struct SpriteObj *sprite = player->sprites[2];

    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    CLEAR_SPRITE(sprite);
    player->sprites[2] = NULL;
}

void Sub_08021874(struct Player *player)
{
    player->savedSprites[2] = *player->sprites[2];
    Sub_08021850(player);
}

void Sub_080218A0(struct Player *player)
{
    Sub_08021810(player);
    Sub_080218D0(player->sprites[2], &player->savedSprites[2], player->unk294[2], player->unk2A0[2]);
}

void Sub_080218D0(struct SpriteObj *sprite, const struct SpriteObj *saved, u32 arg2, u32 arg3)
{
    u8 id = sprite->id;
    u16 tileNum = sprite->tileNum;
    u16 tileCount = sprite->tileCount;
    const struct SpriteFrameTiles *tiles = sprite->tiles;

    *sprite = *saved;
    sprite->id = id;
    sprite->tileNum = tileNum;
    sprite->tileCount = tileCount;
    sprite->tiles = tiles;
    Sub_08030EE0(sprite, arg2, arg3);
    *SPRITE_POSITIONS(sprite) = *SPRITE_POSITIONS(saved);
}

void Sub_0802193C(struct Player *player)
{
    SpriteMatrix_Reserve(0);
    SpriteMatrix_Reserve(1);
    SpriteMatrix_Reserve(2);
}

void Sub_08021954(void)
{
    SpriteMatrix_Free(0);
    SpriteMatrix_Free(1);
    SpriteMatrix_Free(2);
}

void Sub_0802196C(s32 index)
{
    const struct ObjAffineSrcData *src = &gUnk_08398160[index];

    SpriteAffine_SetSrc(1, src);
    SpriteAffine_SetSrc(2, src);
}

void Sub_08021990(s32 angle)
{
    u16 rotation = angle;

    SpriteAffine_GetSrcPtr(0)->rotation = rotation;
    SpriteAffine_GetSrcPtr(1)->rotation = rotation;
    SpriteAffine_GetSrcPtr(2)->rotation = rotation;
}

void Sub_080219B8(void)
{
    SpriteAffine_ApplyInverse(0);
    SpriteAffine_ApplyInverse(1);
    SpriteAffine_ApplyInverse(2);
}

void Sub_080219D0(u8 angle)
{
    Sub_08021990(angle << 8);
    Sub_080219B8();
}

void Sub_080219E4(struct Player *player)
{
    SpriteAffine_SaveState(0, &player->savedAffine[0]);
    SpriteAffine_SaveState(1, &player->savedAffine[1]);
    SpriteAffine_SaveState(2, &player->savedAffine[2]);
    SpriteMatrix_Free(0);
    SpriteMatrix_Free(1);
    SpriteMatrix_Free(2);
}

void Sub_08021A24(struct Player *player)
{
    SpriteMatrix_Reserve(0);
    SpriteMatrix_Reserve(1);
    SpriteMatrix_Reserve(2);
    SpriteAffine_RestoreState(0, &player->savedAffine[0]);
    SpriteAffine_RestoreState(1, &player->savedAffine[1]);
    SpriteAffine_RestoreState(2, &player->savedAffine[2]);
    SpriteAffine_ApplyInverse(0);
    SpriteAffine_ApplyInverse(1);
    SpriteAffine_ApplyInverse(2);
}

void Sub_08021A78(struct Player *player)
{
    SpriteAnim_Start(player->sprites[0], 0, 0);
    SpriteAnim_Start(player->sprites[1], 0, 0);
    SpriteAnim_Start(player->sprites[2], 0, 0);
}

void Sub_08021AB4(void)
{
    Sub_080066B8(0, PLAYER_TILE_COUNT);
}

void Sub_08021AC4(struct Player *player, u32 arg1, u32 arg2)
{
    player->unk294[0] = arg1;
    player->unk2A0[0] = arg2;
}

void Sub_08021AE0(struct Player *player, u32 arg1, u32 arg2)
{
    player->unk294[1] = arg1;
    player->unk2A0[1] = arg2;
}

void Sub_08021AFC(struct Player *player, u32 arg1, u32 arg2)
{
    player->unk294[2] = arg1;
    player->unk2A0[2] = arg2;
}

void Sub_08021B18(struct Player *player, s32 index)
{
    player->sprites[0]->priority = gUnk_0823E360[index][0];
    player->sprites[1]->priority = gUnk_0823E360[index][1];
    player->sprites[2]->priority = gUnk_0823E360[index][2];
}

void Sub_08021B5C(struct Player *player)
{
    Sub_08021B18(player, Sub_08011AC4(player));
}

void Sub_08021B74(struct Room *room)
{
    Sub_08021B5C(Sub_08011720(room));
}

void Sub_08021B84(struct Room *room, s32 index)
{
    Sub_08021B18(Sub_08011720(room), index);
}
