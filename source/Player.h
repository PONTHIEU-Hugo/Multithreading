#ifndef PLAYER
#define PLAYER

#include "framework.h"

struct Asset;

struct Player
{
    Vector2 position = { 0.f, 0.f };
    Vector2 speed = {100, 100};
    float rotation = 0;
    Asset* pAsset = nullptr;
};

#endif