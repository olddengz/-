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
	_playFieldNode->setPosition(0, 580);
	this->addChild(_playFieldNode);

	_stackNode = cocos2d::Node::create();
	_stackNode->setContentSize(cocos2d::Size(1080, 580));
	_stackNode->setPosition(0, 0);
	this->addChild(_stackNode);

	auto undoBtn = cocos2d::ui::Button::create("res/undo_btn.png");//此处可加点击态
	undoBtn->setPosition(cocos2d::Vec2(1080 - 150, 150));
	undoBtn->setScale(0.1f);

	undoBtn->addClickEventListener([this](cocos2d::Ref* sender) {
		if (_onUndoClick) {
			CCLOG("Undo button clicked, notifying Controller...");
			_onUndoClick();
		}
	});
	this->addChild(undoBtn, 999);
}

void GameView::addCardView(CardView* cardView, bool isInStack) {
	if (isInStack) {
		_stackNode->addChild(cardView);
	}
	else {
		_playFieldNode->addChild(cardView);
	}
	_cardMap[cardView->getInstanceID()] = cardView;
}

bool GameView::onTouchBegan(cocos2d::Touch* touch ,cocos2d::Event* event) {
	//遍历所有卡牌视图进行命中测试
	for (auto const& [id, view] : _cardMap) {
		//将触摸点转化为卡牌所在的局部坐标系
		auto localPoint = view->convertToNodeSpace(touch->getLocation());
		auto rect = cocos2d::Rect(0, 0, view->getContentSize().width, view->getContentSize().height);

		//命中测试
		if (rect.containsPoint(localPoint)) {
			if (_onCardClick) _onCardClick(id);//回调给Controller
			break;
		}
	}
	return true;
}
CardView* GameView::getCardViewById(int cardId) {
	// 在 map 中查找对应的 CardView 指针
	auto it = _cardMap.find(cardId);
	if (it != _cardMap.end()) {
		return it->second;
	}
	return nullptr; // 如果没找到返回空，Controller 已经做了判空处理
}