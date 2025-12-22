#ifndef __GAME_MODEL_GENERATOR_H__
#define __GAME_MODEL_GENERATOR_H__

#include "../configs/models/LevelConfig.h"
#include "../models/GameModel.h"

/**
 * @class GameModelFromLevelGenerator
 * @brief 数据加工厂服务
 * 职责：将静态的LevelConfig转换为可运行的GameModel。
 * 关键点：在此处为每一张卡牌分配唯一的 InstanceID。
 */

class GameModelFromLevelGenerator {
public:
    /**
     * 生成完整的运行时游戏数据模型
     * @param config 加载好的关卡配置
     * @return 动态分配的 GameModel 指针（调用者负责管理内存）
     */
    static GameModel* generateGameModel(const LevelConfig& config) {
        GameModel* model = new GameModel();
        int nextId = 1;//自增ID计数器

        // 1.加工桌面牌区（Playfield）
        for (const auto& cardConf : config.playfieldCards) {
            CardModel* card = new CardModel(
                nextId++,
                (CardFaceType)cardConf.cardFace,
                (CardSuitType)cardConf.cardSuit,
                cardConf.position
            );
            model->addCard(card);
        }

        // 2.加工手牌堆区（Stack）
        // 手牌区的特殊处理：堆叠，默认最后一张是“顶部牌”
        int lastStackCardId = -1;
        for (const auto& cardConf : config.stackCards) {
            CardModel* card = new CardModel(nextId++,
                (CardFaceType)cardConf.cardFace,
                (CardSuitType)cardConf.cardSuit,
                cardConf.position
            );
            card->setInStack(true);
            model->addCard(card);
            lastStackCardId = card->getInstanceId();
        }

        // 3.设置初始的顶部牌
        if (lastStackCardId != -1) {
            model->setTopCardId(lastStackCardId);
        }
        return model;
    }
};

#endif // __GAME_MODEL_GENERATOR_H__

