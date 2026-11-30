#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <string>
#include "Center.h"
#include "UI.h"

static bool FileExists(const std::string& path)
{
    std::ifstream file(path);
    return file.is_open();
}

static bool HasDirectory(const std::string& path)
{
    return path.find('/') != std::string::npos ||
           path.find('\\') != std::string::npos;
}

static std::string ResolveInputPath(const std::string& filename)
{
    if (FileExists(filename))
        return filename;

    if (HasDirectory(filename))
        return filename;

    const std::string candidates[] = {
        "Test cases\\" + filename,
        "..\\Test cases\\" + filename,
        "..\\..\\Test cases\\" + filename
    };

    for (const std::string& candidate : candidates)
    {
        if (FileExists(candidate))
            return candidate;
    }

    return filename;
}

static std::string ResolveOutputPath(const std::string& filename,
                                     const std::string& resolvedInputPath)
{
    // An explicitly supplied path is respected. A bare filename is saved
    // beside the input file, so outputs naturally go into the Test cases folder.
    if (HasDirectory(filename))
        return filename;

    const std::string::size_type separator = resolvedInputPath.find_last_of("/\\\\");
    if (separator != std::string::npos)
        return resolvedInputPath.substr(0, separator + 1) + filename;

    return filename;
}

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

    const std::string inputPath = ResolveInputPath(inputFilename);
    const std::string outputPath = ResolveOutputPath(outputFilename, inputPath);

    if (!center.LoadInputFile(inputPath.c_str()))
        return 1;

    center.Simulate(ui, interactive);

    if (!center.WriteOutputFile(outputPath.c_str()))
        return 1;

    if (!interactive)
        ui.PrintSilentEnd();

    std::cout << "Output saved to: " << outputPath << std::endl;

    return 0;
}
