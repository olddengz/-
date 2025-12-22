/**
 * @class GameController
 * @brief 游戏核心控制器，担任 MVC 架构中的 C 层。
 * 职责：
 * 1. 协调 LevelLoader 加载配置并初始化 GameModel。
 * 2. 处理玩家点击卡牌的业务逻辑（匹配校验、坐标更新）。
 * 3. 管理 UndoManager 记录历史步骤，执行连续回退操作。
 * 4. 驱动 GameView 执行平移动画。
 */
#define _SILENCE_CXX17_ITERATOR_BASE_CLASS_DEPRECATION_WARNING
#include "GameController.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../services/GameModelFromLevelGenerator.h"
#include "../services/CardMatchService.h"
#include "../configs/models/CardResConfig.h"

 // 定义手牌堆顶部的目标坐标（相对于屏幕，可根据设计稿调整）
static const cocos2d::Vec2 kStackTopPosition = cocos2d::Vec2(540, 290);
static const float kDefaultAnimDuration = 0.3f;

GameController* GameController::create(GameView* view) {
    GameController* ret = new (std::nothrow) GameController();
    if (ret && ret->init(view)) {
        ret->autorelease();
        return ret;
    }
    CC_SAFE_DELETE(ret);
    return nullptr;
}

bool GameController::init(GameView* view) {
    if (!view) return false;
    _gameView = view;
    _gameModel = nullptr;
    // 规范要求：UndoManager 作为成员变量，禁止单例
    _undoManager = new UndoManager();
    return true;
}

GameController::~GameController() {
    CC_SAFE_DELETE(_gameModel);
    CC_SAFE_DELETE(_undoManager);
}

void GameController::startGame(int levelId) {
    // 1. 生成关卡路径并加载配置 (假设路径规则如下)
    std::string path = cocos2d::StringUtils::format("res/levels/level_%d.json", levelId);
    LevelConfig config = LevelConfigLoader::loadLevelConfig(path);

    // 2. 通过 Service 生成运行时模型
    _gameModel = GameModelFromLevelGenerator::generateGameModel(config);

    // 3. 注册视图回调（View 层捕获输入，Controller 处理逻辑）
    _gameView->setCardTouchCallback(CC_CALLBACK_1(GameController::handleCardClick, this));
    _gameView->setUndoClickCallback(CC_CALLBACK_0(GameController::handleUndo, this));

    // 4. 初始化所有卡牌视图
    _initializeCardViews();
}

void GameController::_initializeCardViews() {
    auto const& allCards = _gameModel->getAllCards();
    for (auto const& [id, cardModel] : allCards) {
        auto cardView = CardView::create(id);
        cardView->updateVisuals(cardModel->getFace(), cardModel->getSuit());
        cardView->setPosition(cardModel->getCurrentPos());

        // 根据初始区域添加至对应容器
        _gameView->addCardView(cardView, cardModel->isInStack());
    }
}

bool GameController::handleCardClick(int cardId) {
    auto card = _gameModel->getCardById(cardId);
    if (!card || card->isRemoved()) return false;

    //获取当前顶牌
    int currentTopId = _gameModel->getTopCardId();
    auto topCard = _gameModel->getCardById(currentTopId);

    // 如果是手牌区 (isInStack)，直接允许点击翻牌替换
    if (card->isInStack()) {
        _processCardMove(cardId, kStackTopPosition, false);
        card->setInStack(false); // 移动后状态变更
        return true;
    }

    //判定桌面牌匹配逻辑
    if (topCard && CardMatchService::canMatch(card->getFace(), topCard->getFace())) {
        _processCardMove(cardId, kStackTopPosition, false);
        return true;
    }

    return false;
}

void GameController::handleUndo() {
    if (!_undoManager->canUndo()) return;

    // 需求3：从管理器弹出最后一条历史记录
    UndoRecord record = _undoManager->popRecord();

    // 执行反向操作：移动回原始位置，且不记入历史
    _processCardMove(record.cardId, record.originPos, true, record.prevTopCardId);
}

void GameController::_processCardMove(int cardId, const cocos2d::Vec2& targetPos, bool isUndo, int prevTopId) {
    auto card = _gameModel->getCardById(cardId);
    auto cardView = _gameView->getCardViewById(cardId);

    if (!isUndo) {
        // 【正向操作】先记录撤销信息，再更新数据
        UndoRecord record(cardId, card->getCurrentPos(), _gameModel->getTopCardId());
        _undoManager->pushRecord(record);

        card->setCurrentPos(targetPos);
        _gameModel->setTopCardId(cardId);
    }
    else {
        // 【回退操作】直接恢复数据
        card->setCurrentPos(targetPos);
        _gameModel->setTopCardId(prevTopId);
    }

    // 驱动 View 执行平移动画
    cardView->playMoveAnimation(targetPos, kDefaultAnimDuration, [card, cardId]() {
        // 动画结束后的可选回调，例如处理层级 ZOrder
        CCLOG("Card %d moved to position.", cardId);
        });
}
