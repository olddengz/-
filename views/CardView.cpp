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
	return nullptr;//1
}

//bool CardView::init(int instanceId) {
//	if (!Node::init()) return false;
//	//CCLOG("CardView Created, ID: %d", instanceId);
//	_instanceId = instanceId;//保留卡牌唯一ID
//
//	//测试
//	/*auto bg = cocos2d::Sprite::create("res/card_bg.png");
//	if (!bg) {
//		CCLOG("ERROR: CardView cannot find res/card_bg.png!");
//	}
//	else {
//		CCLOG("SUCCESS: CardView created with size: %.1f x %.1f",
//			bg->getContentSize().width, bg->getContentSize().height);
//		this->addChild(bg);
//	}*/
//	 //在 CardView.cpp 临时加入
//	auto debugLayer = cocos2d::LayerColor::create(cocos2d::Color4B(255, 0, 0, 100)); // 半透明红色
//	debugLayer->setContentSize(this->getContentSize());
//	this->addChild(debugLayer, 100); // 确保在最上层
//
//
//	auto bg = cocos2d::Sprite::create("card_bg.png");
//	if (bg) {
//		this->addChild(bg);
//		// 关键：必须把图片的大小赋值给 CardView 本身
//		this->setContentSize(bg->getContentSize());
//
//		bg->setPosition(this->getContentSize() / 2);
//	}
//
//	//创建背景底图
//	_background = cocos2d::Sprite::create("res/card_bg.png");
//	if (_background) {
//		this->addChild(_background);
//		auto size = _background->getContentSize();//竖向矩形尺寸
//
//		//初始化显示
//		_smallNumber = cocos2d::Sprite::create();
//		_suitTopRight = cocos2d::Sprite::create();
//		_bigNumber = cocos2d::Sprite::create();
//
//		//布局
//		_smallNumber->setPosition(-size.width / 2 + 25, size.height / 2 - 35);
//		
//		_suitTopRight->setPosition(size.width / 2 - 25, size.height / 2 - 35);
//		_suitTopRight->setScale(0.8f);//缩放0.8
//
//		_bigNumber->setPosition(0, -10);
//		
//		//添加为子节点（跟随CardView同步）
//		this->addChild(_smallNumber);
//		this->addChild(_suitTopRight);
//		this->addChild(_bigNumber);
//	}
//	return true;
//}
bool CardView::init(int instanceId) {
    if (!Node::init()) return false;
    _instanceId = instanceId;

    // 1. 预加载背景图以获取尺寸
    auto bg = cocos2d::Sprite::create("res/card_bg.png");
    if (bg) {
        cocos2d::Size size = bg->getContentSize();

        // 2.设置 CardView 本身的大小和锚点
        this->setContentSize(size);
        this->setAnchorPoint(cocos2d::Vec2::ANCHOR_MIDDLE); // (0.5, 0.5)

        // 3. 将背景图放在 CardView 的中心
        // 因为 CardView 大小已设为 size，其中心点就是 size/2
        bg->setPosition(size.width / 2, size.height / 2);
        this->addChild(bg, 0);
        _background = bg; // 直接复用这个变量

        // 4. 初始化其他装饰图
        _smallNumber = cocos2d::Sprite::create();
        _suitTopRight = cocos2d::Sprite::create();
        _bigNumber = cocos2d::Sprite::create();

        // 5. 布局子节点（坐标现在相对于 CardView 的左下角 (0,0)）
        // 左上角小数字
        _smallNumber->setPosition(25, size.height - 35);
        // 右上角小花色
        _suitTopRight->setPosition(size.width - 25, size.height - 35);
        _suitTopRight->setScale(0.8f);
        // 中心大数字
        _bigNumber->setPosition(size.width / 2, size.height / 2 - 10);

        this->addChild(_smallNumber, 1);
        this->addChild(_suitTopRight, 1);
        this->addChild(_bigNumber, 1);
    }

    // 调试红色遮罩(test
    /*auto debugLayer = cocos2d::LayerColor::create(cocos2d::Color4B(255, 0, 0, 100));
    debugLayer->setContentSize(this->getContentSize());
    this->addChild(debugLayer, 100);*/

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