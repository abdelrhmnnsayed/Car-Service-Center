#include <cstdlib>
#include <ctime>
#include "Center.h"
#include "UI.h"

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    UI ui;

    Center center;
    char inputFilename[256];
    char outputFilename[256];

    bool interactive = ui.ReadModeIsInteractive();
    ui.ReadInputFilename(inputFilename, 256);
    ui.ReadOutputFilename(outputFilename, 256);

    if (!center.LoadInputFile(inputFilename))
        return 1;

    center.Simulate(ui, interactive);

    if (!center.WriteOutputFile(outputFilename))
        return 1;

    if (!interactive)
        ui.PrintSilentEnd();

    return 0;
}
