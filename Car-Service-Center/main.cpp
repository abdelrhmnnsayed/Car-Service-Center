#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <fstream>
#include <iostream>
#include "Center.h"
#include "UI.h"

static bool FileExists(const char* path)
{
    std::ifstream file(path);
    return file.is_open();
}

static bool HasDirectory(const char* path)
{
    return std::strchr(path, '/') != nullptr || std::strchr(path, '\\') != nullptr;
}

// A bare input file name that is not in the current folder is looked for in the
// "Input-Output Files" folder. The path that was found (or the name as typed) goes in 'resolved'.
static void ResolveInputPath(const char* filename, char* resolved, int size)
{
    const char* prefixes[] = { "", "Input-Output Files\\", "..\\Input-Output Files\\", "..\\..\\Input-Output Files\\" };

    if (!HasDirectory(filename))
    {
        for (const char* prefix : prefixes)
        {
            std::snprintf(resolved, size, "%s%s", prefix, filename);

            if (FileExists(resolved))
                return;
        }
    }

    std::snprintf(resolved, size, "%s", filename);
}

// A path typed by the user is respected. A bare file name is saved beside the input file,
// so the outputs go into the Test cases folder next to their inputs.
static void ResolveOutputPath(const char* filename, const char* inputPath, char* resolved, int size)
{
    const char* separator = nullptr;

    for (const char* p = inputPath; *p != '\0'; p++)
    {
        if (*p == '/' || *p == '\\')
            separator = p;
    }

    if (HasDirectory(filename) || separator == nullptr)
    {
        std::snprintf(resolved, size, "%s", filename);
        return;
    }

    int folderLength = static_cast<int>(separator - inputPath) + 1;
    std::snprintf(resolved, size, "%.*s%s", folderLength, inputPath, filename);
}

int main()
{
    srand(static_cast<unsigned int>(time(nullptr)));

    UI ui;
    Center center;

    char inputFilename[256];
    char outputFilename[256];
    char inputPath[256];
    char outputPath[256];

    bool interactive = ui.ReadModeIsInteractive();
    ui.ReadInputFilename(inputFilename, 256);
    ui.ReadOutputFilename(outputFilename, 256);

    ResolveInputPath(inputFilename, inputPath, 256);
    ResolveOutputPath(outputFilename, inputPath, outputPath, 256);

    if (!center.LoadInputFile(inputPath))
        return 1;

    center.Simulate(ui, interactive);

    if (!center.WriteOutputFile(outputPath))
        return 1;

    // Silent mode prints only its two lines.
    if (interactive)
        std::cout << "Output saved to: " << outputPath << std::endl;
    else
        ui.PrintSilentEnd();

    return 0;
}