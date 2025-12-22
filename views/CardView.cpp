#include "CardView.h"
#include "../configs/models/CardResConfig.h"

const float CardView::kAnimationDuration = 0.3f;//统一默认动画时长0.3s

CardView* CardView::create(int instanceId) {
	CardView* ret = new (std::nothrow) CardView();
	if (ret && ret->init(instanceId)) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool CardView::init(int instanceId) {
	if (!Node::init()) return false;
	CCLOG("CardView Created, ID: %d", instanceId);
	_instanceId = instanceId;//保留卡牌唯一ID

	//创建背景底图
	_background = cocos2d::Sprite::create("res/card_bg.png");
	if (_background) {
		this->addChild(_background);
		auto size = _background->getContentSize();//竖向矩形尺寸

		//初始化显示
		_smallNumber = cocos2d::Sprite::create();
		_suitTopRight = cocos2d::Sprite::create();
		_bigNumber = cocos2d::Sprite::create();

		//布局
		_smallNumber->setPosition(-size.width / 2 + 25, size.height / 2 - 35);
		
		_suitTopRight->setPosition(size.width / 2 - 25, size.height / 2 - 35);
		_suitTopRight->setScale(0.8f);//缩放0.8

		_bigNumber->setPosition(0, -10);
		
		//添加为子节点（跟随CardView同步）
		this->addChild(_smallNumber);
		this->addChild(_suitTopRight);
		this->addChild(_bigNumber);
	}
	return true;
}

//
void CardView::updateVisuals(CardFaceType face, CardSuitType suit) {
		_smallNumber->setTexture(CardResConfig::getNumberPath(face, suit,CardResSize::Small));
		_suitTopRight->setTexture(CardResConfig::getSuitPath(suit));
		_bigNumber->setTexture(CardResConfig::getNumberPath(face, suit,CardResSize::Big));
}

void CardView::playMoveAnimation(const cocos2d::Vec2& targetPos, float duration, std::function<void()> onComplete) {
	this->stopAllActions();
	auto moveTo = cocos2d::MoveTo::create(duration, targetPos);
	auto callFunc = cocos2d::CallFunc::create([onComplete]() {
		if (onComplete)onComplete();
		});
	this->runAction(cocos2d::Sequence::create(moveTo, callFunc, nullptr));
}