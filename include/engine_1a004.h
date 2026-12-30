#ifndef GUARD_ENGINE_1A004_H
#define GUARD_ENGINE_1A004_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "game_state.h"
#include "text.h"

// Text rendering (the font functions behind text.c) and the enemy / room
// object system.

// ---------------------------------------------------------------- Text

#define TEXT_STRING_END          0xFF
#define TEXT_NEWLINE             0xFE
#define TEXT_PLACEHOLDER         0xFD
#define TEXT_CONTROL             0xFC
#define TEXT_PROMPT_CLEAR        0xFB
#define TEXT_PROMPT_SCROLL       0xFA
#define TEXT_EXTRA_SYMBOL        0xF9
#define TEXT_ICON                0xF8
#define TEXT_DYNAMIC             0xF7

// Codes following TEXT_CONTROL
#define TEXT_CTRL_FG_COLOR       0x01
#define TEXT_CTRL_BG_COLOR       0x02
#define TEXT_CTRL_SHADOW_COLOR   0x03
#define TEXT_CTRL_ALL_COLORS     0x04
#define TEXT_CTRL_PALETTE        0x05
#define TEXT_CTRL_FONT           0x06
#define TEXT_CTRL_RESET_FONT     0x07
#define TEXT_CTRL_PAUSE          0x08
#define TEXT_CTRL_WAIT_KEY       0x09
#define TEXT_CTRL_WAIT_SOUND     0x0A
#define TEXT_CTRL_PLAY_MUSIC     0x0B
#define TEXT_CTRL_ESCAPE         0x0C
#define TEXT_CTRL_SET_X          0x0D
#define TEXT_CTRL_SET_Y          0x0E
#define TEXT_CTRL_FILL_WINDOW    0x0F
#define TEXT_CTRL_PLAY_SOUND     0x10
#define TEXT_CTRL_CLEAR          0x11
#define TEXT_CTRL_SKIP           0x12
#define TEXT_CTRL_CLEAR_TO       0x13
#define TEXT_CTRL_MIN_SPACING    0x14
#define TEXT_CTRL_FONT_SET_A     0x15
#define TEXT_CTRL_FONT_SET_B     0x16
#define TEXT_CTRL_PAUSE_MUSIC    0x17
#define TEXT_CTRL_RESUME_MUSIC   0x18

// TextPrinter.state
enum
{
    TEXT_STATE_CHAR,
    TEXT_STATE_WAIT,
    TEXT_STATE_CLEAR,
    TEXT_STATE_SCROLL_START,
    TEXT_STATE_SCROLL,
    TEXT_STATE_WAIT_SOUND,
    TEXT_STATE_PAUSE
};

// Contents of TextPrinter.fontState
struct TextFontState
{
    /* 0x0 */ u8 fontId:4;
              u8 spedUp:1;
              u8 unk0_5:3;
    /* 0x1 */ u8 arrowDelay:5;
              u8 arrowFrame:2;
              u8 fontIdSet:1;
    /* 0x2 */ u8 autoDelay;
};

struct TextFlags
{
    u8 canSpeedUp:1;
    u8 altArrow:1;
    u8 autoScroll:1;
};

typedef u32 (*GlyphWidthFunc)(u16 glyph);

struct FontWidthFunc
{
    u32 fontId;
    GlyphWidthFunc func;
};

struct TextIcon
{
    /* 0x0 */ u16 tile;
    /* 0x2 */ u8 width;
    /* 0x3 */ u8 height;
};

extern struct TextFlags gTextFlags;                         // 0x03005414
extern u8 gStringVar1[];                                    // 0x02035BB8
extern u8 gStringVar2[];                                    // 0x02035BCC
extern u8 gStringVar3[];                                    // 0x02035BE0
extern u8 gUnk_02034C50[];                                  // 0x02034C50 (first byte: text speed)

extern const u8 gTextArrowTiles[];                          // 0x0822F0AC
extern const u8 gTextArrowAltTiles[];                       // 0x0822F1AC
extern const u8 gTextArrowFrames[4];                        // 0x0822F5AC
extern const u8 gTextScrollSpeeds[];                        // 0x0822F5B0
extern const struct FontWidthFunc gFontWidthFuncs[6];       // 0x0822F5B4
extern const struct TextIcon gTextIcons[];                  // 0x0822F5E4
extern const u8 gTextIconTiles[][32];                       // 0x0822F624

void Sub_0801A004(void);
u16 Sub_0801A010(struct TextPrinter *printer);
u16 Sub_0801A044(struct TextPrinter *printer);
u16 Sub_0801A07C(struct TextPrinter *printer);
u16 Sub_0801A0B4(struct TextPrinter *printer);
u16 Sub_0801A0EC(struct TextPrinter *printer);
u16 Sub_0801A124(struct TextPrinter *printer);
void Sub_0801A15C(struct TextPrinter *printer);
void Sub_0801A18C(struct TextPrinter *printer);
void Sub_0801A268(struct TextPrinter *printer);
bool8 Sub_0801A29C(struct TextPrinter *printer);
bool16 Sub_0801A2B8(struct TextPrinter *printer);
bool16 Sub_0801A304(struct TextPrinter *printer);
void Sub_0801A348(u8 windowId, u16 x, u16 y, u8 bgColor, u8 hidden, u8 *delay, u8 *frame);
u16 Sub_0801A414(struct TextPrinter *printer);
u32 Sub_0801A8EC(const u8 *str, u8 fontId, u8 letterSpacing);
GlyphWidthFunc Sub_0801AA20(u8 fontId);
u32 Sub_0801AA50(u8 fontId, const u8 *str, s16 letterSpacing);
bool32 Sub_0801AC20(u32 unused0, u32 unused1, const u8 *str);
u8 Sub_0801AD70(u8 windowId, u8 icon, u16 x, u16 y);
u8 Sub_0801ADC0(u8 icon);
u8 Sub_0801ADD0(u8 icon);
u8 Sub_0801ADE0(u8 icon);

// ---------------------------------------------------------------- Enemies

#define ENEMY_COUNT              64
#define ENEMY_INDEX_NONE         0xFF

// EnemyClass.flags
#define ENEMY_CLASS_HURTS_A      0x01
#define ENEMY_CLASS_HURTS_B      0x02     // also while the player is invincible
#define ENEMY_CLASS_DRILLABLE    0x04
#define ENEMY_CLASS_DESPAWNS     0x10     // removed when off screen
#define ENEMY_CLASS_DAMAGEABLE   0x20
#define ENEMY_CLASS_DRILL_TOUCH  0x40

// Enemy.state
#define ENEMY_STATE_DEAD         0x02
#define ENEMY_STATE_DISABLED     0x04

// Flags of the Sub_0801B4B4 / Sub_0801B61C hit handlers
#define ENEMY_HIT_SHOW_GAUGE     0x01
#define ENEMY_HIT_EFFECTS        0x02
#define ENEMY_HIT_DEBRIS         0x04
#define ENEMY_HIT_ALL            0xFFFF

struct Enemy;

// Copy of a placed room object
struct EnemySpawn
{
    /* 0x0 */ u16 param;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ u16 type;
    /* 0x8 */ u8 index;
};

struct EnemyType
{
    /* 0x0 */ s16 hitPoints;
    /* 0x2 */ u8 damage[3];
    /* 0x5 */ u8 hitKind[3];
    /* 0x8 */ u8 debris;
    /* 0x9 */ u8 paletteId;
    /* 0xA */ u8 unkA_0:1;
};

// The drill touching an enemy
struct DrillHit
{
    u32 damage:8;
    u32 id:8;
    u32 unk16:4;
    u32 side:4;
    u32 direction:4;
    u32 gear:4;
};

// An enemy touching the player
struct EnemyHit
{
    u32 damage:8;
    u32 unk8:8;
    u32 kind:3;
    u32 silent:1;
};

typedef bool32 (*EnemyRectFunc)(struct Enemy *enemy, struct MapRect *rect);
typedef u32 (*EnemyHitFunc)(struct Enemy *enemy, struct EnemyHit *hit);
typedef u32 (*EnemyDrillFunc)(struct Enemy *enemy, struct DrillHit *hit);
typedef void (*EnemyFunc)(struct Enemy *enemy);

struct EnemyClass
{
    /* 0x00 */ void (*init)(struct Enemy *enemy, const struct EnemySpawn *spawn);
    /* 0x04 */ EnemyFunc update;
    /* 0x08 */ EnemyFunc destroy;
    /* 0x0C */ EnemyRectFunc touchesPlayer;
    /* 0x10 */ EnemyHitFunc hitPlayer;
    /* 0x14 */ EnemyDrillFunc drillHit;
    /* 0x18 */ EnemyDrillFunc drillTouch;
    /* 0x1C */ EnemyFunc damaged;
    /* 0x20 */ EnemyFunc hide;
    /* 0x24 */ EnemyFunc show;
    /* 0x28 */ u16 flags;
    /* 0x2C */ u32 priority;
    /* 0x30 */ const void *tiles;
};

// 16.16 coordinate
union EnemyCoord
{
    s32 fixed;
    struct
    {
        u16 frac;
        s16 pixel;
    } part;
};

struct EnemyVec
{
    /* 0x0 */ union EnemyCoord x;
    /* 0x4 */ union EnemyCoord y;
};

struct Enemy
{
    /* 0x00 */ struct Task *task;
    /* 0x04 */ const struct EnemyClass *class;
    /* 0x08 */ const struct EnemyType *type;
    /* 0x0C */ struct GameState *gs;            // NULL while the slot is free
    /* 0x10 */ struct Enemy *parent;
    /* 0x14 */ u8 index;                        // index of the room object
    /* 0x16 */ u16 typeId;
    /* 0x18 */ u16 param;
    /* 0x1A */ u16 flags;                       // ENEMY_CLASS_*
    /* 0x1C */ u16 state;                       // ENEMY_STATE_*
    /* 0x20 */ struct MapOffset spawnPos;
    /* 0x24 */ struct MapOffset pos;
    /* 0x28 */ struct MapOffset prevPos;
    /* 0x2C */ struct MapRect hitRect;
    /* 0x34 */ struct MapRect drillRect;
    /* 0x3C */ struct MapRect body;
    /* 0x44 */ struct EnemyVec fixedPos;
    /* 0x4C */ struct EnemyVec speed;
    /* 0x54 */ s8 direction;
    /* 0x56 */ s16 hitPoints;
    /* 0x58 */ s16 maxHitPoints;
    /* 0x5C */ s32 fallSpeed;
    /* 0x60 */ u16 fallTimer;
    /* 0x62 */ u8 unk62[2];
    /* 0x64 */ s16 drillGear;                   // drill state at the time of death
    /* 0x66 */ u8 drillSide;
    /* 0x67 */ u8 unk67;
    /* 0x68 */ u8 lastHitId;
    /* 0x69 */ u8 unk69[3];
    /* 0x6C */ u8 damaged;
    /* 0x6D */ u8 damageSource;
    /* 0x6E */ s16 damage;
    /* 0x70 */ u8 drillReleased:1;
               u8 drillHitting:1;
               u8 drillTouching:1;
    /* 0x71 */ u8 hitByDrill;
    /* 0x72 */ u8 unk72[0x8A];
};

// How a dropped object bounces (Sub_0801CCF0)
struct EnemyBounce
{
    /* 0x00 */ s32 maxFallSpeed;
    /* 0x04 */ s32 jumpSpeed;
    /* 0x08 */ s32 jumpStep;                    // added after each bounce
    /* 0x0C */ s32 speedX;
    /* 0x10 */ s32 friction;
    /* 0x14 */ s32 minSpeedX;
    /* 0x18 */ s32 gravity;
};

extern struct Enemy *gEnemies;                              // 0x02035868
extern s32 gEnemyCount;                                     // 0x0203586C
extern struct Enemy *gCurrentEnemy;                         // 0x02035870
extern u8 gEnemySpritePriority;                             // 0x02035874

extern const struct MapOffset gDrillHitOffsets[];           // 0x08230228
extern const struct EnemyHit gDefaultEnemyHit;              // 0x08230238
extern const struct EnemyClass *const gEnemyClasses[];      // 0x08233F68
extern const void *const gEnemyData10[];                    // 0x0823590C (type ids from 10)
extern const void *const gEnemyData135[];                   // 0x08235AE8 (type ids from 135)
extern const void *const gEnemyData140[];                   // 0x08235AEC (type ids from 140)
extern const void *const gEnemyData210[];                   // 0x08235D7C (type ids from 210)

void Sub_0801ADF0(void);
void Sub_0801AE20(void);
struct Enemy *Sub_0801AE3C(void);
void Sub_0801AE70(struct Enemy *enemy);
struct Enemy *Sub_0801AE98(void);
s32 Sub_0801AEA4(void);
void Sub_0801AEA8(u16 roomId);
void Sub_0801AEB8(struct Enemy *enemy, s32 height);
void Sub_0801AED0(struct Enemy *enemy, s32 height);
void Sub_0801AEF0(struct Enemy *enemy, struct SpriteObj *sprite);
struct SpriteObj *Sub_0801AF20(struct Enemy *enemy, u8 shapeSize);
struct SpriteObj *Sub_0801AF9C(struct Enemy *enemy, u8 shapeSize);
void Sub_0801B04C(struct SpriteObj *sprite);
void Sub_0801B064(struct SpriteObj *sprite);
u16 Sub_0801B07C(struct SpriteObj *sprite, const struct EnemyClass *class);
void Sub_0801B09C(struct SpriteObj *sprite, u32 shake);
void Sub_0801B0B4(u8 index);
void Sub_0801B0C8(struct GameState *gs, const struct EnemySpawn *spawn);
struct Enemy *Sub_0801B0D4(struct GameState *gs, const struct EnemySpawn *spawn, struct Enemy *parent, const struct EnemyClass *class, const struct EnemyType *type);
struct Enemy *Sub_0801B188(struct GameState *gs, const struct EnemySpawn *spawn, struct Enemy *parent);
void Sub_0801B1C4(struct Enemy *enemy);
void Sub_0801B1F4(struct Task *task, struct Enemy *enemy);
struct Enemy *Sub_0801B298(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y);
struct Enemy *Sub_0801B2C4(struct Enemy *parent, u32 typeId, u32 param, s16 x, s16 y);
bool32 Sub_0801B2F4(struct Enemy *enemy);
struct Enemy *Sub_0801B358(const struct EnemyClass *class, struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y, u32 paletteId);
struct SpriteObj *Sub_0801B3A8(struct Enemy *enemy, u8 shapeSize, u32 paletteId);
struct SpriteObj *Sub_0801B3D4(struct Enemy *enemy, u8 shapeSize, u32 paletteId);
struct Enemy *Sub_0801B400(const struct EnemyClass *class, struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y, const struct EnemyType *type);
bool32 Sub_0801B440(struct Enemy *enemy, const struct MapRect *rect);
bool32 Sub_0801B464(struct Enemy *enemy, const struct MapRect *rect);
u32 Sub_0801B4B4(struct Enemy *enemy, const struct DrillHit *hit, u16 flags);
u32 Sub_0801B5D0(struct Enemy *enemy, const struct DrillHit *hit);
u32 Sub_0801B5E0(struct Enemy *enemy);
u32 Sub_0801B61C(struct Enemy *enemy, u16 flags);
u32 Sub_0801B670(struct Enemy *enemy);
void Sub_0801B680(void);
void Sub_0801B6A8(void);
void Sub_0801B6D4(void);
void Sub_0801B700(struct GameState *gs);
void Sub_0801B72C(struct GameState *gs);
void Sub_0801B854(struct GameState *gs);
void Sub_0801BA3C(struct GameState *gs);
void Sub_0801BB58(struct GameState *gs);
void Sub_0801BBB0(struct Enemy *enemy, u32 damaged, u32 damage, u32 source);
bool32 Sub_0801BBE4(struct Enemy *enemy);
struct Enemy *Sub_0801BC0C(s32 *pos, u16 typeId);
struct Enemy *Sub_0801BC50(s32 *pos, bool32 (*func)(struct Enemy *enemy, void *arg), void *arg);
struct Enemy *Sub_0801BC98(s32 *pos, const struct MapRect *rect);
struct Enemy *Sub_0801BCE0(s32 *pos, u16 typeId, const struct MapRect *rect);
struct Enemy *Sub_0801BD34(s32 *pos, const struct MapRect *rect);
struct Enemy *Sub_0801BD88(s32 *pos, struct Enemy *parent);
struct Enemy *Sub_0801BDC8(struct GameState *gs, u32 index);
void Sub_0801BE08(struct Enemy *enemy);
void Sub_0801BE28(struct Enemy *enemy);
void Sub_0801BE68(struct Enemy *enemy, s16 x, s16 y, s32 part);
void Sub_0801BECC(struct Enemy *enemy, s32 part);
void Sub_0801BEE4(struct Enemy *enemy, const struct DrillHit *hit, s16 *x, s16 *y);
bool32 Sub_0801BF10(struct GameState *gs, const struct MapOffset *pos);
void Sub_0801BF48(struct SpriteAnimState *state, struct SpriteObj *sprite);
void Sub_0801BF58(struct SpriteAnimState *state, struct SpriteObj *sprite);
void Sub_0801BF68(struct SpriteAffineState *state, u32 matrixNum);
void Sub_0801BF7C(struct SpriteAffineState *state, u32 matrixNum);
void Sub_0801BF90(struct Enemy *enemy);
u32 Sub_0801BFC0(struct Enemy *enemy, u32 arg1, u32 useDebris);
bool32 Sub_0801BFE4(struct Enemy *enemy, u32 arg1, u32 useDebris);
bool32 Sub_0801C010(struct Enemy *enemy, u32 arg1);
bool8 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight);
u32 Sub_0801C084(struct Enemy *enemy, s32 index);
u32 Sub_0801C09C(struct Enemy *enemy, s32 index);
u32 Sub_0801C0B4(struct Enemy *enemy);
bool32 Sub_0801C0C8(struct Enemy *enemy);
u32 Sub_0801C0E4(struct Enemy *enemy);
u32 Sub_0801C0FC(struct Enemy *enemy);
s32 Sub_0801C114(struct Enemy *enemy);
void Sub_0801C128(struct Enemy *enemy, struct EnemyHit *hit, s32 index);
void Sub_0801C158(void);
void Sub_0801C164(u32 priority);
u8 Sub_0801C170(void);
void Sub_0801C17C(struct Enemy *enemy);
void Sub_0801C194(struct Enemy *enemy);
void Sub_0801C1C8(struct Enemy *enemy);
void Sub_0801C228(struct Enemy *enemy, s32 speedX);
void Sub_0801C258(struct Enemy *enemy, s16 dx, s16 dy);
void Sub_0801C2B4(struct Enemy *enemy, s16 *dx, s16 *dy);
bool32 Sub_0801C2D8(struct Enemy *enemy);
void Sub_0801C320(const struct MapRect *rect, s16 *x, s16 *y);
bool32 Sub_0801C340(struct Enemy *enemy);
bool32 Sub_0801C3F0(struct Enemy *enemy);
bool32 Sub_0801C49C(struct Enemy *enemy);
bool32 Sub_0801C50C(struct Enemy *enemy);
bool32 Sub_0801C548(struct Enemy *enemy);
bool32 Sub_0801C56C(struct Enemy *enemy, const struct MapRect *area);
void Sub_0801C5DC(struct Enemy *enemy, const struct MapRect *area, struct EnemyVec *out);
bool32 Sub_0801C624(struct Enemy *enemy);
bool32 Sub_0801C654(struct Enemy *enemy);
bool32 Sub_0801C688(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_0801C72C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_0801C7E4(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_0801C88C(struct Enemy *enemy);
bool32 Sub_0801C920(struct Enemy *enemy);
bool32 Sub_0801C9B4(struct Enemy *enemy);
bool32 Sub_0801CA54(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_0801CAFC(struct Enemy *enemy, u8 *bounces);
bool32 Sub_0801CBA0(struct Enemy *enemy, u8 *bounces);
void Sub_0801CC44(struct Enemy *enemy, u8 *bounces);
void Sub_0801CC9C(struct Enemy *enemy, u8 *bounces);
bool32 Sub_0801CCF0(struct Enemy *enemy, const struct EnemyBounce *bounce, u8 *bounces, u8 maxBounces);
void Sub_0801CD90(struct Enemy *enemy, const struct EnemyBounce *bounce, u8 *bounces, s32 mode);
void Sub_0801CE04(struct Enemy *enemy);
bool32 Sub_0801CE10(struct Enemy *enemy);
bool32 Sub_0801CE44(struct Enemy *enemy);
bool32 Sub_0801CE78(struct Enemy *enemy, s32 maxFallSpeed, s32 gravity);
void Sub_0801CEB8(struct Enemy *enemy, s32 fallSpeed);
void Sub_0801CECC(struct Enemy *enemy);
void Sub_0801CEE4(struct Enemy *enemy);
const void *Sub_0801CEF8(s32 typeId);
void Sub_0801CF50(struct Enemy *enemy);
void Sub_0801CF68(void);
void Sub_0801CF6C(void);
u32 Sub_0801CF70(void);
u32 Sub_0801CF74(void);

#endif // GUARD_ENGINE_1A004_H
