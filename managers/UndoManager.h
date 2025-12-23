#ifndef __UNDO_MANAGER_H__
#define __UNDO_MANAGER_H__

#include <vector>
#include "../models/UndoRecord.h"

/**
 * @class UndoManager
 * @brief 撤销功能管理器
 * 职责：维护操作历史栈，提供压栈、弹栈及清空功能。
 * 使用场景：作为 GameController 的成员变量，不使用单例模式。
 */

class UndoManager {
public:
    UndoManager() = default;
    ~UndoManager() { _history.clear(); }

    /**
     * 记录一次操作
     * @param record 包含卡牌ID、原始位置、前一个顶部牌ID
     */
    void pushRecord(const UndoRecord& record) {
        _history.push_back(record);
    }

    /**
     * 获取并移除最近的一次记录
     * @return 最后的记录，如果为空则返回无效记录
     */
    UndoRecord popRecord() {
        if (_history.empty()) {
            // 返回一个无效 ID 的记录作为标识
            return UndoRecord(-1, cocos2d::Vec2::ZERO, -1,false);
        }
        UndoRecord last = _history.back();
        _history.pop_back();
        return last;
    }

    /**
     * 是否可以执行回退
     */
    bool canUndo() const {
        return !_history.empty();
    }

    /**
     * 重置管理器（用于关卡重开）
     */
    void clear() {
        _history.clear();
    }

private:
    // 存储历史记录的线性表
    std::vector<UndoRecord> _history;
};
#endif // !__UNDO_MANAGER_H__
