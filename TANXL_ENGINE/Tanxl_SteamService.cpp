#include "Tanxl_SteamService.h"

ISteamUser* Steam_Service::_SteamUser = nullptr;
ISteamApps* Steam_Service::_SteamApps = nullptr;
ISteamUserStats* Steam_Service::_SteamUserStats = nullptr;
ISteamInventory* Steam_Service::_Steam_Invetory = nullptr;
int Steam_Service::_Steam_API_InitStatus = 0;

void Tanxl_Inventory::OnSteamInventoryResult(SteamInventoryResultReady_t* callback)
{
	// Ignore results that belong to some other SteamID - this normally won't happen, unless you start
	// calling SerializeResult/DeserializeResult, but it is better to be safe. Also ignore anything that
	// we just processed in OnSteamInventoryFullUpdate to avoid duplicate work.
	if (callback->m_result == k_EResultOK && _LastFullUpdate != callback->m_handle/* &&
		SteamInventory()->CheckResultSteamID(callback->m_handle, SpaceWarClient()->GetLocalSteamID())*/)
	{
		bool bGotResult = false;
		std::vector<SteamItemDetails_t> vecDetails;
		uint32 count = 0;
		if (SteamInventory()->GetResultItems(callback->m_handle, NULL, &count))
		{
			vecDetails.resize(count);
			bGotResult = SteamInventory()->GetResultItems(callback->m_handle, vecDetails.data(), &count);
		}

		if (bGotResult)
		{
			// For everything already in the inventory, check for update or removal
			std::list<TanxlItem*>::iterator iter;
			for (iter = _listPlayerItems.begin(); iter != _listPlayerItems.end(); /*incr at end of loop*/)
			{
				bool bDestroy = false;
				for (size_t i = 0; i < vecDetails.size(); i++)
				{
					if ((*iter)->GetItemId() == vecDetails[i].m_itemId)
					{
						// If flagged for removal by a partial update, remove it
						if (vecDetails[i].m_unFlags & k_ESteamItemRemoved)
						{
							bDestroy = true;
						}
						else
						{
							(*iter)->GetDetails() = vecDetails[i];
						}

						// Remove elements from the result vector as we process updates (fast swap-and-pop removal)
						if (i < vecDetails.size() - 1)
							vecDetails[i] = vecDetails.back();
						vecDetails.pop_back();

						break;
					}
				}

				if (bDestroy)
				{
					// Delete list element at current iterator and advance.
					delete* iter;
					iter = _listPlayerItems.erase(iter);
				}
				else
				{
					// Increment iterator without deleting.
					++iter;
				}
			}

			// Anything remaining in the result vector is a new item, unless flagged for removal by an operation result.
			for (size_t i = 0; i < vecDetails.size(); ++i)
			{
				if (!(vecDetails[i].m_unFlags & k_ESteamItemRemoved))
				{
					TanxlItem* item{ new TanxlItem() };
					item->SetDetails(vecDetails[i]);
					_listPlayerItems.push_back(item);
				}
			}
		}
	}

	// Clear out any pending handles.
	if (callback->m_handle == _PlaytimeRequestResult)
		_PlaytimeRequestResult = -1;
	//if (callback->m_handle == m_hExchangeRequestResult)
	//	m_hExchangeRequestResult = -1;
	//if (callback->m_handle == m_hPromoRequestResult)
	//	m_hPromoRequestResult = -1;
	if (callback->m_handle == _LastFullUpdate)
		_LastFullUpdate = -1;

	// We're not hanging on the the result after processing it.
	SteamInventory()->DestroyResult(callback->m_handle);
}

void Tanxl_Inventory::OnSteamInventoryFullUpdate(SteamInventoryFullUpdate_t* callback)
{
	bool bGotResult{ false };
	std::vector<SteamItemDetails_t> vecDetails;
	uint32 count{ 0 };
	if (_Steam_Invetory->GetResultItems(callback->m_handle, NULL, &count))
	{
		vecDetails.resize(count);
		bGotResult = _Steam_Invetory->GetResultItems(callback->m_handle, vecDetails.data(), &count);
	}

	if (bGotResult)
	{
		// For everything already in the inventory, check for update (exists in result) or removal (does not exist)
		std::list<TanxlItem*>::iterator iter{ _listPlayerItems.begin() };
		for (; iter != _listPlayerItems.end(); /*incr at end of loop*/)
		{
			bool bFound{ false };
			for (size_t i{ 0 }; i < vecDetails.size(); i++)
			{
				if ((*iter)->GetItemId() == vecDetails[i].m_itemId)
				{
					// Update item with matching item id
					(*iter)->GetDetails() = vecDetails[i];

					// Remove elements from the result vector as we process updates (fast swap-and-pop removal)
					if (i < vecDetails.size() - 1)
						vecDetails[i] = vecDetails.back();
					vecDetails.pop_back();

					bFound = true;
					break;
				}
			}

			if (!bFound)
			{
				// No items in the full update match the existing item. Delete current iterator and advance.
				delete* iter;
				iter = _listPlayerItems.erase(iter);
			}
			else
			{
				// Increment iterator without deleting.
				++iter;
			}
		}

		// Anything remaining in the result vector is a new item, since we removed all the updates.
		for (size_t i{ 0 }; i < vecDetails.size(); ++i)
		{
			TanxlItem* item{ new TanxlItem() };
			item->SetDetails(vecDetails[i]);
			_listPlayerItems.push_back(item);
		}
	}
	this->_LastFullUpdate = callback->m_handle;
}

ISteamUser* Steam_Service::GetSteamUser()
{
	if (NULL == _SteamUserStats || NULL == _SteamUser)// 是否已加载 Steam 若否,则我们无法获取统计
		return nullptr;
	if (!_SteamUser->BLoggedOn())// 用户是否已登录 若否,则我们无法获取统计
		return nullptr;
	if (_Steam_API_InitStatus == 2)
		return _SteamUser;
	return nullptr;
}

ISteamApps* Steam_Service::GetSteamApps()
{
	if (_Steam_API_InitStatus == 2)
		return _SteamApps;
	else
		return nullptr;
}

ISteamUserStats* Steam_Service::GetSteamUserStats()
{
	if (_Steam_API_InitStatus == 2)
		return _SteamUserStats;
	return nullptr;
}

ISteamInventory* Steam_Service::GetSteamInvetory()
{
	if (_Steam_API_InitStatus == 2)
		return _Steam_Invetory;
	return nullptr;
}

bool Steam_Service::Reinit_Steam()
{
	if (_Steam_API_InitStatus == 0)
	{
		if (SteamAPI_RestartAppIfNecessary(1929530))
		{
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
			std::cout << "Fail to init SteamAPI_(1929530) !" << std::endl;
#endif
			_Steam_API_InitStatus = 1;
#if _STEAM_ALPHA_VERSION_
			exit(0);
#endif
		}
		else
		{
			if (!SteamAPI_Init())
			{
				_Steam_API_InitStatus = 1;
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
				std::cout << "Fail to init Steam API !" << std::endl;
#endif
			}
			else
			{
				_Steam_API_InitStatus = 2;

				_Steam_Invetory = SteamInventory();
				_SteamUser = SteamUser();
				_SteamApps = SteamApps();
				_SteamUserStats = SteamUserStats();

#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
				std::cout << "Current user Name :" << SteamFriends()->GetPersonaName() << std::endl;
				std::cout << "Current user State :" << SteamFriends()->GetPersonaState() << std::endl;
				std::cout << "Current user SteamId :" << _SteamApps->GetAppOwner().GetAccountID() << std::endl;
				std::cout << "Current user VAC Status :" << _SteamApps->BIsVACBanned() << std::endl;
				std::cout << "Current Language :" << _SteamApps->GetCurrentGameLanguage() << std::endl;

				std::cout << "Steam API Init Success !" << std::endl;
#endif
			}
		}
	}
	return _Steam_API_InitStatus;
}

int Steam_Service::Get_InitStatus()
{
	return _Steam_API_InitStatus;
}

ECurren_Language Steam_Service::Get_User_Language()
{
	if (SteamApps() == nullptr)
		return ECurren_Language::LANGUAGE_ENGLISH;

	std::string UserLanguage{ SteamApps()->GetCurrentGameLanguage() };
	if (UserLanguage == "french")
		return ECurren_Language::LANGUAGE_FRENCH;
	else if (UserLanguage == "russian")
		return ECurren_Language::LANGUAGE_RUSSIAN;
	else if (UserLanguage == "schinese")
		return ECurren_Language::LANGUAGE_CHINESE;
	else if (UserLanguage == "japanese")
		return ECurren_Language::LANGUAGE_JAPANESE;
	else
		return ECurren_Language::LANGUAGE_ENGLISH;
}

Steam_Service::Steam_Service() {}
Steam_Service::~Steam_Service() {}
Steam_Service::Steam_Service(const Steam_Service&) {}
Steam_Service& Steam_Service::operator=(const Steam_Service&) { return *this; }

Tanxl_Achievement& Tanxl_Achievement::Get_AchievementBase()
{
	static Tanxl_Achievement* Achievement{ new Tanxl_Achievement() };
	return *Achievement;
}

void Tanxl_Achievement::UnlockAchievement(Achievement_t& achievement)
{
	achievement.m_bAchieved = true;
	achievement.m_iIconImage = 0;
	if (Steam_Service::GetSteamUserStats() != nullptr)
	{
		Steam_Service::GetSteamUserStats()->SetAchievement(achievement.m_pchAchievementID);
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
		std::cout << "Achievement Unlock Called !" << std::endl;
#endif
	}
}

void Tanxl_Achievement::Remove_Achievement_Observer()
{
	for (int i{ 0 }; i < this->_State_Remove_List_Size; ++i)
		if (this->_State_RemoveList[i] != nullptr)
		{
			this->_Achievement_State_Subject.Remove_Observer(this->_State_RemoveList[i]);
			this->_State_RemoveList[i] = nullptr;
		}
	this->_State_Remove_List_Size = 0;

	for (int i{ 0 }; i < this->_Count_Remove_List_Size; ++i)
		if (this->_Count_RemoveList[i] != nullptr)
		{
			this->_Achievement_Count_Subject.Remove_Observer(this->_Count_RemoveList[i]);
			this->_Count_RemoveList[i] = nullptr;
		}
	this->_Count_Remove_List_Size = 0;
}

void Tanxl_Achievement::Achievement_State_Notify(int EventData)
{
	if (this->_Achievement_State_Subject.Size() != 0)
		this->_Achievement_State_Subject.Notify(EventData);
	Remove_Achievement_Observer();
}

void Tanxl_Achievement::Achievement_Count_Notify(EAchievement_CountType Type, int EventData)
{
	if (this->_Achievement_Count_Subject.Size() != 0)
		this->_Achievement_Count_Subject.Notify(CountAchType(Type, EventData));
	Remove_Achievement_Observer();
}

bool Tanxl_Achievement::CheckAchievement(Achievement_t& achievement)
{
	bool Is_Unlock{ false };
	if (Steam_Service::GetSteamUserStats() != nullptr)
		Steam_Service::GetSteamUserStats()->GetAchievement(achievement.m_pchAchievementID, &Is_Unlock);
	return Is_Unlock;
}

bool Tanxl_Achievement::Append_Remove_List(Event_Observer<int>* Observer)
{
	if (this->_State_Remove_List_Size >= 9)
		return false;
	else
	{
		this->_State_RemoveList[this->_State_Remove_List_Size] = Observer;
		this->_State_Remove_List_Size++;
		return true;
	}
}

bool Tanxl_Achievement::Append_Remove_List(Event_Observer<CountAchType>* Observer)
{
	if (this->_Count_Remove_List_Size >= 9)
		return false;
	else
	{
		this->_Count_RemoveList[this->_Count_Remove_List_Size] = Observer;
		this->_Count_Remove_List_Size++;
		return true;
	}
}

bool Tanxl_Achievement::Lock_Achievement(Achievement_t& achievement, bool Upload)
{
	bool AchStatus{ Steam_Service::GetSteamUserStats()->ClearAchievement(achievement.m_pchAchievementID) };
	if (Upload)
		return Steam_Service::GetSteamUserStats()->StoreStats();
	else
		return AchStatus;
}

bool Tanxl_Achievement::RequestStats()
{
	if (NULL == Steam_Service::GetSteamUserStats() || NULL == Steam_Service::GetSteamUser())// 是否已加载 Steam 若否,则我们无法获取统计
		return false;
	if (!Steam_Service::GetSteamUser()->BLoggedOn())// 用户是否已登录 若否,则我们无法获取统计
		return false;
	return Steam_Service::GetSteamUserStats()->RequestCurrentStats();
}

Tanxl_Achievement::Tanxl_Achievement() :
	_Achievement_State_Subject(), _Achievement_Count_Subject(), _State_Remove_List_Size(0),
	_State_RemoveList(), _Count_Remove_List_Size(0), _Count_RemoveList()
{
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
	std::cout << "Achievement Init Called" << std::endl;
#endif
	Steam_Service::Reinit_Steam();

	ISteamUserStats* UserStatus{ Steam_Service::GetSteamUserStats() };
	if (UserStatus != nullptr)
	{
		bool Is_Achieved{ false };
		UserStatus->GetAchievement(g_rgAchievements[0].m_pchAchievementID, &Is_Achieved);
		if (Is_Achieved == false)
			this->_Achievement_State_Subject.Add_Observer(new Achievement_State_Observer(g_rgAchievements[0], 5, 4));
		Is_Achieved = false;
		UserStatus->GetAchievement(g_rgAchievements[1].m_pchAchievementID, &Is_Achieved);
		if (Is_Achieved == false)
			this->_Achievement_Count_Subject.Add_Observer(new Achievement_Count_Observer(g_rgAchievements[1], COUNT_MONEY, 100));
		Is_Achieved = false;
		UserStatus->GetAchievement(g_rgAchievements[2].m_pchAchievementID, &Is_Achieved);
		if (Is_Achieved == false)
			this->_Achievement_Count_Subject.Add_Observer(new Achievement_Count_Observer(g_rgAchievements[2], COUNT_MONEY, 500));
	}
}

Achievement_State_Observer::Achievement_State_Observer(Achievement_t Achievement, int EventId, int Times_ToUnlock) :
	_Achievement(Achievement), _Event_Id(EventId), _Times_ToUnlock(Times_ToUnlock), _Internal_Times(0) {}

void Achievement_State_Observer::EventCheck(int& EventId)
{
	if (EventId == _Event_Id)
	{
		EventId = 0;
		_Internal_Times++;
		if (_Internal_Times >= _Times_ToUnlock)
		{
			if (Tanxl_Achievement::Get_AchievementBase().Append_Remove_List(this))
			{
				static SoundBase* SB{ &SoundBase::GetSoundBase() };
				SB->Play_Sound("music/Game_Achievement_Unlock.wav");
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
				std::cout << "Achievement Unlocked" << std::endl;
#endif
				Tanxl_Achievement::Get_AchievementBase().UnlockAchievement(_Achievement);
			}
		}
	}
}

Achievement_Count_Observer::Achievement_Count_Observer(Achievement_t Achievement, EAchievement_CountType Type, int Count_Target)
	:_Achievement(Achievement), _Type(Type), _Count_Target(Count_Target) {}

void Achievement_Count_Observer::EventCheck(CountAchType& Data)
{
	if ((Data._Type == this->_Type) && (Data._CountValue > this->_Count_Target))
	{
		if (Tanxl_Achievement::Get_AchievementBase().Append_Remove_List(this))
		{
			static SoundBase* SB{ &SoundBase::GetSoundBase() };
			SB->Play_Sound("music/Game_Achievement_Unlock.wav");
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
			std::cout << "Achievement Unlocked" << std::endl;
#endif
			Tanxl_Achievement::Get_AchievementBase().UnlockAchievement(_Achievement);
		}
	}
}

Tanxl_Inventory* Tanxl_Inventory::Get_InventoryBase()
{
	if(Steam_Service::Get_InitStatus() == 0)
		Steam_Service::Reinit_Steam();
	if (Steam_Service::Get_InitStatus() == 1)
		return nullptr;
	static Tanxl_Inventory* Inventory{ new Tanxl_Inventory() };
	return Inventory;
}

const std::string Tanxl_Inventory::Get_Version()
{
	return Tanxl_ClassBase::Get_Version();
}

void Tanxl_Inventory::RefreshFromServer()
{
	if (!_SteamInventoryInit_Status)
		return;
	this->_Steam_Invetory->GetAllItems(NULL);
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
	std::cout << "Item Size :" << this->GetInventoryItemSize() << std::endl;
#endif
}

void Tanxl_Inventory::CheckForItemDrops()
{
	if (!_SteamInventoryInit_Status)
		return;
	_Steam_Invetory->TriggerItemDrop(&_PlaytimeRequestResult, Tanxl_Item_Collection_01);
	_Steam_Invetory->DestroyResult(_PlaytimeRequestResult);
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
	std::cout << "Item Drop Called !" << std::endl;
#endif

	std::list<TanxlItem*>::iterator iter;
	for (iter = _listPlayerItems.begin(); iter != _listPlayerItems.end(); ++iter)
	{
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
		std::cout << "InstanceId :" << (*iter)->GetItemId() << std::endl;
#endif
	}
	std::cout << std::endl;
}

void Tanxl_Inventory::GenerateItemsTest(ETanxl_Inventory_ItemDefId Item)
{
	std::vector<SteamItemDef_t> newItems;
	newItems.push_back(Item);
	_Steam_Invetory->GenerateItems(NULL, newItems.data(), NULL, (uint32)newItems.size());
}

void Tanxl_Inventory::ConsumeInvetoryItem(ETanxl_Inventory_ItemDefId ItemInstanceId)
{
	_Steam_Invetory->ConsumeItem(NULL, ItemInstanceId, 1);
}

bool Tanxl_Inventory::AddPromoItem(ETanxl_Inventory_ItemDefId Item)
{
	return _Steam_Invetory->AddPromoItem(NULL, Item);
}

size_t Tanxl_Inventory::GetInventoryItemSize()
{
	return this->_listPlayerItems.size();
}

Tanxl_Inventory::Tanxl_Inventory() :_PlaytimeRequestResult(k_SteamInventoryResultInvalid),
_LastFullUpdate(k_SteamInventoryResultInvalid), _SteamInventoryInit_Status(false),
_SteamInventoryResult(this, &Tanxl_Inventory::OnSteamInventoryResult),
_SteamInventoryFullUpdate(this, &Tanxl_Inventory::OnSteamInventoryFullUpdate),
_Steam_Invetory(nullptr), Tanxl_ClassBase("0.2")
{
	Steam_Service::Reinit_Steam();
	_Steam_Invetory = Steam_Service::GetSteamInvetory();
	if (Steam_Service::Get_InitStatus() == 2)
	{
		_SteamInventoryInit_Status = true;
		_Steam_Invetory->LoadItemDefinitions();
#ifdef _TANXL_STEAMSERVICE_PROGRESS_DEBUG_OUTPUT_
		std::cout << "Inventory Size :" << this->_listPlayerItems.size() << std::endl;
#endif
	}
}

Tanxl_Inventory::~Tanxl_Inventory() {};

Tanxl_Inventory::Tanxl_Inventory(const Tanxl_Inventory&) :_PlaytimeRequestResult(k_SteamInventoryResultInvalid),
_LastFullUpdate(k_SteamInventoryResultInvalid), _SteamInventoryInit_Status(false),
_SteamInventoryResult(this, &Tanxl_Inventory::OnSteamInventoryResult),
_SteamInventoryFullUpdate(this, &Tanxl_Inventory::OnSteamInventoryFullUpdate),
_Steam_Invetory(nullptr), Tanxl_ClassBase("0.2") {}

Tanxl_Inventory& Tanxl_Inventory::operator=(const Tanxl_Inventory&) { return *this; }

CountAchType::CountAchType(EAchievement_CountType Type, int CountValue) :_Type(Type), _CountValue(CountValue) {}
