#include "configs/loaders/LevelConfigLoader.h"
#include "json/document.h"
#include <fstream>
#include <sstream>


using namespace rapidjson;



LevelConfig LevelConfigLoader::loadFromJson(const std::string& path) {
    LevelConfig cfg;
    std::ifstream ifs(path);
    if (!ifs.is_open()) return cfg;
    std::stringstream ss; ss << ifs.rdbuf();
    std::string s = ss.str();
    Document d;
    d.Parse(s.c_str());
    if (d.HasParseError()) return cfg;
    if (d.HasMember("Playfield") && d["Playfield"].IsArray()) {
        for (auto& v : d["Playfield"].GetArray()) {
            CardConfig c;
            c.face = v["CardFace"].GetInt();
            c.suit = v["CardSuit"].GetInt();
            c.pos = cocos2d::Vec2(v["Position"]["x"].GetFloat(), v["Position"]["y"].GetFloat());
            cfg.playfield.push_back(c);
        }
    }
    if (d.HasMember("Stack") && d["Stack"].IsArray()) {
        for (auto& v : d["Stack"].GetArray()) {
            CardConfig c;
            c.face = v["CardFace"].GetInt();
            c.suit = v["CardSuit"].GetInt();
            c.pos = cocos2d::Vec2(v["Position"]["x"].GetFloat(), v["Position"]["y"].GetFloat());
            cfg.stack.push_back(c);
        }
    }
    return cfg;
}
