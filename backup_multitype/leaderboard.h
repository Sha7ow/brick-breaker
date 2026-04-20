#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include <string>
#include <vector>
#include <raylib.h>

struct LeaderboardEntry {
    std::string name;
    int score;
    
    LeaderboardEntry(const std::string& n = "", int s = 0) : name(n), score(s) {}
};

class Leaderboard {
private:
    std::vector<LeaderboardEntry> entries;
    int maxEntries;  // 最多保存的记录数
    std::string saveFile;  // 保存文件名
    
    // 排序（按得分降序）
    void SortEntries();
    
public:
    Leaderboard(int max = 10);
    
    // 加载/保存到文件
    void LoadFromFile();
    void SaveToFile() const;
    
    // 添加新记录（如果得分足够高）
    // 返回是否添加成功
    bool AddEntry(const std::string& name, int score);
    
    // 检查得分是否可以进入排行榜
    bool IsHighScore(int score) const;
    
    // 获取排行榜列表
    const std::vector<LeaderboardEntry>& GetEntries() const { return entries; }
    
    // 绘制排行榜（在指定位置）
    void Draw(int x, int y, int fontSize = 20, int lineSpacing = 25) const;
    
    // 清空排行榜
    void Clear();
};

#endif