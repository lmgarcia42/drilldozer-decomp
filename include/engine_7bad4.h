#ifndef GUARD_ENGINE_7BAD4_H
#define GUARD_ENGINE_7BAD4_H

#include "engine_7b020.h"

// Sprites shared by the menu screens: sliding level cards, the screen title,
// the arrows, the hand and list cursors, the menu icons and the buttons.

#define MENU_BUTTON_COUNT  3

struct MenuTitle
{
    /* 0x0 */ u16 tileNums[2];
    /* 0x4 */ struct SpriteObj *sprites[2];
};

struct MenuArrows
{
    /* 0x0 */ u8 kind;              // index into gUnk_083828BC
    /* 0x2 */ u16 tileNum;
    /* 0x4 */ u8 hidden;
    /* 0x8 */ struct SpriteObj *sprites[2];
};

// 16.16 fixed point
union CursorFixed
{
    s32 raw;
    struct {
        u16 fraction;
        s16 whole;
    } part;
};

struct CursorStep
{
    /* 0x0 */ union CursorFixed x;
    /* 0x4 */ union CursorFixed y;
};

struct MenuCursor
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 timer;
    /* 0x02 */ u8 delay;            // frames before it starts to move
    /* 0x04 */ u16 tileNum;
    /* 0x08 */ float speed;         // 0 until the move starts
    /* 0x0C */ float distance;
    /* 0x10 */ struct Vec2s from;
    /* 0x14 */ struct Vec2s to;
    /* 0x18 */ struct CursorStep step;
    /* 0x20 */ bool32 moving;
    /* 0x24 */ struct SpriteObj *sprite;
};

struct ListCursor
{
    /* 0x00 */ u8 unk00[2];
    /* 0x02 */ u16 tileNum;         // shared by both cursors
    /* 0x04 */ u8 timer;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 spacing;          // pixels between two lines
    /* 0x07 */ u8 count;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ u8 unk10[0x18];
};

struct MenuIcon
{
    /* 0x0 */ u8 index;
    /* 0x2 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct MenuButton
{
    /* 0x0 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
    /* 0x8 */ u8 kind;              // index into gUnk_08382B74
    /* 0x9 */ u8 id;
    /* 0xC */ bool32 pressed;
};

struct MenuArrow
{
    /* 0x0 */ u8 kind;              // index into gUnk_083828BC
    /* 0x2 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct MenuIconGfx
{
    /* 0x0 */ const u16 *palette;
    /* 0x4 */ const void *tiles;
    /* 0x8 */ const struct AnimCmd *anim;
};

extern struct MenuTitle *gUnk_02036110;
extern struct MenuArrows *gUnk_02036114;
extern struct MenuCursor *gUnk_02036118;
extern struct ListCursor *gUnk_0203611C[2];
extern struct MenuButton *gUnk_02036124[MENU_BUTTON_COUNT];
extern struct MenuArrow *gUnk_02036130;

extern const u8 gUnk_082C377C[];
extern const u8 gUnk_08362C70[];
extern const struct MenuIconGfx gUnk_083743C0[];
extern const u8 gUnk_08377704[];
extern const u8 gUnk_08377904[];
extern const u8 gUnk_08377B04[];
extern const u16 gUnk_08377B84[][16];
extern const u8 gUnk_08377BC4[];
extern const u8 gUnk_08377C44[];
extern const u8 gUnk_08379444[];
extern const u16 gUnk_083796C4[];
extern const struct AnimCmd *const gUnk_083826D8[];
extern const struct AnimCmd *const gUnk_08382718[];
extern const struct AnimOffsetCmd *const gUnk_083828BC[];
extern const struct AnimOffsetCmd *const gUnk_0838290C[];
extern const struct AnimOffsetCmd *const gUnk_08382920[];
extern const struct AnimCmd *const gUnk_08382B74[];         // idle, then pressed

void Sub_0807BAD4(struct Task *task, void *data);
void Sub_0807BBA0(struct Task *task, void *data);
void Sub_0807BC68(u8 kind, s16 x, s16 y, u8 palSlot);
void Sub_0807BE4C(u8 index);
void Sub_0807BE88(void);
void Sub_0807BEB0(void);
void Sub_0807BF00(u8 hidden);
void Sub_0807BF18(u8 kind, s16 x1, s16 y1, s16 x2, s16 y2, u8 palSlot);
void Sub_0807C0BC(u8 palSlot);
void Sub_0807C0E4(s16 cursor, s16 first, s16 last);
void Sub_0807C1A4(s16 cursorA, s16 endA, s16 cursorB, s16 endB);
void Sub_0807C218(void);
void Sub_0807C274(u8 hidden);
void Sub_0807C280(s16 x1, s16 y1, s16 x2, s16 y2);
void Sub_0807C2B4(u8 kind);
void Sub_0807C2CC(s16 x, s16 y, u8 palSlot);
bool32 Sub_0807C3DC(void);
void Sub_0807C408(void);
void Sub_0807C43C(u8 hidden);
void Sub_0807C458(struct Vec2s from, struct Vec2s to);
void Sub_0807C464(struct Vec2s from, struct Vec2s to, s32 delay);
void Sub_0807C4A4(struct Task *task, void *data);
void Sub_0807C554(u8 palSlot, u8 index);
void Sub_0807C584(u8 id, s16 x, s16 y, u8 palSlot, u8 spacing, u8 count);
void Sub_0807C6CC(u8 id);
void Sub_0807C704(u8 id, u8 hidden);
void Sub_0807C724(u8 id, u8 cursor);
void Sub_0807C784(struct MenuIcon *icon, u8 index, s16 x, s16 y, u8 palSlot);
void Sub_0807C87C(struct MenuIcon *icon);
u8 Sub_0807C898(u8 kind, s16 x, s16 y, u8 palSlot);
void Sub_0807C9BC(u8 id);
bool32 Sub_0807C9F4(u8 id);
void Sub_0807CA28(u8 id);
void Sub_0807CA50(u8 id);
void Sub_0807CA9C(u8 id, u8 hidden);
void Sub_0807CABC(u8 kind, s16 x, s16 y, u8 palSlot);
void Sub_0807CBD8(void);
void Sub_0807CC04(u8 hidden);
void Sub_0807CC20(void);

#endif // GUARD_ENGINE_7BAD4_H
