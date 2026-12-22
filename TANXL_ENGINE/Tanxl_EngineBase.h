//_VERSION_0_1_ UPDATE LOG
// LAST_UPDATE 2023-10-16 11:24
// 引擎基础类增加名称参数
// 增加游戏坐标模板类
// 引擎基础类增加名称获取函数
// 移动语言枚举到引擎基础模块中
// 移动地图单元类到引擎基础模块中
// 优化引擎基础类的内存空间
// 完成中文字符的显示功能
// 引擎基础类移除名称成员
// 游戏状态的枚举定义移入全局

#pragma once

#ifndef _TANXL_ENGINE_BASE_
#define _TANXL_ENGINE_BASE_

#include <string>

enum ECurren_Language
{
	LANGUAGE_USER,
	LANGUAGE_ENGLISH,
	LANGUAGE_CHINESE,
	LANGUAGE_FRENCH,
	LANGUAGE_RUSSIAN,
	LANGUAGE_JAPANESE
};

enum EGame_Status
{
	GAME_NO_STATUS = -1,
	GAME_START_MENU,
	GAME_PLAYER_ACTIVE,
	GAME_STORE_BUYING_PAGE,
	GAME_PLAYER_DEAD,
	GAME_PLAYER_STATUS_DISPLAY
};

namespace Tanxl_Engine_Base
{
	static EGame_Status GameStatus{ GAME_START_MENU };
};

class Tanxl_ClassBase
{
public:
	Tanxl_ClassBase(std::string Version, std::string Name = "UNDEFINE NAME") :
		_Version(new std::string(Version)) {}

	inline std::string Get_Version()
	{
		return *this->_Version;
	}

	virtual ~Tanxl_ClassBase()
	{
		delete this->_Version;
	}

private:
	const std::string* _Version;
};

//StateUnit
class StateUnit
{
public:
	StateUnit(int State_Id = 0, int Move_Status = 0)
		:_Extra_Status(Move_Status), _State_Id(State_Id) {}

	int _Extra_Status;
	int _State_Id;
};

#endif