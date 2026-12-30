#ifndef GUARD_ENGINE_11BA8_H
#define GUARD_ENGINE_11BA8_H

#include "global.h"
#include "engine_12000.h"

// Player settle task, enemy gravity helper, room object queries/flags,
// and room object/item table accessors.

extern u8 gRoomObjectFlags[256]; // 0x020347BC

void Sub_08011BA8(struct Room *room, s32 *done);
void Sub_08011CE4(struct MapOffset *speed, vu16 *timer);
bool32 Sub_08011D14(u16 roomId, u16 type, struct RoomObjectInfo *out);
u8 Sub_08011D74(const struct RoomObject *objects, u16 type, const struct MapRect *rect, struct RoomObjectInfo *out, u8 maxCount, u8 isExtra);
u8 Sub_08011E4C(const struct RoomObject *objects, u16 type, const struct MapRect *rect, struct RoomObjectInfo *out, u32 maxCount, u32 isExtra);
void Sub_08011E90(u8 index);
u8 Sub_08011EB0(u8 index);
u32 Sub_08011ED4(u32 index, u32 flag);
void Sub_08011EF4(u8 index);
void Sub_08011F10(u8 index);
void Sub_08011F30(u8 index);
void Sub_08011F50(u8 index);
void Sub_08011F70(u16 roomId);
const struct RoomObject *Sub_08011FC0(u16 roomId);
const struct RoomObject *Sub_08011FD8(u16 roomId);
const struct RoomItem *Sub_08011FF0(u16 roomId);

#endif // GUARD_ENGINE_11BA8_H
