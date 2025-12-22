//映射表来读取图片
#ifndef __CARD_RES_CONFIG_H__
#define __CARD_RES_CONFIG_H__

#include <string>
#include <vector>
#include "../CardDefines.h"

/**
 * @class CardResConfig
 * @brief 资源路径配置类，负责将逻辑点数和花色映射为磁盘上的相对路径。
 * * 职责：
 * 1. 提供卡牌点数（数字）图片的相对路径。
 * 2. 提供卡牌花色图标的相对路径。
 * * 使用场景：View层根据Controller传递的Model数据，调用此类获取对应的资源进行渲染。
 */

/**
* 资源尺寸枚举
*/
enum class CardResSize {
	Big,
	Small
};


class CardResConfig {
public:
	/**
	* 获取点数图片路径
	* @param face 点数枚举
	* @param suit 花色枚举
	* @param size 尺寸枚举（默认大图）
	* @return 相对于搜索路径的图片路径
	*/
	static std::string getNumberPath(CardFaceType face, CardSuitType suit,CardResSize size =CardResSize::Big) {
		//枚举决定前缀
		std::string sizePrefix = (size == CardResSize::Big) ? "big_" : "small_";
		
		//红桃和方块用红色逻辑，梅花和黑桃用黑色逻辑
		std::string color = (suit == CST_DIAMONDS || suit == CST_HEARTS) ? "red" : "black";
		std::string faceStr = _getFaceString(face);

		if (faceStr.empty())return "";

		return "number/" + sizePrefix + color + "_" + faceStr + ".png";
	}

	/**
	 * 获取花色图片路径
	 * @param suit 花色枚举
	 * @return	相对于搜索路径的图片路径
	 */
	static std::string getSuitPath(CardSuitType suit) {
		std::string suitName = "";
		switch (suit) {
		case CST_CLUBS:		suitName = "club"; break;
		case CST_DIAMONDS:		suitName = "diamond"; break;
		case CST_HEARTS:		suitName = "heart"; break;
		case CST_SPADES:		suitName = "spade"; break;
		default:				return "";
		}
		return "suits/" + suitName + ".png";
	}
private:
	/**
	 * 内部辅助函数：将点数枚举转换为资源对应的后缀名
	 */
	static std::string _getFaceString(CardFaceType face) { 
		static const std::vector<std::string> kFaceMap = {
			"A","2","3","4","5","6","7","8","9","10","J","Q","K"
		};
		if (face >= 0 && face < kFaceMap.size()) {
			return kFaceMap[face];
		}
		return "";
	}
};
#endif // !__CARD_RES_CONFIG_H__
