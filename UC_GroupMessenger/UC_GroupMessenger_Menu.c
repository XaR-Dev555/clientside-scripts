class UC_GroupMessenger_Menu
{
	private Widget                        m_Root;
	private TextListboxWidget             m_ListBox_Players;
	private ButtonWidget                  m_Button_Send_Invite;
	private TextListboxWidget             m_ListBox_Invites_From_Players;
	private ButtonWidget                  m_Button_Accept;
	private TextListboxWidget             m_ListBox_Invites_From_Me;
	private ButtonWidget                  m_Button_Delete;
	private TextListboxWidget             m_ListBox_Friends;
	private ButtonWidget                  m_Button_Exclude;
	private ButtonWidget                  m_Button_Send_Message;
	private EditBoxWidget                 m_Edit_Message;
	private CheckBoxWidget                m_CheckBox_To_All;
	private CheckBoxWidget                m_CheckBox_To_Friends;
	private CheckBoxWidget                m_CheckBox_Private;

	private ButtonWidget                  m_ButtonWidgetInvites;
	private Widget                        m_PanelWidgetNotify;
	private EditBoxWidget                 m_Edit_MessageFindNickName;
	private ButtonWidget                  m_ButtonFriends;
	private ButtonWidget                  m_ButtonSettings;
	private Widget                        m_PanelWidgetSettings;
	private ButtonWidget                  m_ButtonNotifySettingNotify;
	private ButtonWidget                  m_ButtonNotifySettingAnonim;
	private ImageWidget 				  m_ImageSettingNotifyOFF;
	private ImageWidget 				  m_ImageSettingNotifyON;
	private ImageWidget 				  m_ImageSettingAnonimOFF;
	private ImageWidget 				  m_ImageSettingAnonimON;
	private ImageWidget                   m_ImageSettings;
	private ImageWidget                   m_ImageFriends;
	private ImageWidget                   m_ImageGChat;
	private ButtonWidget                  m_ButtonGChat;
	private TextWidget                    m_CaptionMessenger;
	private Widget                        m_PanelWidgetContacts;
	private Widget                        m_PanelMessages;

	// --- AVATAR UI ---
	private ButtonWidget                  m_ButtonChangeAvatar;
	private Widget                        m_PanelWidgetChangeAvatar;
	private ImageWidget                   m_ImageShowAvatar;
	private ButtonWidget                  m_PanelButtonLeft;
	private ButtonWidget                  m_PanelButtonRight;
	private ButtonWidget                  m_PanelButtonAccept;
	private ImageWidget                   m_ImageAvatar;

	private bool                          m_ViewGlobal = true;
	private string                        m_CurrentFriendName = "";
	private bool                          m_NotificationsEnabled = true;
	private bool                          m_AnonEnabled = false;
	private bool 						  m_WaitServerNotify = false;
	private bool 						  m_WaitServerAnon   = false;
	private bool 						  m_PendingNotifyVal = false;
	private bool 						  m_PendingAnonVal   = false;
	private int                           m_AvatarIndex = 0;
	private bool 						  m_LockSettingsEvents = false;
	

	private ImageWidget                   m_ImageNotify;
	private string 						  m_MyAvaEcho = "";
	private string                        m_IconSettingsPath = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/settings.edds";
	private string                        m_IconFriendsPath  = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/friends_icon.edds";
	private string                        m_IconGChatPath    = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/globalchat.edds";
	private string                        m_IconDefaultPath  = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/pdanotif.edds";
	private string                        m_IconInvitePath   = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/pdanotif2.edds";
	private string 						  m_PathNotify 		 = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/settings_onoff.edds"; 
	private string 						  m_PathAnon   		 = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/settings_onoff.edds";

	private ScrollWidget                  m_ScrollWidget_Messages;
	private ref UC_GroupMessenger_Player  m_UC_GroupMessenger_Player;
	private ref array<ref MultilineTextWidget> m_MessageWidgets = new array<ref MultilineTextWidget>;
	private float                         m_MessagesHeight = 0;
	private ref array<string> m_LastKeys = new array<string>();

	static const int UC_COLOR_CHAT = ARGB(255, 223, 209, 167);
	static const int GM_COLOR_MSG = ARGB(255, 185, 185, 185);
	static const int    GM_AVATAR_COUNT = 38;
	static const string GM_AVATAR_DIR   = "Ultima/scripts/4_World/Ultima/Ultima_Notify/images";
	static const string GM_ANON_AVATAR = "Ultima/scripts/4_World/Ultima/Ultima_Notify/images/anonimava.edds";

	// момент открытия меню (UTC сек) — чтобы не показывать уведомления для истории
	private int m_MenuOpenedAtSec = 0;
	
	void CacheMyAvatarEcho()
	{
		string uid = Ultima_ManagerGlobal.GetUID();
		string ava = UC_GM_ClientStorage.GetAvatarFor(uid); // уже "N.edds"

		if (ava == "" || ava == "0")
		{
			// пробуем индекс
			int idx = UC_GM_ClientStorage.GetAvatarIndex(uid);
			if (idx > 0)
				ava = idx.ToString() + ".edds";
			else
				ava = "anonimava.edds";
		}

		m_MyAvaEcho = ava;
	}
	// ──────────────────────────────────────────────────────────────────────────
	void FillFreePlayers()
	{
		int v_X, v_I; bool v_InLists;

		if (!m_ListBox_Players)
			m_ListBox_Players = TextListboxWidget.Cast(m_Root.FindAnyWidget("ListBox_Players"));
		if (!m_ListBox_Players) return;

		m_ListBox_Players.ClearItems();

		for (v_X = 0; v_X < Ultima_ManagerGlobal.Get_UC_Players().Count(); v_X++)
		{
			if (Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetUID() == Ultima_ManagerGlobal.GetUID())
				continue;

			v_InLists = false;

			for (v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe().Count(); v_I++)
			{
				if (Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetUID() == Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe()[v_I].GetUID())
				{ v_InLists = true; break; }
			}
			if (v_InLists) continue;

			for (v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe().Count(); v_I++)
			{
				if (Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetUID() == Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe()[v_I].GetUID())
				{ v_InLists = true; break; }
			}
			if (v_InLists) continue;

			for (v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends().Count(); v_I++)
			{
				if (Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetUID() == Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].GetUID())
				{ v_InLists = true; break; }
			}
			if (v_InLists) continue;

			m_ListBox_Players.AddItem(Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetName(),new UC_GroupMessenger_Player(Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetUID(),Ultima_ManagerGlobal.Get_UC_Players()[v_X].GetName()),0);
		}
	}

	void AddMessage(string v_strData)
	{
		int posSet = v_strData.IndexOf("SETTINGS|");
		if (posSet == 0) return;

		TStringArray a = new TStringArray;
		v_strData.Split("|", a);
		if (a == NULL) return;

		int countA = a.Count();
		if (countA < 4) return;

		string stamp = a[0];
		string from  = a[1];
		string text  = a[2];
		int    whom  = a[3].ToInt();

		string toUID = "";
		if (countA >= 5) toUID = a[4];

		string avaName = "";
		if (countA >= 6) avaName = a[5];
		bool isPrivateView = false;
		if (m_ViewGlobal == false) isPrivateView = true;

		if (isPrivateView)
		{
			if (whom != UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE) return;

			string selfName = "";
			PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
			bool gotPB = false;
			if (pb != NULL) gotPB = true;
			if (gotPB)
			{
				bool hasId = false;
				if (pb.GetIdentity() != NULL) hasId = true;
				if (hasId) selfName = pb.GetIdentity().GetName();
			}

			string frUID = "";
			ref array<ref UC_GroupMessenger_Player> frs = Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends();
			bool canFriends = false;
			if (frs != NULL) canFriends = true;
			if (canFriends)
			{
				string target = m_CurrentFriendName;
				target.ToLower();
				int fi = 0;
				while (fi < frs.Count())
				{
					UC_GroupMessenger_Player f = frs[fi];
					if (f != NULL)
					{
						string n = f.GetName();
						n.ToLower();
						if (n == target)
						{
							frUID = f.GetUID();
							fi = frs.Count();
						}
					}
					fi = fi + 1;
				}
			}

			string fromL = from; fromL.ToLower();
			string meL   = selfName; meL.ToLower();
			string frL   = m_CurrentFriendName; frL.ToLower();

			bool incomingOk = false;
			if (fromL == frL) incomingOk = true;

			bool toMatch = false;
			if (toUID != "")
			{
				if (frUID != "")
				{
					if (toUID == frUID) toMatch = true;
				}
			}

			bool fromMe = false;
			if (fromL == meL) fromMe = true;

			bool outgoingOk = false;
			if (fromMe)
			{
				if (toMatch) outgoingOk = true;
			}

			bool pass = false;
			if (incomingOk) pass = true;
			if (outgoingOk) pass = true;
			if (pass == false) return;
		}

		bool anonLocalOn = false;
		if (m_AnonEnabled == true) anonLocalOn = true;
		if (anonLocalOn)
		{
			bool isAll = false;
			if (whom == UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL) isAll = true;
			if (isAll)
			{
				string fromL2 = from; fromL2.ToLower();
				bool alreadyAnon = false;
				if (fromL2 == "неизвестный") alreadyAnon = true;

				if (alreadyAnon == false)
				{
					string selfName2 = "";
					PlayerBase pb2 = PlayerBase.Cast(GetGame().GetPlayer());
					bool gotPB2 = false;
					if (pb2 != NULL) gotPB2 = true;
					if (gotPB2)
					{
						bool hasId2 = false;
						if (pb2.GetIdentity() != NULL) hasId2 = true;
						if (hasId2) selfName2 = pb2.GetIdentity().GetName();
					}
					string selfL2 = selfName2; selfL2.ToLower();
					if (fromL2 == selfL2)
					{
						from = "Неизвестный";
						avaName = "anonimava.edds";
					}
				}
			}
		}

		if (m_LastKeys == NULL) m_LastKeys = new array<string>();
		string key = string.Format("%1|%2|%3|%4", stamp, from, text, whom);

		int i = m_LastKeys.Count() - 1;
		int checkedCount = 0;
		bool isDup = false;
		while (i >= 0 && checkedCount < 400)
		{
			string prev = m_LastKeys[i];
			bool same = false;
			if (prev == key) same = true;
			if (same) isDup = true;

			if (same)
			{
				i = -1;
			}
			else
			{
				i = i - 1;
			}
			checkedCount = checkedCount + 1;
		}
		if (isDup) return;

		m_LastKeys.Insert(key);
		if (m_LastKeys.Count() > 1200)
		{
			m_LastKeys.Remove(0);
		}

		AddMessageFormatted(stamp, from, text, whom, avaName);

		if (m_ScrollWidget_Messages != NULL)
		{
			m_ScrollWidget_Messages.Update();
			float pos = m_ScrollWidget_Messages.GetVScrollPos01();
			bool nearBottom = false;
			if (pos >= 0.85) nearBottom = true;
			if (nearBottom)
			{
				m_ScrollWidget_Messages.VScrollToPos01(1.5);
			}
		}
	}


	EditBoxWidget Get_Edit_Message() { return m_Edit_Message; }

	// ПРИЁМ уже отформатированной строки даты-времени (например "03.22 14:05")
	void AddMessageFormatted(string stamp, string v_From, string v_Text, int v_Whom, string avaName)
	{
		// заголовок
		MultilineTextWidget head = MultilineTextWidget.Cast(GetGame().GetWorkspace().CreateWidgets("Ultima/scripts/4_World/Ultima/UC_GroupMessenger/layouts/UC_GroupMessenger_Message.layout",m_ScrollWidget_Messages));
		if (head)
		{
			string headLine = v_From + " " + stamp;
			head.SetText(headLine);
			head.SetSize(1, 0.05);
			head.SetPos(0, -m_MessagesHeight);
			m_MessagesHeight = m_MessagesHeight - 0.05;
			head.SetColor(UC_COLOR_CHAT);
			m_MessageWidgets.Insert(head);
		}

		// пузырь
		Widget bubble = GetGame().GetWorkspace().CreateWidgets("Ultima/scripts/4_World/Ultima/UC_GroupMessenger/layouts/UC_GroupMessenger_MessageBubble.layout",m_ScrollWidget_Messages);
		if (!bubble) return;

		bubble.SetSize(1, 0.10);
		bubble.SetPos(0, -m_MessagesHeight);
		m_MessagesHeight = m_MessagesHeight - 0.10;
		bubble.SetColor(ARGB(140, 0, 0, 0));
		m_MessageWidgets.Insert(bubble);

		// текст
		MultilineTextWidget textW = MultilineTextWidget.Cast(bubble.FindAnyWidget("MessageText"));
		if (!textW) textW = MultilineTextWidget.Cast(bubble.FindAnyWidget("TextMessage"));
		if (!textW)
		{
			Widget ch = bubble.GetChildren();
			while (ch && !textW)
			{
				textW = MultilineTextWidget.Cast(ch);
				ch = ch.GetSibling();
			}
		}
		if (textW)
		{
			textW.SetText(v_Text);
			textW.SetColor(GM_COLOR_MSG);
			m_MessageWidgets.Insert(textW);
		}

		// аватар
		ImageWidget ava = ImageWidget.Cast(bubble.FindAnyWidget("ImageAvatarChat"));
		if (!ava) return;

		string path = "";
		string dir = GM_AVATAR_DIR;

		// 1) если сервер прислал avaName — используем
		if (avaName != "")
		{
			string f = avaName;
			if (f.IndexOf(".") == -1) f = f + ".edds";

			bool hasSlash = false;
			if (f.IndexOf("/") != -1) hasSlash = true;
			if (f.IndexOf("\\") != -1) hasSlash = true;

			if (hasSlash)
			{
				if (FileExist(f))
				{
					ava.LoadImageFile(0, f);
					ava.SetImage(0);
					return;
				}
			}

			string p1 = dir + "/" + f;
			if (FileExist(p1))
			{
				ava.LoadImageFile(0, p1);
				ava.SetImage(0);
				return;
			}
		}

		// 2) если это моё сообщение — читаем свой индекс из хранилища (НЕ m_AvatarIndex)
		string selfName = "";
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (pb && pb.GetIdentity()) selfName = pb.GetIdentity().GetName();

		string fromL = v_From;  fromL.ToLower();
		string selfL = selfName; selfL.ToLower();

		if (fromL == selfL)
		{
			string myUID = Ultima_ManagerGlobal.GetUID();
			int idx = UC_GM_ClientStorage.GetAvatarIndex(myUID); // zero-based
			if (idx < 0) idx = 0;

			int maxCount = GM_AVATAR_COUNT;
			if (idx >= maxCount) idx = maxCount - 1;

			int oneBased = idx + 1;
			string myFile = oneBased.ToString() + ".edds";
			string pSelf = dir + "/" + myFile;
			if (FileExist(pSelf))
			{
				path = pSelf;
			}
		}

		// 3) чужое сообщение — через ResolveAvatarForMessage
		if (path == "")
		{
			string calc = ResolveAvatarForMessage(v_From);
			if (calc != "")
			{
				if (calc.IndexOf(".") == -1) calc = calc + ".edds";
				string p2 = dir + "/" + calc;
				if (FileExist(p2)) path = p2;
			}
		}

		// 4) дефолт
		if (path == "" || !FileExist(path))
		{
			path = dir + "/anonimava.edds";
			if (!FileExist(path)) path = m_IconDefaultPath;
		}

		ava.LoadImageFile(0, path);
		ava.SetImage(0);
	}

	void FillMessages()
	{
		ref array<ref UC_GroupMessenger_Message> arr = Ultima_ManagerGlobal.Get_UC_GroupMessenger().Get_UC_GroupMessenger_Messages();
		if (!arr) return;

		// имена для фильтра приватного диалога
		string selfName = "";
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (pb && pb.GetIdentity()) selfName = pb.GetIdentity().GetName();

		string friendName = m_CurrentFriendName;

		string selfL = selfName; selfL.ToLower();
		string frL   = friendName; frL.ToLower();

		for (int i = 0; i < arr.Count(); i++)
		{
			UC_GroupMessenger_Message m = arr[i];
			if (!m) continue;

			int whom = m.GetWhom();

			if (m_ViewGlobal)
			{
				// только ALL
				if (whom != UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL) continue;
			}
			else
			{
				// только PRIVATE
				if (whom != UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE) continue;

				// фильтр приватки по именам (я ↔ выбранный друг)
				string fromL = m.GetFrom(); fromL.ToLower();
				bool belongs = false;
				if (fromL == frL) belongs = true;   // входящее от друга
				if (fromL == selfL) belongs = true; // исходящее от меня
				if (!belongs) continue;
			}

			// СТАЛО — другое имя переменной и явное формирование строки
			string avaNameStr = m.GetAvaName();
			if (avaNameStr != "")
			{
				avaNameStr.Replace("\r", "");
				avaNameStr.Replace("\n", "");
				avaNameStr.Replace("\t", "");
				avaNameStr.Trim();
			}

			// если пусто — фолбэк
			if (avaNameStr == "")
			{
				avaNameStr = ResolveAvatarForMessage(m.GetFrom());
			}

			// гарантированно string
			string avaArg = "" + avaNameStr;
			AddMessageFormatted(m.GetDateTime(), m.GetFrom(), m.GetText(), whom, avaArg);
		}

		if (m_ScrollWidget_Messages)
		{
			m_ScrollWidget_Messages.Update();
			m_ScrollWidget_Messages.VScrollToPos01(1.0);
		}
	}


	// ──────────────────────────────────────────────────────────────────────────
	// ctor
	void UC_GroupMessenger_Menu(Widget v_Parent)
	{
		if (ULTIMA_INT_DEBUG_LEVEL > 10)
			UC_F_StaticFunctions.PrintDebug("[ UC_GroupMessenger_Menu ]: Constructor");

		m_Root = GetGame().GetWorkspace().CreateWidgets("Ultima/scripts/4_World/Ultima/UC_GroupMessenger/layouts/UC_GroupMessenger.layout", v_Parent);

		m_ListBox_Players              = TextListboxWidget.Cast(m_Root.FindAnyWidget("ListBox_Players"));
		m_Button_Send_Invite           = ButtonWidget.Cast(m_Root.FindAnyWidget("Button_Send_Invite"));
		m_ListBox_Invites_From_Players = TextListboxWidget.Cast(m_Root.FindAnyWidget("ListBox_Invites_From_Players"));
		m_Button_Accept                = ButtonWidget.Cast(m_Root.FindAnyWidget("Button_Accept"));
		m_ListBox_Invites_From_Me      = TextListboxWidget.Cast(m_Root.FindAnyWidget("ListBox_Invites_From_Me"));
		m_Button_Delete                = ButtonWidget.Cast(m_Root.FindAnyWidget("Button_Delete"));
		m_ListBox_Friends              = TextListboxWidget.Cast(m_Root.FindAnyWidget("ListBox_Friends"));
		m_Button_Exclude               = ButtonWidget.Cast(m_Root.FindAnyWidget("Button_Exclude"));
		m_Button_Send_Message          = ButtonWidget.Cast(m_Root.FindAnyWidget("Button_Send_Message"));
		m_Edit_Message                 = EditBoxWidget.Cast(m_Root.FindAnyWidget("Edit_Message"));
		m_CheckBox_To_All              = CheckBoxWidget.Cast(m_Root.FindAnyWidget("CheckBox_To_All"));
		m_CheckBox_To_Friends          = CheckBoxWidget.Cast(m_Root.FindAnyWidget("CheckBox_To_Friends"));
		m_CheckBox_Private             = CheckBoxWidget.Cast(m_Root.FindAnyWidget("CheckBox_Private"));
		m_ScrollWidget_Messages        = ScrollWidget.Cast(m_Root.FindAnyWidget("ScrollWidget_Messages"));
		m_Edit_MessageFindNickName     = EditBoxWidget.Cast(m_Root.FindAnyWidget("Edit_MessageFindNickName"));
		m_PanelMessages                = m_Root.FindAnyWidget("Panel_Messages");
		m_PanelWidgetContacts          = m_Root.FindAnyWidget("PanelWidgetContacts");
		m_ButtonWidgetInvites          = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonWidgetInvites"));
		m_PanelWidgetNotify            = m_Root.FindAnyWidget("PanelWidgetNotify");
		m_ButtonGChat                  = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonGChat"));
		m_CaptionMessenger             = TextWidget.Cast(m_Root.FindAnyWidget("Caption_Messenger"));
		m_ButtonNotifySettingNotify = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonNotifySettingNotify"));
		m_ButtonNotifySettingAnonim = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonNotifySettingAnonim"));
		m_ImageSettingNotifyOFF        = ImageWidget.Cast(m_Root.FindAnyWidget("ImageSettingNotifyOFF"));
		m_ImageSettingNotifyON = ImageWidget.Cast(m_Root.FindAnyWidget("ImageSettingNotifyON"));
		m_ImageSettingAnonimOFF        = ImageWidget.Cast(m_Root.FindAnyWidget("ImageSettingAnonimOFF"));
		m_ImageSettingAnonimON = ImageWidget.Cast(m_Root.FindAnyWidget("ImageSettingAnonimON"));

		m_ImageNotify   = ImageWidget.Cast(m_Root.FindAnyWidget("ImageNotify"));
		m_ImageSettings = ImageWidget.Cast(m_Root.FindAnyWidget("ImageSettings"));
		m_ImageFriends  = ImageWidget.Cast(m_Root.FindAnyWidget("ImageFriends"));
		m_ImageGChat    = ImageWidget.Cast(m_Root.FindAnyWidget("ImageGChat"));

		// AVATAR UI
		m_ButtonChangeAvatar      = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonChangeAvatar"));
		m_PanelWidgetChangeAvatar = m_Root.FindAnyWidget("PanelWidgetChangeAvatar");
		m_ImageShowAvatar         = ImageWidget.Cast(m_Root.FindAnyWidget("ImageShowAvatar"));
		m_PanelButtonLeft         = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonLeft"));
		m_PanelButtonRight        = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonRight"));
		m_PanelButtonAccept       = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonAccept"));
		m_ImageAvatar             = ImageWidget.Cast(m_Root.FindAnyWidget("ImageAvatar"));

		if (m_ImageAvatar)	{ m_ImageAvatar.LoadImageFile(0, "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/avatar.edds"); m_ImageAvatar.SetImage(0); }
		// иконки
		if (m_ImageNotify)   { m_ImageNotify.LoadImageFile(0, m_IconDefaultPath); m_ImageNotify.SetImage(0); }
		if (m_ImageSettings) { m_ImageSettings.LoadImageFile(0, m_IconSettingsPath); m_ImageSettings.SetImage(0); }
		if (m_ImageFriends)  { m_ImageFriends.LoadImageFile(0, m_IconFriendsPath);  m_ImageFriends.SetImage(0); }
		if (m_ImageGChat)    { m_ImageGChat.LoadImageFile(0, m_IconGChatPath);      m_ImageGChat.SetImage(0);   }
		if (m_ImageSettingNotifyOFF) GM_LoadIfExists(m_ImageSettingNotifyOFF, m_PathNotify);
		if (m_ImageSettingNotifyON)  GM_LoadIfExists(m_ImageSettingNotifyON,  m_PathNotify);
		if (m_ImageSettingAnonimOFF) GM_LoadIfExists(m_ImageSettingAnonimOFF, m_PathAnon);
		if (m_ImageSettingAnonimON)  GM_LoadIfExists(m_ImageSettingAnonimON,  m_PathAnon);
		// стартовое состояние (допустим, всё “выкл”)
		if (m_ImageSettingNotifyON)  m_ImageSettingNotifyON.Show(false);
		if (m_ImageSettingAnonimON)  m_ImageSettingAnonimON.Show(false);


		// кнопки/панели/чекбоксы
		m_ButtonFriends         = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonFriends"));
		m_ButtonSettings        = ButtonWidget.Cast(m_Root.FindAnyWidget("ButtonSettings"));
		m_PanelWidgetSettings   = m_Root.FindAnyWidget("PanelWidgetSettings");
		
		// дефолты до применения реальных настроек
		m_ViewGlobal = true;
		if (m_CaptionMessenger)
			m_CaptionMessenger.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_CAPTION_MESSAGES"));

		if (m_PanelWidgetNotify)   m_PanelWidgetNotify.Show(false);
		if (m_PanelMessages)       m_PanelMessages.Show(false);
		if (m_PanelWidgetContacts) m_PanelWidgetContacts.Show(false);
		if (m_PanelWidgetSettings) m_PanelWidgetSettings.Show(false);
		if (m_PanelWidgetChangeAvatar) m_PanelWidgetChangeAvatar.Show(false);

		// применяем локальные настройки к UI (НЕ отправляем их на сервер здесь!)
		ApplySettingsFromStorage();

		// запомним момент открытия меню
		string __d, __t; UC_Time.NowUtcStrings(__d, __t, m_MenuOpenedAtSec);

		// очистка визуала
		for (int i = 0; i < m_MessageWidgets.Count(); i++) if (m_MessageWidgets[i]) m_MessageWidgets[i].Unlink();
		m_MessageWidgets.Clear();
		m_MessagesHeight = 0;
		m_LastKeys = new array<string>();
		if (m_ScrollWidget_Messages) m_ScrollWidget_Messages.Update();

		// запрос истории только если локальный буфер пуст
		ref array<ref UC_GroupMessenger_Message> buf = Ultima_ManagerGlobal.Get_UC_GroupMessenger().Get_UC_GroupMessenger_Messages();
		bool needHistory = (buf && buf.Count() == 0);
		if (needHistory)
			UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_REQUEST_HISTORY, "300", NULL);

		FillFreePlayers();
		FillInvitesForMe();
		FillInvitesFromMe();
		FillFriends();
		SetMessageCheckBoxIndex();
		CacheMyAvatarEcho();

		if (m_ScrollWidget_Messages)
			m_ScrollWidget_Messages.VScrollToPos01(1.5);
	}

	bool GM_LoadIfExists(ImageWidget img, string p)
	{
		if (!img) return false;
		if (p == "") return false;
		if (!FileExist(p)) return false;
		img.LoadImageFile(0, p);
		img.SetImage(0);
		return true;
	}

	void ~UC_GroupMessenger_Menu()
	{
		if (ULTIMA_INT_DEBUG_LEVEL > 10)
			UC_F_StaticFunctions.PrintDebug("[ UC_GroupMessenger_Menu ]: Destructor");
		if (m_Root) m_Root.Unlink();
	}

	string ResolveAvatarForMessage(string fromName)
	{
		if (fromName == "") return "icon_notify.edds";

		string fromL0 = fromName;
		fromL0.ToLower();
		if (fromL0 == "неизвестный") return "anonimava.edds";

		string selfName = "";
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (pb && pb.GetIdentity()) selfName = pb.GetIdentity().GetName();

		string selfL = selfName;
		selfL.ToLower();

		// ЕСЛИ ЭТО Я: читаем индекс из клиентского хранилища КАЖДЫЙ РАЗ
		if (fromL0 == selfL)
		{
			string myUID = Ultima_ManagerGlobal.GetUID();
			int idx = UC_GM_ClientStorage.GetAvatarIndex(myUID); // zero-based
			if (idx < 0) idx = 0;

			int maxCount = GM_AVATAR_COUNT;
			if (idx >= maxCount) idx = maxCount - 1;

			int oneBased = idx + 1;
			string myName = oneBased.ToString() + ".edds";
			return myName; // например "34.edds"
		}

		// иначе ищем UID по имени
		string uid = "";
		array<ref Ultima_Player> players = Ultima_ManagerGlobal.Get_UC_Players();
		if (players)
		{
			string target = fromName;
			target.ToLower();
			for (int i = 0; i < players.Count(); i++)
			{
				Ultima_Player p = players[i];
				if (!p) continue;
				string n = p.GetName();
				n.ToLower();
				if (n == target)
				{
					uid = p.GetUID();
					break;
				}
			}
		}

		if (uid == "")
		{
			ref array<ref UC_GroupMessenger_Player> frs = Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends();
			if (frs)
			{
				string target2 = fromName;
				target2.ToLower();
				for (int fi = 0; fi < frs.Count(); fi++)
				{
					UC_GroupMessenger_Player f = frs[fi];
					if (!f) continue;
					string n2 = f.GetName();
					n2.ToLower();
					if (n2 == target2)
					{
						uid = f.GetUID();
						break;
					}
				}
			}
		}

		if (uid == "" || uid == "0") return "icon_notify.edds";

		string ava = UC_GM_ClientStorage.GetAvatarFor(uid); // вернёт "N.edds" по индексу
		if (ava == "" || ava == "0") ava = "icon_notify.edds";
		return ava;
	}

	void ShowAvatarPreview()
	{
		if (!m_ImageShowAvatar) return;

		int n = UC_GM_ClientStorage.GetAvatarCatalogCount();
		if (n <= 0) return;

		if (m_AvatarIndex < 0)        m_AvatarIndex = 0;
		if (m_AvatarIndex >= n)       m_AvatarIndex = n - 1;

		string fn = UC_GM_ClientStorage.GetAvatarPathByIndex(m_AvatarIndex);
		if (!FileExist(fn)) {
			fn = "Ultima/scripts/4_World/Ultima/UC_GroupMessenger/Images/anonimava.edds";
		}

		m_ImageShowAvatar.LoadImageFile(0, fn);
		m_ImageShowAvatar.SetImage(0);
	}

	void AvatarPrev()
	{
		int n = UC_GM_ClientStorage.GetAvatarCatalogCount();
		if (n <= 0) return;
		m_AvatarIndex = (m_AvatarIndex + n - 1) % n;
		ShowAvatarPreview();
	}

	void AvatarNext()
	{
		int n = UC_GM_ClientStorage.GetAvatarCatalogCount();
		if (n <= 0) return;
		m_AvatarIndex = (m_AvatarIndex + 1) % n;
		ShowAvatarPreview();
	}

	void AvatarAccept()
	{
		string myUID = Ultima_ManagerGlobal.GetUID();
		UC_GM_ClientStorage.SetAvatarIndex(myUID, m_AvatarIndex); // локально запомним
		UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD,UC_INT_REQUEST_GROUPMESSENGER,UC_INT_CTS_PCK_GROUPMESSENGER_SET_AVATAR,"" + m_AvatarIndex,NULL);
		CacheMyAvatarEcho();
	}
	
	void GM_ToggleFlipPair(ImageWidget normalImg, ImageWidget flippedImg, bool enabled)
	{
		if (!normalImg || !flippedImg) return;

		if (enabled)
		{
			normalImg.Show(false);
			flippedImg.Show(true);
		}
		else
		{
			flippedImg.Show(false);
			normalImg.Show(true);
		}
	}

	void RebuildView()
	{
		// очистка контейнера
		if (m_ScrollWidget_Messages)
		{
			Widget ch = m_ScrollWidget_Messages.GetChildren();
			while (ch)
			{
				Widget next = ch.GetSibling();
				ch.Unlink();
				ch = next;
			}
		}
		for (int i0 = 0; i0 < m_MessageWidgets.Count(); i0++)
		{
			if (m_MessageWidgets[i0]) m_MessageWidgets[i0].Unlink();
		}
		m_MessageWidgets.Clear();
		m_MessagesHeight = 0;

		// заголовок
		if (m_ViewGlobal)
		{
			if (m_CaptionMessenger)
				m_CaptionMessenger.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_CAPTION_MESSAGES"));
		}
		else
		{
			if (m_CaptionMessenger)
				m_CaptionMessenger.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_CAPTION_MESSAGES_FRIEND"));
		}

		// одна точка входа
		FillMessages();

		// автоскролл
		if (m_ScrollWidget_Messages)
		{
			m_ScrollWidget_Messages.Update();
			m_ScrollWidget_Messages.VScrollToPos01(1.5);
		}
	}
	
	void RefreshSettingsUI(int notifI, int anonI, int aidx)
	{
		m_LockSettingsEvents = true;

		bool srvNotif = false;
		if (notifI == 1) { srvNotif = true; }

		bool srvAnon = false;
		if (anonI == 1) { srvAnon = true; }

		// Если ждём подтверждение — игнорируем конфликтующие SETTINGs
		if (m_WaitServerNotify && srvNotif != m_PendingNotifyVal) {
			m_LockSettingsEvents = false;
			return;
		}
		if (m_WaitServerAnon && srvAnon != m_PendingAnonVal) {
			m_LockSettingsEvents = false;
			return;
		}

		// Подтверждено (или первичная инициализация)
		m_WaitServerNotify = false;
		m_WaitServerAnon   = false;

		m_NotificationsEnabled = srvNotif;
		m_AnonEnabled          = srvAnon;
		m_AvatarIndex          = aidx;

		GM_ToggleFlipPair(m_ImageSettingNotifyOFF, m_ImageSettingNotifyON, m_NotificationsEnabled);
		GM_ToggleFlipPair(m_ImageSettingAnonimOFF, m_ImageSettingAnonimON,  m_AnonEnabled);

		ShowAvatarPreview();
		m_LockSettingsEvents = false;
	}

	// Проставляет значения в UI из клиентского хранилища
	void ApplySettingsFromStorage()
	{
		string myUID = Ultima_ManagerGlobal.GetUID();
		bool notif = UC_GM_ClientStorage.GetNotifyEnabled();
		bool anon = UC_GM_ClientStorage.GetAnonEnabled();
		int aidx = UC_GM_ClientStorage.GetAvatarIndex(myUID);


		int notifI = 0;
		if (notif) notifI = 1;
		int anonI = 0;
		if (anon) anonI = 1;


		RefreshSettingsUI(notifI, anonI, aidx);
	}

	// панели
	void HideAllPanels()
	{
		//if (m_ListBox_Friends)           m_ListBox_Friends.Show(false);
		if (m_PanelWidgetNotify)         m_PanelWidgetNotify.Show(false);
		if (m_PanelWidgetSettings)       m_PanelWidgetSettings.Show(false);
		if (m_PanelWidgetContacts)       m_PanelWidgetContacts.Show(false);
		if (m_PanelMessages)             m_PanelMessages.Show(false);
		if (m_PanelWidgetChangeAvatar)   m_PanelWidgetChangeAvatar.Show(false);
	}

	void ShowOnly(Widget w)
	{
		HideAllPanels();
		if (!w) return;
		w.SetAlpha(1.0);
		w.SetSort(9999);
		Widget parent = w.GetParent();
		if (parent) parent.AddChild(w, true);
		w.Show(true);
		w.Update();
	}

	bool ClickDelay(int v_Timeout)
	{
		static int lastClick = 0;
		int now = GetGame().GetTime();
		if ((now - lastClick) < v_Timeout)
		{
			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_MESSAGE_GUI_NOT_SO_FAST_BRO"));
			return false;
		}
		lastClick = now;
		return true;
	}

	void FillInvitesForMe()
	{
		if (!m_ListBox_Invites_From_Players) return;
		m_ListBox_Invites_From_Players.ClearItems();

		for (int v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe().Count(); v_I++)
		{
			m_ListBox_Invites_From_Players.AddItem(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe()[v_I].GetName(),new UC_GroupMessenger_Player(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe()[v_I].GetUID(),Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe()[v_I].GetName()),0);
		}
		FillFreePlayers();
	}

	void FillInvitesFromMe()
	{
		if (!m_ListBox_Invites_From_Me) return;
		m_ListBox_Invites_From_Me.ClearItems();

		for (int v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe().Count(); v_I++)
		{
			m_ListBox_Invites_From_Me.AddItem(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe()[v_I].GetName(),new UC_GroupMessenger_Player(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe()[v_I].GetUID(),Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesFromMe()[v_I].GetName()),0);
		}
		FillFreePlayers();
	}

	void FillFriends()
	{
		if (!m_ListBox_Friends) return;
		int v_Index;
		m_ListBox_Friends.ClearItems();

		for (int v_I = 0; v_I < Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends().Count(); v_I++)
		{
			v_Index = m_ListBox_Friends.AddItem(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].GetName(),new UC_GroupMessenger_Player(Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].GetUID(),Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].GetName(),Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].IsOnline()),0);

			if (Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends()[v_I].IsOnline())
				m_ListBox_Friends.SetItemColor(v_Index, 0, UC_COLOR_CHAT);
			else
				m_ListBox_Friends.SetItemColor(v_Index, 0, UC_F_INT_COLOR_GRAY);
		}
		FillFreePlayers();
	}

	void SetMessageCheckBoxIndex()
	{
		if (m_CheckBox_To_All)     m_CheckBox_To_All.SetChecked(false);
		if (m_CheckBox_To_Friends) m_CheckBox_To_Friends.SetChecked(false);
		if (m_CheckBox_Private)    m_CheckBox_Private.SetChecked(false);

		if (m_Button_Send_Message)
			m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND"));

		switch (Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetMessageCheckBoxIndex())
		{
			case UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE:
				if (m_CheckBox_Private) m_CheckBox_Private.SetChecked(true);
				if (m_UC_GroupMessenger_Player && m_Button_Send_Message)
					m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND") + " ( " + m_UC_GroupMessenger_Player.GetName() + " )");
			break;

			case UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL:
				if (m_CheckBox_To_All) m_CheckBox_To_All.SetChecked(true);
			break;
		}
	}

	// из списков уже удалены!
	void ParseRequest(int v_PckId, string v_strData)
	{
		switch (v_PckId)
		{
			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_INVITE_FOR_ME:
				FillInvitesForMe();
				if (m_ImageNotify && Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetInvitesForMe().Count() == 0)
				{ m_ImageNotify.LoadImageFile(0, m_IconDefaultPath); m_ImageNotify.SetImage(0); }
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_INVITE_FOR_ME:
				FillInvitesForMe();
				if (m_ImageNotify && m_NotificationsEnabled)
				{ m_ImageNotify.LoadImageFile(0, m_IconInvitePath); m_ImageNotify.SetImage(0); }
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_INVITE_FROM_ME:
				FillInvitesFromMe();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_INVITE_FROM_ME:
				FillInvitesFromMe();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_DELETE_FROM_FRIENDS:
				FillFriends();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_TO_FRIENDS:
				FillFriends();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_SET_ONLINE_STATUS:
				FillFriends();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_RENEW_LIST_FREE_PLAYERS:
				FillFreePlayers();
			break;

			case UC_INT_STC_PCK_GROUPMESSENGER_ADD_MESSAGE:
			{
				AddMessage(v_strData);  
			}
			break;
		}
	}

	void OnItemSelected(Widget w, int x, int y, int row, int column, int oldRow, int oldColumn)
	{
		if (!TextListboxWidget.Cast(w)) return;
		if (TextListboxWidget.Cast(w).GetSelectedRow() < 0) return;

		switch (w)
		{
			case m_ListBox_Players:
				if (Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetMessageCheckBoxIndex() == UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE)
				{
					m_ListBox_Players.GetItemData(m_ListBox_Players.GetSelectedRow(), 0, m_UC_GroupMessenger_Player);
					if (m_UC_GroupMessenger_Player && m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND") + " ( " + m_UC_GroupMessenger_Player.GetName() + " )");
					else if (m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND"));
				}
			break;

			case m_ListBox_Invites_From_Players:
				if (Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetMessageCheckBoxIndex() == UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE)
				{
					m_ListBox_Invites_From_Players.GetItemData(m_ListBox_Invites_From_Players.GetSelectedRow(), 0, m_UC_GroupMessenger_Player);
					if (m_UC_GroupMessenger_Player && m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND") + " ( " + m_UC_GroupMessenger_Player.GetName() + " )");
					else if (m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND"));
				}
			break;

			case m_ListBox_Invites_From_Me:
				if (Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetMessageCheckBoxIndex() == UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE)
				{
					m_ListBox_Invites_From_Me.GetItemData(m_ListBox_Invites_From_Me.GetSelectedRow(), 0, m_UC_GroupMessenger_Player);
					if (m_UC_GroupMessenger_Player && m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND") + " ( " + m_UC_GroupMessenger_Player.GetName() + " )");
					else if (m_Button_Send_Message)
						m_Button_Send_Message.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_BUTTON_SEND"));
				}
			break;

			case m_ListBox_Friends:
			{
				m_ListBox_Friends.GetItemData(m_ListBox_Friends.GetSelectedRow(), 0, m_UC_GroupMessenger_Player);
				if (m_UC_GroupMessenger_Player)
				{
					m_ViewGlobal = false;
					m_CurrentFriendName = m_UC_GroupMessenger_Player.GetName();
					if (m_PanelMessages) m_PanelMessages.Show(true);
					Ultima_ManagerGlobal.Get_UC_GroupMessenger().SetMessageCheckBoxIndex(UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE);
					SetMessageCheckBoxIndex();
					UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_REQUEST_PRIVATE, m_UC_GroupMessenger_Player.GetUID(), NULL);
					CacheMyAvatarEcho();
					RebuildView();
				}
				else
				{
					m_ViewGlobal = true;
					m_CurrentFriendName = "";
					RebuildView();
				}
			}
			break;
		}
	}

	void OnChange(Widget w, int x, int y, bool finished)
	{
		if (EditBoxWidget.Cast(w))
		{
			switch (w)
			{
				case m_Edit_Message:
					ReplaceReserverdSymbolsInMessage();
				break;
			}
		}
	}

	void OnClick(Widget w, int x, int y, int button)
	{
		
		if (CheckBoxWidget.Cast(w))
		{
			switch (w)
			{}
			SetMessageCheckBoxIndex();
			return;
		}

		if (ButtonWidget.Cast(w))
		{
			switch (w)
			{
				case m_Button_Send_Invite:  SendInvite(); break;
				case m_Button_Accept:       AcceptInvite(); break;
				case m_Button_Delete:       DeleteInvite(); break;
				case m_Button_Exclude:      ExcludeFromFriends(); break;
				case m_Button_Send_Message: SendMessage(); break;

				case m_ButtonFriends:
				{
					if (!m_PanelWidgetContacts) break;

					if (m_PanelWidgetContacts.IsVisible())
					{
						m_PanelWidgetContacts.Show(false);
					}
					else
					{
						ShowOnly(m_PanelWidgetContacts);
						FillFriends();
					}

					if (m_ListBox_Friends)
					{
						int row = m_ListBox_Friends.GetSelectedRow();
						if (row >= 0)
						{
							UC_GroupMessenger_Player fr;
							m_ListBox_Friends.GetItemData(row, 0, fr);
							if (fr)
							{
								m_ViewGlobal = false;
								m_CurrentFriendName = fr.GetName();
								UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_REQUEST_PRIVATE, fr.GetUID(), NULL);
								Ultima_ManagerGlobal.Get_UC_GroupMessenger().SetMessageCheckBoxIndex(UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE);
								SetMessageCheckBoxIndex();
								CacheMyAvatarEcho();
								RebuildView();
							}
						}
					}
				}
				break;

				case m_ButtonNotifySettingNotify:
				{
					bool newVal = !m_NotificationsEnabled;

					// локально переключаем и обновляем иконку
					m_NotificationsEnabled = newVal;
					GM_ToggleFlipPair(m_ImageSettingNotifyOFF, m_ImageSettingNotifyON, m_NotificationsEnabled);

					// сохраняем локально
					UC_GM_ClientStorage.SetNotifyEnabled(newVal);

					// ждём сервер
					m_WaitServerNotify = true;
					m_PendingNotifyVal = newVal;

					// отправляем на сервер (без тернарника)
					string onoff = "0";
					if (newVal) { onoff = "1"; }
					UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD,UC_INT_REQUEST_GROUPMESSENGER,UC_INT_CTS_PCK_GROUPMESSENGER_SET_NOTIFYS,onoff,NULL);
				}
				break;

				case m_ButtonNotifySettingAnonim:
				{
					bool newAnon = !m_AnonEnabled;

					m_AnonEnabled = newAnon;
					GM_ToggleFlipPair(m_ImageSettingAnonimOFF, m_ImageSettingAnonimON, m_AnonEnabled);

					UC_GM_ClientStorage.SetAnonEnabled(newAnon);

					m_WaitServerAnon = true;
					m_PendingAnonVal = newAnon;

					string anonFlag = "0";
					if (newAnon) { anonFlag = "1"; }
					UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD,UC_INT_REQUEST_GROUPMESSENGER,UC_INT_CTS_PCK_GROUPMESSENGER_SET_ANON,anonFlag,NULL);
				}
				break;

				case m_ButtonWidgetInvites:
				{
					if (!m_PanelWidgetNotify) break;
					if (m_PanelWidgetNotify.IsVisible()) m_PanelWidgetNotify.Show(false);
					else ShowOnly(m_PanelWidgetNotify);
				}
				break;

				case m_ButtonSettings:
				{
					if (!m_PanelWidgetSettings) break;
					if (m_PanelWidgetSettings.IsVisible()) m_PanelWidgetSettings.Show(false);
					else ShowOnly(m_PanelWidgetSettings);
				}
				break;

				case m_ButtonGChat:
				{
					if (m_PanelMessages) ShowOnly(m_PanelMessages);
					if (m_PanelWidgetChangeAvatar) m_PanelWidgetChangeAvatar.Show(false);

					m_ViewGlobal = true;
					m_CurrentFriendName = "";

					Ultima_ManagerGlobal.Get_UC_GroupMessenger().SetMessageCheckBoxIndex(UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL);
					SetMessageCheckBoxIndex();

					if (m_CaptionMessenger)
						m_CaptionMessenger.SetText(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_CAPTION_MESSAGES"));

					RebuildView();

					// просим историю только при пустом буфере
					ref array<ref UC_GroupMessenger_Message> buf = Ultima_ManagerGlobal.Get_UC_GroupMessenger().Get_UC_GroupMessenger_Messages();
					if (!buf || buf.Count() == 0)
						UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_REQUEST_HISTORY, "300", NULL);
				}
				break;

				case m_ButtonChangeAvatar:
				{
					if (!m_PanelWidgetChangeAvatar) break;
					if (m_PanelWidgetChangeAvatar.IsVisible()) m_PanelWidgetChangeAvatar.Show(false);
					else ShowOnly(m_PanelWidgetChangeAvatar);
				}
				break;

				case m_PanelButtonLeft:   AvatarPrev();   break;
				case m_PanelButtonRight:  AvatarNext();   break;
				case m_PanelButtonAccept: AvatarAccept(); break;
			}
			return;
		}
	}
	
	void SendInvite()
	{
		string nick = "";
		if (m_Edit_MessageFindNickName) nick = m_Edit_MessageFindNickName.GetText();

		if (nick.Length() > 0)
		{
			string nick_l = nick; nick_l.ToLower();

			array<ref Ultima_Player> players = Ultima_ManagerGlobal.Get_UC_Players();
			if (players)
			{
				for (int i = 0; i < players.Count(); i++)
				{
					Ultima_Player p = players.Get(i);
					if (!p) continue;

					string name_l = p.GetName(); name_l.ToLower();

					if (name_l == nick_l)
					{
						if (p.GetUID() == Ultima_ManagerGlobal.GetUID())
						{
							UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_CANT_INVITE_SELF"));
							return;
						}

						UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_SEND_INVITE_TO_FREE_PLAYER, p.GetUID(), NULL);
						UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_INVITE_SENT") + " " + p.GetName());
						return;
					}
				}
			}

			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_NICK_NOT_FOUND") + " " + nick);
			return;
		}

		if (!m_ListBox_Players) return;

		int row = m_ListBox_Players.GetSelectedRow();
		if (row < 0)
		{
			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_NOT_SELECT_PLAYER"));
			return;
		}

		UC_GroupMessenger_Player selPlayer;
		m_ListBox_Players.GetItemData(row, 0, selPlayer);
		if (!selPlayer) return;

		UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_SEND_INVITE_TO_FREE_PLAYER, selPlayer.GetUID(), NULL);
	}

	int GetCountFriendsAndInvites()
	{
		int a = 0, b = 0, c = 0;
		if (m_ListBox_Invites_From_Players) a = m_ListBox_Invites_From_Players.GetNumItems();
		if (m_ListBox_Invites_From_Me)      b = m_ListBox_Invites_From_Me.GetNumItems();
		if (m_ListBox_Friends)              c = m_ListBox_Friends.GetNumItems();
		return a + b + c;
	}

	void AcceptInvite()
	{
		if (GetCountFriendsAndInvites() >= UC_INT_GROUPMESSENGER_MAX_FRIENDS_IN_GROUP)
		{
			UC_F_StaticFunctions.SelfChatMessage(string.Format("%1%2", Widget.TranslateString("#STR_UC_GROUP_MESSAGES_MAX_GROUP_FIRENDS_AND_INVITES"), UC_INT_GROUPMESSENGER_MAX_FRIENDS_IN_GROUP));
			return;
		}
		if (!m_ListBox_Invites_From_Players || m_ListBox_Invites_From_Players.GetSelectedRow() < 0)
		{
			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_NOT_SELECT_PLAYER"));
			return;
		}

		UC_GroupMessenger_Player p;
		m_ListBox_Invites_From_Players.GetItemData(m_ListBox_Invites_From_Players.GetSelectedRow(), 0, p);
		if (!p) return;

		UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_ACCEPT_INVITE_FOR_ME, p.GetUID(), NULL);
	}

	void DeleteInvite()
	{
		if (!m_ListBox_Invites_From_Me || m_ListBox_Invites_From_Me.GetSelectedRow() < 0)
		{
			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_NOT_SELECT_PLAYER"));
			return;
		}

		UC_GroupMessenger_Player p;
		m_ListBox_Invites_From_Me.GetItemData(m_ListBox_Invites_From_Me.GetSelectedRow(), 0, p);
		if (!p) return;

		UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD,UC_INT_REQUEST_GROUPMESSENGER,UC_INT_CTS_PCK_GROUPMESSENGER_DELETE_INVITE_TO_FREE_PLAYER,p.GetUID(),NULL);
	}


	void ExcludeFromFriends()
	{
		if (!m_ListBox_Friends || m_ListBox_Friends.GetSelectedRow() < 0)
		{
			UC_F_StaticFunctions.SelfChatMessage(Widget.TranslateString("#STR_UC_GROUP_MESSAGES_NOT_SELECT_PLAYER"));
			return;
		}

		UC_GroupMessenger_Player p;
		m_ListBox_Friends.GetItemData(m_ListBox_Friends.GetSelectedRow(), 0, p);
		if (!p) return;

		UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD, UC_INT_REQUEST_GROUPMESSENGER, UC_INT_CTS_PCK_GROUPMESSENGER_EXCLUDE_FROM_FRIENDS, p.GetUID(), NULL);
	}

	void ReplaceReserverdSymbolsInMessage()
	{
		if (!m_Edit_Message) return;

		string v_Message = m_Edit_Message.GetText();
		v_Message.Replace("|", " ");
		v_Message.Trim();
		while (v_Message.Contains("  ")) v_Message.Replace("  ", " ");
		if (v_Message.Length() > 150) v_Message = v_Message.Substring(0, 150);
		m_Edit_Message.SetText(v_Message);
	}

	void SendMessage()
	{
		if (m_Edit_Message == NULL) return;

		string v_Message = m_Edit_Message.GetText();
		if (v_Message == "") return;

		v_Message.Replace("|", " ");
		if (v_Message.Length() > 150)
		{
			v_Message = v_Message.Substring(0, 150);
		}

		string v_strData = "";

		int mode = Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetMessageCheckBoxIndex();

		if (mode == UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE)
		{
			string friendName = m_CurrentFriendName;
			string uidTo = "";

			bool hasSel = false;
			if (m_UC_GroupMessenger_Player != NULL) hasSel = true;
			if (hasSel)
			{
				uidTo = m_UC_GroupMessenger_Player.GetUID();
			}

			bool needLookup = false;
			if (uidTo == "") needLookup = true;
			if (needLookup)
			{
				ref array<ref UC_GroupMessenger_Player> frs = Ultima_ManagerGlobal.Get_UC_GroupMessenger().GetFriends();
				bool canIter = false;
				if (frs != NULL) canIter = true;
				if (canIter)
				{
					string target = friendName;
					target.ToLower();
					int i = 0;
					while (i < frs.Count())
					{
						UC_GroupMessenger_Player f = frs[i];
						if (f != NULL)
						{
							string n = f.GetName();
							n.ToLower();
							if (n == target)
							{
								uidTo = f.GetUID();
								i = frs.Count();
							}
						}
						i = i + 1;
					}
				}
			}

			if (uidTo == "")
			{
				UC_F_StaticFunctions.SelfChatMessage("Не найден UID получателя. Выберите друга из списка.");
				return;
			}

			v_strData = string.Format("%1|%2|%3", UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_PRIVATE, v_Message, uidTo);
		}
		else
		{
			v_strData = string.Format("%1|%2", UC_INT_GROUPMESSENGER_CHECKBOX_INDEX_ALL, v_Message);
		}

		bool canSend = false;
		if (v_strData != "") canSend = true;
		if (canSend)
		{
			UC_F_StaticFunctions.SendPacket(ULTIMA_INT_PACKET_ID_MOD,UC_INT_REQUEST_GROUPMESSENGER,UC_INT_CTS_PCK_GROUPMESSENGER_SEND_MESSAGE,v_strData,NULL);
		}

		m_Edit_Message.SetText("");
	}
}
