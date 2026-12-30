#include "player_move.h"

void *memset(void *dest, int value, unsigned long size);
struct Enemy *Sub_0801AE98(void);                                                   // All enemies
s32 Sub_0801AEA4(void);                                                             // and their count
bool32 Sub_0800D0E0(struct Room *room, s32 top, const struct MapRect *rect);
bool32 Sub_0800D20C(struct Room *room, const struct MapRect *rect);
s16 Sub_0800F810(s16 x);                                                            // Clamp to the map
s16 Sub_0800F840(s16 y);
bool32 Sub_0800FDFC(struct Room *room, struct MapRect *out);                        // Camera limits
struct Player *Sub_08011720(struct Room *room);
void Sub_08011824(struct Player *player, struct FixedVec *out);                     // Get fixedPos
void Sub_08011834(struct Player *player, struct MapOffset *out);                    // Get pos
void Sub_08011840(struct Player *player, struct MapOffset *out);                    // Get prevPos
s32 Sub_080118A4(struct Player *player);                                            // Get state
s32 Sub_080118FC(struct Player *player);
s32 Sub_08011950(struct Player *player);
s32 Sub_08011964(struct Player *player);
s32 Sub_080119C8(struct Player *player);
s32 Sub_080119D4(struct Player *player);
u16 Sub_080119F0(struct Player *player, u16 keys);                                  // Pressed keys
u16 Sub_08011A04(struct Player *player, u16 keys);                                  // Held keys
void Sub_08011A38(struct Player *player, u32 flags);
u32 Sub_08011A48(struct Player *player, u32 flags);
void Sub_08011A64(struct Player *player, u32 flags);                                // moveFlags
void Sub_08011A74(struct Player *player, u32 flags);
u32 Sub_08011A78(struct Player *player);
u32 Sub_08011A7C(struct Player *player, u32 flags);
u32 Sub_08011AC4(struct Player *player);
s32 Sub_08012C98(s16 dx, s16 dy);                                                   // Direction of a vector
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);              // Overlap
bool32 Sub_080135E8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014E20(struct Room *room, s16 x, s16 y);                                  // GROUND_* at a pixel
s16 Sub_08015010(struct Room *room, u16 x, u16 y);
u32 Sub_080154F4(struct Room *room, const struct MapRect *rect, const struct FixedVec *pos, struct FixedVec *delta);
u32 Sub_080156E8(struct Room *room, const struct MapRect *rect, const struct FixedVec *pos, struct FixedVec *delta);
u32 Sub_080159B4(struct Room *room, const struct MapRect *rect, const struct FixedVec *pos, struct FixedVec *delta);
s32 Sub_08017E54(struct Player *player);
struct Enemy *Sub_0802479C(const struct MapRect *rect, const struct MapOffset *pos, const struct MapOffset *prevPos, s32 *kind);
bool32 Sub_08024C20(const struct MapRect *rect, const struct MapOffset *pos, const struct MapOffset *prevPos, struct FixedVec *out, struct PlatformRider *rider);
void Sub_08024D6C(struct Enemy **enemy, struct FixedVec *out);
void Sub_080560B0(struct PlatformRider *rider, struct Room *room, struct Player *player);
struct Player *Sub_080560D0(struct PlatformRider *rider);
struct Enemy *Sub_080560D8(struct PlatformRider *rider);
void Sub_080560EC(struct PlatformRider *rider, struct Enemy *enemy, u32 kind);
void Sub_080560F4(struct PlatformRider *rider, u32 (*func)(struct PlatformRider *rider, struct FixedVec *delta));
void Sub_0805610C(struct PlatformRider *rider, bool32 (*func)(struct PlatformRider *rider));
void Sub_08056130(struct PlatformRider *rider, void (*func)(struct PlatformRider *rider, struct MapRect *body, struct MapOffset *pos, struct MapOffset *prevPos));
void Sub_0805614C(struct PlatformRider *rider, void (*func)(struct PlatformRider *rider, struct Enemy *enemy, u32 kind));
void Sub_08056150(struct PlatformRider *rider, struct Enemy *enemy, u32 kind, const struct MapRect *body);
void Sub_0806D550(struct Player *player, u32 arg1, struct Unk0806D550 *arg2);
u32 Sub_0806D5CC(struct Player *player);

#define GROUND_NONE            0
#define GROUND_SOLID           1
#define GROUND_SLOPE_DOWN      2
#define GROUND_SLOPE_UP        3
#define GROUND_PLATFORM        4

#define RIDER(player) ((struct PlatformRider *)(player)->rider)

#define OFFSET_RECT(rect, dx, dy) \
{                                 \
    (rect)->left += dx;           \
    (rect)->right += dx;          \
    (rect)->top += dy;            \
    (rect)->bottom += dy;         \
}

// Makes the pixel position follow fixedPos
#define SYNC_POS(player)                                \
{                                                       \
    (player)->prevPos = (player)->pos;                  \
    (player)->pos.x = (player)->fixedPos.x.h.pixel;     \
    (player)->pos.y = (player)->fixedPos.y.h.pixel;     \
}

void Sub_0802E3AC(struct Player *player, s16 x, s16 y, s8 facing)
{
    struct PlatformRider *rider;
    u32 kind;

    memset(&player->flags, 0, 0x1B8);
    player->pos.x = x;
    player->pos.y = y;
    player->prevPos.x = x;
    player->prevPos.y = y;
    player->fixedPos.x.h.pixel = x;
    player->fixedPos.y.h.pixel = y;
    player->facing = facing;

    rider = Sub_080305B8(player);
    Sub_080560B0(rider, player->room, player);
    Sub_080560F4(rider, Sub_0802FC10);
    Sub_0805610C(rider, Sub_0802FC5C);
    Sub_08056130(rider, Sub_0802FC7C);
    Sub_0805614C(rider, Sub_0802FCBC);

    kind = Sub_08011AC4(player);
    if (kind == 1)
        Sub_0802FF2C(player, 21, 0);
    else if (kind == 2)
        Sub_0802FF2C(player, 38, 0);
    if (player->room->unkF3 == 1)
        Sub_08011A38(player, 1);
}

void Sub_0802E478(struct Player *player)
{
    Sub_0802E494(player);
    Sub_0802E498(player);
    Sub_0802FCEC(player);
}

void Sub_0802E494(struct Player *player)
{
}

void Sub_0802E498(struct Player *player)
{
    while (Sub_0802FD44(player)->update(player) == 1)
        ;
}

// Runs the current step of a state; 1 means run the next one right away
bool32 Sub_0802E4B8(struct Player *player, const PlayerStateFunc *steps)
{
    while (TRUE)
    {
        u8 result = steps[player->step](player);

        if (result == 2)
            return TRUE;
        if (result != 1)
            return FALSE;
    }
}

void Sub_0802E4E4(struct Player *player, const struct MapOffset *pos, struct MapRect *out, s32 facing, s32 index)
{
    const struct MapRect *rect = gPlayerBodyRects[facing];

    rect += index;
    out->left = pos->x + rect->left;
    out->right = pos->x + rect->right;
    out->top = pos->y + rect->top;
    out->bottom = pos->y + rect->bottom;
}

void Sub_0802E520(struct Player *player, const struct MapOffset *pos, struct MapRect *out)
{
    s32 facing;

    if (Sub_08011A48(player, 1))
        facing = 7;
    else
        facing = Sub_08011964(player);
    Sub_0802E4E4(player, pos, out, facing, Sub_08011950(player));
}

void Sub_0802E55C(struct Player *player, struct MapRect *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E520(player, &pos, out);
}

void Sub_0802E57C(struct Room *room, struct MapRect *out)
{
    Sub_0802E55C(Sub_08011720(room), out);
}

void Sub_0802E590(struct Room *room, struct MapRect *out, s32 index)
{
    struct Player *player = Sub_08011720(room);
    struct MapOffset pos;
    s32 facing;

    Sub_08011834(player, &pos);
    if (Sub_08011A48(player, 1))
        facing = 7;
    else
        facing = Sub_08011964(player);
    Sub_0802E4E4(player, &pos, out, facing, index);
}

void Sub_0802E5D0(const struct MapOffset *pos, const struct MapRect *rect, struct MapRect *out)
{
    u16 x = pos->x;
    u16 y;

    out->left = x + rect->left;
    out->right = x + rect->right;
    y = pos->y;
    out->top = y + rect->top;
    out->bottom = y + rect->bottom;
}

void Sub_0802E5F4(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824CF5C[index], out);
}

void Sub_0802E610(struct Player *player, s32 index, struct MapRect *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E5F4(index, &pos, out);
}

void Sub_0802E630(s32 index, const struct MapOffset *pos, struct ProbeLine *out)
{
    const struct ProbeLine *line = &gUnk_0824CF8C[index];

    out->x0 = pos->x + line->x0;
    out->y0 = pos->y + line->y0;
    out->x1 = pos->x + line->x1;
    out->y1 = pos->y + line->y1;
}

void Sub_0802E664(struct Player *player, struct ProbeLine *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E630(Sub_080119D4(player), &pos, out);
}

void Sub_0802E688(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824CFEC[index], out);
}

void Sub_0802E6A4(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824D0A4[index], out);
}

void Sub_0802E6C0(struct Player *player, s32 index, u32 kind, struct MapRect *out)
{
    struct SpriteObj *sprite = player->sprites[2];
    s16 x = sprite->x + sprite->offsetX - player->spriteOffsets[2].center.x;
    s16 y = sprite->y + sprite->offsetY - player->spriteOffsets[2].center.y;
    const struct MapRect *rect;

    if (kind == 2)
        rect = &gUnk_0824D04C[index];
    else
        rect = &gUnk_0824D01C[index];
    out->top = y + rect->top;
    out->bottom = y + rect->bottom;
    out->left = x + rect->left;
    out->right = x + rect->right;
}

void Sub_0802E738(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824D074[index], out);
}

void Sub_0802E754(struct Player *player, struct MapRect *out)
{
    s32 index = Sub_080118FC(player);
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E6A4(index, &pos, out);
}

void Sub_0802E77C(struct Player *player, struct MapRect *out)
{
    s32 index = Sub_080118FC(player);
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E738(index, &pos, out);
}

void Sub_0802E7A4(struct Player *player, s32 index, struct MapRect *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E738(index, &pos, out);
}

// Position of the drill's tip
void Sub_0802E7C4(struct Room *room, struct MapOffset *out)
{
    struct Player *player = Sub_08011720(room);
    u32 index = Sub_080118FC(player);
    u32 kind = Sub_08011AC4(player);
    struct MapRect rect;

    Sub_0802E6C0(player, index, kind, &rect);
    if (kind == 2)
    {
        switch (index)
        {
        case 0:
            out->x = ((rect.right - rect.left) >> 1) + rect.left;
            out->y = rect.top;
            break;
        case 1:
        case 2:
            out->x = rect.left;
            out->y = rect.top;
            break;
        case 3:
        case 4:
        default:
            out->x = rect.right;
            out->y = rect.top;
            break;
        }
    }
    else
    {
        switch (index)
        {
        case 0:
            out->x = ((rect.right - rect.left) >> 1) + rect.left;
            out->y = rect.top;
            break;
        case 1:
            out->x = ((rect.right - rect.left) >> 1) + rect.left;
            out->y = rect.bottom;
            break;
        case 2:
            out->x = rect.left;
            out->y = ((rect.bottom - rect.top) >> 1) + rect.top;
            break;
        case 4:
            out->x = rect.left;
            out->y = ((rect.bottom - rect.top) >> 1) + rect.top;
            break;
        case 3:
        case 5:
            out->x = rect.right;
            out->y = ((rect.bottom - rect.top) >> 1) + rect.top;
            break;
        }
    }
}

void Sub_0802E8D0(const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824D0D4, out);
}

void Sub_0802E8E4(struct Player *player, struct MapRect *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0802E8D0(&pos, out);
}

void Sub_0802E900(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824D0DC[index], out);
}

void Sub_0802E91C(s32 index, const struct MapOffset *pos, struct MapRect *out)
{
    Sub_0802E5D0(pos, &gUnk_0824D10C[index], out);
}

// Limits delta by the blocks, following slopes
u32 Sub_0802E938(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body)
{
    struct FixedVec newPos = *pos;
    u32 result;
    u32 hitX;

    if (Sub_08011A7C(player, MOVE_FLAG_GHOST))
        return Sub_0802E9C8(player, delta, pos, body);

    result = Sub_080154F4(player->room, body, &newPos, delta);
    hitX = result & MOVE_HIT_X;
    newPos.x.raw += delta->x.raw;
    if (!Sub_080560D8(RIDER(player)) && !Sub_08011A7C(player, MOVE_FLAG_GHOST) && (result & 2))
    {
        delta->y.h.frac = 0;
        delta->y.h.pixel = Sub_08015010(player->room, newPos.x.h.pixel, newPos.y.h.pixel);
    }
    return hitX;
}

// Limits delta by the blocks: tries x and y together, then each alone
u32 Sub_0802E9C8(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body)
{
    struct FixedVec both;
    struct FixedVec single;
    u32 result;

    both.x = delta->x;
    both.y = delta->y;
    result = Sub_080156E8(player->room, body, pos, &both);
    if (result == 0)
    {
        delta->x = both.x;
        delta->y = both.y;
        return 0;
    }

    single.x = both.x;
    single.y = delta->y;
    result = Sub_080156E8(player->room, body, pos, &single);
    if (result == 0)
    {
        delta->x = single.x;
        delta->y = single.y;
        return MOVE_HIT_X;
    }

    single.x = delta->x;
    single.y = both.y;
    result = Sub_080156E8(player->room, body, pos, &single);
    delta->x = single.x;
    delta->y = single.y;
    if (result == 0)
        return MOVE_HIT_Y;
    return MOVE_HIT_X | MOVE_HIT_Y;
}

// The same while falling, where landing on a slope counts as success
u32 Sub_0802EA58(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body)
{
    struct FixedVec first;
    struct FixedVec second;
    struct FixedVec both;
    u32 result;

    first.x = delta->x;
    first.y = delta->y;
    result = Sub_080159B4(player->room, body, pos, &first);
    if (result == 0)
    {
        delta->x = first.x;
        delta->y = first.y;
        return 0;
    }
    if (result == 2)
    {
        delta->x = first.x;
        delta->y = first.y;
        return MOVE_HIT_Y;
    }

    both = first;
    first.y = delta->y;
    result = Sub_080159B4(player->room, body, pos, &first);
    if (result == 0)
    {
        delta->x = first.x;
        delta->y = first.y;
        return MOVE_HIT_X;
    }
    if (result == 2)
    {
        delta->x = first.x;
        delta->y = first.y;
        return MOVE_HIT_Y;
    }

    second.x = delta->x;
    second.y = both.y;
    result = Sub_080159B4(player->room, body, pos, &second);
    if (result != 0)
    {
        if (result != 2)
        {
            delta->x = second.x;
            delta->y = first.y;
            return MOVE_HIT_X | MOVE_HIT_Y;
        }
        delta->x = second.x;
        delta->y = second.y;
        return MOVE_HIT_Y;
    }
    delta->x = second.x;
    delta->y = second.y;
    return MOVE_HIT_Y;
}

u32 Sub_0802EB14(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body)
{
    u32 result;
    u32 pushed;

    if (delta->y.raw < 0)
    {
        if (!Sub_08011A7C(player, MOVE_FLAG_KEEP_RIDE))
            Sub_08056150(Sub_080305B8(player), NULL, 0, NULL);
        return Sub_0802E9C8(player, delta, pos, body);
    }

    result = 0;
    pushed = Sub_0802ED74(player, body, delta);
    if (pushed == TRUE)
        result = MOVE_HIT_Y;

    if (delta->y.raw > 0)
    {
        result |= Sub_0802EA58(player, delta, pos, body);
        return result;
    }
    if (delta->y.raw < 0 || (pushed == TRUE && delta->y.raw == 0))
    {
        result |= Sub_0802E9C8(player, delta, pos, body);
        return result;
    }
    return Sub_0802E938(player, delta, pos, body);
}

// Moves along with the enemy the player stands on
bool32 Sub_0802EBAC(struct Player *player, const struct MapRect *body, const struct MapOffset *pos, const struct MapOffset *prevPos, struct FixedVec *delta)
{
    struct FixedVec push;
    struct PlatformRider *rider;

    if (Sub_08011A7C(player, MOVE_FLAG_NO_PUSH))
        return FALSE;

    push.x.raw = 0;
    push.y.raw = 0;
    rider = Sub_080305B8(player);
    if (!Sub_08024C20(body, pos, prevPos, &push, rider))
    {
        if (!Sub_08011A7C(player, MOVE_FLAG_KEEP_RIDE))
            Sub_08056150(rider, NULL, 0, NULL);
        return FALSE;
    }
    delta->x.raw += push.x.raw;
    delta->y.raw = push.y.raw;
    return TRUE;
}

// Movement of the enemy the player stands on
bool32 Sub_0802EC24(struct Player *player, const struct MapRect *body, const struct MapOffset *pos, const struct MapOffset *prevPos, struct FixedVec *out)
{
    struct Enemy *enemy;
    bool32 result;

    out->x.raw = 0;
    out->y.raw = 0;
    enemy = Sub_080560D8(Sub_080305B8(player));
    if (enemy != NULL)
    {
        Sub_08024D6C(&enemy, out);
        result = TRUE;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

bool32 Sub_0802EC54(struct Player *player, struct FixedVec *out)
{
    struct FixedVec fixedPos;
    struct MapOffset prevPos;
    struct MapRect body;
    struct MapOffset pos;

    Sub_08011824(player, &fixedPos);
    Sub_08011840(player, &prevPos);
    Sub_0802F86C(player, &fixedPos, &body);
    pos.x = fixedPos.x.h.pixel;
    pos.y = fixedPos.x.h.pixel;
    return Sub_0802EC24(player, &body, &pos, &prevPos, out);
}

// Would the player stand on an enemy if its body was at `body`?
bool32 Sub_0802ECC0(struct Player *player, const struct MapRect *body, s32 *kind)
{
    struct FixedVec delta;
    struct MapRect moved = *body;
    struct MapOffset pos;

    Sub_0802EC54(player, &delta);
    moved.left += delta.x.h.pixel;
    moved.right += delta.x.h.pixel;
    moved.top += delta.y.h.pixel;
    moved.bottom += delta.y.h.pixel;
    pos.x = ((moved.right - moved.left) >> 1) + moved.left;
    pos.y = moved.bottom;
    if (Sub_0802479C(&moved, &pos, &pos, kind) == NULL)
        return FALSE;
    return TRUE;
}

bool32 Sub_0802ED74(struct Player *player, const struct MapRect *body, struct FixedVec *delta)
{
    struct MapOffset pos;
    struct MapOffset prevPos;

    Sub_08011834(player, &pos);
    Sub_08011840(player, &prevPos);
    return Sub_0802EBAC(player, body, &pos, &prevPos, delta);
}

// Limits delta by the solid enemies in the way
u32 Sub_0802EDAC(struct Player *player, struct FixedVec *delta, const struct MapRect *body)
{
    struct MapRect swept;
    struct MapRect solid;
    struct MapOffset first;
    struct MapOffset second;
    struct Enemy *enemy;
    bool32 found;
    u32 result;
    bool32 hit;
    s32 count;
    s32 i;

    if (Sub_08011A7C(player, MOVE_FLAG_NO_ENEMIES))
        return 0;

    swept = *body;
    switch (Sub_08012C98(delta->x.h.pixel, delta->y.h.pixel))
    {
    case 0:
        swept.top += delta->y.h.pixel;
        break;
    case 1:
        swept.bottom += delta->y.h.pixel;
        break;
    case 2:
        swept.left += delta->x.h.pixel;
        break;
    case 3:
        swept.right += delta->x.h.pixel;
        break;
    case 4:
        swept.left += delta->x.h.pixel;
        swept.top += delta->y.h.pixel;
        break;
    case 5:
        swept.right += delta->x.h.pixel;
        swept.top += delta->y.h.pixel;
        break;
    case 6:
        swept.left += delta->x.h.pixel;
        swept.bottom += delta->y.h.pixel;
        break;
    case 7:
        swept.right += delta->x.h.pixel;
        swept.bottom += delta->y.h.pixel;
        break;
    }

    found = FALSE;
    result = 0;
    enemy = Sub_0801AE98();
    count = Sub_0801AEA4();
    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->room == NULL)
            continue;
        if (!(enemy->flags & ENEMY_FLAG_SOLID))
            continue;
        if (Sub_08012D78(body, &enemy->body) == TRUE)
            continue;
        if (!Sub_08012D78(&swept, &enemy->body))
            continue;

        if (!found)
        {
            solid = enemy->body;
            found = TRUE;
        }
        else
        {
            if (solid.left > enemy->body.left)
                solid.left = enemy->body.left;
            if (solid.right < enemy->body.right)
                solid.right = enemy->body.right;
            if (solid.top > enemy->body.top)
                solid.top = enemy->body.top;
            if (solid.bottom < enemy->body.bottom)
                solid.bottom = enemy->body.bottom;
        }
    }

    if (found)
    {
        first.x = delta->x.h.pixel;
        first.y = delta->y.h.pixel;
        hit = Sub_080135E8(body, &solid, &first.x, &first.y);
        if (hit)
        {
            second.x = first.x;
            second.y = delta->y.h.pixel;
            hit = Sub_080135E8(body, &solid, &second.x, &second.y);
            if (!hit)
            {
                delta->x.h.pixel = second.x;
                delta->x.h.frac = 0;
                result |= MOVE_HIT_X;
                asm(""); // FAKEMATCH: keeps this tail from being merged with the one below
            }
            else
            {
                second.x = delta->x.h.pixel;
                second.y = first.y;
                hit = Sub_080135E8(body, &solid, &second.x, &second.y);
                if (hit)
                {
                    delta->x.h.pixel = first.x;
                    delta->x.h.frac = 0;
                    delta->y.h.pixel = first.y;
                    delta->y.h.frac = 0;
                    result |= MOVE_HIT_X | MOVE_HIT_Y;
                }
                else
                {
                    delta->y.h.pixel = second.y;
                    delta->y.h.frac = 0;
                    result |= MOVE_HIT_Y;
                }
            }
        }
    }
    return result;
}

// Sub_0802EDAC for x alone, y alone and then both
u32 Sub_0802F0B0(struct Player *player, struct FixedVec *delta, const struct MapRect *body)
{
    struct FixedVec single;
    u32 result = 0;
    u32 hit;

    single.x = delta->x;
    single.y.raw = 0;
    hit = Sub_0802EDAC(player, &single, body);
    if (hit & MOVE_HIT_X)
    {
        result = MOVE_HIT_X;
        delta->x = single.x;
    }
    single.x.raw = 0;
    single.y = delta->y;
    hit = Sub_0802EDAC(player, &single, body);
    if (hit & MOVE_HIT_Y)
    {
        result |= MOVE_HIT_Y;
        delta->y = single.y;
    }
    result |= Sub_0802EDAC(player, delta, body);
    return result;
}

bool32 Sub_0802F114(struct Player *player, const struct MapRect *ignored, const struct MapRect *rect)
{
    struct Enemy *enemy = Sub_0801AE98();
    s32 count = Sub_0801AEA4();
    s32 i;

    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->room != NULL && enemy->flags & ENEMY_FLAG_SOLID)
        {
            if (Sub_08012D78(ignored, &enemy->body) == TRUE)
                return FALSE;
            if (Sub_08012D78(rect, &enemy->body) == TRUE)
                return TRUE;
        }
    }
    return FALSE;
}

bool32 Sub_0802F178(struct Player *player, const struct MapRect *rect)
{
    struct Enemy *enemy = Sub_0801AE98();
    s32 count = Sub_0801AEA4();
    s32 i;

    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->room != NULL && enemy->flags & ENEMY_FLAG_SOLID)
        {
            if (Sub_08012D78(rect, &enemy->body) == TRUE)
                return TRUE;
        }
    }
    return FALSE;
}

bool32 Sub_0802F1C0(struct Player *player, const struct MapRect *ignored, const struct MapRect *rect, struct MapRect *out)
{
    struct Enemy *enemy = Sub_0801AE98();
    s32 count = Sub_0801AEA4();
    s32 i;

    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->room != NULL && enemy->flags & ENEMY_FLAG_SOLID)
        {
            if (Sub_08012D78(ignored, &enemy->body) == TRUE)
                continue;
            if (Sub_08012D78(rect, &enemy->body) == TRUE)
            {
                *out = enemy->body;
                return TRUE;
            }
        }
    }
    return FALSE;
}

bool32 Sub_0802F234(struct Player *player, const struct MapRect *rect)
{
    struct Enemy *enemy = Sub_0801AE98();
    s32 count = Sub_0801AEA4();
    s32 i;

    for (i = 0; i < count; i++, enemy++)
    {
        if (enemy->room != NULL)
        {
            if (Sub_08012D78(rect, &enemy->body) == TRUE)
                return TRUE;
        }
    }
    return FALSE;
}

// Keeps the player inside of the camera limits
u32 Sub_0802F274(struct Player *player, struct FixedVec *delta, const struct MapRect *body)
{
    struct MapRect limits;
    struct MapRect moved;
    u32 result;

    if (!Sub_0800FDFC(player->room, &limits))
        return 0;

    result = 0;
    moved.left = body->left + delta->x.h.pixel;
    moved.right = body->right + delta->x.h.pixel;
    moved.top = body->top + delta->y.h.pixel;
    moved.bottom = body->bottom + delta->y.h.pixel;

    if (limits.left > moved.left)
    {
        delta->x.h.pixel -= moved.left - limits.left;
        delta->x.h.frac = 0;
        result |= MOVE_HIT_X;
    }
    else if (limits.right < moved.right)
    {
        delta->x.h.pixel -= moved.right - limits.right;
        delta->x.h.frac = 0;
        result |= MOVE_HIT_X;
    }

    if (limits.top > moved.top)
    {
        delta->y.h.pixel -= moved.top - limits.top;
        delta->y.h.frac = 0;
        result |= MOVE_HIT_Y;
    }
    else if (limits.bottom < moved.bottom)
    {
        delta->y.h.pixel -= moved.bottom - limits.bottom;
        delta->y.h.frac = 0;
        result |= MOVE_HIT_Y;
    }
    return result;
}

// Is there anything to stand on?
bool32 Sub_0802F398(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset prevPos;
    struct FixedVec fixedPos;
    struct MapRect body;
    struct FixedVec delta;
    s32 result;

    Sub_08011834(player, &pos);
    Sub_08011840(player, &prevPos);
    Sub_08011824(player, &fixedPos);
    Sub_0802F86C(player, &fixedPos, &body);
    Sub_0802EC54(player, &delta);
    pos.x += delta.x.h.pixel;
    pos.y += delta.y.h.pixel;
    OFFSET_RECT(&body, delta.x.h.pixel, delta.y.h.pixel);
    if (Sub_0802479C(&body, &pos, &prevPos, &result) == NULL)
    {
        body.bottom = body.top = body.bottom + 1;
        result = Sub_0800D0E0(player->room, body.bottom - 1, &body);
        if (result != TRUE)
        {
            body.top--;
            body.bottom--;
            fixedPos.x.raw = 0;
            fixedPos.y.raw = 0x10000;
            result = Sub_0802F0B0(player, &fixedPos, &body);
            if (!(result & MOVE_HIT_Y))
                return FALSE;
        }
    }
    return TRUE;
}

bool32 Sub_0802F478(struct Room *room)
{
    return Sub_0802F398(Sub_08011720(room));
}

// Is something solid in the space above the player's feet?
bool32 Sub_0802F488(struct Player *player)
{
    struct FixedVec pos;
    struct FixedVec delta;
    struct MapRect rect;
    struct MapRect body;

    Sub_08011824(player, &pos);
    Sub_0802EC54(player, &delta);
    pos.x.raw += delta.x.raw;
    pos.y.raw += delta.y.raw;
    Sub_0802F8A8(player, &pos, &rect);
    if (Sub_0802F4E8(player, &rect) == TRUE)
        return TRUE;
    Sub_0802F8C4(player, &body);
    return Sub_0802F114(player, &body, &rect);
}

bool32 Sub_0802F4E8(struct Player *player, const struct MapRect *rect)
{
    struct MapRect area;
    s32 x, y;

    if (!Sub_0800D20C(player->room, rect))
        return FALSE;

    area.left = Sub_0800F810(rect->left);
    area.right = Sub_0800F810(rect->right);
    area.top = Sub_0800F840(rect->top);
    area.bottom = Sub_0800F840(rect->bottom);
    for (x = area.left; x <= area.right; x += 16)
    {
        for (y = area.top; y <= area.bottom; y += 16)
        {
            u32 ground = Sub_08014E20(player->room, x, y);

            if (ground != GROUND_NONE && ground != GROUND_PLATFORM && ground != GROUND_SLOPE_UP && ground != GROUND_SLOPE_DOWN)
                return TRUE;
        }
    }
    return FALSE;
}

// Does rect touch a slope?
bool32 Sub_0802F5D0(struct Player *player, const struct MapRect *rect)
{
    struct MapRect area;
    s32 x, y;

    if (!Sub_0800D20C(player->room, rect))
        return FALSE;

    area.left = Sub_0800F810(rect->left);
    area.right = Sub_0800F810(rect->right);
    area.top = Sub_0800F840(rect->top);
    area.bottom = Sub_0800F840(rect->bottom);
    for (x = area.left; x <= area.right; x += 16)
    {
        for (y = area.top; y <= area.bottom; y += 16)
        {
            u32 ground = Sub_08014E20(player->room, x, y);

            if (ground == GROUND_SLOPE_DOWN || ground == GROUND_SLOPE_UP)
                return TRUE;
        }
    }
    return FALSE;
}

// Bit 0: rect touches flat ground, bit 1: rect touches a slope
u32 Sub_0802F6B0(struct Player *player, const struct MapRect *rect)
{
    struct MapRect area;
    s32 x, y;
    u32 result = 0;

    if (!Sub_0800D20C(player->room, rect))
        return 0;

    area.left = Sub_0800F810(rect->left);
    area.right = Sub_0800F810(rect->right);
    area.top = Sub_0800F840(rect->top);
    area.bottom = Sub_0800F840(rect->bottom);
    for (x = area.left; x <= area.right; x += 16)
    {
        for (y = area.top; y <= area.bottom; y += 16)
        {
            switch (Sub_08014E20(player->room, x, y))
            {
            case GROUND_NONE:
                break;
            case GROUND_SLOPE_DOWN:
                result |= 2;
                break;
            case GROUND_SLOPE_UP:
                result |= 2;
                break;
            case GROUND_SOLID:
            case GROUND_PLATFORM:
                result |= 1;
                break;
            }
        }
    }
    return result;
}

bool32 Sub_0802F7BC(struct Room *room)
{
    struct Player *player = Sub_08011720(room);
    struct MapRect rect;
    u32 ground;

    Sub_0802E610(player, Sub_080119D4(player), &rect);
    ground = Sub_0802F6B0(player, &rect);
    if (ground)
    {
        if (ground & 2)
        {
            if (!(ground & ~2))
                return TRUE;
        }
    }
    return FALSE;
}

u32 Sub_0802F804(struct Player *player)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    pos.y += 2;
    return Sub_08014E20(player->room, pos.x, pos.y);
}

void Sub_0802F830(struct Player *player, const struct FixedVec *pos, struct MapRect *out, s32 facing, s32 index)
{
    const struct MapRect *rect = gPlayerSolidRects[facing];

    rect += index;
    out->left = pos->x.h.pixel + rect->left;
    out->right = pos->x.h.pixel + rect->right;
    out->top = pos->y.h.pixel + rect->top;
    out->bottom = pos->y.h.pixel + rect->bottom;
}

void Sub_0802F86C(struct Player *player, const struct FixedVec *pos, struct MapRect *out)
{
    s32 facing;

    if (Sub_08011A48(player, 1))
        facing = 7;
    else
        facing = Sub_08011964(player);
    Sub_0802F830(player, pos, out, facing, Sub_08011950(player));
}

void Sub_0802F8A8(struct Player *player, const struct FixedVec *pos, struct MapRect *out)
{
    u16 y;

    out->left = pos->x.h.pixel - 7;
    out->right = pos->x.h.pixel + 6;
    y = pos->y.h.pixel;
    out->top = y - 23;
    out->bottom = y - 8;
}

void Sub_0802F8C4(struct Player *player, struct MapRect *out)
{
    struct FixedVec pos;

    Sub_08011824(player, &pos);
    Sub_0802F86C(player, &pos, out);
}

void Sub_0802F8E4(struct Room *room, struct MapRect *out)
{
    Sub_0802F8C4(Sub_08011720(room), out);
}

void Sub_0802F8F8(struct Room *room, struct MapRect *out, s32 index)
{
    struct Player *player = Sub_08011720(room);
    struct FixedVec pos;
    s32 facing;

    Sub_08011824(player, &pos);
    if (Sub_08011A48(player, 1))
        facing = 7;
    else
        facing = Sub_08011964(player);
    Sub_0802F830(player, &pos, out, facing, index);
}

// Limits delta by everything the player collides with
u32 Sub_0802F938(struct Player *player, struct FixedVec *delta)
{
    struct FixedVec pos;
    struct MapRect body;
    struct FixedVec whole;
    u32 result;
    u32 hit;

    Sub_08011824(player, &pos);
    Sub_0802F86C(player, &pos, &body);

    Sub_0802FA58(delta, &pos, &whole);
    result = Sub_0802F274(player, &whole, &body);
    if (result & MOVE_HIT_X)
        delta->x = whole.x;
    if (result & MOVE_HIT_Y)
        delta->y = whole.y;

    result |= Sub_0802EB14(player, delta, &pos, &body);

    Sub_0802FA58(delta, &pos, &whole);
    hit = Sub_0802F0B0(player, &whole, &body);
    if (hit & MOVE_HIT_X)
        delta->x = whole.x;
    if (hit & MOVE_HIT_Y)
        delta->y = whole.y;
    return result | hit;
}

u32 Sub_0802F9E4(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos)
{
    struct MapRect body;
    struct FixedVec whole;
    u32 result;
    u32 hit;

    Sub_0802F86C(player, pos, &body);
    result = Sub_0802EB14(player, delta, pos, &body);

    Sub_0802FA58(delta, pos, &whole);
    hit = Sub_0802F0B0(player, &whole, &body);
    hit |= Sub_0802F274(player, &whole, &body);
    if (hit & MOVE_HIT_X)
        delta->x = whole.x;
    if (hit & MOVE_HIT_Y)
        delta->y = whole.y;
    result |= hit;
    return result;
}

// Rounds delta up to a whole pixel when the fraction of pos carries over
void Sub_0802FA58(const struct FixedVec *delta, const struct FixedVec *pos, struct FixedVec *out)
{
    union Fixed sum;
    union Fixed whole;

    *out = *delta;

    sum.raw = delta->x.raw + pos->x.raw;
    whole.h.pixel = delta->x.h.pixel + pos->x.h.pixel;
    if (sum.h.pixel != whole.h.pixel)
    {
        out->x.h.pixel = sum.h.pixel - pos->x.h.pixel;
        out->x.h.frac = 0;
    }

    sum.raw = delta->y.raw + pos->y.raw;
    whole.h.pixel = delta->y.h.pixel + pos->y.h.pixel;
    if (sum.h.pixel != whole.h.pixel)
    {
        out->y.h.pixel = sum.h.pixel - pos->y.h.pixel;
        out->y.h.frac = 0;
    }
}

u32 Sub_0802FAB4(struct Player *player)
{
    u32 result;

    player->delta = player->speed;
    player->delta.x.raw += player->extraSpeed.x.raw;
    player->delta.y.raw += player->extraSpeed.y.raw;
    player->wantedDelta = player->delta;
    result = Sub_0802F938(player, &player->delta);
    Sub_0803031C(player);
    return result;
}

u32 Sub_0802FB14(struct Player *player, const struct FixedVec *delta)
{
    u32 result;

    player->delta = *delta;
    player->delta.x.raw += player->extraSpeed.x.raw;
    player->delta.y.raw += player->extraSpeed.y.raw;
    player->wantedDelta = player->delta;
    result = Sub_0802F938(player, &player->delta);
    Sub_0803031C(player);
    return result;
}

u32 Sub_0802FB6C(struct Room *room, s32 x, s32 y)
{
    struct FixedVec delta;
    struct FixedVec *vec = &delta;
    u32 result;

    delta.x.raw = x << 16;
    delta.y.raw = y << 16;
    result = Sub_0802F938(Sub_08011720(room), &delta);
    Sub_0803044C(room, vec->x.h.pixel, vec->y.h.pixel);
    return result;
}

void Sub_0802FBA0(struct Player *player, const struct FixedVec *speed)
{
    player->unk074 = 0;
    player->speed = *speed;
}

void Sub_0802FBB4(struct Room *room, const struct FixedVec *speed)
{
    Sub_0802FBA0(Sub_08011720(room), speed);
}

void Sub_0802FBC8(struct Room *room, struct FixedVec *out)
{
    *out = Sub_08011720(room)->speed;
}

s32 Sub_0802FBE4(const struct FixedVec *vec)
{
    s32 direction = PLAYER_DIR_NONE;

    if (vec->x.raw < 0)
        direction = 2;
    else if (vec->x.raw > 0)
        direction = 3;
    if (vec->y.raw < 0)
        direction = 0;
    else if (vec->y.raw > 0)
        direction = 1;
    return direction;
}

// Rider callback: move the player along with its platform
u32 Sub_0802FC10(struct PlatformRider *rider, struct FixedVec *delta)
{
    struct Player *player = Sub_080560D0(rider);
    u32 flags = Sub_08011A78(player);
    u32 result;

    Sub_08011A64(player, MOVE_FLAG_KEEP_RIDE | MOVE_FLAG_NO_PUSH);
    result = Sub_0802F938(player, delta);
    Sub_08011A74(player, flags);
    if (result == 0)
        return 0;
    if (delta->x.raw == 0 && delta->y.raw == 0)
        return 2;
    return 1;
}

bool32 Sub_0802FC5C(struct PlatformRider *rider)
{
    if (Sub_080560D8(RIDER(Sub_080560D0(rider))) != NULL)
        return FALSE;
    return TRUE;
}

void Sub_0802FC7C(struct PlatformRider *rider, struct MapRect *body, struct MapOffset *pos, struct MapOffset *prevPos)
{
    struct Player *player = Sub_080560D0(rider);
    struct FixedVec fixedPos;

    Sub_08011834(player, pos);
    Sub_08011840(player, prevPos);
    Sub_08011824(player, &fixedPos);
    Sub_0802F86C(player, &fixedPos, body);
}

void Sub_0802FCBC(struct PlatformRider *rider, struct Enemy *enemy, u32 kind)
{
    struct Player *player = Sub_080560D0(rider);

    if (kind == 2 || kind == 3)
        Sub_0802FF2C(player, 18, 0);
    Sub_080560EC(rider, enemy, kind);
}

void Sub_0802FCEC(struct Player *player)
{
    player->fixedPos.x.h.pixel += player->push.x.h.pixel;
    player->fixedPos.y.h.pixel += player->push.y.h.pixel;
    player->pos.x = player->fixedPos.x.h.pixel;
    player->pos.y = player->fixedPos.y.h.pixel;
}

void Sub_0802FD34(struct Room *room)
{
    Sub_0802FCEC(Sub_08011720(room));
}

const struct PlayerState *Sub_0802FD44(struct Player *player)
{
    return &gPlayerStates[player->state];
}

const struct PlayerState *Sub_0802FD58(s32 state)
{
    return &gPlayerStates[state];
}

void Sub_0802FD6C(struct Player *player)
{
    memset(player->unk0FC, 0, 0x20);
}

void Sub_0802FD7C(struct Player *player)
{
    memset(player->unk11C, 0, 0x20);
}

void *Sub_0802FD90(struct Player *player)
{
    return player->unk11C;
}

bool32 Sub_0802FD98(struct Player *player)
{
    if (player->speed.x.h.pixel != 0)
        return TRUE;
    return FALSE;
}

void Sub_0802FDB4(struct Player *player)
{
    if (player->speed.x.h.pixel > 0)
        player->speed.x.raw -= 0x8000;
    else if (player->speed.x.h.pixel < 0)
        player->speed.x.raw += 0x8000;
    if (player->speed.x.h.pixel == 0)
        player->speed.x.raw = 0;
}

void Sub_0802FE08(struct Player *player)
{
    if (player->speed.x.h.pixel > 0)
        player->speed.x.raw -= 0x10000;
    else if (player->speed.x.h.pixel < 0)
        player->speed.x.raw += 0x10000;
    if (player->speed.x.h.pixel == 0)
        player->speed.x.raw = 0;
}

// Gravity
void Sub_0802FE5C(struct Player *player)
{
    player->speed.y.raw += 0x8000;
    if (player->speed.y.raw > 0x80000)
        player->speed.y.raw = 0x80000;
}

s32 Sub_0802FE7C(struct Player *player)
{
    s16 speed = player->speed.x.h.pixel;

    if (speed < 0)
        speed = -speed;
    return speed;
}

s32 Sub_0802FE9C(struct Player *player)
{
    s32 speed = player->speed.x.raw;

    if (speed < 0)
        speed = -speed;
    return speed;
}

s32 Sub_0802FEB0(struct Player *player)
{
    s16 speed = player->speed.y.h.pixel;

    if (speed < 0)
        speed = -speed;
    return speed;
}

s32 Sub_0802FED0(struct Player *player)
{
    s32 speed = player->speed.y.raw;

    if (speed < 0)
        speed = -speed;
    return speed;
}

void Sub_0802FEE4(struct Player *player, s32 speed, s32 direction)
{
    if (direction == 2 && speed > 0)
        speed = -speed;
    player->speed.x.raw = 0;
    player->speed.x.h.pixel = speed;
}

bool32 Sub_0802FF0C(struct Player *player)
{
    if (player->unk074 == 0 && Sub_0802FE7C(player) <= 2)
        return FALSE;
    return TRUE;
}

void Sub_0802FF2C(struct Player *player, s32 state, s32 step)
{
    if (player->state != state)
    {
        PlayerExitFunc exit = Sub_0802FD44(player)->exit;

        if (exit != NULL)
            exit(player, &state);
    }
    player->prevState = player->state;
    player->state = state;
    player->step = step;
}

void Sub_0802FF64(struct Room *room, s32 state)
{
    Sub_0802FF2C(Sub_08011720(room), state, 0);
}

s32 Sub_0802FF7C(struct Player *player)
{
    s32 x = player->speed.x.raw;

    if (x < 0)
        return 2;
    if (x > 0)
        return 3;
    return PLAYER_DIR_NONE;
}

s32 Sub_0802FFA0(struct Player *player)
{
    s32 y = player->speed.y.raw;

    if (y < 0)
        return 0;
    if (y > 0)
        return 1;
    return PLAYER_DIR_NONE;
}

// Direction (0-7) the player is moving in
s32 Sub_0802FFC4(struct Player *player)
{
    s32 x = Sub_0802FF7C(player);
    s32 y = Sub_0802FFA0(player);

    if (y == PLAYER_DIR_NONE)
        return x;
    if (x == PLAYER_DIR_NONE)
        return y;
    if (y == 0)
        return x + 2;
    return x + 4;
}

s32 Sub_0802FFF4(struct Room *room)
{
    return Sub_0802FFC4(Sub_08011720(room));
}

s32 Sub_08030004(struct Player *player)
{
    s32 x = player->wantedDelta.x.raw;

    if (x < 0)
        return 2;
    if (x > 0)
        return 3;
    return PLAYER_DIR_NONE;
}

s32 Sub_08030028(struct Player *player)
{
    s32 y = player->wantedDelta.y.raw;

    if (y < 0)
        return 0;
    if (y > 0)
        return 1;
    return PLAYER_DIR_NONE;
}

s32 Sub_0803004C(struct Player *player)
{
    s32 x = Sub_08030004(player);
    s32 y = Sub_08030028(player);

    if (y == PLAYER_DIR_NONE)
        return x;
    if (x == PLAYER_DIR_NONE)
        return y;
    if (y == 0)
        return x + 2;
    return x + 4;
}

s32 Sub_0803007C(struct Room *room)
{
    return Sub_0803004C(Sub_08011720(room));
}

s32 Sub_0803008C(struct Player *player)
{
    s32 x = player->delta.x.raw;

    if (x < 0)
        return 2;
    if (x > 0)
        return 3;
    return PLAYER_DIR_NONE;
}

s32 Sub_080300B0(struct Player *player)
{
    s32 y = player->delta.y.raw;

    if (y < 0)
        return 0;
    if (y > 0)
        return 1;
    return PLAYER_DIR_NONE;
}

s32 Sub_080300D4(struct Player *player)
{
    s32 x = Sub_0803008C(player);
    s32 y = Sub_080300B0(player);

    if (y == PLAYER_DIR_NONE)
        return x;
    if (x == PLAYER_DIR_NONE)
        return y;
    if (y == 0)
        return x + 2;
    return x + 4;
}

s32 Sub_08030104(struct Room *room)
{
    return Sub_080300D4(Sub_08011720(room));
}

void Sub_08030114(struct Player *player, const struct MapOffset *pos)
{
    player->prevPos = player->pos;
    player->pos = *pos;
    player->fixedPos.x.raw = 0;
    player->fixedPos.x.h.pixel = pos->x;
    player->fixedPos.y.raw = 0;
    player->fixedPos.y.h.pixel = pos->y;
}

void Sub_08030154(struct Player *player)
{
    player->fixedPos.x.h.frac = 0;
    player->fixedPos.y.h.frac = 0;
}

void Sub_0803016C(struct Player *player)
{
    player->pos.x = player->fixedPos.x.h.pixel;
    player->pos.y = player->fixedPos.y.h.pixel;
}

void Sub_08030190(struct Room *room, s16 x, s16 y)
{
    struct Player *player = Sub_08011720(room);
    struct MapOffset pos;

    pos.x = x;
    pos.y = y;
    Sub_08030114(player, &pos);
}

void Sub_080301B8(struct Player *player, const struct FixedVec *pos)
{
    player->fixedPos = *pos;
    SYNC_POS(player);
}

void Sub_080301F4(struct Player *player)
{
    SYNC_POS(player);
}

void Sub_08030220(struct Player *player)
{
    player->fixedPos.x.raw += player->speed.x.raw;
    player->fixedPos.y.raw += player->speed.y.raw;
    SYNC_POS(player);
}

void Sub_08030274(struct Player *player, const struct FixedVec *delta)
{
    player->fixedPos.x.raw += delta->x.raw;
    player->fixedPos.y.raw += delta->y.raw;
    SYNC_POS(player);
}

void Sub_080302C0(struct Player *player, const struct MapOffset *delta)
{
    player->fixedPos.x.h.frac = 0;
    player->fixedPos.x.h.pixel += delta->x;
    player->fixedPos.y.h.frac = 0;
    player->fixedPos.y.h.pixel += delta->y;
    SYNC_POS(player);
}

void Sub_0803031C(struct Player *player)
{
    player->fixedPos.x.raw += player->delta.x.raw;
    player->fixedPos.y.raw += player->delta.y.raw;
    SYNC_POS(player);
}

void Sub_08030370(struct Player *player)
{
    Sub_08056150(RIDER(player), NULL, 0, NULL);
}

bool32 Sub_08030388(struct Player *player)
{
    if (Sub_0802FD44(player)->flags & PLAYER_STATE_FLAG_1)
        return TRUE;
    return FALSE;
}

bool32 Sub_080303A4(struct Player *player)
{
    if (Sub_0802FD44(player)->flags & PLAYER_STATE_FLAG_0 && !Sub_08017E54(player))
        return TRUE;
    return FALSE;
}

u32 Sub_080303CC(struct Player *player, u32 mask)
{
    return Sub_0802FD44(player)->flags & mask;
}

u32 Sub_080303E0(struct Room *room, u32 mask)
{
    return Sub_080303CC(Sub_08011720(room), mask);
}

bool32 Sub_080303F4(struct Player *player)
{
    if (Sub_0802FD44(player)->flags & PLAYER_STATE_FLAG_2)
        return FALSE;
    return TRUE;
}

u32 Sub_08030410(s32 index)
{
    return gUnk_0824CEB4[index];
}

void Sub_08030420(struct Room *room, s32 x, s32 y)
{
    struct Player *player = Sub_08011720(room);

    player->push.x.h.pixel += x;
    player->push.y.h.pixel += y;
}

void Sub_0803044C(struct Room *room, s32 x, s32 y)
{
    struct Player *player = Sub_08011720(room);

    player->push.x.h.pixel = x;
    player->push.x.h.frac = 0;
    player->push.y.h.pixel = y;
    player->push.y.h.frac = 0;
}

void Sub_0803047C(struct Room *room, s32 x, s32 y)
{
    struct Player *player = Sub_08011720(room);

    player->extraSpeed.x.raw = x;
    player->extraSpeed.y.raw = y;
}

void Sub_0803049C(struct Room *room, s32 x, s32 y)
{
    struct Player *player = Sub_08011720(room);

    player->extraSpeed.x.raw += x;
    player->extraSpeed.y.raw += y;
}

s32 Sub_080304C8(struct Room *room)
{
    return Sub_080119C8(Sub_08011720(room));
}

bool32 Sub_080304D8(struct Player *player)
{
    if (Sub_080119F0(player, Sub_08030500(player)))
        return TRUE;
    return FALSE;
}

s32 Sub_08030500(struct Player *player)
{
    return 1;
}

bool32 Sub_08030504(struct Player *player)
{
    if (Sub_08011A04(player, Sub_08030500(player)))
        return TRUE;
    return FALSE;
}

bool32 Sub_0803052C(struct Player *player)
{
    if (player->unk150 != 0 || Sub_08011A48(player, 1) || !Sub_08011A04(player, Sub_0803056C(player)))
        return FALSE;
    return TRUE;
}

s32 Sub_0803056C(struct Player *player)
{
    return 2;
}

s32 Sub_08030570(s32 x, s32 y)
{
    if (y == PLAYER_DIR_NONE)
        return x;
    return gUnk_0824CED8[x];
}

s32 Sub_08030594(s32 x, s32 y)
{
    if (y == PLAYER_DIR_NONE)
        return x;
    return gUnk_0824CEF8[y];
}

struct PlatformRider *Sub_080305B8(struct Player *player)
{
    return RIDER(player);
}

struct PlatformRider *Sub_080305C0(struct Room *room)
{
    return Sub_080305B8(Sub_08011720(room));
}

s32 Sub_080305D0(struct Room *room)
{
    switch (Sub_080118A4(Sub_08011720(room)))
    {
    case 16:
        return 0;
    case 18:
        return 1;
    default:
        return 2;
    }
}

struct MapOffset *Sub_080305F0(struct Player *player)
{
    return &player->unk148;
}

void Sub_080305F8(struct Player *player, s32 x)
{
    player->unk148.x = x;
}

void Sub_08030604(struct Player *player, s32 y)
{
    player->unk148.y = y;
}

void Sub_08030610(struct Player *player, s32 x, s32 y)
{
    player->unk148.x = x;
    player->unk148.y = y;
}

void Sub_0803062C(struct Room *room, s32 arg1, s32 arg2, s32 arg3)
{
    struct Player *player = Sub_08011720(room);
    struct Unk0806D550 arg;

    arg.unk0 = arg1;
    arg.unk4 = arg2;
    arg.unk8 = arg3;
    Sub_0806D550(player, 1, &arg);
}

bool32 Sub_08030650(struct Room *room)
{
    if (Sub_0806D5CC(Sub_08011720(room)) == 1)
        return TRUE;
    return FALSE;
}

void Sub_08030668(struct Room *room, struct FixedVec *out)
{
    *out = Sub_08011720(room)->unk1C0;
}
