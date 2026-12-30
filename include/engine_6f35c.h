#ifndef GUARD_ENGINE_6F35C_H
#define GUARD_ENGINE_6F35C_H

#include "engine_42000.h"
#include "engine_54070.h"

// A marker drawn around another object, the message tables, the flash shown
// where the player is hit, and a wheel that rolls along the walls together
// with the event that releases it.

#define MARKER_SPRITE_COUNT  4

// Work area of the marker
struct Marker
{
    /* 0x00 */ struct Enemy *target;
    /* 0x04 */ struct SpriteObj *sprites[MARKER_SPRITE_COUNT];
};

// Flash shown where the player is hit
struct HitFlash
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ struct Task *task;
    /* 0x0C */ struct SpriteAnimState savedAnim;
    /* 0x14 */ s16 savedX;
    /* 0x16 */ s16 savedY;
    /* 0x18 */ u8 active;
    /* 0x19 */ u8 kind;                         // index into gUnk_0834C098
};

// EnemyHit.kind without a flash
#define HIT_KIND_NO_FLASH    3

// ENEMY_PHASE of the wheel (index into gUnk_0834F5F0)
enum
{
    WHEEL_STATE_HIDDEN,
    WHEEL_STATE_APPEAR,
    WHEEL_STATE_ROLL,
    WHEEL_STATE_VANISH,
    WHEEL_STATE_DESTROY,
    WHEEL_STATE_KEEP,                           // returned to stay in the state
    WHEEL_STATE_DESTROYED
};

// Direction in which a wheel is rotated around a corner
enum
{
    WHEEL_SPIN_NONE,
    WHEEL_SPIN_RIGHT,
    WHEEL_SPIN_LEFT
};

// Work area of the wheel
struct Wheel
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct MapOffset target;         // where the wheel shrinks away
    /* 0x08 */ struct MapOffset turnPos;
    /* 0x0C */ s16 turnAngle;
    /* 0x0E */ s8 nextDirection;
    /* 0x0F */ s8 lastBlock;
    /* 0x10 */ u8 wasHit:1;
               u8 hidden:1;
               u8 appeared:1;
               u8 shrinking:1;
               u8 shrunk:1;
               u8 turning:1;
               u8 noTarget:1;
               u8 vanishing:1;
    /* 0x12 */ s16 xScale;
    /* 0x14 */ s16 yScale;
    /* 0x16 */ s16 shrinkAmount;
    /* 0x18 */ u16 rotation;
    /* 0x1A */ u16 startRotation;
    /* 0x1C */ u16 spinAngle;
    /* 0x1E */ u8 spin;                         // WHEEL_SPIN_*
    /* 0x20 */ struct SpriteAnimState savedAnim;
    /* 0x28 */ struct SpriteAffineState savedAffine;
};

typedef s32 (*WheelFunc)(struct Enemy *enemy, struct Wheel *wheel);

// ENEMY_PHASE of the wheel event (index into gUnk_0834F604)
enum
{
    WHEEL_EVENT_IDLE,
    WHEEL_EVENT_START,
    WHEEL_EVENT_RELEASE,
    WHEEL_EVENT_END,
    WHEEL_EVENT_KEEP,                           // returned to stay in the state
    WHEEL_EVENT_DESTROYED
};

// Work area of the event
struct WheelEvent
{
    /* 0x00 */ struct Enemy *wheel;
};

typedef s32 (*WheelEventFunc)(struct Enemy *enemy, struct WheelEvent *event);

extern struct HitFlash *gUnk_0203607C;

extern const struct AnimCmd gUnk_08235ED0[];
extern const s8 gUnk_08341CE8[MARKER_SPRITE_COUNT][2];      // offsets of the marker sprites
extern const struct SpriteFrameTiles *const gUnk_08342510[];
extern const struct SceneMessage *const gUnk_0834B304[];    // by map type
extern const struct SceneMessage *const gUnk_0834B334[];
extern const struct SceneMessage *const gUnk_0834B364[];
extern const u8 gUnk_0834B394[];                            // list lengths, by map type
extern const u8 gUnk_0834B3A0[];
extern const u8 gUnk_0834B3AC[];
extern const struct SceneMessage gUnk_0834B3E0;
extern const struct SpriteTemplate gUnk_0834B3F0;
extern const struct SpriteFrameTiles gUnk_0834BFF4[];
extern const struct AnimCmd *const gUnk_0834C098[];
extern const struct AnimCmd *const gUnk_0834F5E4[];
extern const WheelFunc gUnk_0834F5F0[];
extern const WheelEventFunc gUnk_0834F604[];

// Marker
void Sub_0806F35C(struct Enemy *enemy);
void Sub_0806F378(struct Enemy *enemy);
void Sub_0806F3A8(struct Enemy *enemy);
void Sub_0806F3B8(struct Enemy *enemy);
void Sub_0806F3C8(struct Enemy *enemy);
void Sub_0806F3E4(struct Enemy *enemy, struct Marker *marker);
void Sub_0806F450(struct Enemy *enemy, struct Marker *marker);
void Sub_0806F468(struct Enemy *enemy, struct Marker *marker);

// Messages
const struct SceneMessage *Sub_0806F4D8(struct GameState *gs, u32 id);
const struct SceneMessage *Sub_0806F520(struct GameState *gs, u32 id);
const struct SceneMessage *Sub_0806F568(struct GameState *gs, u32 id);

// Hit flash
void Sub_0806F5B0(void);
void Sub_0806F5C8(void);
void Sub_0806F5FC(void);
void Sub_0806F678(struct GameState *gs);
void Sub_0806F6AC(void);
void Sub_0806F6D8(struct Task *task, struct HitFlash *flash);
void Sub_0806F72C(s32 x, s32 y, u32 kind);
void Sub_0806F78C(struct HitFlash *flash, u32 kind);
bool32 Sub_0806F7D4(struct HitFlash *flash);
void Sub_0806F7E8(struct HitFlash *flash);

// Wheel
void Sub_0806F840(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0806F92C(struct Enemy *enemy);
bool32 Sub_0806F984(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_0806F9C4(struct Enemy *enemy);
void Sub_0806F9D4(struct Enemy *enemy);
void Sub_0806FA04(struct Enemy *enemy);
s32 Sub_0806FA50(struct Enemy *enemy, struct Wheel *wheel);
s32 Sub_0806FA5C(struct Enemy *enemy, struct Wheel *wheel);
s32 Sub_0806FAB8(struct Enemy *enemy, struct Wheel *wheel);
s32 Sub_0806FB58(struct Enemy *enemy, struct Wheel *wheel);
s32 Sub_0806FBAC(struct Enemy *enemy, struct Wheel *wheel);
void Sub_0806FBC0(struct Enemy *enemy, struct Wheel *wheel);
void Sub_0806FC1C(struct Enemy *enemy, struct Wheel *wheel);
void Sub_0806FC3C(struct Enemy *enemy, struct Wheel *wheel);
void Sub_0806FC7C(struct Enemy *enemy, struct Wheel *wheel, bool32 redraw);
void Sub_0806FCD4(struct Enemy *enemy, struct Wheel *wheel, bool32 redraw);
void Sub_0806FDA8(struct Enemy *enemy, struct Wheel *wheel, s32 state);
void Sub_0806FDBC(struct Enemy *enemy, struct Wheel *wheel, s32 anim);
void Sub_0806FDD0(struct Enemy *enemy, struct Wheel *wheel, u32 spin);
bool32 Sub_0806FE04(struct Enemy *enemy, struct Wheel *wheel);
void Sub_0806FECC(struct Enemy *enemy, struct Wheel *wheel, s32 block);
void Sub_0807016C(struct Enemy *enemy, struct Wheel *wheel, u32 sound);

// Wheel event
void Sub_080701B4(struct Enemy *enemy);
void Sub_080701D8(struct Enemy *enemy);
bool32 Sub_08070218(struct Enemy *enemy);
s32 Sub_08070230(struct Enemy *enemy, struct WheelEvent *event);
s32 Sub_08070234(struct Enemy *enemy, struct WheelEvent *event);
s32 Sub_080702B8(struct Enemy *enemy, struct WheelEvent *event);
s32 Sub_08070340(struct Enemy *enemy, struct WheelEvent *event);

#endif // GUARD_ENGINE_6F35C_H
