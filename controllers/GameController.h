#ifndef __GAME_CONTROLLER_H__
#define __GAME_CONTROLLER_H__

#include "cocos2d.h"
#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../managers/UndoManager.h"

/**
 * @class GameController
 * @brief 协调模型和视图的核心控制器
 * 职责：处理用户操作逻辑、更新数据状态、驱动视图动画
 */
class GameController :public cocos2d::Ref {
public:
	static GameController* create(GameView* view);
	virtual bool init(GameView* view);
	
	virtual ~GameController();
	//游戏初始化加载
	void startGame(int levelId);

	//处理卡片点击逻辑
	bool handleCardClick(int cardId);

	//o处理回退
	void handleUndo();
private:
	GameView* _gameView;
	GameModel* _gameModel;
	UndoManager * _undoManager;

	void _initializeCardViews();
	void _processCardMove(int cardId, const cocos2d::Vec2& targetPos, bool isUndo, int prevTopId = -1);

};

#endif // !__GAME_CONTROLLER_H__

