#include "SaveManager.h"
#include <fstream>
#include <iostream>

CSaveManager* CSaveManager::instance = nullptr;

CSaveManager::CSaveManager()
{
    saveFilePath = "game_save.dat";
}

CSaveManager* CSaveManager::GetInstance()
{
    if (instance == nullptr)
        instance = new CSaveManager();
    return instance;
}

void CSaveManager::SaveGame(const std::string& sceneName, const Vector2& position)
{
    std::ofstream file(saveFilePath, std::ios::binary);
    if (!file.is_open())
    {
        return;  
    }

    size_t sceneNameLength = sceneName.length();
    file.write(reinterpret_cast<const char*>(&sceneNameLength), sizeof(sceneNameLength));
    file.write(sceneName.c_str(), sceneNameLength);

    file.write(reinterpret_cast<const char*>(&position.x), sizeof(float));
    file.write(reinterpret_cast<const char*>(&position.y), sizeof(float));

    file.close();
}

bool CSaveManager::LoadGame(std::string& outSceneName, Vector2& outPosition)
{
    if (!HasSaveFile())
        return false;

    std::ifstream file(saveFilePath, std::ios::binary);
    if (!file.is_open())
        return false;

    size_t sceneNameLength;
    file.read(reinterpret_cast<char*>(&sceneNameLength), sizeof(sceneNameLength));

    char* sceneNameBuffer = new char[sceneNameLength + 1];
    file.read(sceneNameBuffer, sceneNameLength);
    sceneNameBuffer[sceneNameLength] = '\0';
    outSceneName = std::string(sceneNameBuffer);
    delete[] sceneNameBuffer;

    file.read(reinterpret_cast<char*>(&outPosition.x), sizeof(float));
    file.read(reinterpret_cast<char*>(&outPosition.y), sizeof(float));

    file.close();
    return true;
}

bool CSaveManager::HasSaveFile()
{
    std::ifstream file(saveFilePath, std::ios::binary);
    bool exists = file.good();
    file.close();
    return exists;
}

void CSaveManager::ClearSave()
{
    std::remove(saveFilePath.c_str());
}