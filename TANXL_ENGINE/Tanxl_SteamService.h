//_VERSION_0_2_ UPDATE LOG
// LAST_UPDATE 2024-07-15 18:03
// 库存类增加库存物品数量获取接口
// 增加一个库存服务的回调函数
// 增加宏控制控制台信息输出

#pragma once

#ifndef _TANXL_STEAMSERVICE_
#define _TANXL_STEAMSERVICE_

#include <list>
#include <vector>
#include <iostream>

#include "public/steam/steam_api.h"
#include "public/steam/isteamapps.h"
#include "Tanxl_EngineBase.h"
#include "Tanxl_ObserverBase.h"
#include "Tanxl_SoundBase.h"

#define _STEAM_ALPHA_VERSION_ 0
#define _STEAM_REINIT_ENABLE_ 0

#define _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_  1


enum ETanxl_Inventory_ItemDefId
{
	Tanxl_Pormise_LIMITED_ITEM			= 1,
	                                         //Rarity   Rate
	Tanxl_Secret_Core_LIMITED_DROP_ITEM = 2, //Common     25
	Tanxl_Medic_Kit_LIMITED_DROP_ITEM   = 3, //Common     25
	Tanxl_State_Block_LIMITED_DROP_ITEM = 4, //Common     25
	Tanxl_State_Coin_LIMITED_DROP_ITEM  = 5, //Common     25
	Tanxl_Equipment_LIMITED_DROP_ITEM   = 6, //Rare        5
	Tanxl_Key_Card_LIMITED_DROP_ITEM    = 7, //Rare        5
	Tanxl_Art_Work_LIMITED_DROP_ITEM    = 8, //Ultra Rare  1

	Tanxl_Item_Collection_01			= 10001 //Posted on 2024/06/07
};

enum ETanxl_Achievement_DefId
{
	ACHIEVEMENT_SECRET_PROPERTY = 1,
	ACHIEVEMENT_BAG_OF_MONEY	= 2,
	ACHIEVEMENT_PLENTY_OF_MONEY	= 3
};

class TanxlItem
{
public:
	SteamItemInstanceID_t GetItemId() const { return _Details.m_itemId; }
	SteamItemDef_t GetDefinition() const { return _Details.m_iDefinition; }
	uint16 GetQuantity() const { return _Details.m_unQuantity; }
	SteamItemDetails_t GetDetails() const { return this->_Details; }
	void SetDetails(SteamItemDetails_t Details) { this->_Details = Details; }
private:
	SteamItemDetails_t _Details;
};

struct Achievement_t
{
	ETanxl_Achievement_DefId m_eAchievementID;
	const char* m_pchAchievementID;
	char m_rgchName[128];
	char m_rgchDescription[256];
	bool m_bAchieved;
	int m_iIconImage;
};

#define _ACH_ID( id, name ) { id, #id, name, ""}

static Achievement_t g_rgAchievements[] =
{
	_ACH_ID(ACHIEVEMENT_SECRET_PROPERTY, "Secret"),
	_ACH_ID(ACHIEVEMENT_BAG_OF_MONEY, "100 Coins"),
	_ACH_ID(ACHIEVEMENT_PLENTY_OF_MONEY, "500 Coins")
};

class Steam_Service
{
public:
	static ISteamUser* GetSteamUser();
	static ISteamApps* GetSteamApps();
	static ISteamUserStats* GetSteamUserStats();
	static ISteamInventory* GetSteamInvetory();

	static bool Reinit_Steam();
	static int Get_InitStatus();
	static ECurren_Language Get_User_Language();

private:
	Steam_Service();
	~Steam_Service();
	Steam_Service(const Steam_Service&);
	Steam_Service& operator=(const Steam_Service&);

	static ISteamUser* _SteamUser;
	static ISteamApps* _SteamApps;
	static ISteamUserStats* _SteamUserStats;
	static ISteamInventory* _Steam_Invetory;

	static int _Steam_API_InitStatus;
};

enum EAchievement_TriggerType
{
	STATE_TRIGGER,
	COUNT_TRIGGER
};

enum EAchievement_CountType
{
	COUNT_MONEY,
	COUNT_STATE
};

struct CountAchType
{
	CountAchType(EAchievement_CountType Type, int CountValue);

	EAchievement_CountType _Type;
	int _CountValue;
};

class Tanxl_Achievement
{
public:
	static Tanxl_Achievement& Get_AchievementBase();

	void UnlockAchievement(Achievement_t& achievement);

	void Achievement_State_Notify(int EventData);

	void Achievement_Count_Notify(EAchievement_CountType Type, int EventData);

	bool CheckAchievement(Achievement_t& achievement);

	bool Append_Remove_List(Event_Observer<int>* Observer);

	bool Append_Remove_List(Event_Observer<CountAchType>* Observer);

	bool Lock_Achievement(Achievement_t& achievement, bool Upload = false);

	bool RequestStats();//请求用户统计数据

private:
	Tanxl_Achievement();

	void Remove_Achievement_Observer();

	EventSubject<int> _Achievement_State_Subject;

	int _State_Remove_List_Size;
	Event_Observer<int>* _State_RemoveList[10];

	EventSubject<CountAchType> _Achievement_Count_Subject;

	int _Count_Remove_List_Size;
	Event_Observer<CountAchType>* _Count_RemoveList[10];
};

class Achievement_State_Observer : public Event_Observer<int>
{
public:
	Achievement_State_Observer(Achievement_t Achievement, int EventId, int Times_ToUnlock = 1);

	void EventCheck(int& EventId);

private:
	Achievement_t _Achievement;
	int _Event_Id;
	int _Internal_Times;
	int _Times_ToUnlock;
};

class Achievement_Count_Observer : public Event_Observer<CountAchType>
{
public:
	Achievement_Count_Observer(Achievement_t Achievement, EAchievement_CountType Type, int Count_Target);

	void EventCheck(CountAchType& Data);

private:
	Achievement_t _Achievement;
	EAchievement_CountType _Type;
	int _Count_Target;
};

class Tanxl_Inventory : public Tanxl_ClassBase
{
public:

	static Tanxl_Inventory* Get_InventoryBase();

	const std::string Get_Version();

	void RefreshFromServer();

	void CheckForItemDrops();

	void GenerateItemsTest(ETanxl_Inventory_ItemDefId Item);

	void ConsumeInvetoryItem(ETanxl_Inventory_ItemDefId ItemInstanceId);

	bool AddPromoItem(ETanxl_Inventory_ItemDefId Item);

	size_t GetInventoryItemSize();

private:

	Tanxl_Inventory();

	~Tanxl_Inventory();
	Tanxl_Inventory(const Tanxl_Inventory&);
	Tanxl_Inventory& operator=(const Tanxl_Inventory&);

	STEAM_CALLBACK(Tanxl_Inventory, OnSteamInventoryResult, SteamInventoryResultReady_t, _SteamInventoryResult);
	STEAM_CALLBACK(Tanxl_Inventory, OnSteamInventoryFullUpdate, SteamInventoryFullUpdate_t, _SteamInventoryFullUpdate);

	ISteamInventory* _Steam_Invetory;

	std::list<TanxlItem*> _listPlayerItems;

	SteamInventoryResult_t _PlaytimeRequestResult;
	SteamInventoryResult_t _LastFullUpdate;
	bool _SteamInventoryInit_Status;
};

#endif