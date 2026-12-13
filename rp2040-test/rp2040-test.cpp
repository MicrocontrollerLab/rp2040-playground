
#include "src/app/setup.h"
#include "src/app/loop.h"

int main()
{
    setup();

    while (true)
    {
        loop();
    }
}
