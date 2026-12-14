//_VERSION_1_5_ UPDATE LOG
// LAST_UPDATE 2024-06-17 17:23
// 绘制层类增加矩阵统一变量的设置接口
// 中文的金币个数显示字体缩小
// 移除绘制层类的着色器程序获取接口
// 修改游戏暂停按键
// 增加四个对话背景纹理
// 增加向下移动的动作
// 增加八个向下移动的纹理
// 地图顶点着色器一的多个静态数据改为动态
// 动作纹理合并到一个数组中
// 新增一个用于管理动作纹理的结构体
// 新增简化版的动作纹理添加接口
// 修改预定义的动作纹理及其初始化方式
// 绘制层类设置复用纹理接口减少一个参数
// 在地图绘制层上测试复用纹理功能
// 增加一个复用纹理设置接口的重载版本
// 绘制层类使用最新的纹理复用技术
// 动作类适配纹理复用功能的改动
// 增加重新载入动作纹理的接口
// 绘制层类的定义移入源文件
// 绘制层类增加层编号设定
// 增加纹理复用内存管理功能
// 修复检测纹理接口不是所有位置都有返回值的问题
// 新增纹理内存管理类
// 层编号与纹理数结构体增加两个构造函数
// 纹理内存分区为静态区和动态区
// 移除绘制类中的纹理内存管理部分
// 绘制层类增加通用信息获取接口
// 纹理内存管理类增加记录当前绑定类数量的私有成员
// 完成纹理内存管理类的添加纹理接口
// 纹理内存管理类增加静态与动态纹理初始化接口
// 纹理内存管理类移除绘制类指针
// 纹理内存管理类添加纹理接口返回起始纹理编号
// 修复纹理内存管理类添加静态纹理时内存泄漏的问题
// 游戏主角的纹理移入静态区绘制
// 纹理内存管理类添加纹理接口拆分为两个
// 绘制循环中有关游戏状态的变量转移到显示接口

#pragma once

#ifndef _TANXL_OPENGL_DRAW_
#define _TANXL_OPENGL_DRAW_

#define _ENABLE_TANXL_OPENGLDRAW_CONSOLE_OUTPUT_   0

#if _ENABLE_TANXL_OPENGLDRAW_CONSOLE_OUTPUT_

#define _TANXL_OPENGLDRAW_REALTIME_LOCATION_OUTPUT_     0
#define _TANXL_OPENGLDRAW_RELOAD_STATE_DATA_OUTPUT_     1

#endif

#include <math.h>
#include <queue>

#include "Tanxl_OpenGL_Render.h"
#include "Tanxl_DataBase.h"
#include "Tanxl_GameState.h"
#include "Tanxl_InsertAction.h"
#include "Tanxl_RandomBase.h"
#include "Tanxl_GameObject.h"
#include "Tanxl_SoundBase.h"
#include "Tanxl_FontBase.h"
#include "Tanxl_SteamService.h"
#include "Tanxl_Console_List.h"

class Motion_Cycle;
class OpenGL_Draw;
class Layer;

struct Motion_Struct;

namespace TanxlOD
{
	struct TexListInfor
	{
		const Motion_Struct* Motion;
		int TexSize;
	};

	static const char* TexDirt_01				{ "Texture/TANXL_DIRT_01.png"				};
	static const char* TexGrass_01				{ "Texture/TANXL_GRASS_01.png"				};
	static const char* TexGrass_02				{ "Texture/TANXL_GRASS_02.png"				};
	static const char* TexGrass_Snowy_01		{ "Texture/TANXL_GRASS_SNOWY_01.png"		};
	static const char* TexGrass_Snowy_02		{ "Texture/TANXL_GRASS_SNOWY_02.png"		};
	static const char* TexOcean_01				{ "Texture/TANXL_OCEAN_01.png"				};
	static const char* TexCoin_01_64x64			{ "Texture/TANXL_COIN_01_64X64.png"			};
	static const char* TexLockedDoor_Red		{ "Texture/TANXL_LOCKED_DOOR_RED.png"		};
	static const char* TexLockedDoor_Blue		{ "Texture/TANXL_LOCKED_DOOR_BLUE.png"		};
	static const char* TexSecretCore_01_64x64	{ "Texture/TANXL_SECRET_CORE_01_64X64.png"	};
	static const char* TexHealth_01_32x32		{ "Texture/TANXL_HEALTH_01_64X64.png"		};
	static const char* TexObject_Slot_01		{ "Texture/TANXL_OBJECT_SLOT_01_64X64.png"	};
	static const char* TexObject_Slot_02		{ "Texture/TANXL_OBJECT_SLOT_02_64X64.png"	};
	static const char* TexObject_Slot_03		{ "Texture/TANXL_OBJECT_SLOT_03_64X64.png"	};
	static const char* TexObject_Slot_04		{ "Texture/TANXL_OBJECT_SLOT_04_64X64.png"	};
	static const char* TexPrincess_01_9x11		{ "Texture/YANG_PRINCESS_01_9X11.png"		};
	static const char* TexPrincess_01			{ "Texture/TANXL_PRINCESS_01.png"			};
	static const char* TexPrincess_02			{ "Texture/TANXL_PRINCESS_02.png"			};
	static const char* TexPrincess_03			{ "Texture/TANXL_PRINCESS_03.png"			};
	static const char* TexPrincess_04			{ "Texture/TANXL_PRINCESS_04.png"			};
	static const char* TexMedic_01_64x64		{ "Texture/TANXL_MEDIC_01_64X64.png"		};
	static const char* TexStartMenuLogo_01		{ "Texture/TANXL_MENU_LOGO_01.png"			};
	static const char* TexTextBackGround_01		{ "Texture/TANXL_TEXT_BACKGROUND_01.png"	};
	static const char* TexTextBackGround_02		{ "Texture/TANXL_TEXT_BACKGROUND_02.png"	};
	static const char* TexTextBackGround_03		{ "Texture/TANXL_TEXT_BACKGROUND_03.png"	};
	static const char* TexTextBackGround_04		{ "Texture/TANXL_TEXT_BACKGROUND_04.png"	};

	static const char* TexEquipment[]
	{
		{ "Texture/Equipment/TANXL_EQUIPMENT_00_NOEQUIPMENT.png"	},
		{ "Texture/Equipment/TANXL_EQUIPMENT_01_MEDICKIT.png"		},
		{ "Texture/Equipment/TANXL_EQUIPMENT_02_GOLDCOIN.png"		},
		{ "Texture/Equipment/TANXL_EQUIPMENT_03_STATEBLOCK.png"		},
		{ "Texture/Equipment/TANXL_EQUIPMENT_04_SECRETCORE.png"		},
		{ "Texture/Equipment/TANXL_EQUIPMENT_05_RED_KEY_CARD.png"	},
		{ "Texture/Equipment/TANXL_EQUIPMENT_06_BLUE_KEY_CARD.png"	}
	};

	void framebuffer_size_callback(GLFWwindow* window, int width, int height);

	static float InstanceCoord[] =
	{
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f
	};

	static float textureCoordinates[] =
	{
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
		0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f,
		1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f,
	};
}

enum EGame_Status
{
	GAME_NO_STATUS = -1,
	GAME_START_MENU,
	GAME_PLAYER_ACTIVE,
	GAME_STORE_BUYING_PAGE,
	GAME_PLAYER_DEAD,
	GAME_PLAYER_STATUS_DISPLAY
};

struct ReuseTextureInfor
{
	ReuseTextureInfor(int ShaderLocation, int ReuseTextureId, const char* ReuseTexture)
		:_ShaderLocation(ShaderLocation), _ReuseTextureId(ReuseTextureId), _ReuseTexture(ReuseTexture) {}

	int _ShaderLocation;
	int _ReuseTextureId;
	const char* _ReuseTexture;
};

struct SLayerId_AndTexture
{
	SLayerId_AndTexture();
	SLayerId_AndTexture(Layer* CLayer, short Layer_Id, int Texture_Count);

	Layer* _Layer;
	short _Layer_Id;
	int _Texture_Count;
};

class TextureMemoryControl
{
public:
	TextureMemoryControl(int StaticSize, int DynamicSize);

	bool Check_Texture(short Layer_Id) const;
	//↓记录动态纹理的添加 不含对重复添加的检测 需要在Check_Texture之后调用
	int Append_Dynamic_Texture(SLayerId_AndTexture LiaT);

	int Append_Static_Texture() const;

	void Init_Static();

	void Init_Dynamic();

private:
	short _StaticSize;
	short _DynamicSize;

	short _CurStatic;
	short _CurDynamic;
	short _DynamicTextureS;

	short _LayerSize;

	SLayerId_AndTexture* _LayerDynamic;
	//静态纹理区仅支持包含一个纹理的绘制层
	SLayerId_AndTexture* _LayerStatic;
};

class Layer
{
public:
	Layer(OpenGL_Draw* DrawEngine);

	Layer(OpenGL_Draw* DrawEngine, const char* VertShader_Program, const char* FragShader_Program, int Coord_Counts = 0);

	void Init_Shader(const char* VertShader_Program, const char* FragShader_Program, int Coord_Counts = 0);

	void Set_ReuseTexture(int Shader_Location, const char* Texture);

	void Set_ReuseTexture(const char* Texture);

	void Draw_Layer(int Coord_Counts);

	void Draw_Layer();

	void Set_UniformValue(int UniformId, int Value);

	void Set_UniformValue(int UniformId, float Value);

	void Set_UniformValue(const char* UniformName, glm::ivec2& StateData);

	void Set_UniformValue(int UniformId, glm::mat4 Value);

	void Reload_Texture();

	SLayerId_AndTexture Get_Layer_Infor();

	int Get_Layer_Id() const;

private:
	static int _Layer_Count;
	OpenGL_Draw* _DrawEngine;

	std::vector<ReuseTextureInfor*> _ReuseInfor;
	GLuint _Shader_Program;
	int _Coord_Counts;
	int _Layer_Id;
};

class GameScene
{
public:
	virtual void DisplayScene() = 0;
	virtual ~GameScene();
};

class BaseGameScene : public GameScene
{
public:
	BaseGameScene();

	void DisplayScene();
private:

	std::vector<Layer*> _Layer;
};

class MiddleScene : public GameScene
{
public:
	MiddleScene(BaseGameScene* From, BaseGameScene* To, Layer* Middle_Layer);

	void DisplayScene();

	void Set_MaxFrame(int MaxFrame);

private:
	int _Max_Middle_Frame;
	int _Cur_Middle_Frame;

	Layer* _Middle_Layer;

	BaseGameScene* _MiddlePage_Layer_From;
	BaseGameScene* _MiddlePage_Layer_To;
};

class OpenGL_Draw : public Tanxl_ClassBase
{
public:
	static OpenGL_Draw& GetOpenGLBase(int ScreenWidth = 960, int ScreenHeight = 800, bool Window_Adjust = true);

	const std::string Get_Version();
	//绘制模块主要初始化函数 window为需要绘制的窗口 State为单例类，需要完成地图设置后再调用此函数初始化
	void init(GameStateBase* State);
	void init_StateData(GameStateBase* State);
	void display(GLFWwindow* window, GameStateBase* State);
	//进行一次游戏画面绘制
	void Render_Once(GameStateBase* State);
	void Set_PreLoad(int PreLoads);
	void Set_Clear(bool Clear);
	void Set_PreMove(int PreMoveX, int PreMoveY);
	void Set_DisplaySize(int WindowWidth, int WindowHeight);
	void Set_Max_Middle_Frame(int Max_Middle_Frame);
	void Set_Game_Status(EGame_Status Game_Status);
	void Set_Scene_Stop(bool Enable);
	//编号不变 替换为新纹理
	void Reinit_Texture(int CurrentId, const char* Texture);
	void Reload_MotionTexture();
	//删除OpenGL窗口
	void Destroy_Window();
	void Enable_State_Adjust(bool Enable);
	//用于第一次或重新加载整个地图场景
	void Update_VertData(glm::ivec2* StateInfor);
	int Get_Adjust_Status() const;
	//获取预载的数值
	int Get_PreLoad() const;
	double Get_DeltaTime() const;
	EGame_Status Get_Game_Status() const;
	//获取OpenGL窗口
	GLFWwindow* Get_Window()const;
private:
	OpenGL_Draw(int ScreenWidth, int ScreenHeight, bool Window_Adjust);

	void Init_Texture_Slot();

	bool _Clear_Function;
	bool _Trigger_Mode{ false };
	//仅在初始化时可控制窗口是否可调整大小
	bool _Window_Adjust_Enable;
	bool _Is_Adjust_Enable{ true };
	bool _Is_Init_Need{ true };
	bool _Is_Scene_Stop{ false };

	GLuint _Insta_RenderingProgram{ 0 };
	GLuint _Fonts_RenderingProgram{ 0 };

	GLuint _vao[3];
	GLuint _vbo[32];
	GLuint _Font_vbo[5];

	//当前游戏状态
	int _Current_Status{ 0 };
	//记载额外加载的地图环数量
	int _PreLoads;
	//当前绘制状态 为0时绘制起始界面为1绘制游戏画面
	int _Draw_Status{ GAME_START_MENU };
	//最大的中间页面编号
	int _Max_Middle_Frame{ 0 };
	//记录地图数据信息的长度
	int _StateInfor_Size{ 0 };
	//设置可复用纹理的数量
	int _TextureSize{ 25 };
	//当前已使用的复用纹理的数量
	int _Current_TexSize{ 0 };
	//当前静态复用纹理的数量
	int* _Texture_Static_Slot;
	//当前动态复用纹理的数量
	int* _Texture_Dynamic_Slot;
	//记录地图场景的高度与宽度基本矩形行数
	Tanxl_Coord<int> _Scene_Int{ 0, 0 };
	//窗口的宽/高度
	Tanxl_Coord<int> _Screen_Length;
	//记录在地图初始化时 玩家方块的初始移动距离
	Tanxl_Coord<int> _Pre_Move{ 3, 3 };
	//记录需要绘制的生命值纹理之间的距离
	float _Health_Image_Margin{ 0.06f };
	EGame_Status _Game_Status{ GAME_START_MENU };
	//当前的中间页面编号
	double _Middle_Frame{ 0 };
	//距离上次调用绘制的增量时间
	double _Delta_Time{ 0 };
	//新版动作测试
	std::vector<Motion_Cycle*> _MotionS;
	//页面测试
	Layer* MiddleLayer;
	Layer* GameTalkLayer;
	Layer* GameStateLayer;
	Layer* GameEventLayer;
	Layer* PlayerHealthLayer;
	Layer* AdjustPlayerLayer;
	Layer* StartMenuLayer;

	TextureMemoryControl* _TMC;

	GLFWwindow* _Main_Window;
	glm::ivec2* _StateInfor;
};

struct Motion_Struct
{
	Motion_Struct(const char* Image, double Delta_Time);

	const char* _Image;
	double _Delta_Time;
};

class Motion_Cycle
{
public:
	Motion_Cycle(int Motion_Id, OpenGL_Draw* DrawEngine, bool Reverse_Cycle = false);

	~Motion_Cycle();

	void Append_Montion_Image(const char* Motion_Image, double Delta_Time);

	void Append_Montion_Image(const TanxlOD::TexListInfor TexList);

	void Start_Motion(double Delta_Time);

	void Set_Idle_Image(const char* Motion_Image);

	void Idle_Image();

private:
	int _Motion_Id;
	int _Motion_Count;
	int _Current_Motion_Id;
	int _Internal_Id;
	static int _SLastMotion_Id;
	static int _SMotions_Count;
	bool _Idle_Status{ false };
	bool _Reverse_Cycle;
	bool _Direction{ true };
	std::vector<Motion_Struct*> _MotionS;
	const char* _Idle_Image;

	OpenGL_Draw* _DrawEngine;
};

namespace TanxlOD
{
	static const Motion_Struct TexPrincess_01_Run[]
	{
		{ "Texture/TANXL_PRINCESS_01_RUN_01.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_02.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_03.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_04.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_03.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_02.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_01.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_05.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_06.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_07.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_08.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_07.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_06.png", 3 },
		{ "Texture/TANXL_PRINCESS_01_RUN_05.png", 3 }
	};

	static const TexListInfor Princess_01_Run{ TexPrincess_01_Run , 14 };

	static const Motion_Struct TexPrincess_01_Blink[]
	{
		{ "Texture/TANXL_PRINCESS_01_BLINK_01.png", 15},
		{ "Texture/TANXL_PRINCESS_01_BLINK_02.png", 10},
		{ "Texture/TANXL_PRINCESS_01_BLINK_01.png", 15}
	};

	static const TexListInfor Princess_01_Blink{ TexPrincess_01_Blink , 3 };

	static const Motion_Struct TexPrincess_02_Run[]
	{
		{ "Texture/TANXL_PRINCESS_02_RUN_01.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_02.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_03.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_04.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_05.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_06.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_07.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_08.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_09.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_10.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_11.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_12.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_13.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_14.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_15.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_16.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_17.png", 2 },
		{ "Texture/TANXL_PRINCESS_02_RUN_18.png", 2 }
	};

	static const TexListInfor Princess_02_Run{ TexPrincess_02_Run , 18 };

	static const Motion_Struct TexPrincess_04_Run[]
	{
		{ "Texture/TANXL_PRINCESS_04_RUN_01.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_02.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_03.png", 2},
		{ "Texture/TANXL_PRINCESS_04_RUN_04.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_05.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_06.png", 2},
		{ "Texture/TANXL_PRINCESS_04_RUN_07.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_08.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_09.png", 2},
		{ "Texture/TANXL_PRINCESS_04_RUN_10.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_11.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_12.png", 2},
		{ "Texture/TANXL_PRINCESS_04_RUN_13.png", 3},
		{ "Texture/TANXL_PRINCESS_04_RUN_14.png", 3}
	};

	static const TexListInfor Princess_04_Run{ TexPrincess_04_Run , 14 };
}

#endif