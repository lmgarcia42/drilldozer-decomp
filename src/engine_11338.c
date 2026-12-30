#include "engine_11338.h"

extern void Sub_0800E014(struct Room *room, struct MapRect *out);
extern u8 Sub_0800E14C(struct Room *room, s16 *x);
extern u8 Sub_0800E15C(struct Room *room, s16 *y);
extern void Sub_0800E17C(s16 x, s16 y);

// 0x08011338
void Sub_08011338(struct Player *player, s16 x, s16 y, s16 dx, s16 dy, s16 targetX, s16 targetY)
{
    struct MapRect cameraRect;
    struct MapRect screenRect;
    s16 relX;
    s16 relY;

    if (!Sub_0800FDFC(player->room, &cameraRect))
    {
        Sub_0800E014(player->room, &screenRect);
        relX = x - screenRect.left;
        relY = y - screenRect.top;

        if (dx == 0)
        {
            if (relX < targetX)
                dx--;
            else if (relX > targetX)
                dx = 1;
        }
        if (Sub_0800E14C(player->room, &dx) == 2)
            dx = 0;
        else if (relX < targetX && dx > 0)
            dx = 0;
        else if (relX > targetX && dx < 0)
            dx = 0;

        if (dy == 0)
        {
            if (relY < targetY)
                dy--;
            else if (relY > targetY)
                dy = 1;
        }
        if (Sub_0800E15C(player->room, &dy) == 2)
            dy = 0;
        else if (relY < targetY && dy > 0)
            dy = 0;
        else if (relY > targetY && dy < 0)
            dy = 0;
    }
    else
    {
        Sub_0800E014(player->room, &screenRect);
        relX = x - screenRect.left;
        relY = y - screenRect.top;

        if (dx == 0)
        {
            if (relX < targetX)
                dx--;
            else if (relX > targetX)
                dx++;
        }
        if (screenRect.left + dx < cameraRect.left)
            dx += cameraRect.left - (screenRect.left + dx);
        else if (screenRect.right + dx > cameraRect.right)
            dx += cameraRect.right - (screenRect.right + dx);
        if (Sub_0800E14C(player->room, &dx) == 2)
            dx = 0;
        else if (dx > 0 && relX < targetX)
            dx = 0;
        else if (dx < 0 && relX > targetX)
            dx = 0;

        if (dy == 0)
        {
            if (relY < targetY)
                dy--;
            else if (relY > targetY)
                dy++;
        }
        if (screenRect.top + dy < cameraRect.top)
            dy += cameraRect.top - (screenRect.top + dy);
        else if (screenRect.bottom + dy > cameraRect.bottom)
            dy -= (screenRect.bottom + dy) - cameraRect.bottom;
        if (Sub_0800E15C(player->room, &dy) == 2)
            dy = 0;
        else if (dy > 0 && relY < targetY)
            dy = 0;
        else if (dy < 0 && relY > targetY)
            dy = 0;
    }

    Sub_0800E17C(dx, dy);
}

// 0x08011600
void Sub_08011600(struct Player *player, s16 *dx, s16 *dy)
{
    struct MapRect cameraRect;
    struct MapRect screenRect;

    if (!Sub_0800FDFC(player->room, &cameraRect))
    {
        if (Sub_0800E14C(player->room, dx) == 2)
            *dx = 0;
        if (Sub_0800E15C(player->room, dy) == 2)
            *dy = 0;
    }
    else
    {
        Sub_0800E014(player->room, &screenRect);
        if (screenRect.left + *dx < cameraRect.left)
            *dx += cameraRect.left - (screenRect.left + *dx);
        else if (screenRect.right + *dx > cameraRect.right)
            *dx += cameraRect.right - (screenRect.right + *dx);
        if (Sub_0800E14C(player->room, dx) == 2)
            *dx = 0;

        if (screenRect.top + *dy < cameraRect.top)
            *dy += cameraRect.top - (screenRect.top + *dy);
        else if (screenRect.bottom + *dy > cameraRect.bottom)
            *dy -= (screenRect.bottom + *dy) - cameraRect.bottom;
        if (Sub_0800E15C(player->room, dy) == 2)
            *dy = 0;
    }
}
