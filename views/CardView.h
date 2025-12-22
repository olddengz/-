#ifndef __CARD_VIEW_H__
#define __CARD_VIEW_H__

#include "cocos2d.h"
#include "../configs/CardDefines.h"

/**
 * @class CardView
 * @brief 负责单张卡牌的显示与动画执行
 * 职责：根据数据更新图片、执行平移动画（MoveTo）
 * 使用场景：由 Controller 创建并管理，添加到 GameView 的容器中
 */
class CardView :public cocos2d::Node {
public:
	static CardView* create(int instanceId);
	virtual bool init(int instanceId);

	//更新卡牌的外观
	void updateVisuals(CardFaceType face, CardSuitType suit);

	/**
	 * 执行平移动画
	 * @param targetPos 目标坐标
	 * @param duration 动画时长
	 */
	void playMoveAnimation(const cocos2d::Vec2& targetPOs, float duration, std::function<void()> onComplete = nullptr);//onComplete为动画完成的回调函数

	int getInstanceID() const { return _instanceId; }

private:
	int _instanceId;
	cocos2d::Sprite* _background;//卡牌底图
	cocos2d::Sprite* _smallNumber;
	cocos2d::Sprite* _suitTopRight;
	cocos2d::Sprite* _bigNumber;//花色图片

	static const float kAnimationDuration;//默认的动画时长为0.3s
};


#endif // !__CARD_VIEW_H__
