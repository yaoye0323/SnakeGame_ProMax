#ifndef SAVESYSTEM_H
#define SAVESYSTEM_H
#include "Common.h"
#include <string>

class SaveSystem {
public:
    static bool SaveGame(const GameSaveData& data, const std::string& filename = "save.dat");
    static bool LoadGame(GameSaveData& data, const std::string& filename = "save.dat");
    static void SaveTopScore(int score, const std::string& filename = "topscore.dat");
    static int LoadTopScore(const std::string& filename = "topscore.dat");
};

#endif