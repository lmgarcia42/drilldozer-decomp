#ifndef GUARD_TITLE_SCREEN_H
#define GUARD_TITLE_SCREEN_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"

// Title screen: company logo, scrolling intro, title letters flying to their
// places, "press start" and the start of the demo.

#define TITLE_LETTER_COUNT  14
#define TITLE_SMOKE_COUNT   3
#define TITLE_NOTICE_COUNT  6

// TitleScreen.state
#define TITLE_STATE_ALLOC        0
#define TITLE_STATE_RESET        1
#define TITLE_STATE_LOGO         2
#define TITLE_STATE_LOGO_WAIT    3
#define TITLE_STATE_SCROLL       4
#define TITLE_STATE_SCROLL_DONE  5
#define TITLE_STATE_IMPACT       6
#define TITLE_STATE_SHAKE_1      7
#define TITLE_STATE_SHAKE_2      8
#define TITLE_STATE_SHAKE_3      9
#define TITLE_STATE_LETTERS_INIT 10
#define TITLE_STATE_ZOOM_IN      11
#define TITLE_STATE_FLASH        12
#define TITLE_STATE_SCREEN_INIT  13
#define TITLE_STATE_PRESS_START  14
#define TITLE_STATE_ZOOM_OUT     15
#define TITLE_STATE_TO_MENU      16
#define TITLE_STATE_TO_DEMO      17
#define TITLE_STATE_SKIP         18

struct TitleScreen
{
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 subState;
    /* 0x008 */ s32 timer;
    /* 0x00C */ s32 scroll;                 // 24.8
    /* 0x010 */ s32 demoTimer;
    /* 0x014 */ u16 scrollTimer;
    /* 0x016 */ u16 scrollStep;
    /* 0x018 */ struct MapOffset letterSteps[TITLE_LETTER_COUNT];
    /* 0x050 */ struct MapOffset letterRests[TITLE_LETTER_COUNT];   // spread over the first steps
    /* 0x088 */ u16 rotation;
    /* 0x08A */ u16 scale;
    /* 0x08C */ u8 blink;
    /* 0x08D */ u8 leaving;
    /* 0x08E */ u8 unk8E;
    /* 0x08F */ u8 lettersActive:1;
                u8 lettersCreated:1;
                u8 skippable:1;
                u8 smokeActive:1;
                u8 scrollPart1:1;
                u8 scrollPart2:1;
                u8 skipped:2;
    /* 0x090 */ u16 *tilemap0;
    /* 0x094 */ u16 *tilemap1;
    /* 0x098 */ u16 *tilemap2;
    /* 0x09C */ u8 *affineTilemap;
    /* 0x0A0 */ struct SpriteObj *letters[TITLE_LETTER_COUNT];
    /* 0x0D8 */ struct SpriteObj *smoke[TITLE_SMOKE_COUNT];
    /* 0x0E4 */ struct SpriteObj *notice[TITLE_NOTICE_COUNT];
    /* 0x0FC */ struct SpriteObj *drill;
    /* 0x100 */ s32 fadeStarted;
    /* 0x104 */ u8 unk104;
    /* 0x105 */ u8 unk105;
    /* 0x106 */ u8 unk106[2];
    /* 0x108 */ u8 smokeTimers[TITLE_SMOKE_COUNT];
};

extern u8 gUnk_03005444;                                    // 0x03005444

extern const u8 gTitleScrollSteps[][2];                     // 0x0827C9AC (speed, duration)
extern const u16 gUnk_0827C9D8[];                           // 0x0827C9D8
extern const u16 gUnk_0827D1D8[];                           // 0x0827D1D8
extern const u16 gUnk_0827F1D8[];                           // 0x0827F1D8
extern const u8 gUnk_08289458[];                            // 0x08289458
extern const u8 gUnk_0829AA58[];                            // 0x0829AA58
extern const u8 gUnk_0829B658[];                            // 0x0829B658
extern const u8 gUnk_0829E258[];                            // 0x0829E258
extern const u16 gUnk_082A2258[];                           // 0x082A2258
extern const u16 gUnk_082A2458[];                           // 0x082A2458
extern const u16 gUnk_082A2598[];                           // 0x082A2598
extern const u16 gUnk_082A2658[];                           // 0x082A2658
extern const u16 gUnk_082A2698[];                           // 0x082A2698
extern const u8 gUnk_082A2898[];                            // 0x082A2898
extern const u8 gUnk_082A7898[];                            // 0x082A7898
extern const u16 gUnk_082AC898[];                           // 0x082AC898
extern const struct BgTemplate gUnk_082AD0F8[];             // 0x082AD0F8
extern const u8 gTitleLetterKinds[];                        // 0x082AD104
extern const u8 gTitleLetterPriorities[];                   // 0x082AD112
extern const struct MapOffset gTitleLetterStarts[];         // 0x082AD120
extern const struct MapOffset gTitleLetterTargets[];        // 0x082AD158
extern const struct MapOffset gUnk_082AD190[];              // 0x082AD190
extern const struct SpriteTemplate gUnk_082AD1A0;           // 0x082AD1A0
extern const struct SpriteFrameTiles gUnk_082AD1A4[];       // 0x082AD1A4
extern const struct SpriteTemplate gUnk_082AD1BC;           // 0x082AD1BC
extern const struct SpriteFrameTiles gUnk_082AD1C0[];       // 0x082AD1C0
extern const struct AnimCmd gUnk_082AD1E0[];                // 0x082AD1E0
extern const struct AnimCmd gUnk_082AD1E8[];                // 0x082AD1E8
extern const struct AnimCmd gUnk_082AD1F0[];                // 0x082AD1F0
extern const struct AnimCmd gUnk_082AD204[];                // 0x082AD204
extern const struct AnimCmd gUnk_082AD20C[];                // 0x082AD20C
extern const struct AnimCmd gUnk_082AD214[];                // 0x082AD214
extern const struct AnimCmd gUnk_082AD21C[];                // 0x082AD21C
extern const struct AffineAnimCmd *const gUnk_082AD24C[];   // 0x082AD24C
extern const struct AffineAnimCmd *const gUnk_082AD294[];   // 0x082AD294
extern const struct SpriteTemplate gUnk_082AD298;           // 0x082AD298
extern const struct SpriteFrameTiles gUnk_082AD29C[];       // 0x082AD29C
extern const struct SpriteFrameTiles gUnk_082AD2A4[];       // 0x082AD2A4
extern const struct SpriteFrameTiles gUnk_082AD2AC[];       // 0x082AD2AC
extern const struct AnimCmd gUnk_082AD2B4[];                // 0x082AD2B4
extern const struct SpriteTemplate gUnk_082AD2C0;           // 0x082AD2C0
extern const struct SpriteFrameTiles gUnk_082AD2C4[];       // 0x082AD2C4
extern const struct SpriteFrameTiles gUnk_082AD2CC[];       // 0x082AD2CC
extern const struct SpriteFrameTiles gUnk_082AD2D4[];       // 0x082AD2D4
extern const struct SpriteFrameTiles gUnk_082AD2DC[];       // 0x082AD2DC
extern const struct SpriteFrameTiles gUnk_082AD2E4[];       // 0x082AD2E4
extern const struct SpriteFrameTiles gUnk_082AD2EC[];       // 0x082AD2EC
extern const struct AnimCmd gUnk_082AD2F4[];                // 0x082AD2F4
extern const u16 gUnk_082AD700[];                           // 0x082AD700
extern const struct SpriteTemplate gUnk_082AD900;           // 0x082AD900
extern const struct SpriteFrameTiles gUnk_082AD904[];       // 0x082AD904
extern const struct AnimCmd gUnk_082AD90C[];                // 0x082AD90C
extern const struct MapOffset gUnk_082AD918;                // 0x082AD918
extern const struct AffineAnimCmd *const gUnk_082ADAA4[];   // 0x082ADAA4

void Sub_080324A4(void);
void Sub_080324E0(struct TitleScreen *title);
void Sub_08032590(struct Task *task, struct TitleScreen *title);
void Sub_08032CD8(void);
bool32 Sub_08032DA0(struct TitleScreen *title);
void Sub_08032E24(struct TitleScreen *title, u8 useAffine);
void Sub_08032E54(struct TitleScreen *title, u8 useAffine);
bool32 Sub_08032E94(struct TitleScreen *title);
void Sub_08032F08(struct TitleScreen *title);
bool32 Sub_08032F7C(struct TitleScreen *title);
void Sub_08033014(struct TitleScreen *title);
void Sub_08033044(struct TitleScreen *title);
void Sub_0803306C(struct TitleScreen *title);
void Sub_08033094(struct TitleScreen *title);
void Sub_080330BC(struct TitleScreen *title);
bool32 Sub_08033128(struct TitleScreen *title);
void Sub_0803317C(struct TitleScreen *title);
void Sub_0803323C(struct TitleScreen *title, u8 step);
bool32 Sub_080332A0(struct TitleScreen *title, u8 mode);
void Sub_0803332C(struct TitleScreen *title);
bool32 Sub_0803335C(struct TitleScreen *title);
bool32 Sub_08033380(struct TitleScreen *title);

// Title letters
void Sub_08033518(struct TitleScreen *title);
struct SpriteObj *Sub_080335A0(u8 index);
struct SpriteObj *Sub_08033608(const struct SpriteTemplate *tpl, u8 priority, const struct MapOffset *pos, const struct SpriteFrameTiles *tiles, u8 tileCount);
void Sub_08033650(struct SpriteObj **sprite);
void Sub_08033674(struct TitleScreen *title);
void Sub_08033728(struct TitleScreen *title);

// Backgrounds
void Sub_08033804(void);
void Sub_08033824(struct TitleScreen *title);
void Sub_08033854(struct TitleScreen *title);
void Sub_08033870(struct TitleScreen *title, u8 useAffine);

// Smoke
void Sub_080338C8(struct TitleScreen *title);
void Sub_08033970(struct TitleScreen *title);
void Sub_0803398C(struct TitleScreen *title);
void Sub_080339B4(struct TitleScreen *title);
void Sub_08033A00(struct TitleScreen *title, s16 offsetA, s16 offsetB);

// Scrolling tilemap
void Sub_08033A38(struct TitleScreen *title);
void Sub_08033A7C(struct TitleScreen *title);
void Sub_08033AB8(struct TitleScreen *title);

void Sub_08033AF4(void);
void Sub_08033B2C(struct TitleScreen *title);
bool32 Sub_08033BC4(struct TitleScreen *title, u8 index);

// Copyright notice and the spinning drill
void Sub_08033C68(struct TitleScreen *title);
void Sub_08033D68(struct TitleScreen *title);
void Sub_08033D84(struct TitleScreen *title);
void Sub_08033DAC(struct TitleScreen *title);
void Sub_08033E00(struct TitleScreen *title);
struct SpriteObj *Sub_08033E30(struct TitleScreen *title);
void Sub_08033E58(struct TitleScreen *title);

#endif // GUARD_TITLE_SCREEN_H
