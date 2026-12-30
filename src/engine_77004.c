#include "engine_42000.h"
#include "engine_4804c.h"

// Work area of the class whose callbacks are at 0x08231A24
struct EnemyRollerArea
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct MapRect area;
};

extern const struct MapRect gUnk_08364D8C;   // 0x08364D8C
extern const s8 gUnk_08364D94[][2];          // 0x08364D94

// 0x08077004
void Sub_08077004(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyRollerArea *work = ENEMY_WORK(enemy, EnemyRollerArea);
    s32 range = spawn->param >> 8;
    s32 distance;
    s32 i;

    Sub_0801AED0(enemy, gUnk_08364D8C.bottom);
    Sub_08048618(&enemy->body, &enemy->pos, &gUnk_08364D8C);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_08012C08(&work->area, &enemy->pos, 16, 16);

    distance = (range + 1) * 16;
    for (i = 0; i < 2; i++)
    {
        switch (gUnk_08364D94[(u8)spawn->param][i])
        {
        case 0:
            work->area.top = enemy->pos.y - distance;
            break;
        case 1:
            work->area.bottom = enemy->pos.y + distance;
            break;
        case 2:
            work->area.left = enemy->pos.x - distance;
            break;
        case 3:
            work->area.right = enemy->pos.x + distance;
            break;
        }
    }
}
