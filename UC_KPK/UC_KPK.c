//	АБВ
class UC_KPK : UC_NPC
{
	private	ref UC_KPK_Menu	m_UC_KPK_Menu;
	
	ref UC_KPK_Menu Get_UC_KPK_Menu()
	{
		return m_UC_KPK_Menu;
	}
	
	override bool InLocation()
	{
		PlayerBase	v_PlayerBase	=	PlayerBase.Cast( GetGame().GetPlayer() );
		int 		v_I;
		
		if ( !v_PlayerBase )
		{
			return false;
		}	
		for ( v_I = 0; v_I < m_UC_NPCs_Data.Count(); v_I++ )
		{
			m_NPC_Object	=	m_UC_NPCs_Data[ v_I ].GetObjectByNetId();
			if ( !m_NPC_Object )
			{
				continue;
			}					
			if ( UC_F_StaticFunctions.Distance2D( v_PlayerBase.GetPosition(), m_NPC_Object.GetPosition() ) > 5 )
			{
				continue;
			}
			return true;
		}
		return false;
	}
	
	void ShowMenu( int v_MenuId, Object v_Object = NULL )
	{
		if ( m_UC_KPK_Menu )
		{
			m_UC_KPK_Menu.ShowMenu( v_MenuId );
		}
		if ( GetGame().GetUIManager().GetMenu() )
		{
			return;
		}
		switch ( v_MenuId )
		{
			case UC_CONST_INT_MENU_BANK:
				if ( !Ultima_ManagerGlobal.Get_Ultima_Bank().InLocation() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_AUCTION:
				if ( !Ultima_ManagerGlobal.Get_UC_Auction().InLocation() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_VIRTUAL_GARAGE:
				if ( !Ultima_ManagerGlobal.Get_UC_Virtual_Garage().IsAllowMenuOpen() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_FRACTION:
				if ( !Ultima_ManagerGlobal.Get_Ultima_Fractions().IsAllowMenuOpen() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_TRADE:
				if ( !Ultima_ManagerGlobal.Get_Ultima_Trade().IsAllowMenuOpen() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_DONAT:
				if ( !Ultima_ManagerGlobal.Get_Ultima_Trade_Donat().IsAllowMenuOpen() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_VIRTUAL_BOX:
				if ( !Ultima_ManagerGlobal.Get_UC_Virtual_Box().IsAllowMenuOpen() )
				{
					return;
				}
			break;
			case UC_CONST_INT_MENU_PDA:
				if ( !UC_F_StaticFunctions.CheckNeedItems( UC_KPK_STRING_NEED_ITEM_TO_OPEN_CLASSNAMES, true ) )
				{
					return;
				}
			break;
		}
		m_UC_KPK_Menu	=	new UC_KPK_Menu();
		array<int> v_MenuIds = new array<int>;
		if ( UC_KPK_BOOL_SHOW_FULL_MENU_IF_USE_HOT_KEY || ( v_MenuId == UC_CONST_INT_MENU_PDA ) )
		{
			v_MenuIds.Insert( UC_CONST_INT_MENU_INFO );
			if ( UC_BOOL_USE_SKILLS )
			{
				v_MenuIds.Insert( UC_CONST_INT_MENU_SKILLS );
			}
			v_MenuIds.Insert( UC_CONST_INT_MENU_GROUP_MESSENGER );
			v_MenuIds.Insert( UC_CONST_INT_MENU_BANK );
			v_MenuIds.Insert( UC_CONST_INT_MENU_AUCTION );
			v_MenuIds.Insert( UC_CONST_INT_MENU_VIRTUAL_GARAGE );
			v_MenuIds.Insert( UC_CONST_INT_MENU_FRACTION );
			v_MenuIds.Insert( UC_CONST_INT_MENU_MAP );
			if ( !UC_USE_PHYSICAL_MONEY )
			{
				v_MenuIds.Insert( UC_CONST_INT_MENU_CASH );
			}
			v_MenuIds.Insert( UC_CONST_INT_MENU_TRADE );
			v_MenuIds.Insert( UC_CONST_INT_MENU_DONAT );
			v_MenuIds.Insert( UC_CONST_INT_MENU_VIRTUAL_BOX );
			/*
			if ( UC_USE_TRANSPORT_KEYS )
			{
				v_MenuIds.Insert( UC_CONST_INT_MENU_VEHICLE_KEY );
			}
			*/
		}
		else
		{
			v_MenuIds.Insert( v_MenuId );
		}
		m_UC_KPK_Menu.SetWindowList( v_MenuIds );
		GetGame().GetUIManager().ShowScriptedMenu( m_UC_KPK_Menu, NULL );
		m_UC_KPK_Menu.ShowMenu( v_MenuId, v_Object );
	}
	
	void Update()
	{
		if ( m_UC_KPK_Menu )
		{
			if ( m_UC_KPK_Menu.Get_UC_Map_Menu() )
			{
				m_UC_KPK_Menu.Get_UC_Map_Menu().Update();
			}
			if ( m_UC_KPK_Menu.Get_Ultima_Info_Menu() )
			{
				m_UC_KPK_Menu.Get_Ultima_Info_Menu().Update();
			}
		}
	}
}