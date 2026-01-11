#pragma once
#include <string>
#include "Vector2.h"

class CSaveManager
{
public:
    static CSaveManager* GetInstance();

    void SaveGame(const std::string& sceneName, const Vector2& position);

    bool LoadGame(std::string& outSceneName, Vector2& outPosition);

    bool HasSaveFile();

    void ClearSave();

private:
    CSaveManager();
    CSaveManager(const CSaveManager&) = delete;
    CSaveManager& operator=(const CSaveManager&) = delete;

    static CSaveManager* instance;
    std::string saveFilePath;
};