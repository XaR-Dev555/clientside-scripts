//	АБВ
class UC_KPK_Menu extends UIScriptedMenu
{
	private	ref	array<int>							m_MenuIds								=	new array<int>;
	private		Widget								m_PanelLeft;
	private		float 								m_LP_Width;
	private		float 								m_LP_Height;
	private		ButtonWidget						m_ButtonWidget_Left_Panel_Resize;
	private		Widget								m_PanelRight;
	private		TextListboxWidget					m_TextListboxWidget;
	private		int									m_TimeStamp;
	private	ref	Ultima_Bank_Menu					m_Ultima_Bank_Menu;
	private	ref	UC_Auction_Menu						m_UC_Auction_Menu;
	private	ref	UC_Virtual_Garage_Menu				m_UC_Virtual_Garage_Menu;
	private	ref	Ultima_CodeLock_Menu				m_Ultima_CodeLock_Menu;
	private	ref	Ultima_Fractions_Menu_Leader		m_Ultima_Fractions_Menu_Leader;
	private	ref	Ultima_Fractions_Menu_Free_Player	m_Ultima_Fractions_Menu_Free_Player;
	private	ref	Ultima_Fractions_Menu_Member		m_Ultima_Fractions_Menu_Member;
	private	ref	Ultima_Map_Menu						m_UC_Map_Menu;
	private	ref	Ultima_Money_Menu					m_Ultima_Money_Menu;
	private	ref	Ultima_Respawn_Monitor_Menu			m_Ultima_Respawn_Monitor_Menu;
	private	ref	Ultima_Trade_Menu					m_Ultima_Trade_Menu;
	private	ref	Ultima_Trade_Donat_Menu				m_Ultima_Trade_Donat_Menu;
	private	ref	Ultima_Info_Menu					m_Ultima_Info_Menu;
	private	ref	UC_GroupMessenger_Menu				m_UC_GroupMessenger_Menu;	
	private	ref	UC_Virtual_Box_Menu					m_UC_Virtual_Box_Menu;
	private	ref	UC_Skills_Menu						m_UC_Skills_Menu;
	private	ref	UC_Vehicle_Key_Menu					m_UC_Vehicle_Key_Menu;
	
	void UC_KPK_Menu()
	{
		GetGame().GetMission().PlayerControlDisable( INPUT_EXCLUDE_ALL );
		m_TimeStamp	=	GetGame().GetTime();
	}
	
	void ~UC_KPK_Menu()
	{
		 
		if ( GetGame().GetPlayer() )
		{
			if ( GetGame().GetMission() )
			{
				GetGame().GetMission().PlayerControlEnable( true );
				UC_Global_StopPDAEmote(); // сразу
				GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UC_Global_StopPDAEmote, 40, false); // и через тик
				UC_Global_StopPDAEmote_Tick();
				GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UC_Global_StopPDAEmote_Tick, 60, false);
			}
		}		
	}
	
	ref UC_Vehicle_Key_Menu Get_UC_Vehicle_Key_Menu()
	{
		return m_UC_Vehicle_Key_Menu;
	}
	
	ref Ultima_Bank_Menu Get_Ultima_Bank_Menu()
	{
		return m_Ultima_Bank_Menu;
	}
	
	ref UC_Auction_Menu	Get_UC_Auction_Menu()
	{
		return m_UC_Auction_Menu;
	}
	
	ref UC_Virtual_Garage_Menu Get_UC_Virtual_Garage_Menu()
	{
		return m_UC_Virtual_Garage_Menu;
	}

	ref Ultima_CodeLock_Menu Get_Ultima_CodeLock_Menu()
	{
		return m_Ultima_CodeLock_Menu;
	}
	
	ref Ultima_Fractions_Menu_Leader Get_Ultima_Fractions_Menu_Leader()
	{
		return m_Ultima_Fractions_Menu_Leader;
	}

	ref Ultima_Fractions_Menu_Free_Player Get_Ultima_Fractions_Menu_Free_Player()
	{
		return m_Ultima_Fractions_Menu_Free_Player;
	}
	
	ref Ultima_Fractions_Menu_Member Get_Ultima_Fractions_Menu_Member()
	{
		return m_Ultima_Fractions_Menu_Member;
	}
	
	ref Ultima_Map_Menu Get_UC_Map_Menu()
	{
		return m_UC_Map_Menu;
	}
	
	ref Ultima_Money_Menu Get_Ultima_Money_Menu()
	{
		return m_Ultima_Money_Menu;
	}
	
	ref Ultima_Respawn_Monitor_Menu Get_Ultima_Respawn_Monitor_Menu()
	{
		return m_Ultima_Respawn_Monitor_Menu;
	}
	
	ref Ultima_Trade_Menu Get_Ultima_Trade_Menu()
	{
		return m_Ultima_Trade_Menu;
	}
	
	ref Ultima_Trade_Donat_Menu Get_Ultima_Trade_Donat_Menu()
	{
		return m_Ultima_Trade_Donat_Menu;
	}
	
	ref Ultima_Info_Menu Get_Ultima_Info_Menu()
	{
		return m_Ultima_Info_Menu;
	}
	
	ref UC_Skills_Menu Get_UC_Skills_Menu()
	{
		return m_UC_Skills_Menu;
	}
	
	ref UC_GroupMessenger_Menu Get_UC_GroupMessenger_Menu()
	{
		return m_UC_GroupMessenger_Menu;
	}
	
	ref UC_Virtual_Box_Menu Get_UC_Virtual_Box_Menu()
	{
		return m_UC_Virtual_Box_Menu;
	}
	
	void UC_PlayPDAEmote()
	{
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (!pb) return;

		// в неподходящих состояниях не запускаем
		if (pb.IsInVehicle() || pb.IsSwimming() || pb.IsClimbingLadder() || pb.IsRestrained() || pb.IsUnconscious())
			return;

		// 1) Быстрый локальный фолбэк (чтобы игрок моментально увидел)
		EmoteManager em = pb.GetEmoteManager();
		if (em && !em.IsEmotePlaying())
			em.PlayEmote(UC_EMOTE_ID_PDA);

		// 2) Официальный старт на сервере (этого хватит, чтобы увидели все)
		if (GetGame().IsClient() && GetGame().IsMultiplayer())
			GetGame().RPCSingleParam(pb, UC_RPC_PDA_EMOTE_START, new Param1<int>(UC_EMOTE_ID_PDA), true, null);
	}

	// СБРОС
	void UC_StopPDAEmote()
	{
		PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
		if (!pb) return;

		// локально прерываем (на всякий)
		auto am = pb.GetActionManager(); if (am) am.Interrupt();
		auto cmd = pb.GetCommand_Action(); if (cmd) cmd.Cancel();

		// просим сервер тоже остановить (чтобы прекратилось у всех клиентов)
		if (GetGame().IsClient() && GetGame().IsMultiplayer())
			GetGame().RPCSingleParam(pb, UC_RPC_PDA_EMOTE_STOP, null, true, null);
	}
	
	override Widget Init()
	{
		layoutRoot							=	GetGame().GetWorkspace().CreateWidgets( "Ultima/scripts/4_World/Ultima/UC_KPK/layouts/UC_KPK_Menu.layout" );
		m_PanelLeft							=	Widget.Cast( layoutRoot.FindAnyWidget( "PanelWidget_Left" ) );
		m_ButtonWidget_Left_Panel_Resize	=	ButtonWidget.Cast( layoutRoot.FindAnyWidget( "ButtonWidget_Left_Panel_Resize" ) );	
		m_PanelRight						=	Widget.Cast( layoutRoot.FindAnyWidget( "PanelWidget_Right" ) );	
		m_TextListboxWidget					=	TextListboxWidget.Cast( layoutRoot.FindAnyWidget( "TextListboxWidget0" ) );
		FillWindowList();
		m_PanelLeft.GetSize( m_LP_Width, m_LP_Height );
		return layoutRoot;
	}
	
	void SetWindowList( array<int> v_MenuIds )
	{
		m_MenuIds	=	new array<int>;
		for ( int v_I = 0; v_I < v_MenuIds.Count(); v_I++ )
		{
			m_MenuIds.Insert( v_MenuIds[ v_I ] );
		}
	}
	
	void FillWindowList()
	{
		m_TextListboxWidget.ClearItems();
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_INFO ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_INFO" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_INFO ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_SKILLS ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_SKILLS" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_SKILLS ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_GROUP_MESSENGER ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_GROUP_MESSENGER" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_GROUP_MESSENGER ), 0 );
		}		
		/*if ( m_MenuIds.Find( UC_CONST_INT_MENU_BANK ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_BANK" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_BANK ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_AUCTION ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_AUCTION" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_AUCTION ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_VIRTUAL_GARAGE ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_VIRTUAL_GARAGE" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_VIRTUAL_GARAGE ), 0 );
		}*/
		/*
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_CODE_LOCK ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_CODE_LOCK" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_CODE_LOCK ), 0 );
		}
		*/
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_FRACTION ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_FRACTION" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_FRACTION ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_MAP ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_MAP" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_MAP ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_DONAT ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_DONAT" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_DONAT ), 0 );		
		}
		/*if ( m_MenuIds.Find( UC_CONST_INT_MENU_CASH ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_CASH" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_CASH ), 0 );
		}*/
		/*
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_RESPAWN_MONITOR ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_RESPAWN_MONITOR" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_RESPAWN_MONITOR ), 0 );
		}
		
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_TRADE ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_TRADE" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_TRADE ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_VIRTUAL_BOX ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_VIRTUAL_BOX" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_VIRTUAL_BOX ), 0 );
		}
		if ( m_MenuIds.Find( UC_CONST_INT_MENU_VEHICLE_KEY ) >= 0 )
		{
			m_TextListboxWidget.AddItem( Widget.TranslateString( "#STR_UC_WINDOW_VEHICLE_KEY" ), new UC_KPK_Window_Item( UC_CONST_INT_MENU_VEHICLE_KEY ), 0 );
		}*/
	}

	override void OnShow()
	{
		super.OnShow();
		UC_PlayPDAEmote();
	}

	void ShowMenu( int v_WindowId, Object v_Object = NULL )
	{
		//Скрываем HUD при открытии КПК
		Mission mission = GetGame().GetMission();
		if (mission && mission.GetHud())
		{
			mission.GetHud().ShowHud(false);
			mission.GetHud().ShowHudUI(false);
		}
		CloseAllMenu();
		switch( v_WindowId )
		{
			case UC_CONST_INT_MENU_INFO:
				ShowInfoMenu();
			break;
			case UC_CONST_INT_MENU_SKILLS:
				ShowSkillsMenu();
			break;
			case UC_CONST_INT_MENU_GROUP_MESSENGER:
				ShowGroupMessengerMenu();
			break;			
			case UC_CONST_INT_MENU_BANK:
				ShowBankMenu();
			break;
			case UC_CONST_INT_MENU_AUCTION:
				ShowAuctionMenu();
			break;
			case UC_CONST_INT_MENU_VIRTUAL_GARAGE:
				ShowVirtualGarageMenu();
			break;
			case UC_CONST_INT_MENU_CODE_LOCK:
				ShowCodeLockMenu();
			break;
			case UC_CONST_INT_MENU_FRACTION:
				ShowFractionMenu();
			break;
			case UC_CONST_INT_MENU_MAP:
				ShowMapMenu();
			break;
			case UC_CONST_INT_MENU_CASH:
				ShowCashMenu();
			break;
			case UC_CONST_INT_MENU_RESPAWN_MONITOR:
				ShowRespawnMonitorMenu();
			break;
			case UC_CONST_INT_MENU_VEHICLE_KEY:
				ShowVehicleKeyMenu( v_Object );
			break;
			case UC_CONST_INT_MENU_TRADE:
				ShowTradeMenu();
			break;
			case UC_CONST_INT_MENU_DONAT:
				ShowDonatMenu();
			break;
			case UC_CONST_INT_MENU_VIRTUAL_BOX:
				ShowVirtualBoxMenu();
			break;
		}
	}
	
	void ShowMenu()
	{
		if ( m_TextListboxWidget.GetSelectedRow() < 0 )
		{
			return;
		}
		UC_KPK_Window_Item	v_UC_KPK_Window_Item;
		m_TextListboxWidget.GetItemData( m_TextListboxWidget.GetSelectedRow(), 0, v_UC_KPK_Window_Item );
		if ( !v_UC_KPK_Window_Item )
		{
			return;
		}
		ShowMenu( v_UC_KPK_Window_Item.GetWindowId() );
	}
	override void OnHide()
	{
		super.OnHide();
		//Возвращаем HUD при закрытии КПК
		Mission mission = GetGame().GetMission();
		if (mission && mission.GetHud())
		{
			mission.GetHud().ShowHud(true);
			mission.GetHud().ShowHudUI(true);
			Mission m = GetGame().GetMission();
			if (m) m.PlayerControlEnable(true);
			UC_StopPDAEmote();
			GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UC_Global_StopPDAEmote, 35, false);
			g_UC_StopTries = 10; // ~0.5 сек
			UC_Global_StopPDAEmote_Tick();
		}
	}
	void CloseAllMenu()
	{
		m_Ultima_Bank_Menu					=	NULL;
		m_UC_Auction_Menu					=	NULL;
		m_UC_Virtual_Garage_Menu			=	NULL;
		m_Ultima_CodeLock_Menu				=	NULL;
		m_Ultima_Fractions_Menu_Leader		=	NULL;
		m_Ultima_Fractions_Menu_Free_Player	=	NULL;
		m_Ultima_Fractions_Menu_Member		=	NULL;
		m_UC_Map_Menu						=	NULL;
		m_Ultima_Money_Menu					=	NULL;
		m_Ultima_Respawn_Monitor_Menu		=	NULL;
		m_Ultima_Trade_Menu					=	NULL;
		m_Ultima_Trade_Donat_Menu			=	NULL;
		m_Ultima_Info_Menu					=	NULL;
		m_UC_Skills_Menu					=	NULL;
		m_UC_GroupMessenger_Menu			=	NULL;
		m_UC_Virtual_Box_Menu				=	NULL;
		m_UC_Vehicle_Key_Menu				=	NULL;
	}
	
	override bool OnKeyDown( Widget w, int x, int y, int key )
	{
		if (key == KeyCode.KC_ESCAPE)
		{
			GetGame().GetUIManager().Back();    // это триггерит PlayerControlEnable и стоп
			return true;
		}
		return super.OnKeyDown( w, x, y, key );
	}	
	
	override bool OnKeyPress( Widget w, int x, int y, int key )
	{
		if ( m_Ultima_Bank_Menu )
		{
			m_Ultima_Bank_Menu.OnKeyPress( w, x, y, key );
			return super.OnKeyPress( w, x, y, key );
		}
		if ( m_UC_Vehicle_Key_Menu )
		{
			m_UC_Vehicle_Key_Menu.OnKeyPress( w, x, y, key );
			return super.OnKeyPress( w, x, y, key );
		}
		return super.OnKeyPress( w, x, y, key );
	}
	
	override bool OnKeyUp( Widget w, int x, int y, int key )
	{
		if ( m_Ultima_Bank_Menu )
		{
			m_Ultima_Bank_Menu.OnKeyUp( w, x, y, key );
			return super.OnKeyUp( w, x, y, key );
		}
		return super.OnKeyUp( w, x, y, key );
	}	
	
	bool GUI_Delay( int v_Timeout )
	{
		if ( ( GetGame().GetTime() - m_TimeStamp ) < v_Timeout )
		{
			UC_F_StaticFunctions.SelfChatMessage( Widget.TranslateString( "#STR_MESSAGE_GUI_NOT_SO_FAST_BRO" ) );
			return false;
		}
		m_TimeStamp	=	GetGame().GetTime();
		return true;
	}
	override bool OnItemSelected( Widget w, int x, int y, int row, int column, int oldRow, int oldColumn )
	{
		switch( w )
		{
			case m_TextListboxWidget:
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
				if ( !GUI_Delay( 1000 ) )
				{
					return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
				}
				ShowMenu();
			break;
		}
		if ( m_UC_Auction_Menu )
		{
			m_UC_Auction_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );			
		}
		if ( m_UC_GroupMessenger_Menu )
		{
			m_UC_GroupMessenger_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
		}
		if ( m_Ultima_Bank_Menu )
		{
			m_Ultima_Bank_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
		}
		if ( m_UC_Virtual_Garage_Menu )
		{
			m_UC_Virtual_Garage_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
		}
		if ( m_Ultima_Money_Menu )
		{
			m_Ultima_Money_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
		}
		if ( m_Ultima_Respawn_Monitor_Menu )
		{
			m_Ultima_Respawn_Monitor_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );			
		}
		if ( m_Ultima_Trade_Menu )
		{
			m_Ultima_Trade_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );			
		}
		if ( m_Ultima_Trade_Donat_Menu )
		{
			m_Ultima_Trade_Donat_Menu.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
			return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );				
		}
		return super.OnItemSelected( w, x, y, row, column, oldRow, oldColumn );
	}
	
	override bool OnClick( Widget w, int x, int y, int button )
	{
		if (w == m_TextListboxWidget)
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			return super.OnClick(w, x, y, button);
		}
		if ( w == m_ButtonWidget_Left_Panel_Resize )
		{
			float v_X, v_Y;
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_PanelLeft.GetSize( v_X, v_Y );
			if ( m_LP_Width == v_X )
			{
				m_PanelLeft.SetSize( 0, v_Y );
				m_PanelRight.GetSize( v_X, v_Y );
				m_PanelRight.SetSize( v_X + m_LP_Width, v_Y );
				
				m_PanelRight.GetPos( v_X, v_Y );
				m_PanelRight.SetPos( v_X - m_LP_Width, v_Y );
				m_ButtonWidget_Left_Panel_Resize.SetText( ">>>" );
			}
			else
			{
				m_PanelLeft.SetSize( m_LP_Width, m_LP_Height );
				m_PanelRight.GetSize( v_X, v_Y );
				m_PanelRight.SetSize( v_X - m_LP_Width, v_Y );
				
				m_PanelRight.GetPos( v_X, v_Y );
				m_PanelRight.SetPos( v_X + m_LP_Width, v_Y );
				m_ButtonWidget_Left_Panel_Resize.SetText( "<<<" );
			}		
			return super.OnClick( w, x, y, button );
		}
		if ( m_UC_GroupMessenger_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_UC_GroupMessenger_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_Ultima_Bank_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Bank_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_UC_Auction_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_UC_Auction_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_UC_Virtual_Garage_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_UC_Virtual_Garage_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_Ultima_CodeLock_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_CodeLock_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		if ( m_Ultima_Fractions_Menu_Leader )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Fractions_Menu_Leader.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		if ( m_Ultima_Fractions_Menu_Member )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Fractions_Menu_Member.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		if ( m_Ultima_Fractions_Menu_Free_Player )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Fractions_Menu_Free_Player.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		if ( m_UC_Map_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_UC_Map_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_Ultima_Money_Menu )
		{
			m_Ultima_Money_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );
		}
		if ( m_Ultima_Respawn_Monitor_Menu )
		{
			m_Ultima_Respawn_Monitor_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		if ( m_Ultima_Trade_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Trade_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );				
		}
		if ( m_Ultima_Trade_Donat_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_Ultima_Trade_Donat_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );				
		}
		if ( m_UC_Virtual_Box_Menu )
		{
			SEffectManager.PlaySound("XR_Sound_ClickPDA", GetGame().GetPlayer().GetPosition());
			m_UC_Virtual_Box_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );				
		}
		if ( m_UC_Vehicle_Key_Menu )
		{
			m_UC_Vehicle_Key_Menu.OnClick( w, x, y, button );
			return super.OnClick( w, x, y, button );			
		}
		return super.OnClick( w, x, y, button );
	}
	
	override bool OnDoubleClick( Widget w, int x, int y, int button )
	{
		if ( m_UC_Map_Menu )
		{
			m_UC_Map_Menu.OnDoubleClick( w, x, y, button );
			return super.OnDoubleClick( w, x, y, button );
		}
		if ( m_Ultima_Trade_Menu )
		{
			m_Ultima_Trade_Menu.OnDoubleClick( w, x, y, button );
			return super.OnDoubleClick( w, x, y, button );				
		}
		return super.OnDoubleClick( w, x, y, button );
	}
	
	override bool OnMouseButtonDown(Widget w, int x, int y, int button)
	{
		if ( m_Ultima_Trade_Menu )
		{
			m_Ultima_Trade_Menu.OnMouseButtonDown( w, x, y, button );
		}
		return super.OnMouseButtonDown( w, x, y, button );
	}
	
	override bool OnMouseButtonUp(Widget w, int x, int y, int button)
	{
		if ( m_Ultima_Trade_Menu )
		{
			m_Ultima_Trade_Menu.OnMouseButtonUp( w, x, y, button );
		}
		return super.OnMouseButtonUp( w, x, y, button );
	}
	
	override bool OnChange( Widget w, int x, int y, bool finished )
	{
		if ( m_UC_GroupMessenger_Menu )
		{
			m_UC_GroupMessenger_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_UC_Auction_Menu )
		{
			m_UC_Auction_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_UC_Map_Menu )
		{
			m_UC_Map_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_Ultima_Trade_Menu )
		{
			m_Ultima_Trade_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_Ultima_Bank_Menu )
		{
			m_Ultima_Bank_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_UC_Virtual_Box_Menu )
		{
			m_UC_Virtual_Box_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}
		if ( m_UC_Vehicle_Key_Menu )
		{
			m_UC_Vehicle_Key_Menu.OnChange( w, x, y, finished );
			return super.OnChange( w, x, y, finished );
		}		
		return super.OnChange( w, x, y, finished );
	}
	
	void ShowInfoMenu()
	{
		if ( m_Ultima_Info_Menu )
		{
			return;
		}
		m_Ultima_Info_Menu	=	new Ultima_Info_Menu( m_PanelRight );
		LeftPanelRollup();
	}
	
	void ShowSkillsMenu()
	{
		if ( m_UC_Skills_Menu )
		{
			return;
		}
		m_UC_Skills_Menu	=	new UC_Skills_Menu( m_PanelRight );
		LeftPanelRollup();
	}
	
	void ShowGroupMessengerMenu()
	{
		if ( m_UC_GroupMessenger_Menu )
		{
			return;
		}
		m_UC_GroupMessenger_Menu	=	new UC_GroupMessenger_Menu( m_PanelRight );
		LeftPanelRollup();
	}
	
	void ShowBankMenu()
	{
		if ( m_Ultima_Bank_Menu )
		{
			return;
		}
		if ( Ultima_ManagerGlobal.Get_Ultima_Bank().InLocation() )
		{
			m_Ultima_Bank_Menu	=	new Ultima_Bank_Menu( m_PanelRight );
			LeftPanelRollup();
		}
	}
	
	void ShowVirtualGarageMenu()
	{
		if ( m_UC_Virtual_Garage_Menu )
		{
			return;
		}
		if ( Ultima_ManagerGlobal.Get_UC_Virtual_Garage().IsAllowMenuOpen() )
		{
			m_UC_Virtual_Garage_Menu	=	new UC_Virtual_Garage_Menu( m_PanelRight );
			LeftPanelRollup();
		}
	}
	
	void Create_Ultima_Trade_Menu()
	{
		if ( m_Ultima_Trade_Menu )
		{
			return;
		}
		m_Ultima_Trade_Menu	=	new Ultima_Trade_Menu( m_PanelRight );
		LeftPanelRollup();		
	}

	private void LeftPanelRollup()
	{
		float	v_X, v_Y;
		
		m_PanelLeft.GetSize( v_X, v_Y );
		if ( m_LP_Width == v_X )
		{
			m_PanelLeft.SetSize( 0, v_Y );
			m_PanelRight.GetSize( v_X, v_Y );
			m_PanelRight.SetSize( v_X + m_LP_Width, v_Y );
			m_PanelRight.GetPos( v_X, v_Y );
			m_PanelRight.SetPos( v_X - m_LP_Width, v_Y );
			m_ButtonWidget_Left_Panel_Resize.SetText( ">>>" );
		}
	}
	
	void ShowTradeMenu()
	{
		if ( m_Ultima_Trade_Menu )
		{
			return;
		}
		Ultima_ManagerGlobal.Get_Ultima_Trade().MenuOpenRequest();
	}
	
	void ShowAuctionMenu()
	{
		if ( m_UC_Auction_Menu )
		{
			return;
		}
		if ( Ultima_ManagerGlobal.Get_UC_Auction().IsAllowMenuOpen() )
		{
			m_UC_Auction_Menu	=	new UC_Auction_Menu( m_PanelRight );
			LeftPanelRollup();
		}
	}
	
	void ShowCodeLockMenu()
	{
		if ( m_Ultima_CodeLock_Menu )
		{
			return;
		}
		m_Ultima_CodeLock_Menu	=	new Ultima_CodeLock_Menu( m_PanelRight );
		LeftPanelRollup();		
	}
	
	void ShowVehicleKeyMenu( Object v_Object )
	{
		if ( m_UC_Vehicle_Key_Menu )
		{
			return;
		}
		m_UC_Vehicle_Key_Menu	=	new UC_Vehicle_Key_Menu( m_PanelRight, v_Object );
		LeftPanelRollup();		
	}
	
	void ShowFractionMenu()
	{
		if ( !Ultima_ManagerGlobal.Get_Ultima_Fractions().IsLeader() )
		{
			if ( Ultima_ManagerGlobal.Get_Ultima_Fractions().GetFraction() == "-" )
			{
				if ( m_Ultima_Fractions_Menu_Free_Player )
				{
					return;
				}
				if ( Ultima_ManagerGlobal.Get_Ultima_Fractions().IsAllowMenuOpen() )
				{
					m_Ultima_Fractions_Menu_Free_Player	=	new Ultima_Fractions_Menu_Free_Player( m_PanelRight );
					LeftPanelRollup();
				}
			}
			else
			{
				if ( m_Ultima_Fractions_Menu_Member )
				{
					return;
				}
				if ( Ultima_ManagerGlobal.Get_Ultima_Fractions().IsAllowMenuOpen() )
				{
					m_Ultima_Fractions_Menu_Member	=	new Ultima_Fractions_Menu_Member( m_PanelRight );
					LeftPanelRollup();
				}
			}
		}
		else
		{
			if ( m_Ultima_Fractions_Menu_Leader )
			{
				return;
			}
			if ( Ultima_ManagerGlobal.Get_Ultima_Fractions().IsAllowMenuOpen() )
			{
				m_Ultima_Fractions_Menu_Leader	=	new Ultima_Fractions_Menu_Leader( m_PanelRight );
				LeftPanelRollup();				
			}
			return;
		}		
	}
	
	void ShowDonatMenu()
	{
		if ( m_Ultima_Trade_Donat_Menu )
		{
			return;
		}
		if ( Ultima_ManagerGlobal.Get_Ultima_Trade_Donat().IsAllowMenuOpen() )
		{
			m_Ultima_Trade_Donat_Menu	=	new Ultima_Trade_Donat_Menu( m_PanelRight );
			LeftPanelRollup();			
		}
	}
	
	void ShowMapMenu()
	{
		if ( m_UC_Map_Menu )
		{
			return;
		}
		if ( Ultima_Map_Menu.IsAllowMenuOpen() )
		{
			m_UC_Map_Menu	=	new Ultima_Map_Menu( m_PanelRight );
			LeftPanelRollup();			
		}
	}
	
	void ShowCashMenu()
	{
		if ( m_Ultima_Money_Menu )
		{
			return;
		}
		m_Ultima_Money_Menu	=	new Ultima_Money_Menu( m_PanelRight );
		LeftPanelRollup();
	}
	
	void ShowRespawnMonitorMenu()
	{
		if ( m_Ultima_Respawn_Monitor_Menu )
		{
			return;
		}
		m_Ultima_Respawn_Monitor_Menu	=	new Ultima_Respawn_Monitor_Menu( m_PanelRight );
		LeftPanelRollup();		
	}
	
	void ShowVirtualBoxMenu()
	{
		if ( m_UC_Virtual_Box_Menu )
		{
			return;
		}
		m_UC_Virtual_Box_Menu	=	new UC_Virtual_Box_Menu( m_PanelRight );
		LeftPanelRollup();
	}
}
static void UC_Global_StopPDAEmote()
{
	PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
	if (!pb) return;

	auto am = pb.GetActionManager();
	if (am) am.Interrupt();

	auto cmd = pb.GetCommand_Action();
	if (cmd) cmd.Cancel();
}
static int g_UC_StopTries = 0;
static void UC_Global_StopPDAEmote_Tick()
{
	PlayerBase pb = PlayerBase.Cast(GetGame().GetPlayer());
	if (!pb) { g_UC_StopTries = 0; return; }

	// штатный стоп
	auto am = pb.GetActionManager();
	if (am) am.Interrupt();

	auto cmd = pb.GetCommand_Action();
	if (cmd) cmd.Cancel();

	// если эмоут больше не играет — заканчиваем
	EmoteManager em = pb.GetEmoteManager();
	if (em && !em.IsEmotePlaying()) { g_UC_StopTries = 0; return; }

	// иначе — ещё пару тиков
	if (--g_UC_StopTries > 0)
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(UC_Global_StopPDAEmote_Tick, 50, false);
}