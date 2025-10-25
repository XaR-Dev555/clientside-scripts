class UC_GroupMessenger
{
	private ref array<ref UC_GroupMessenger_Player>   m_InvitesForMe                = new array<ref UC_GroupMessenger_Player>;
	private ref array<ref UC_GroupMessenger_Player>   m_InvitesFromMe              = new array<ref UC_GroupMessenger_Player>;
	private ref array<ref UC_GroupMessenger_Player>   m_Friends                    = new array<ref UC_GroupMessenger_Player>;
	private int                                       m_MessageCheckBoxIndex       = UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL;
	private ref array<ref UC_GroupMessenger_Message>  m_UC_GroupMessenger_Messages = new array<ref UC_GroupMessenger_Message>;
	private ref array<string>                         m_LastKeys                   = new array<string>();
	
	bool IsFriend(string v_UID)
	{
		for (int i = 0; i < m_Friends.Count(); i++)
		{
			if (m_Friends[i].GetUID() == v_UID) return true;
		}
		return false;
	}

	ref array<ref UC_GroupMessenger_Player> GetInvitesForMe() { return m_InvitesForMe; }
	ref array<ref UC_GroupMessenger_Player> GetInvitesFromMe(){ return m_InvitesFromMe; }
	ref array<ref UC_GroupMessenger_Player> GetFriends()       { return m_Friends; }

	int  GetMessageCheckBoxIndex()        { return m_MessageCheckBoxIndex; }
	void SetMessageCheckBoxIndex(int v)   { m_MessageCheckBoxIndex = v;    }

	bool IsMenuExist()
	{
		if (!Ultima_ManagerGlobal.Get_UC_KPK()) return false;
		if (!Ultima_ManagerGlobal.Get_UC_KPK().Get_UC_KPK_Menu()) return false;
		if (!Ultima_ManagerGlobal.Get_UC_KPK().Get_UC_KPK_Menu().Get_UC_GroupMessenger_Menu()) return false;
		return true;
	}

	void DeleteInviteForMe(string v_UID)
	{
		for (int i = 0; i < m_InvitesForMe.Count(); i++)
		{
			if (m_InvitesForMe[i].GetUID() == v_UID)
			{
				m_InvitesForMe.Remove(i);
				break;
			}
		}
	}

	void AddInviteForMe(string v_strData)
	{
		TStringArray a = new TStringArray;
		v_strData.Split("|", a);
		if (!a) return;

		string uid = ""; string name = "";
		if (a.Count() >= 1) uid = a[0];
		if (a.Count() >= 2) name = a[1];

		for (int i = 0; i < m_InvitesForMe.Count(); i++)
		{
			if (m_InvitesForMe[i].GetUID() == uid) return;
		}
		m_InvitesForMe.Insert(new UC_GroupMessenger_Player(uid, name));
	}

	void DeleteInviteFromMe(string v_UID)
	{
		for (int i = 0; i < m_InvitesFromMe.Count(); i++)
		{
			if (m_InvitesFromMe[i].GetUID() == v_UID)
			{
				m_InvitesFromMe.Remove(i);
				break;
			}
		}
	}

	void AddInviteFromMe(string v_strData)
	{
		TStringArray a = new TStringArray;
		v_strData.Split("|", a);
		if (!a) return;

		string uid = ""; string name = "";
		if (a.Count() >= 1) uid = a[0];
		if (a.Count() >= 2) name = a[1];

		for (int i = 0; i < m_InvitesFromMe.Count(); i++)
		{
			if (m_InvitesFromMe[i].GetUID() == uid) return;
		}
		m_InvitesFromMe.Insert(new UC_GroupMessenger_Player(uid, name));
	}

	void DeleteFriend(string v_UID)
	{
		for (int i = 0; i < m_Friends.Count(); i++)
		{
			if (m_Friends[i].GetUID() == v_UID)
			{
				m_Friends.Remove(i);
				break;
			}
		}
	}

	void AddFriend(string v_strData)
	{
		TStringArray a = new TStringArray;
		v_strData.Split("|", a);
		if (!a) return;

		string uid = ""; string name = "";
		if (a.Count() >= 1) uid = a[0];
		if (a.Count() >= 2) name = a[1];

		for (int i = 0; i < m_Friends.Count(); i++)
		{
			if (m_Friends[i].GetUID() == uid) return;
		}
		m_Friends.Insert(new UC_GroupMessenger_Player(uid, name));
	}

	void SetFriendOnlineStatus(string v_strData)
	{
		TStringArray a = new TStringArray;
		v_strData.Split("|", a);
		if (!a) return;
		if (a.Count() < 2) return;

		string uid = a[0];
		bool online = false;
		if (a[1] == "1") online = true;

		for (int i = 0; i < m_Friends.Count(); i++)
		{
			if (m_Friends[i].GetUID() == uid)
			{
				m_Friends[i].SetIsOnline(online);
				break;
			}
		}
	}

	void ApplySettingsFromStorage()
	{
		if (!IsMenuExist()) return;

		string myUID = "";
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (pb && pb.GetIdentity())
		{
			myUID = pb.GetIdentity().GetId();
		}

		bool notif = UC_GM_ClientStorage.GetNotifyEnabled();
		bool anon  = UC_GM_ClientStorage.GetAnonEnabled();
		int  aidx  = UC_GM_ClientStorage.GetAvatarIndex(myUID);

		int notifI = 0;
		if (notif) notifI = 1;
		int anonI = 0;
		if (anon)  anonI = 1;

		UC_KPK_Menu kpkMenu = null;
		UC_GroupMessenger_Menu menu = null;

		if (Ultima_ManagerGlobal.Get_UC_KPK())
		{
			kpkMenu = Ultima_ManagerGlobal.Get_UC_KPK().Get_UC_KPK_Menu();
			if (kpkMenu)
			{
				menu = kpkMenu.Get_UC_GroupMessenger_Menu();
			}
		}

		if (menu)
		{
			menu.RefreshSettingsUI(notifI, anonI, aidx);
		}
	}
	void AddMessage(string v_strData)
	{
		// 1) SETTINGS — применяем и выходим, в буфер не кладём
		if (v_strData.IndexOf("SETTINGS|") == 0)
		{
			TStringArray b = new TStringArray();
			v_strData.Split("|", b);
			if (b && b.Count() >= 4)
			{
				int notifI = b[1].ToInt();
				int anonI  = b[2].ToInt();
				int aidx   = b[3].ToInt();

				bool notif = (notifI == 1);
				bool anon  = (anonI  == 1);
				string myUID = Ultima_ManagerGlobal.GetUID();

				UC_GM_ClientStorage.SetNotifyEnabled(notif);
				UC_GM_ClientStorage.SetAnonEnabled(anon);
				UC_GM_ClientStorage.SetAvatarIndex(myUID, aidx);

				// если меню уже есть — обновим UI
				if (IsMenuExist())
				{
					UC_KPK_Menu k = Ultima_ManagerGlobal.Get_UC_KPK().Get_UC_KPK_Menu();
					if (k && k.Get_UC_GroupMessenger_Menu())
						k.Get_UC_GroupMessenger_Menu().RefreshSettingsUI(notifI, anonI, aidx);
				}
			}
			return;
		}

		// 2) Разбор сообщения (новый/старый формат)
		TStringArray a = new TStringArray();
		v_strData.Split("|", a);
		if (!a) return;

		string dtOrTime = "";
		string from     = "";
		string text     = "";
		int    whom     = UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL;
		string avaName  = "";
		int    tsSec    = 0;
		bool   hasTs    = false;

		if (a.Count() >= 5)
		{
			// Пытаемся понять 5-е поле: это TS или AVA
			int maybeTs = a[4].ToInt();
			bool field4IsPureInt = false;
			if (a[4] != "")
			{
				string back = string.ToString(maybeTs);
				if (a[4] == back) field4IsPureInt = true;
			}

			if (!field4IsPureInt)
			{
				// Новый: DT|FROM|TEXT|WHOM|AVA
				dtOrTime = a[0];
				from     = a[1];
				text     = a[2];
				whom     = a[3].ToInt();
				avaName  = a[4];
			}
			else
			{
				// Старый: TIME|FROM|TEXT|WHOM|TS|[AVA]
				if (a.Count() < 5) return;
				dtOrTime = a[0];
				from     = a[1];
				text     = a[2];
				whom     = a[3].ToInt();
				tsSec    = a[4].ToInt();
				hasTs    = true;
				if (a.Count() >= 6) avaName = a[5];
			}
		}
		else
		{
			return; // недостаточно полей
		}

		// 3) Пустые — игнор
		if (from) from.TrimInPlace();
		if (text) text.TrimInPlace();
		if (from == "" || text == "") return;

		// 4) Дедуп ключом (stamp|from|text|whom) — stamp у нас в dtOrTime
		if (!m_LastKeys) m_LastKeys = new array<string>();
		string key = string.Format("%1|%2|%3|%4", dtOrTime, from, text, whom);

		int i = m_LastKeys.Count() - 1;
		int checkedCount = 0;
		while (i >= 0 && checkedCount < 600)
		{
			if (m_LastKeys[i] == key) return;
			i = i - 1;
			checkedCount = checkedCount + 1;
		}
		m_LastKeys.Insert(key);
		if (m_LastKeys.Count() > 2000) m_LastKeys.Remove(0);

		// СОХРАНЯЕМ В БУФЕР + АВАТАР + TS
		UC_GroupMessenger_Message loc = new UC_GroupMessenger_Message(dtOrTime, from, text, whom);

		// аватар из пакета (если есть)
		if (avaName && avaName != "")
		{
			loc.SetAvaName(avaName);
		}

		// таймстемп из пакета (если есть)
		if (hasTs)
		{
			loc.SetTsMs(tsSec);
		}

		m_UC_GroupMessenger_Messages.Insert(loc);
	}


	ref array<ref UC_GroupMessenger_Message> Get_UC_GroupMessenger_Messages()
	{
		return m_UC_GroupMessenger_Messages;
	}

	void UC_HandleNotifyPacket(string payload)
	{
		// если у игрока выключены уведомления — не показываем
		if (!UC_GM_ClientStorage.GetNotifyEnabled()) return;
		if (payload == "") return;

		TStringArray a = new TStringArray();
		payload.Split("|", a);
		if (a.Count() == 0) return;

		string icon    = "icon_notify";
		string caption = "Уведомление"; // дефолтный заголовок на русском
		int    color   = UC_F_INT_COLOR_ICE;
		string message = "";

		if (a.Count() >= 1 && a[0] != "") icon    = a[0];
		if (a.Count() >= 2 && a[1] != "") caption = a[1];  // НИКАКИХ '#' и переводов
		if (a.Count() >= 3 && a[2] != "") color   = a[2].ToInt();

		if (a.Count() >= 4) {
			message = a[3];
			for (int i = 4; i < a.Count(); i++)
				message = message + "|" + a[i]; // поддержка '|' внутри текста
		}

		UC_NotifyStack ns = UC_NotifyStack.Get();
		if (ns) ns.Add(icon, color, caption, message);
	}

	void ParseRequest(int v_PckId, string v_strData)
	{
		switch (v_PckId)
		{
			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_INVITE_FOR_ME:
				DeleteInviteForMe(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_INVITE_FOR_ME:
				AddInviteForMe(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_INVITE_FROM_ME:
				DeleteInviteFromMe(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_INVITE_FROM_ME:
				AddInviteFromMe(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_FROM_FRIENDS:
				DeleteFriend(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_TO_FRIENDS:
				AddFriend(v_strData);
			break;

			/*case UC_INT_STC_PCK_GROUPMESSENGER_SET_FRIENDS:
			{
				m_Friends.Clear();
				TStringArray a = new TStringArray;
				v_strData.Split(";", a);
				if (a)
				{
					for (int i = 0; i < a.Count(); i++)
					{
						TStringArray b = new TStringArray;
						a[i].Split("|", b);
						if (!b) continue;
						if (b.Count() < 2) continue;
						m_Friends.Insert(new UC_GroupMessenger_Player(b[0], b[1]));
					}
				}
			}
			break;*/

			case UC_INT_STC_PCK_GROUPMESSENGER_SET_ONLINE_STATUS:
				SetFriendOnlineStatus(v_strData);
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_MESSAGE:
				AddMessage(v_strData);
			break;
			case UC_INT_STC_PCK_NOTIFY:
				UC_HandleNotifyPacket(v_strData);
			break;
		}

		if (!IsMenuExist()) return;
		Ultima_ManagerGlobal.Get_UC_KPK().Get_UC_KPK_Menu().Get_UC_GroupMessenger_Menu().ParseRequest(v_PckId, v_strData);
	}
}
