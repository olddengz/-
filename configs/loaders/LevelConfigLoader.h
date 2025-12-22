//处理文件I/O，讲JSON文本转化为LevelConfig对象
#ifndef __LEVEL_CONFIG_LOADER_H__
#define __LEVEL_CONFIG_LOADER_H__

#include "cocos2d.h"
#include "../models/LevelConfig.h"
/*#include "json/document"*///使用cocos自带的repidjson
#include "json/document.h"
#include "json/writer.h"
#include "json/stringbuffer.h"

class LevelConfigLoader {
public:
	static LevelConfig loadLevelConfig(const std::string& jsonPath) {
		LevelConfig config;
		//读取文件内容
		std::string content = cocos2d::FileUtils::getInstance()->getStringFromFile(jsonPath);
		rapidjson::Document doc;
		doc.Parse(content.c_str());
		//处理错误
		if (doc.HasParseError()) {
			CCLOG("JSON 解析错误：错误码=%d，错误位置=%u", doc.GetParseError(), doc.GetErrorOffset());
			return config;
		}
		//解析Playfield部分
		if (doc.HasMember("Playfield") && doc["Playfield"].IsArray()) {
			for (const auto& item : doc["Playfield"].GetArray()) {
				CardNodeConfig node;
				// 校验 CardFace 字段存在且为整数
				if (item.HasMember("CardFace") && item["CardFace"].IsInt()) {
					node.cardFace = item["CardFace"].GetInt();
				}
				else {
					CCLOG("Playfield 卡牌缺少 CardFace 字段或类型错误");
					continue; // 跳过无效卡牌
				}
				// 校验 CardSuit 字段
				if (item.HasMember("CardSuit") && item["CardSuit"].IsInt()) {
					node.cardSuit = item["CardSuit"].GetInt();
				}
				else {
					CCLOG("Playfield 卡牌缺少 CardSuit 字段或类型错误");
					continue;
				}
				// 校验 Position 字段（包含 x/y）
				if (item.HasMember("Position") && item["Position"].IsObject() &&
					item["Position"].HasMember("x") && item["Position"]["x"].IsDouble() &&
					item["Position"].HasMember("y") && item["Position"]["y"].IsDouble()) {
					node.position = cocos2d::Vec2(item["Position"]["x"].GetDouble(), item["Position"]["y"].GetDouble());
				}
				else {
					CCLOG("Playfield 卡牌 Position 字段错误");
					continue;
				}
				config.playfieldCards.push_back(node);
			}
		}

		//解析Stack部分
		if (doc.HasMember("Stack") && doc["Stack"].IsArray()) {
			for (const auto& item : doc["Stack"].GetArray()) {
				CardNodeConfig node;
				node.cardFace = item["CardFace"].GetInt();
				node.cardSuit = item["CardSuit"].GetInt();
				node.position = cocos2d::Vec2(item["Position"]["x"].GetDouble(), item["Position"]["y"].GetDouble());
				config.stackCards.push_back(node);
			}
		}
		return config;
	}
};
#endif