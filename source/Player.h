#ifndef PLAYER
#define PLAYER

#include "framework.h"

struct Asset;

struct Player
{
    Vector2 position = { 0.f, 0.f };
    float rotation = 0;
    Asset* pAsset = nullptr;
};

#endif