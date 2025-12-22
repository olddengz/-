//全局通用的常量和枚举
#ifndef __CARD_DEFINES_H__
#define __CARD_DEFINES_H__

// 设计分辨率与区域尺寸 [cite: 1, 2]
namespace GameConfig {
    static const float kDesignWidth = 1080.0f;//分辨率：宽
    static const float kDesignHeight = 2080.0f;//分辨率：高
    static const float kPlayFieldHeight = 1500.0f;//游玩高度
    static const float kStackHeight = 580.0f;//牌堆高度
}

// 花色类型
enum CardSuitType
{
    CST_NONE = -1,
    CST_CLUBS,      // 梅花
    CST_DIAMONDS,   // 方块
    CST_HEARTS,     // 红桃
    CST_SPADES,     // 黑桃
    CST_NUM_CARD_SUIT_TYPES
};

// 正面类型
enum CardFaceType
{
    CFT_NONE = -1,
    CFT_ACE,
    CFT_TWO,
    CFT_THREE,
    CFT_FOUR,
    CFT_FIVE,
    CFT_SIX,
    CFT_SEVEN,
    CFT_EIGHT,
    CFT_NINE,
    CFT_TEN,
    CFT_JACK,
    CFT_QUEEN,
    CFT_KING,
    CFT_NUM_CARD_FACE_TYPES
};

#endif