//单纯的“数据容器”存储解析后的JSON信息，不包含逻辑
#ifndef __LEVEL_CONFIG_H__



#define __LEVEL_CONFIG_H__

#include "cocos2d.h"
#include "../CardDefines.h"
#include <vector>

//单个卡牌的配置数据结构
struct CardNodeConfig {
	int cardFace;
	int cardSuit;
	cocos2d::Vec2 position;
};

class LevelConfig {
public:
	std::vector<CardNodeConfig> playfieldCards;
	std::vector<CardNodeConfig> stackCards;
};
#endif