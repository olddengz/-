#ifndef __GAME_MODEL_H__
#define __GAME_MODEL_H__

#include <vector>
#include <map>
#include "CardModel.h"

/**
 * @class GameModel
 * @brief 管理整个关卡的实时数据集合。
 * 职责：维护桌面牌池、手牌堆栈以及当前的顶部卡牌状态。
 */
class GameModel {
public:
    GameModel() : _topCardId(-1) {}
    ~GameModel() {
        // 清理动态分配的内存
        for (auto it : _allCards) {
            delete it.second;
        }
        _allCards.clear();
    }

    // 数据操作接口
    void addCard(CardModel* card) {
        _allCards[card->getInstanceId()] = card;
    }

    CardModel* getCardById(int instanceId) {
        if (_allCards.find(instanceId) != _allCards.end()) {
            return _allCards[instanceId];
        }
        return nullptr;
    }

    // 顶部卡牌状态管理
    void setTopCardId(int cardId) { _topCardId = cardId; }
    int getTopCardId() const { return _topCardId; }

    // 获取所有卡牌（用于初始化View）
    const std::map<int, CardModel*>& getAllCards() const { return _allCards; }

private:
    std::map<int, CardModel*> _allCards; // 使用ID映射卡牌对象
    int _topCardId;                      // 当前手牌区最顶部的卡牌ID
};

#endif
