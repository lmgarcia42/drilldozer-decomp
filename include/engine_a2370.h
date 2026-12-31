#ifndef GUARD_ENGINE_A2370_H
#define GUARD_ENGINE_A2370_H

#include "engine_5b9f0.h"
#include "engine_7bad4.h"
#include "input.h"
// save.h returns this as u8, but the callers here treat it as 32-bit
#define Sub_0802C690 Sub_0802C690U8
#include "save.h"
#undef Sub_0802C690

// The save file menu shown after the title screen: three files that can be
// played, copied and erased, and the sound and rumble settings.

#define FILE_COUNT              3
#define FILE_ICON_COUNT         7
#define FILE_MENU_LABEL_COUNT   12

// FileMenu.cursor. The first entries are the files.
#define FILE_MENU_ENTRY_ACTION  3               // copy or erase, only when there is a file
#define FILE_MENU_ENTRY_SOUND   4
#define FILE_MENU_ENTRY_RUMBLE  5

// FileMenu.state, indices into gUnk_083FB694
enum
{
    FILE_MENU_INIT,
    FILE_MENU_LOAD,
    FILE_MENU_SHOW,
    FILE_MENU_START_FILE,
    FILE_MENU_BACK,
    FILE_MENU_SELECT,
    FILE_MENU_SLIDE_OUT,
    FILE_MENU_COPY,
    FILE_MENU_ERASE
};

// FileMenu.mode
enum
{
    FILE_MODE_NORMAL,
    FILE_MODE_COPY,
    FILE_MODE_ERASE
};

struct FileSprite
{
    /* 0x0 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct FileInfo
{
    /* 0x0 */ u8 exists;
    /* 0x1 */ u8 isMarked;
    /* 0x2 */ u8 iconCount;
    /* 0x3 */ u8 map;
    /* 0x4 */ u8 isCleared;
    /* 0x5 */ u8 chapter;                       // index into gUnk_0847344C
    /* 0x6 */ u8 unk6[2];
};

struct FileMenu
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ struct Task *task;
    /* 0x0008 */ u8 secretPressed;              // until all buttons are released
    /* 0x0009 */ u8 hasSave;
    /* 0x000A */ u8 state;
    /* 0x000B */ u8 step;
    /* 0x000C */ u8 nextStep;
    /* 0x000D */ u8 slide;                      // step of the yes/no box, or distance of the files
    /* 0x000E */ u8 startsNewGame;
    /* 0x000F */ u8 blinkTimer;
    /* 0x0010 */ u8 isLeaving;
    /* 0x0011 */ u8 pickingTarget;
    /* 0x0012 */ u8 targetFile;
    /* 0x0013 */ u8 mode;
    /* 0x0014 */ u8 choice;
    /* 0x0015 */ u8 stereo;
    /* 0x0016 */ u8 action;                     // 0: copy, 1: erase
    /* 0x0017 */ u8 rumble;
    /* 0x0018 */ u8 cursor;
    /* 0x0019 */ u8 sourceFile;
    /* 0x001A */ u8 lastCursor;
    /* 0x001B */ u8 lastEntry;
    /* 0x001C */ u8 anyFile;
    /* 0x001D */ u8 cursorAnim;
    /* 0x001E */ u8 unk001E[2];
    /* 0x0020 */ u8 windowIds[FILE_COUNT];
    /* 0x0024 */ struct FileInfo files[FILE_COUNT];
    /* 0x003C */ u8 confirmButton;
    /* 0x003D */ u8 cancelButton;
    /* 0x0040 */ struct FileSprite frame;       // around the selected file
    /* 0x0048 */ struct FileSprite frameEnd;
    /* 0x0050 */ struct FileSprite hand;
    /* 0x0058 */ struct FileSprite labels[FILE_MENU_LABEL_COUNT];
    /* 0x00B8 */ struct FileSprite marks[FILE_COUNT];
    /* 0x00D0 */ struct DrillIcon icons[FILE_COUNT][FILE_ICON_COUNT];
    /* 0x0178 */ struct FileSprite areas[FILE_COUNT];
    /* 0x0190 */ u8 tilemap3[0x1000];
    /* 0x1190 */ u8 tilemap1[0x2000];
    /* 0x3190 */ u8 tilemap2[0x2000];
    /* 0x5190 */ u8 tilemap0[0x1000];
};

// One of the texts and settings below the files
struct FileMenuLabel
{
    /* 0x0 */ const void *tiles;
    /* 0x4 */ u16 size;
    /* 0x6 */ u8 shape;
    /* 0x7 */ u8 objSize;
    /* 0x8 */ s16 x;
    /* 0xA */ s16 y;
    /* 0xC */ u8 entry;
};

typedef bool32 (*FileMenuFunc)(struct Task *task, struct FileMenu *menu);

extern u8 gUnk_02039188;                                    // the two settings below are valid
extern u8 gUnk_02039189;                                    // stereo
extern u8 gUnk_0203918A;                                    // rumble
extern u8 gUnk_03005710;                                    // frames to wait while saving

extern const u16 gUnk_083F4D14[];
extern const u16 gUnk_083F4D34[];                           // blinking colors
extern const u16 gUnk_083F4D74[];                           // selected file
extern const u16 gUnk_083F4D94[];                           // other files
extern const u16 gUnk_083F4DB4[];                           // file to copy to
extern const u16 gUnk_083F4DD4[];                           // blinking colors
extern const u8 gUnk_083F4DF4[];
extern const u8 gUnk_083F53CC[];
extern const u8 gUnk_083F570C[];
extern const u8 gUnk_083F58B0[];
extern const u8 gUnk_083F5FFC[];
extern const struct WindowTemplate gUnk_083FB664[];
extern const struct BgTemplate gUnk_083FB684[];
extern const FileMenuFunc gUnk_083FB694[];

u32 Sub_0802C690(u8 slot);

void Sub_080A2370(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A23EC(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2500(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2524(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A25F0(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2760(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2870(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2AAC(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2C0C(struct Task *task, struct FileMenu *menu);
bool32 Sub_080A2FF8(struct Task *task, struct FileMenu *menu);
void Sub_080A330C(struct FileMenu *menu, u8 state);
bool32 Sub_080A3330(struct FileMenu *menu);
void Sub_080A3468(struct SpriteObj *sprite);
bool32 Sub_080A3480(struct FileMenu *menu);                 // Open the yes/no box, TRUE when done
bool32 Sub_080A35D4(struct FileMenu *menu);                 // Close the yes/no box, TRUE when done
void Sub_080A372C(struct FileMenu *menu);
void Sub_080A381C(struct FileMenu *menu);
void Sub_080A3844(struct FileMenu *menu);
void Sub_080A3F98(struct FileMenu *menu);
void Sub_080A3FF4(struct FileMenu *menu);
void Sub_080A4050(struct FileMenu *menu, u8 message);
void Sub_080A40A0(struct FileMenu *menu);
void Sub_080A41EC(struct FileMenu *menu);
void Sub_080A4300(struct FileMenu *menu);
void Sub_080A43E0(struct FileSprite *frame, struct FileSprite *frameEnd, s16 x, s16 y, u8 palSlot);
void Sub_080A4580(struct FileSprite *frame, struct FileSprite *frameEnd, struct FileMenu *menu, u8 cursor, u8 oldCursor, u8 mode);
void Sub_080A4670(struct FileSprite *frame, struct FileSprite *frameEnd);
void Sub_080A46AC(struct FileSprite *hand, s16 x, s16 y, u8 palSlot);
void Sub_080A47AC(struct FileSprite *hand, u8 file, u8 mode);
void Sub_080A47FC(struct FileSprite *hand);
void Sub_080A4820(struct FileMenu *menu, u8 palSlot);
void Sub_080A4914(struct FileMenu *menu, u8 palSlot);
void Sub_080A4BA0(struct FileMenu *menu);
void Sub_080A4BDC(struct FileMenu *menu, u8 palSlot);
void Sub_080A4D00(struct FileMenu *menu);
void Sub_080A4D54(struct FileMenu *menu);
void Sub_080A4D84(struct FileMenu *menu, u8 palSlot);
void Sub_080A4EA0(struct FileMenu *menu);
void Sub_080A4F10(struct FileMenu *menu);
void Sub_080A4F40(struct FileMenu *menu, u8 palSlot);
void Sub_080A50E4(struct FileMenu *menu);
void Sub_080A512C(void);

#endif // GUARD_ENGINE_A2370_H
