#ifndef __UNDO_RECORD_H__
#define __UNDO_RECORD_H__

#include "cocos2d.h"

/**
 * @struct UndoRecord
 * @brief 记录单次操作的数据快照，用于回退逻辑。
 * 职责：保存操作涉及的卡牌ID、移动前的位置、以及被覆盖前的顶部牌状态。
 */
struct UndoRecord {
    int cardId;                 // 本次移动的卡牌ID
    cocos2d::Vec2 originPos;    // 移动前的原始坐标
    int prevTopCardId;          // 操作发生前，手牌堆顶部的牌ID（用于恢复顶部状态）
    bool isFromStack;

    UndoRecord(int id, const cocos2d::Vec2& pos, int topId,bool fromStack)
        : cardId(id), originPos(pos), prevTopCardId(topId),isFromStack(fromStack) {
    }
};

#endif
