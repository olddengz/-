#ifndef __CARD_MODEL_H__
#define __CARD_MODEL_H__

#include "cocos2d.h"
#include "../configs/CardDefines.h"

/**
 * @class CardModel
 * @brief 描述单张卡牌在游戏运行时的动态数据状态。
 * 职责：存储卡牌的唯一ID、点数、花色、当前坐标以及当前所属区域。
 */
class CardModel {
public:
    // 构造函数
    CardModel(int instanceId, CardFaceType face, CardSuitType suit, const cocos2d::Vec2& pos)
        : _instanceId(instanceId)
        , _face(face)
        , _suit(suit)
        , _currentPos(pos)
        , _isRemoved(false)
        , _isInStack(false)
    {
    }

    // 属性访问器 (Getters)
    int getInstanceId() const { return _instanceId; }
    CardFaceType getFace() const { return _face; }
    CardSuitType getSuit() const { return _suit; }
    cocos2d::Vec2 getCurrentPos() const { return _currentPos; }
    bool isRemoved() const { return _isRemoved; }
    bool isInStack() const { return _isInStack; }
    void setInStack(bool value) { _isInStack = value; }

    // 属性修改器 (Setters)
    void setCurrentPos(const cocos2d::Vec2& pos) { _currentPos = pos; }
    void setRemoved(bool removed) { _isRemoved = removed; }

private:
    int _instanceId;            // 唯一实例ID（用于区分多张相同的牌，如两张红桃A）
    CardFaceType _face;         // 点数
    CardSuitType _suit;         // 花色
    cocos2d::Vec2 _currentPos;  // 实时位置
    bool _isRemoved;            // 标识该牌是否已从桌面移除
    bool _isInStack;
};

#endif