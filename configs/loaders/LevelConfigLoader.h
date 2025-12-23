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
		if (doc.HasMember("playField") && doc["playField"].IsArray()) {
			for (const auto& item : doc["playField"].GetArray()) {
				CardNodeConfig node;
				// 校验 CardFace 字段存在且为整数
				if (item.HasMember("face") && item["face"].IsInt()) {
					node.cardFace = item["face"].GetInt();
				}
				else {
					CCLOG("Playfield 卡牌缺少 CardFace 字段或类型错误");
					continue; // 跳过无效卡牌
				}
				// 校验 CardSuit 字段
				if (item.HasMember("suit") && item["suit"].IsInt()) {
					node.cardSuit = item["suit"].GetInt();
				}
				else {
					CCLOG("Playfield 卡牌缺少 CardSuit 字段或类型错误");
					continue;
				}
				// 校验 Position 字段（包含 x/y）
				if (item.HasMember("posX") && item.HasMember("posY")) {
					float px = item["posX"].IsDouble() ? item["posX"].GetDouble() : item["posX"].GetInt();
					float py = item["posY"].IsDouble() ? item["posY"].GetDouble() : item["posY"].GetInt();
					node.position = cocos2d::Vec2(px, py);
				}
				else {
					CCLOG("Playfield 卡牌 Position 字段错误");
					continue;
				}
				config.playfieldCards.push_back(node);
			}
		}

		if (doc.HasMember("stack") && doc["stack"].IsArray()) {
			for (const auto& item : doc["stack"].GetArray()) {
				CardNodeConfig node;
				if (item.HasMember("face")) node.cardFace = item["face"].GetInt();
				if (item.HasMember("suit")) node.cardSuit = item["suit"].GetInt();
				if (item.HasMember("posX") && item.HasMember("posY")) {
					float px = item["posX"].IsDouble() ? item["posX"].GetDouble() : item["posX"].GetInt();
					float py = item["posY"].IsDouble() ? item["posY"].GetDouble() : item["posY"].GetInt();
					node.position = cocos2d::Vec2(px, py);
				}
				config.stackCards.push_back(node);
			}
		}
		if (doc.HasMember("initialTopCardId") && doc["initialTopCardId"].IsInt()) {
			// config.topCardId = doc["initialTopCardId"].GetInt();
		}

		CCLOG("解析完成，Playfield: %d 张, Stack: %d 张", (int)config.playfieldCards.size(), (int)config.stackCards.size());
		return config;
	}
};
#endif