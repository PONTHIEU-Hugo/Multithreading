#include <iostream>
#include "Assets.h"
#include "App.h"
#include "AtomicVector.h"

struct Vector2F
{
    int x = 0 , y = 0;

    void AddX(int _x)
    {
        x += _x;
        std::cout << x << "  " << std::endl;
    }
    void Addy(int _y)
    {
        y += _y;
        std::cout << y << "  " << std::endl;
    }
    void AddBoth(int _x, int _y)
    {
        x += _x;
        y += _y;

        std::cout << x << "  " << y << std::endl;
    }
};
int main()
{
    Vector2F vec;
   

    /* exemple du Atomic Vector
    AVector av;
    av.add([&vec]() { vec.AddX(10); });
    av.add([&vec]() { vec.Addy(10); });
    av.add([&vec]() { vec.AddBoth(5,5); });

    av.executeAll();
    */

    ASSET_MANAGER;

    App app("Musou", { 1280, 720 });
    app.Run();

    RELEASE_ASSET_MANAGER;
    return 0;
}