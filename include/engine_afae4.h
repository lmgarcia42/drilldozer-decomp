#ifndef GUARD_ENGINE_AFAE4_H
#define GUARD_ENGINE_AFAE4_H

#include "engine_622ec.h"           // redefines some prototypes, has to come first
#include "engine_42000.h"
#include "engine_7df58.h"
#include "game_init.h"
#include "rumble_mgr.h"

// Skits: the short scenes the player and a partner act out before a door or
// another map. A task shows the characters and the equipped item, a second one
// runs the script (a list of struct SkitCmd) of the scene.

#define SKIT_FLASH              8       // scenes without the item icons
#define SKIT_ENTITY             9
#define SKIT_STORY              10      // picks its script by the progress
#define SKIT_LAST               11

#define SKIT_FALL_LENGTH        43
#define SKIT_SPARK_COUNT        14

// Skit.scriptStatus and the value SkitScript.status points to
#define SKIT_SCRIPT_RUNNING     0
#define SKIT_SCRIPT_ENDED       1
#define SKIT_SCRIPT_SKIPPED     2

// SkitScript.state
enum
{
    SKIT_RUN,
    SKIT_END,
    SKIT_JUMP_START,            // to the end of the scene, after a black screen
    SKIT_JUMP,
    SKIT_SKIP
};

struct Skit;
struct SkitScript;

typedef s32 (*SkitStepFunc)(struct Skit *skit);
typedef s32 (*SkitCmdFunc)(struct SkitScript *script);

struct Skit
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Enemy *partner;
    /* 0x08 */ struct SpriteObj *signs[2];
    /* 0x10 */ struct SpriteObj *gems[2];       // affine
    /* 0x18 */ struct SpriteObj *items[2];
    /* 0x20 */ struct Entity *entity;
    /* 0x24 */ s32 state;                       // index into steps
    /* 0x28 */ s32 step;
    /* 0x2C */ s32 id;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u32 scriptStatus;
    /* 0x38 */ u16 timer;
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ const SkitStepFunc *steps;
    /* 0x40 */ u16 unk40;
    /* 0x42 */ u16 canSkip;                     // seen before
    /* 0x44 */ void (*callback)(void);
}; // size 0x48

struct SkitCmd
{
    /* 0x0 */ u32 op;
    /* 0x4 */ s32 arg1;
    /* 0x8 */ s32 arg2;
};

struct SkitCmdDef
{
    /* 0x0 */ u32 op;
    /* 0x4 */ SkitCmdFunc func;
};

struct SkitScript
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ const struct SkitCmd *cmd;
    /* 0x08 */ const struct SkitCmd *returnCmd;
    /* 0x0C */ struct Enemy **partner;
    /* 0x10 */ struct SpriteObj **signs[2];
    /* 0x18 */ struct SpriteObj **gems[2];
    /* 0x20 */ struct SpriteObj **items[2];
    /* 0x28 */ u32 unk28;
    /* 0x2C */ u32 state;
    /* 0x30 */ s32 step;                        // of the command
    /* 0x34 */ s32 hasDialog;
    /* 0x38 */ s32 timer;
    /* 0x3C */ struct Task *task;
    /* 0x40 */ struct DialogWindow window;
    /* 0x7C */ struct KeyState *keys;
    /* 0x80 */ s32 *status;
    /* 0x84 */ u16 *canSkip;
    /* 0x88 */ s32 id;
    /* 0x8C */ u16 isSkipping;
    /* 0x8E */ u16 skipLocked;
    /* 0x90 */ u16 keyMask;                     // keys left to the player
    /* 0x92 */ u8 unk92;
    /* 0x93 */ u8 unk93;
    /* 0x94 */ s16 fall;                        // 12.4
    /* 0x96 */ u8 hasBackdrop;
    /* 0x97 */ u8 isFadedOut;
}; // size 0x98

// Text window of a scene
struct SkitDialogLayout
{
    /* 0x0 */ u8 left;
    /* 0x1 */ u8 top;
    /* 0x2 */ u8 width;
    /* 0x3 */ u8 height;
    /* 0x4 */ u8 arrowX;
    /* 0x5 */ u8 arrowY;
    /* 0x6 */ u8 frameStyle;
    /* 0x8 */ u16 portrait;                     // 0xFF: none
    /* 0xA */ u16 unk0A;
};

struct SkitSparks
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *sprites[SKIT_SPARK_COUNT];
    /* 0x3C */ s32 timer;
}; // size 0x40

// Scrolls the background up to a position
struct SkitScroll
{
    /* 0x0 */ u16 frames;
    /* 0x4 */ s32 speed;                        // 24.8
    /* 0x8 */ s32 target;
};

struct SkitBlink
{
    /* 0x0 */ u16 timer;
    /* 0x2 */ u8 isLit;
    /* 0x3 */ u8 isLast;
};

// Start of the partner's work area
struct SkitPartner
{
    /* 0x00 */ u8 unk00[0x14];
    /* 0x14 */ struct SpriteObj *sprite;
};

extern s32 gUnk_030019C8;                                   // id of the next skit
extern u8 gUnk_030019CC;                                    // frames until the text goes on
extern u16 gUnk_02034CF4[];                                 // palette buffer
extern u16 gUnk_02034D0A[];
extern u16 gUnk_02035054[];
extern u8 gUnk_02035BF4[];                                  // expanded text
extern s32 gUnk_02039194;                                   // position in the text
extern s32 gUnk_02039198;                                   // more text follows

extern const u16 gUnk_08333960[];
extern const struct SkitCmd gUnk_084197B4[];                // scripts
extern const struct SkitCmd gUnk_08419ACC[];
extern const struct SkitCmd gUnk_08419C04[];
extern const struct SkitCmd gUnk_08419CD0[];
extern const struct SkitCmd gUnk_08419D30[];
extern const struct SkitCmd gUnk_08419E08[];
extern const struct SkitCmd gUnk_08419E80[];
extern const struct SkitCmd gUnk_08419F10[];
extern const struct SkitCmd gUnk_08419FA0[];
extern const struct SkitCmd gUnk_0841A054[];
extern const struct SkitCmd gUnk_0841A138[];
extern const struct SkitCmd gUnk_0841A234[];
extern const struct SkitCmd gUnk_0841A33C[];
extern const struct SkitCmd gUnk_0841A390[];
extern const struct SkitCmd gUnk_0841A3CC[];
extern const struct SkitCmd gUnk_0841A414[];
extern const struct SpriteTemplate gUnk_0841C470;
extern const struct SpriteFrameTiles gUnk_0841C474[];
extern const struct AnimCmd gUnk_0841C494[];
extern const struct SpriteTemplate gUnk_0841C4A0;
extern const struct SpriteFrameTiles gUnk_0841C4A4[];
extern const struct AnimCmd gUnk_0841C4BC[];
extern const struct MapOffset gUnk_0841C4C8;                // sprite positions
extern const struct MapOffset gUnk_0841C4CC;
extern const struct MapOffset gUnk_0841C4D0;
extern const struct MapOffset gUnk_0841C4D4;
extern const struct MapOffset gUnk_0841C4D8;
extern const struct MapOffset gUnk_0841C4DC;
extern const u8 gUnk_0841C4E0[];                            // tiles by shape and size
extern const struct AffineAnimCmd gUnk_0841C4EC[];
extern const struct AffineAnimCmd gUnk_0841C4FC[];
extern const u8 gUnk_0841DD0C[][32];                        // item palettes
extern const struct SpriteTemplate gUnk_0841DDCC;
extern const struct SpriteFrameTiles gUnk_0841DDD0[][2];    // item tiles
extern const struct AnimCmd gUnk_0841DE30[];
extern const struct AnimCmd gUnk_0841DE38[];
extern const SkitStepFunc gUnk_0841DE40[];
extern const SkitStepFunc gUnk_0841DE50[];
extern const u16 gUnk_0841DE60[];
extern const u16 gUnk_0841DE62[];
extern const struct SpriteTemplate gUnk_0841DE64;
extern const struct SpriteFrameTiles gUnk_0841DE68[];
extern const struct AnimCmd gUnk_0841DE88[];
extern const u16 gUnk_0841DE9C[];
extern const u8 gUnk_0841DEBC[];
extern const u8 gUnk_0841E23C[];
extern const struct SkitDialogLayout gUnk_0841E6D8[];
extern const s16 gUnk_0841E708[SKIT_FALL_LENGTH][2];        // x and y steps of a gem flying off
extern const s16 gUnk_0841E7B4[SKIT_SPARK_COUNT][3];        // x, y and first frame of the sparks
extern const struct AnimCmd gUnk_0841E808[];
extern const struct SpriteTemplate gUnk_0841E824;
extern const struct SkitCmdDef gUnk_0841E828[];
extern const struct BgTemplate gUnk_0841E998;

void Sub_080AFAE4(struct GameState *gs, s32 arg1, void (*callback)(void));
void Sub_080AFB44(struct GameState *gs, s32 arg1);
void Sub_080AFBB4(struct Task *task, void *arg);
s32 Sub_080AFC18(struct Skit *skit);
s32 Sub_080AFCA0(struct Skit *skit);
s32 Sub_080AFCDC(struct Skit *skit);
s32 Sub_080AFD70(struct Skit *skit);
s32 Sub_080AFE48(struct Skit *skit);
void Sub_080AFE8C(struct Skit *skit);
void Sub_080AFE98(struct Skit *skit, s32 anim);
s32 Sub_080AFF20(struct Skit *skit);
s32 Sub_080AFF24(struct Skit *skit);
void Sub_080AFF34(struct Skit *skit);
struct SpriteObj *Sub_080AFFD8(const struct SpriteTemplate *tpl, u8 priority, const struct MapOffset *pos, const struct SpriteFrameTiles *tiles);
void Sub_080B0028(struct Skit *skit);
void Sub_080B00C4(struct Skit *skit);
void Sub_080B0148(struct Skit *skit);
void Sub_080B0200(struct Skit *skit, struct SpriteObj *sprite, const struct MapOffset *pos, const struct AnimCmd *anim);
bool32 Sub_080B021C(struct Skit *skit, struct SpriteObj *sprite, const struct MapOffset *pos);
void Sub_080B0228(struct SpriteObj **sprite);
void Sub_080B024C(s32 id);
s32 Sub_080B0258(void);
void Sub_080B0264(struct Skit *skit, const struct SkitCmd *script);
void Sub_080B027C(struct Skit *skit);
void Sub_080B03A4(struct Skit *skit);
bool32 Sub_080B0430(struct Skit *skit);
void Sub_080B044C(struct Skit *skit);
void Sub_080B04F4(struct Skit *skit);
void Sub_080B0510(struct GameState *gs, const struct SkitCmd *cmd, struct Skit *skit);
void Sub_080B0598(struct Task *task, struct SkitScript *script);
s32 Sub_080B0698(struct SkitScript *script);
void Sub_080B06B4(struct GameState *gs, u16 mask);
void Sub_080B06C8(struct SpriteObj **sprite);
void Sub_080B06EC(struct SkitScript *script);

// Script commands
s32 Sub_080B06FC(struct SkitScript *script);
s32 Sub_080B0710(struct SkitScript *script);
s32 Sub_080B0750(struct SkitScript *script);
s32 Sub_080B076C(struct SkitScript *script);
s32 Sub_080B07AC(struct SkitScript *script);
s32 Sub_080B07CC(struct SkitScript *script);
s32 Sub_080B07E8(struct SkitScript *script);
s32 Sub_080B0824(struct SkitScript *script);
s32 Sub_080B0864(struct SkitScript *script);
s32 Sub_080B0934(struct SkitScript *script);
s32 Sub_080B099C(struct SkitScript *script);
s32 Sub_080B09F4(struct SkitScript *script);
s32 Sub_080B0AB8(struct SkitScript *script);
s32 Sub_080B0BB4(struct SkitScript *script);
s32 Sub_080B0BF4(struct SkitScript *script);
s32 Sub_080B0C2C(struct SkitScript *script);
s32 Sub_080B0C44(struct SkitScript *script);
s32 Sub_080B0C5C(struct SkitScript *script);
s32 Sub_080B0C80(struct SkitScript *script);
s32 Sub_080B0CA0(struct SkitScript *script);
s32 Sub_080B0CF0(struct SkitScript *script);
s32 Sub_080B0D0C(struct SkitScript *script);
s32 Sub_080B0D28(struct SkitScript *script);
s32 Sub_080B0D44(struct SkitScript *script);
s32 Sub_080B0D64(struct SkitScript *script);
s32 Sub_080B0DEC(struct SkitScript *script);
s32 Sub_080B0E10(struct SkitScript *script);
s32 Sub_080B0E2C(struct SkitScript *script);
s32 Sub_080B0E48(struct SkitScript *script);
s32 Sub_080B0E80(struct SkitScript *script);
s32 Sub_080B0EC4(struct SkitScript *script);
s32 Sub_080B0F04(struct SkitScript *script);
s32 Sub_080B0F4C(struct SkitScript *script);
s32 Sub_080B0F98(struct SkitScript *script);
s32 Sub_080B1098(struct SkitScript *script);
void Sub_080B10C4(struct Task *task, struct SkitSparks *sparks);
void Sub_080B117C(struct Task *task, struct SkitSparks *sparks);
s32 Sub_080B11AC(struct SkitScript *script);
s32 Sub_080B11CC(struct SkitScript *script);
s32 Sub_080B11EC(struct SkitScript *script);
s32 Sub_080B11FC(struct SkitScript *script);
s32 Sub_080B1204(struct SkitScript *script);
s32 Sub_080B1298(struct SkitScript *script);
s32 Sub_080B12B8(struct SkitScript *script);
s32 Sub_080B1370(struct SkitScript *script);
void Sub_080B1394(u16 distance, s32 frames);
void Sub_080B13D0(void);
void Sub_080B1400(struct Task *task, struct SkitScroll *scroll);
void Sub_080B143C(struct Task *task, struct SkitBlink *blink);
void Sub_080B14F0(void);
bool8 Sub_080B1534(struct SkitScript *script);
bool8 Sub_080B15E0(struct SkitScript *script);
s32 Sub_080B1658(struct SkitScript *script);
s32 Sub_080B1694(struct SkitScript *script);
void Sub_080B17AC(struct SkitScript *script);
s32 Sub_080B1820(struct SkitScript *script);

#endif // GUARD_ENGINE_AFAE4_H
