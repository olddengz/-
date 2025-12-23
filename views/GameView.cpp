#include "GameView.h"
#include "ui/CocosGUI.h"

GameView* GameView::create() {
	GameView* ret = new(std::nothrow) GameView();
	if (ret && ret->init()) {
		ret->autorelease();
		return ret;
	}
	CC_SAFE_DELETE(ret);
	return nullptr;
}

bool GameView::init() {
	if (!Scene::init())return false;

	setupLayout();

	//注册全局点击监听
	auto listener = cocos2d::EventListenerTouchOneByOne::create();
	listener->onTouchBegan = CC_CALLBACK_2(GameView::onTouchBegan, this);
	_eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);


	return true;
}

void GameView::setupLayout() {
	//设置分辨率

	_playFieldNode = cocos2d::Node::create();
	_playFieldNode->setContentSize(cocos2d::Size(1080, 1500));
	_playFieldNode->setPosition(cocos2d::Vec2::ZERO);
	this->addChild(_playFieldNode,1);

	/*_stackNode = cocos2d::Node::create();
	_stackNode->setContentSize(cocos2d::Size(1080, 580));
	_stackNode->setPosition(cocos2d::Vec2::ZERO);
	this->addChild(_stackNode,1);*/

	auto undoBtn = cocos2d::ui::Button::create("res/undo_btn.png");//此处可加点击态
	undoBtn->setPosition(cocos2d::Vec2(1080 - 50, 50));
	undoBtn->setScale(0.05f);

	undoBtn->addClickEventListener([this](cocos2d::Ref* sender) {
		if (_onUndoClick) {
			CCLOG("Undo button clicked, notifying Controller...");
			_onUndoClick();
		}
	});
	this->addChild(undoBtn, 999);
}

void GameView::addCardView(CardView* cardView, bool isInStack) {
	_playFieldNode->addChild(cardView);
	_cardMap[cardView->getInstanceID()] = cardView;
	CCLOG("CardView added to %s at local pos: %.1f, %.1f",
		isInStack ? "Stack" : "Field",
		cardView->getPositionX(), cardView->getPositionY());
}

bool GameView::onTouchBegan(cocos2d::Touch* touch ,cocos2d::Event* event) {
	
//遍历所有卡牌视图进行命中测试
	for (auto const& [id, view] : _cardMap) {
		//将触摸点转化为卡牌所在的局部坐标系
		auto localPoint = view->convertToNodeSpaceAR(touch->getLocation());
		auto s = view->getContentSize();
		auto rect = cocos2d::Rect(-s.width / 2, -s.height / 2, s.width, s.height);

		//命中测试
		if (rect.containsPoint(localPoint)) {
			CCLOG("Card Clicked! ID: %d", id);
			if (_onCardClick) _onCardClick(id);//回调给Controller
			return true;
		}
	}
	return false;
}
CardView* GameView::getCardViewById(int cardId) {
	// 在 map 中查找对应的 CardView 指针
	auto it = _cardMap.find(cardId);
	if (it != _cardMap.end()) {
		return it->second;
	}
	return nullptr; // 如果没找到返回空，Controller 已经做了判空处理
}