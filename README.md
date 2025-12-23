# 纸牌小游戏
写于2025/12/21~2025/12/23
## 一个基于 Cocos2d-x 4.0 (C++) 开发的经典卡牌匹配消除游戏。项目采用标准 MVC (Model-View-Controller) 架构开发，实现了复杂的卡牌交互逻辑、跨容器坐标转换以及无限次撤销（Undo）系统。

## 核心玩法

匹配消除：点击桌面上与当前“牌顶（Top Slot）”点数相同或符合规则的卡牌，卡牌将平移覆盖到牌顶。

牌堆发牌：当桌面无匹配项时，点击牌顶卡牌，系统将从储备牌堆（Stack）中从右往左自动抽取一张新牌覆盖牌顶。

撤销系统：支持点击 Undo 按钮，完美回退卡牌位置、层级（Z-Order）及内存状态。

## 技术亮点

### 1. 架构设计 (MVC)

Model (GameModel): 维护卡牌的逻辑状态（isInStack, face, suit, currentPos）。

View (GameView, CardView): 负责视觉渲染。通过统一的 _playFieldNode 容器管理所有卡牌，解决跨容器层级遮挡问题。

Controller (GameController): 业务逻辑中枢。处理点击事件分发、匹配校验及驱动动画。

### 2. 跨容器坐标与层级控制

为了实现“任何来源的新牌都能覆盖旧牌”的效果，项目克服了 Cocos2d-x 父节点渲染隔离的限制：

统一渲染层级：所有卡牌在初始化后统一挂载至主游戏容器。

动态 Z-Order：采用全局递增的 static int globalTopZ 机制，确保每一张新飞向牌顶的卡牌其 LocalZOrder 始终高于前一张，实现物理意义上的完美堆叠。

### 3. 高级撤销系统 (Undo System)

通过自定义 UndoManager 和 UndoRecord 结构体，实现了非单例模式下的撤销逻辑：

记录每步操作的 cardId、originPos、prevTopCardId 及 isFromStack 标记。

回退时不仅恢复坐标，还会自动修正卡牌的逻辑身份（如将已发出的牌重新归位到牌堆状态）。

## 环境要求

Engine: Cocos2d-x v3.17.2

Language: C++ 17

IDE: Visual Studio 2022 / Xcode(也可以其他，这里用的VS)

Platform: Windows / iOS / Android（目前只实现了Windows）

## 如何运行

克隆项目：git clone https://github.com/olddengz/easy_card_game.git

使用 Cocos 命令行工具编译：cocos run -p win32 -m debug

需要将Resource文件夹放到proj.win32\Debug.win32文件夹里

确保 Resources/levels 文件夹下存在正确的 level_n.json 关卡配置（目前有测试用level_1.json）

注：因为项目有较短的时间做出，目前处于非常简陋的版本（1.0）只能简单的实现卡牌的移动和匹配，牌堆的匹配可能还有缺漏，等待进一步完善，欢迎交流学习，邮箱：1427428199@qq.com.
