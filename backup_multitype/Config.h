#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <raylib.h>
#include <fstream>
#include <iostream>

#ifdef __has_include
    #if __has_include(<nlohmann/json.hpp>)
        #include <nlohmann/json.hpp>
    #elif __has_include("json.hpp")
        #include "json.hpp"
    #else
        #error "JSON library not found"
    #endif
#else
    #include <nlohmann/json.hpp>
#endif

using json = nlohmann::json;

class Config {
private:
    json data;
    static Config* instance;
    Config() { Load("config.json"); }
    
public:
    static Config& Get() {
        if (!instance) instance = new Config();
        return *instance;
    }
    
    void Load(const std::string& filename) {
        std::ifstream file(filename);
        if (file.is_open()) {
            file >> data;
            std::cout << "Config loaded from " << filename << std::endl;
        } else {
            std::cerr << "Failed to load " << filename << ", using defaults" << std::endl;
            CreateDefault();
        }
    }
    
    void CreateDefault() {
        data["window"]["width"] = 1000;
        data["window"]["height"] = 600;
        data["window"]["title"] = "Brick Breaker";
        data["game"]["game_area_width"] = 800;
        data["game"]["lives"] = 3;
        data["game"]["ball_speed_x"] = 5;
        data["game"]["ball_speed_y"] = 5;
        data["game"]["ball_radius"] = 8;
        data["paddle"]["width"] = 100;
        data["paddle"]["height"] = 20;
        data["paddle"]["speed"] = 8;
        data["paddle"]["y_offset"] = 50;
        data["bricks"]["rows"] = 5;
        data["bricks"]["cols"] = 10;
        data["bricks"]["width"] = 65;
        data["bricks"]["height"] = 25;
        data["bricks"]["spacing"] = 6;
        data["bricks"]["start_x"] = 30;
        data["bricks"]["start_y"] = 80;
        data["bricks"]["special_chance"] = 30;
        data["leaderboard"]["max_entries"] = 8;
    }
    
    template<typename T>
    T GetNested(const std::string& path, T defaultValue) const {
        size_t dot = path.find('.');
        if (dot == std::string::npos) {
            if (data.contains(path)) return data[path].get<T>();
            return defaultValue;
        }
        std::string first = path.substr(0, dot);
        std::string rest = path.substr(dot + 1);
        if (!data.contains(first)) return defaultValue;
        try {
            json sub = data[first];
            if (sub.contains(rest)) return sub[rest].get<T>();
        } catch(...) {}
        return defaultValue;
    }
    
    const json& GetData() const { return data; }
    
    static void Destroy() {
        delete instance;
        instance = nullptr;
    }
};

#endif
