#include "../include/SaveSystem.h"
#include <fstream>

bool SaveSystem::SaveGame(const GameSaveData& data, const std::string& filename) {
    std::ofstream os(filename, std::ios::binary); 
    if (!os) return false;
    os.write(reinterpret_cast<const char*>(&data), sizeof(GameSaveData)); 
    return true;
}

bool SaveSystem::LoadGame(GameSaveData& data, const std::string& filename) {
    std::ifstream is(filename, std::ios::binary); 
    if (!is) return false;
    is.read(reinterpret_cast<char*>(&data), sizeof(GameSaveData)); 
    return true;
}

void SaveSystem::SaveTopScore(int score, const std::string& filename) { 
    std::ofstream os(filename, std::ios::binary); 
    if(os) os.write(reinterpret_cast<const char*>(&score), sizeof(int)); 
}

int SaveSystem::LoadTopScore(const std::string& filename) { 
    int score = 0; 
    std::ifstream is(filename, std::ios::binary); 
    if(is) is.read(reinterpret_cast<char*>(&score), sizeof(int)); 
    return score; 
}