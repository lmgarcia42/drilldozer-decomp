#ifndef GUARD_ENGINE_11704_H
#define GUARD_ENGINE_11704_H

#include "global.h"
#include "engine_0f07c.h"
#include "engine_11338.h"

// Player/room accessors, hitbox/position queries, event/flag bit helpers,
// and player drill/SFX triggers.

void Sub_08011704(struct Player *player, s16 *dx, s16 *dy);
struct Player *Sub_08011720(struct Room *room);
void Sub_08011724(struct Room *room, struct Player *player);
void Sub_08011728(struct Room *room, s16 *outX, s16 *outY);
void Sub_0801174C(struct Room *room, s16 *outX, s16 *outY);
void Sub_0801179C(struct Room *room, struct MapOffset *out);
void Sub_080117BC(struct Room *room, struct MapOffset *out);
struct SpriteObj *Sub_080117D4(struct Room *room);
struct SpriteObj *Sub_080117E8(struct Room *room);
void Sub_080117FC(struct Room *room, u32 events);
void Sub_08011810(struct Room *room, u32 events);
void Sub_08011824(struct Player *player, struct MapRect *out);
void Sub_08011834(struct Player *player, struct MapOffset *out);
void Sub_08011840(struct Player *player, struct MapOffset *out);
void Sub_0801184C(struct Player *player, const struct MapOffset *pos);
void Sub_08011858(struct Room *room, const struct MapOffset *pos);
void Sub_0801186C(struct Player *player, s32 *outX, s32 *outY);
u32 Sub_08011890(struct Player *player);
u32 Sub_08011894(struct Room *room);
u32 Sub_080118A4(struct Player *player);
u8 Sub_080118A8(struct Room *room);
void Sub_080118BC(struct Room *room, u32 hide);
u32 Sub_080118FC(struct Player *player);
u32 Sub_08011924(struct Room *room);
u32 Sub_08011934(struct Player *player);
u32 Sub_08011950(struct Player *player);
u32 Sub_08011954(struct Room *room);
u32 Sub_08011964(struct Player *player);
u32 Sub_08011968(struct Room *room);
u32 Sub_08011978(struct Player *player, u32 events);
void Sub_08011980(struct Player *player, u32 val);
void Sub_08011984(struct Player *player, u32 val);
void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
void Sub_08011990(struct Player *player, u32 val4C, u32 val50);
void Sub_08011998(struct Player *player, u32 val);
void Sub_0801199C(struct Room *room, u32 val);
void Sub_080119B0(struct Player *player, u32 val);
void Sub_080119B4(struct Room *room, u32 val);
u32 Sub_080119C8(struct Player *player);
u32 Sub_080119CC(struct Player *player);
void Sub_080119D0(struct Player *player, u32 val);
u32 Sub_080119D4(struct Player *player);
u32 Sub_080119D8(struct Player *player);
u32 Sub_080119F0(struct Player *player, u32 mask);
u16 Sub_080119F8(struct Room *room);
u32 Sub_08011A04(struct Player *player, u32 mask);
u16 Sub_08011A0C(struct Room *room);
u32 Sub_08011A18(struct Player *player);
void Sub_08011A1C(struct Player *player, u32 mode);
void Sub_08011A20(struct Room *room, u32 mode);
void Sub_08011A34(struct Player *player, u32 flags);
void Sub_08011A38(struct Player *player, u32 flags);
void Sub_08011A40(struct Player *player, u32 flags);
u32 Sub_08011A48(struct Player *player, u32 flags);
u32 Sub_08011A50(struct Room *room, u32 flags);
void Sub_08011A64(struct Player *player, u32 flags);
void Sub_08011A6C(struct Player *player, u32 flags);
void Sub_08011A74(struct Player *player, u32 flags);
u32 Sub_08011A78(struct Player *player);
u32 Sub_08011A7C(struct Player *player, u32 flags);
void Sub_08011A84(struct Room *room, const struct MapRect *rect);
void Sub_08011AA0(struct Player *player, struct MapOffset *out);
u8 Sub_08011AC4(struct Player *player);
void Sub_08011ACC(struct Player *player);
void Sub_08011B28(void);
void Sub_08011B34(struct Player *player);
void Sub_08011B40(struct Player *player);
void Sub_08011B50(struct Player *player);
void Sub_08011B5C(struct Player *player, u32 muted);
void Sub_08011B60(struct Room *room, u32 muted);
u32 Sub_08011B74(struct Player *player);
void Sub_08011B78(struct Player *player, u32 song);
void Sub_08011B94(struct Room *room, u32 song);

#endif // GUARD_ENGINE_11704_H
