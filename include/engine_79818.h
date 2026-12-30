#ifndef GUARD_ENGINE_79818_H
#define GUARD_ENGINE_79818_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "input.h"
#include "window.h"
#include "text.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"
#include "game_state.h"

// The area select screen: pick an area, then one of its levels, then confirm.

#define AREA_COUNT             7
#define AREA_EXTRA             6        // reached from the end of the list once open
#define AREA_LEVEL_COUNT       3
#define LEVEL_TREASURE_COUNT   3
#define LEVEL_FLAG_COUNT       19

#define TREASURE_NONE          99
#define MAP_NONE               0xF8
#define LEVEL_FLAG_ALWAYS      0xFE

// AreaSelect.state (index into gUnk_083774CC)
enum
{
    AREA_SELECT_STATE_INIT,
    AREA_SELECT_STATE_LOAD,
    AREA_SELECT_STATE_SHOW,
    AREA_SELECT_STATE_LEAVE,
    AREA_SELECT_STATE_AREA,
    AREA_SELECT_STATE_CONFIRM,
    AREA_SELECT_STATE_LEVEL,
    AREA_SELECT_STATE_OPEN_CONFIRM,
    AREA_SELECT_STATE_CLOSE_CONFIRM
};

// AreaSelect.areaStatus
enum
{
    AREA_STATUS_LOCKED,
    AREA_STATUS_OPEN,
    AREA_STATUS_CLEARED
};

struct AreaSelect
{
    /* 0x0000 */ u8 state;
    /* 0x0001 */ u8 step;
    /* 0x0002 */ u8 comboHeld;
    /* 0x0003 */ u8 altPalette;
    /* 0x0004 */ u8 extraOpen;
    /* 0x0005 */ u8 area;
    /* 0x0006 */ u8 firstArea;
    /* 0x0007 */ u8 lastArea;
    /* 0x0008 */ u8 areaCount;
    /* 0x0009 */ u8 level;
    /* 0x000A */ u8 confirmCursor;      // 0: yes, 1: no
    /* 0x000B */ u8 buttonA;
    /* 0x000C */ u8 buttonB;
    /* 0x000D */ u8 levelOpen[AREA_LEVEL_COUNT];
    /* 0x0010 */ u8 nextMode;           // how the main menu is entered next
    /* 0x0012 */ u16 tileNum;
    /* 0x0014 */ u8 levelFlags[LEVEL_FLAG_COUNT];
    /* 0x0027 */ u8 levelNew[LEVEL_FLAG_COUNT];
    /* 0x003A */ u8 areaOpen[AREA_COUNT];
    /* 0x0041 */ u8 areaStatus[AREA_COUNT];
    /* 0x0048 */ u8 lastLevelOpen[AREA_COUNT + 1];
    /* 0x0050 */ struct SpriteObj *markers[AREA_COUNT];
    /* 0x006C */ struct Task *task;
    /* 0x0070 */ u8 tilemap0[0x1000];
    /* 0x1070 */ u8 tilemap1[0x1000];
    /* 0x2070 */ u8 tilemap2[0x2000];
};

struct AreaInfo
{
    /* 0x00 */ u8 levelCount;
    /* 0x04 */ s32 maps[AREA_LEVEL_COUNT];
    /* 0x10 */ const u8 *names[AREA_LEVEL_COUNT];
};

struct AreaText
{
    /* 0x00 */ const u8 *title;
    /* 0x04 */ const u8 *levels[AREA_LEVEL_COUNT];
    /* 0x10 */ const u8 *locked[AREA_LEVEL_COUNT];
    /* 0x1C */ const u8 *confirm[AREA_LEVEL_COUNT];
};

typedef s32 (*AreaSelectFunc)(struct Task *task, struct AreaSelect *select);

extern const u16 gUnk_08374504[];
extern const u8 gUnk_083745A4[];
extern const u8 gUnk_083751FC[];
extern const u8 gUnk_08376318[];
extern const u8 gUnk_08376790[];
extern const u8 gUnk_083768D8[];
extern const u8 gUnk_08376B6C[];
extern const u16 gUnk_08376E6C[];
extern const u8 gUnk_08376E95[];
extern const u8 gUnk_0837730C[];
extern const u8 gUnk_08377310[];
extern const u8 gUnk_08377318[];
extern const u8 gUnk_08377324[];
extern const u8 gUnk_08377328[];
extern const struct AreaText gUnk_08377364[AREA_COUNT];
extern const struct WindowTemplate gUnk_0837747C[];
extern const struct BgTemplate gUnk_083774A4[];
extern const u8 *const gUnk_083774C0[];                     // text colors
extern const AreaSelectFunc gUnk_083774CC[];
extern const u8 gUnk_083774F0[60];                          // an empty text
extern const u8 gUnk_0837752C[AREA_COUNT][AREA_LEVEL_COUNT][LEVEL_TREASURE_COUNT];
extern const u8 gUnk_0837756B[][10];                        // level numbers
extern const struct AnimCmd gUnk_08377594[];
extern const struct AnimCmd gUnk_0837759C[];
extern const struct Vec2s gUnk_083775FC[];                  // areas, then yes and no
extern const u8 gUnk_08377620[];                            // game flags that open the areas
extern const struct AreaInfo gUnk_08377628[AREA_COUNT];
extern const u8 gUnk_083776EC[AREA_COUNT][AREA_LEVEL_COUNT]; // game flags that open the levels
extern const u8 gUnk_08473378[];
extern const u8 gUnk_0847337C[];
extern const u8 gUnk_0847338C[];
extern const u8 gUnk_0847343C[];

void Sub_08079818(struct Task *task, struct AreaSelect *select);
s32 Sub_08079854(struct Task *task, struct AreaSelect *select);
s32 Sub_08079874(struct Task *task, struct AreaSelect *select);
s32 Sub_08079894(struct Task *task, struct AreaSelect *select);
s32 Sub_08079954(struct Task *task, struct AreaSelect *select);
s32 Sub_080799F0(struct Task *task, struct AreaSelect *select);
s32 Sub_08079BBC(struct Task *task, struct AreaSelect *select);
s32 Sub_08079D78(struct Task *task, struct AreaSelect *select);
s32 Sub_08079F24(struct Task *task, struct AreaSelect *select);
s32 Sub_0807A07C(struct Task *task, struct AreaSelect *select);
void Sub_0807A1D4(struct AreaSelect *select);
void Sub_0807A2B8(struct AreaSelect *select);
bool32 Sub_0807A2D4(struct AreaSelect *select);
void Sub_0807A3F4(struct AreaSelect *select, u32 state);
void Sub_0807A3FC(struct AreaSelect *select, s32 showLevel);
void Sub_0807A4B0(struct AreaSelect *select);
void Sub_0807A51C(struct AreaSelect *select);
void Sub_0807A574(struct AreaSelect *select);
void Sub_0807A6C4(struct AreaSelect *select);
void Sub_0807A71C(struct AreaSelect *select);
void Sub_0807A8B0(u8 *dest, u8 area, u8 level);
void Sub_0807A8FC(u8 *dest, u8 area, u8 level);
void Sub_0807A984(u8 *dest, u8 area, u8 level);
bool32 Sub_0807A9D8(struct GameState *gs, s32 area);
bool32 Sub_0807AA80(struct GameState *gs, s32 area, s32 lastLevelOpen);
bool32 Sub_0807AB60(struct GameState *gs, s32 area);
void Sub_0807AC34(struct AreaSelect *select, u8 palSlot);
void Sub_0807AD60(struct AreaSelect *select);
void Sub_0807ADC8(struct AreaSelect *select);
void Sub_0807ADF4(void);

#endif // GUARD_ENGINE_79818_H
