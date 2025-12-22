#ifndef __CARD_MATCH_SERVICE_H__
#define __CARD_MATCH_SERVICE_H__
#include "../configs/CardDefines.h"
#include <cmath>

/**
* @class CardMatchService
* @brief 核心玩法逻辑服务
* 职责：判断两张卡牌是否满足匹配消除/移动的规则
* 场景：Controller在收到点击事件后，调用此类进行逻辑校验
*/

class CardMatchService {
public:
	static bool canMatch(CardFaceType faceA, CardFaceType faceB) {
		//检查如果有牌无效，则无法匹配
		if (faceA == CFT_NONE || faceB == CFT_NONE) {
			return false;
		}

		//相减取绝对值
		int diff = std::abs((int)faceA - (int)faceB);
		return (diff == 1);
	}
};

#endif // !__CARD_MATCH_SERVICE_H__

