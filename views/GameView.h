#ifndef __GAME_VIEW_H__
#define __GAME_VIEW_H__

#include "cocos2d.h"
#include "CardView.h"
#include <map>

/**
 * @class GameView
 * @brief 游戏主场景布局容器
 * 职责：管理区域布局、捕获用户输入并回调给 Controller
 */
class GameView :public cocos2d::Scene {
public:
	static GameView* create();
	virtual bool init() override;

	//视图操作接口
	void addCardView(CardView* cardView, bool isStack);
	CardView* getCardViewById(int id);

	//事件回调接口（供Controller注册）
	void setCardTouchCallback(std::function<void(int)> cb) { _onCardClick = cb; }
	void setUndoClickCallback(std::function<void()> cb) { _onUndoClick = cb; }

	cocos2d::Node* getStackNode() const { return _stackNode; }
	cocos2d::Node* getPlayFieldNode() const { return _playFieldNode; }
	const std::map<int, CardView*>& getCardMap() const { return _cardMap; }

private:
	std::map<int, CardView*> _cardMap;
	std::function<void(int)> _onCardClick;
	std::function<void()> _onUndoClick;

	cocos2d::Node* _playFieldNode;//主牌区
	cocos2d::Node* _stackNode;//堆牌区


	void setupLayout();
	bool onTouchBegan(cocos2d::Touch* touch, cocos2d::Event* event);
};


#endif // !__GAME_VIEW_H__

