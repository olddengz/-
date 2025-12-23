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
    _undoManager = new UndoManager();
    return true;
}

GameController::~GameController() {
    CC_SAFE_DELETE(_gameModel);
    CC_SAFE_DELETE(_undoManager);
}

void GameController::startGame(int levelId) {
    auto fileUtils = cocos2d::FileUtils::getInstance();
    CCLOG("--- GameController::startGame STARTED ---");//////////////

    std::string fullPath = fileUtils->fullPathForFilename("levels/level_1.json");
    //CCLOG("Full Path Search Result: %s", fullPath.c_str());




    // 1. 生成关卡路径并加载配置 (假设路径规则如下)
    std::string path = cocos2d::StringUtils::format("levels/level_%d.json", levelId);
    CCLOG("Attempting to load level from: %s", path.c_str());
    LevelConfig config = LevelConfigLoader::loadLevelConfig(path);

    // 2. 通过 Service 生成运行时模型
    _gameModel = GameModelFromLevelGenerator::generateGameModel(config);

    //添加查找
    if(!_gameModel) {
        CCLOG("CRITICAL: _gameModel is NULL!");
        return;
    }

    auto const& allCards = _gameModel->getAllCards();//
    CCLOG("DEBUG: Card Count in Model = %d", (int)allCards.size());//


    // 3. 注册视图回调（View 层捕获输入，Controller 处理逻辑）
    _gameView->setCardTouchCallback(CC_CALLBACK_1(GameController::handleCardClick, this));
    _gameView->setUndoClickCallback(CC_CALLBACK_0(GameController::handleUndo, this));

    // 4. 初始化所有卡牌视图
    _initializeCardViews();
    
    CCLOG("--- GameController::startGame FINISHED ---");//
}

void GameController::_initializeCardViews() {
    auto const& allCards = _gameModel->getAllCards();
    for (auto const& [id, cardModel] : allCards) {
        auto cardView = CardView::create(id);
        cardView->updateVisuals(cardModel->getFace(), cardModel->getSuit());

        auto size = cardView->getContentSize();
        cocos2d::Vec2 centerPos = cardModel->getCurrentPos() + cocos2d::Vec2(size.width / 2, size.height / 2);
        cardModel->setCurrentPos(centerPos);
        cardView->setPosition(centerPos);

        // 设置初始层级
        if (id == _gameModel->getTopCardId()) {
            cardModel->setInStack(false);
            cardView->setLocalZOrder(100); // 初始顶牌在最前
        }
        else if (cardModel->isInStack()) {
            cardView->setLocalZOrder(50);  // 储备牌在后
        }
        else {
            cardView->setLocalZOrder(10);  // 桌面牌在底层
        }

        _gameView->addCardView(cardView, cardModel->isInStack());
    }
}

bool GameController::handleCardClick(int clickedId) {
    auto clickedCardModel = _gameModel->getCardById(clickedId);
    if (!clickedCardModel || clickedCardModel->isRemoved()) return false;

    int currentTopId = _gameModel->getTopCardId();
    auto topView = _gameView->getCardViewById(currentTopId);
    cocos2d::Vec2 targetPos = topView->getPosition();

    // 点击当前的牌顶 
    if (clickedId == currentTopId) {
        // 1. 寻找所有还在牌堆里 (isInStack) 且不是当前牌顶的牌
        std::vector<CardModel*> stackCandidates;
        auto const& allCards = _gameModel->getAllCards();

        for (auto const& [id, model] : allCards) {
            // 必须在牌堆里，且 ID 不是当前已经在牌顶的那张
            if (model->isInStack() && id != currentTopId) {
                if (model->getCurrentPos().distance(targetPos) < 20.0f) {
                    continue;
                }
                stackCandidates.push_back(model);
            }
        }

        if (stackCandidates.empty()) {
            CCLOG("Stack is empty!");
            return false;
        }

        // 从右往左取牌 -> 按 X 坐标从大到小排序
        std::sort(stackCandidates.begin(), stackCandidates.end(),
            [](CardModel* a, CardModel* b) {
                return a->getCurrentPos().x > b->getCurrentPos().x;
            });

        // 取出排序后的第一张（也就是最右边的那张）
        CardModel* nextCard = stackCandidates[0];
        int nextId = nextCard->getInstanceId();

        CCLOG("Deal Card: Moving Rightmost Stack Card %d to Top", nextId);

        
        // 此时 nextCard->isInStack() 为 true。
        // 调用移动 (内部会记录 wasInStack = true)
        _processCardMove(nextId, targetPos, false);

        //改变状态
        nextCard->setInStack(false);
        _gameModel->setTopCardId(nextId);

        return true;
    }

    //点击了桌面上的牌
    if (!clickedCardModel->isInStack() && clickedId != currentTopId) {
        auto topCardModel = _gameModel->getCardById(currentTopId);

        // 校验匹配
        if (topCardModel && CardMatchService::canMatch(clickedCardModel->getFace(), topCardModel->getFace())) {
            CCLOG("Matched! Moving PlayField Card %d to Top", clickedId);

            _processCardMove(clickedId, targetPos, false);
            _gameModel->setTopCardId(clickedId);
            return true;
        }
        else {
            CCLOG("Match Failed");
            // 这里可以加一个左右摇晃的动画提示匹配失败
            return false;
        }
    }

    return false;
}
void GameController::handleUndo() {
    if (!_undoManager->canUndo()) return;

    // 从管理器弹出最后一条历史记录
    UndoRecord record = _undoManager->popRecord();

    //如果这张牌原本是在牌堆里的，回退时必须把状态设回去
    if (record.isFromStack) {
        auto card = _gameModel->getCardById(record.cardId);
        if (card) {
            card->setInStack(true); // 恢复“在牌堆中”的身份
            CCLOG("Undo: Restored Card %d to Stack status", record.cardId);
        }
    }
    // 执行反向操作：移动回原始位置，且不记入历史
    _processCardMove(record.cardId, record.originPos, true, record.prevTopCardId);
}

void GameController::_processCardMove(int cardId, const cocos2d::Vec2& targetPos, bool isUndo, int prevTopId) {
    auto cardModel = _gameModel->getCardById(cardId);
    auto cardView = _gameView->getCardViewById(cardId);
    if (!cardView) return;

    //数据更新
    if (!isUndo) {
        bool wasInStack = cardModel->isInStack();
        UndoRecord record(cardId, cardModel->getCurrentPos(), _gameModel->getTopCardId(),wasInStack);
        _undoManager->pushRecord(record);

        cardModel->setCurrentPos(targetPos);
    }
    else {
        cardModel->setCurrentPos(targetPos);
        _gameModel->setTopCardId(prevTopId);
    }

    cardView->setLocalZOrder(9999);

    //执行动画
    cardView->playMoveAnimation(targetPos, kDefaultAnimDuration, [cardView, isUndo]() {
        if (!isUndo) {
            static int globalTopZ = 1000;
            cardView->setLocalZOrder(globalTopZ++);
        }
        else {
            cardView->setLocalZOrder(20);
        }
        });
}
