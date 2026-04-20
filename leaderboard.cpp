#include "leaderboard.h"
#include <fstream>
#include <algorithm>
#include <cstdio>

Leaderboard::Leaderboard(int max) : maxEntries(max) {
    saveFile = "leaderboard.dat";
    LoadFromFile();
}

void Leaderboard::SortEntries() {
    std::sort(entries.begin(), entries.end(),
        [](const LeaderboardEntry& a, const LeaderboardEntry& b) {
            return a.score > b.score;
        });
}

void Leaderboard::LoadFromFile() {
    entries.clear();
    
    std::ifstream file(saveFile, std::ios::binary);
    if (!file.is_open()) {
        // 文件不存在，创建一些示例数据
        AddEntry("AAA", 500);
        AddEntry("BBB", 450);
        AddEntry("CCC", 400);
        AddEntry("DDD", 350);
        AddEntry("EEE", 300);
        SaveToFile();
        return;
    }
    
    // 读取记录数量
    int count;
    file.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (count <= 0 || count > maxEntries * 2) {
        file.close();
        return;
    }
    
    for (int i = 0; i < count && i < maxEntries; i++) {
        int nameLen;
        file.read(reinterpret_cast<char*>(&nameLen), sizeof(nameLen));
        
        std::string name;
        name.resize(nameLen);
        file.read(&name[0], nameLen);
        
        int score;
        file.read(reinterpret_cast<char*>(&score), sizeof(score));
        
        entries.push_back(LeaderboardEntry(name, score));
    }
    
    file.close();
    SortEntries();
}

void Leaderboard::SaveToFile() const {
    std::ofstream file(saveFile, std::ios::binary);
    if (!file.is_open()) return;
    
    int count = entries.size();
    file.write(reinterpret_cast<const char*>(&count), sizeof(count));
    
    for (const auto& entry : entries) {
        int nameLen = entry.name.length();
        file.write(reinterpret_cast<const char*>(&nameLen), sizeof(nameLen));
        file.write(entry.name.c_str(), nameLen);
        file.write(reinterpret_cast<const char*>(&entry.score), sizeof(entry.score));
    }
    
    file.close();
}

bool Leaderboard::AddEntry(const std::string& name, int score) {
    // 如果名称为空或得分无效，不添加
    if (name.empty() || score <= 0) return false;
    
    // 检查是否已经有同名记录（如果有，保留更高的分数）
    for (auto& entry : entries) {
        if (entry.name == name) {
            if (score > entry.score) {
                entry.score = score;
                SortEntries();
                SaveToFile();
                return true;
            }
            return false;
        }
    }
    
    // 添加新记录
    entries.push_back(LeaderboardEntry(name, score));
    SortEntries();
    
    // 如果超出最大数量，删除最低分
    while ((int)entries.size() > maxEntries) {
        entries.pop_back();
    }
    
    SaveToFile();
    return true;
}

bool Leaderboard::IsHighScore(int score) const {
    if (entries.size() < (size_t)maxEntries) return true;
    return score > entries.back().score;
}

void Leaderboard::Draw(int x, int y, int fontSize, int lineSpacing) const {
    DrawRectangle(x - 10, y - 10, 200, lineSpacing * maxEntries + 20, Fade(BLACK, 0.7f));
    DrawRectangleLines(x - 10, y - 10, 200, lineSpacing * maxEntries + 20, GOLD);
    
    DrawTextEx(GetFontDefault(), "=== 排行榜 ===", (Vector2){(float)x, (float)y}, fontSize, 1, YELLOW);
    
    int currentY = y + lineSpacing;
    for (size_t i = 0; i < entries.size(); i++) {
        char buffer[256];
        sprintf(buffer, "%d. %-8s %6d", (int)(i + 1), entries[i].name.c_str(), entries[i].score);
        
        Color textColor = (i == 0) ? GOLD : (i == 1) ? LIGHTGRAY : (i == 2) ? ORANGE : WHITE;
        DrawTextEx(GetFontDefault(), buffer, (Vector2){(float)x, (float)currentY}, fontSize - 2, 1, textColor);
        
        currentY += lineSpacing;
    }
}

void Leaderboard::Clear() {
    entries.clear();
    SaveToFile();
}