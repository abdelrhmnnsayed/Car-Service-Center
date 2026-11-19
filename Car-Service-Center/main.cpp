#include <cstdlib>
#include <ctime>
#include "Center.h"
#include "UI.h"

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    UI ui;

    // 5 diagnosis bays, 6 mechanical, 4 electrical, 3 wash bays (capacity 5 cars each).
    Center center(5, 6, 4, 3, 5);

    center.GenerateRandomCars(1000);

    bool interactive = ui.ReadModeIsInteractive();
    center.SimulateRandom(ui, interactive);

    return 0;
}
