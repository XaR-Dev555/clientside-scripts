//	АБВ
class Ultima_Manager
{
	private		int									m_TimeStamp					=	GetGame().GetTime();
	private		int									m_Seconds					=	0;
	private		bool								m_SHIFT						=	false;
	private		bool								m_CTRL						=	false;
	private		bool								m_ALT						=	false;	
	private		PlayerBase							m_Player					=	NULL;
	private		string								m_UID						=	"";
	private		string								m_Name						=	"";
	private		int									m_Cash						=	0;
	private		int									m_Bank						=	0;
	private		int									m_Donat						=	0;
	private		int									m_BankMaxValue				=	0;
	private		int									m_KillsZombies				=	0;
	private		int									m_KillsHumans				=	0;
	private		int									m_PlayersCount				=	0;
	private		int									m_Reputation				=	0;
	private		bool								m_IsDebugShow				=	ULTIMA_SHOW_DEBUG_IN_START;
	private		bool								m_IsMiniMapShow				=	true;	
	private		string								m_MissionTime				=	"00:00";
	private		string								m_TimeToRestart				=	"00:00";
	private	ref	array<ref Ultima_Player>			m_Ultima_Players;
	private	ref UC_KPK								m_UC_KPK;
	private	ref	Ultima_No_Deploy_Territory			m_UC_No_Deploy_Territorys;
	private	ref	Ultima_Respawn_Monitor				m_Ultima_Respawn_Monitor;
	private	ref	Ultima_Notifys						m_Ultima_Notifys;
	private	ref	UC_Zones							m_UC_Zones;
	private	ref	Ultima_SafeZones					m_Ultima_SafeZones;
	private	ref	Ultima_PVP_Zones					m_Ultima_PVP_Zones;
	private	ref	Ultima_PVE_Zones					m_Ultima_PVE_Zones;
	private	ref	Ultima_Trade						m_Ultima_Trade;
	private	ref	Ultima_Trade_Donat					m_Ultima_Trade_Donat;
	private	ref	UC_Auction							m_UC_Auction;
	private	ref	Ultima_Bank							m_Ultima_Bank;
	private	ref	Ultima_Fractions					m_Ultima_Fractions;
	private ref Ultima_ESP							m_Ultima_ESP;
	private	ref	Ultima_Radiation_Zones				m_Ultima_Radiation_Zones;
	private	ref	UC_EarPlugs							m_UC_EarPlugs;
	private	ref	Ultima_CodeLock						m_Ultima_CodeLock;
	private	ref	UC_Virtual_Garage					m_UC_Virtual_Garage;
	private	ref	UC_Virtual_Box						m_UC_Virtual_Box;	
	private	ref	UC_Sound_Zones						m_UC_Sound_Zones;
	private	ref	UC_GroupMessenger					m_UC_GroupMessenger;
	private	ref	UC_Skills							m_UC_Skills;
	private		bool								m_Init						=	false;
	private		bool								m_IsAutorun					=	false;
	private		int									m_AutoRunLastSpeed			=	0;
	private	ref array<ref UC_F_ItemInfo>			m_VirtualSafeItems			=	new array<ref UC_F_ItemInfo>;
	private		Widget								m_CombatExitRootWidget;	
	private		TextWidget							m_CombatExitTextWidget;
	private		int									m_CombatExitTimer			=	0;
	
	void Ultima_Manager()
	{
		UC_F_StaticFunctions.PrintDebug( "[ Ultima_Manager ]: Constructor" );
		new	UC_Key_Binds();
		m_UC_No_Deploy_Territorys	=	new	Ultima_No_Deploy_Territory();
		m_Ultima_Respawn_Monitor	=	new Ultima_Respawn_Monitor();
		m_Ultima_Notifys			=	new Ultima_Notifys();
		m_UC_KPK					=	new UC_KPK( ULTIMA_NPC_TYPE_KPK );
		m_Ultima_Trade				=	new Ultima_Trade( ULTIMA_NPC_TYPE_TRADER );
		m_Ultima_Trade_Donat		=	new Ultima_Trade_Donat( ULTIMA_NPC_TYPE_TRADER_DONAT );
		m_UC_Auction				=	new	UC_Auction( ULTIMA_NPC_TYPE_AUCTIONER );
		m_Ultima_Bank				=	new Ultima_Bank( ULTIMA_NPC_TYPE_BANKIR );
		m_UC_Zones					=	new UC_Zones();
		m_Ultima_SafeZones			=	new Ultima_SafeZones();
		m_Ultima_PVP_Zones			=	new Ultima_PVP_Zones();
		m_Ultima_PVE_Zones			=	new Ultima_PVE_Zones();
		m_Ultima_Players			=	new array<ref Ultima_Player>;
		m_Ultima_ESP				=	new Ultima_ESP();
		m_Ultima_Fractions			=	new Ultima_Fractions( ULTIMA_NPC_TYPE_FRACTION_MANAGER );
		m_UC_EarPlugs				=	new UC_EarPlugs();
		m_Ultima_Radiation_Zones	=	new Ultima_Radiation_Zones();
		m_Ultima_CodeLock			=	new	Ultima_CodeLock();
		m_UC_Virtual_Garage			=	new UC_Virtual_Garage( ULTIMA_NPC_TYPE_VIRTUAL_GARAGE );
		m_UC_Sound_Zones			=	new UC_Sound_Zones();
		m_UC_GroupMessenger			=	new UC_GroupMessenger();
		m_UC_Virtual_Box			=	new UC_Virtual_Box( ULTIMA_NPC_TYPE_VIRTUAL_BOX );
		m_UC_Skills					=	new	UC_Skills();
		m_IsDebugShow				=	ULTIMA_SHOW_DEBUG_IN_START;
		GetGame().GetCallQueue( CALL_CATEGORY_SYSTEM ).CallLater( Update, 10, true );
		
		m_CombatExitRootWidget		=	GetGame().GetWorkspace().CreateWidgets( "Ultima/scripts/4_World/Ultima/UC_Layouts/UC_CombatExit.layout");
		m_CombatExitTextWidget		=	TextWidget.Cast( m_CombatExitRootWidget.FindAnyWidget( "TextWidget_Timer" ) );
		m_CombatExitRootWidget.Show( false );
	}
	
	void OnInventoryMenuClose()
	{
		m_UC_Virtual_Box.OnInventoryMenuClose();
		m_Ultima_Fractions.OnInventoryMenuClose();
	}	
	
	void ClearStatic()
	{
		Ultima_Map_Menu.ClearStatic();
	}
	
	void ~Ultima_Manager()
	{
		if ( ULTIMA_INT_DEBUG_LEVEL > 10 )
		{
			UC_F_StaticFunctions.PrintDebug( "[ Ultima_Manager ]: Destructor" );
		}
		if ( m_CombatExitRootWidget )
		{
			delete m_CombatExitRootWidget;
		}
		if ( GetGame() )
		{
			GetGame().GetCallQueue( CALL_CATEGORY_SYSTEM ).Remove( Update );
		}
		ClearStatic();
	}
	
	ref UC_Skills Get_UC_Skills()
	{
		return m_UC_Skills;
	}
	
	ref	Ultima_No_Deploy_Territory	Get_UC_No_Deploy_Territorys()
	{
		return m_UC_No_Deploy_Territorys;
	}
	
	ref	array<ref Ultima_Player> Get_UC_Players()
	{
		return m_Ultima_Players;
	}
	
	ref UC_KPK Get_UC_KPK()
	{
		return m_UC_KPK;
	}
	
	ref	Ultima_Radiation_Zones Get_Ultima_Radiation_Zones()
	{
		return m_Ultima_Radiation_Zones;
	}
	
	ref UC_Virtual_Garage Get_UC_Virtual_Garage()
	{
		return m_UC_Virtual_Garage;
	}
	
	ref UC_Virtual_Box Get_UC_Virtual_Box()
	{
		return m_UC_Virtual_Box;
	}
	
	ref Ultima_CodeLock Get_Ultima_CodeLock()
	{
		return m_Ultima_CodeLock;
	}
	
	ref UC_EarPlugs Get_UC_EarPlugs()
	{
		return m_UC_EarPlugs;
	}
	
	void SwitchDebugShow()
	{
		m_IsDebugShow	=	!m_IsDebugShow;
	}
	
	bool IsDebugShow()
	{
		return m_IsDebugShow;
	}
	
	void SwitchMiniMapShow()
	{
		m_IsMiniMapShow	=	!m_IsMiniMapShow;
	}
	
	bool IsMiniMapShow()
	{
		return m_IsMiniMapShow;
	}
	
	ref	Ultima_SafeZones GetSafeZones()
	{
		return m_Ultima_SafeZones;
	}
	
	ref Ultima_PVP_Zones Get_Ultima_PVP_Zones()
	{
		return m_Ultima_PVP_Zones;
	}

	ref Ultima_PVE_Zones Get_Ultima_PVE_Zones()
	{
		return m_Ultima_PVE_Zones;
	}
	
	ref	UC_Auction Get_UC_Auction()
	{
		return m_UC_Auction;
	}
	
	ref	Ultima_Fractions Get_Ultima_Fractions()
	{
		return m_Ultima_Fractions;
	}
	
	ref Ultima_Respawn_Monitor Get_Ultima_Respawn_Monitor()
	{
		return m_Ultima_Respawn_Monitor;
	}
	
	ref Ultima_Bank Get_Ultima_Bank()
	{
		return m_Ultima_Bank;
	}

	ref Ultima_Trade Get_Ultima_Trade()
	{
		return m_Ultima_Trade;
	}
	
	ref Ultima_Trade_Donat Get_Ultima_Trade_Donat()
	{
		return m_Ultima_Trade_Donat;
	}
	
	ref UC_GroupMessenger Get_UC_GroupMessenger()
	{
		return m_UC_GroupMessenger;
	}
	
	bool GetShiftState()
	{
		return m_SHIFT;
	}
	
	bool GetCtrlState()
	{
		return m_CTRL;
	}

	bool GetAltState()
	{
		return m_ALT;
	}	
	
	Ultima_ESP Get_Ultima_ESP()
	{
		return m_Ultima_ESP;
	}
	
	PlayerBase GetPlayer()
	{
		return m_Player;
	}
	
	bool IsPlayerExist()
	{
		m_Player	=	PlayerBase.Cast( GetGame().GetPlayer() );
		if ( !m_Player )
		{
			return false;
		}
		if ( !m_Player.IsAlive() )
		{
			return false;
		}
		return true;
	}
	
	string GetName()
	{
		return m_Name;
	}
	
	string GetUID()
	{
		return m_UID;
	}
	
	int GetCash()
	{
		return m_Cash;
	}
	
	void AddCash( int v_Value )
	{
		m_Cash	+=	v_Value;
		if ( m_Cash < 0 )
		{
			m_Cash	=	0;
		}		
	}
	
	void SetCash( int v_Value )
	{
		m_Cash	=	v_Value;
		if ( m_Cash < 0 )
		{
			m_Cash	=	0;
		}		
	}
	
	int GetBank()
	{
		return m_Bank;
	}
	
	void AddBank( int v_Value )
	{
		m_Bank	+=	v_Value;
		if ( m_Bank < 0 )
		{
			m_Bank	=	0;
		}
	}
	
	void SetBank( int v_Value )
	{
		m_Bank	=	v_Value;
		if ( m_Bank < 0 )
		{
			m_Bank	=	0;
		}		
	}
	
	int GetDonat()
	{
		return m_Donat;
	}
	
	void AddDonat( int v_Value )
	{
		m_Donat	+= v_Value;
		if ( m_Donat < 0 )
		{
			m_Donat	=	0;
		}
	}
	
	void SetDonat( int v_Value )
	{
		m_Donat	=	v_Value;
		if ( m_Donat < 0 )
		{
			m_Donat	=	0;
		}		
	}
	
	void SetBankMaxValue( int v_Value )
	{
		m_BankMaxValue	=	v_Value;
		if ( m_BankMaxValue < 0 )
		{
			m_BankMaxValue	=	0;
		}		
	}
	
	int GetBankMaxValue()
	{
		return m_BankMaxValue;
	}
	
	int GetReputation()
	{
		return m_Reputation;
	}
	
	void AddReputation( int v_Value )
	{
		m_Reputation	=	m_Reputation + v_Value;
	}		
	
	int	GetKillsHumans()
	{
		return m_KillsHumans;
	}
	
	void AddKillsHumans( int v_Value )
	{
		m_KillsHumans	+=	v_Value;
		if ( m_KillsHumans < 0 )
		{
			m_KillsHumans	=	0;
		}
	}
	
	int GetKillsZombies()
	{
		return m_KillsZombies;
	}
	
	void AddKillsZombies( int v_Value )
	{
		m_KillsZombies	+=	v_Value;
		if ( m_KillsZombies < 0 )
		{
			m_KillsZombies	=	0;
		}
	}
	
	string GetMissionTime()
	{
		return m_MissionTime;
	}
	
	string GetTimeToRestart()
	{
		return m_TimeToRestart;
	}
	
	void AddNotifyMessage( string v_IconName, string v_Caption, int v_Color, string v_Text )
	{
		m_Ultima_Notifys.AddNotify( v_IconName, v_Caption, v_Color, v_Text );
		UC_NotifyStack stack = UC_NotifyStack.Get();
		if (stack)
		{
			stack.Add(v_IconName, v_Color, v_Caption, v_Text);
		}
	}
	
	/*
	void SetAnimItems()
	{
		DayzPlayerItemBehaviorCfg 	v_ToolsOneHanded;
		DayZPlayerType 				v_DayZPlayerType;

		if ( !IsPlayerExist() )
		{
			return;
		}
		Print( "[Ultima_Manager]: SetAnimItems" );
		
		GetGame().ProfilerStart( "DayZPlayerTypeRegisterItems" );
		
		v_ToolsOneHanded	=	new DayzPlayerItemBehaviorCfg;
		v_DayZPlayerType	=	m_Player.GetDayZPlayerType();
		v_ToolsOneHanded.SetToolsOneHanded();
		
		//v_DayZPlayerType.AddItemInHandsProfileIK( "Ultima_Vehicle_Key", "dz/anims/workspaces/player/player_main/props/player_main_1h_keys.asi", v_ToolsOneHanded, "dz/anims/anm/player/ik/gear/handcuff_keys.anm" );
		//v_DayZPlayerType.AddItemInHandsProfileIK( "Device_Geiger_02", "dz/anims/workspaces/player/player_main/props/player_main_1h_compass.asi", v_ToolsOneHanded, "dz/anims/anm/player/ik/gear/compass.anm" );
		v_DayZPlayerType.AddItemInHandsProfileIK( "Ultima_Geiger_01", "dz/anims/workspaces/player/player_main/props/player_main_1h_compass.asi", v_ToolsOneHanded, "dz/anims/anm/player/ik/gear/compass.anm" );

		
		v_DayZPlayerType.DebugPreloadAnimationInstances();
		GetGame().ProfilerStop( "DayZPlayerTypeRegisterItems" );
	}
	*/
	
	void Init( PlayerBase v_PlayerBase = NULL )
	{
		m_Name	=	"";
		if ( !GetGame().IsMultiplayer() && !GetGame().IsMissionMainMenu() && GetGame().GetUserManager().GetSelectedUser() )
		{
			m_Name	=	GetGame().GetUserManager().GetSelectedUser().GetName();
		}
		else
		{
			if ( IsPlayerExist() )
			{
				if ( v_PlayerBase )
				{
					if ( v_PlayerBase != m_Player )
					{
						return;
					}
				}
				m_Name	=	m_Player.GetIdentity().GetName();
			}
		}
		if ( m_Name == "" )
		{
			return;
		}
		UC_F_StaticFunctions.PrintDebug( "[ Ultima_Manager ]: [ Init ]: m_Name: " + m_Name );
		//SetAnimItems();
		if ( ( m_Ultima_Trade.GetAllTradeElements().Count() <= 0 ) && ( m_Ultima_Trade_Donat.GetAllTradeElements().Count() <= 0 ) && ( m_UC_Auction.GetAuctionAllowElements().Count() <= 0 ) )
		{
			UC_F_StaticFunctions.SendPacket( ULTIMA_INT_PACKET_ID_MOD, ULTIMA_INT_REQUEST_MANAGER, ULTIMA_INT_STC_PCK_ID_GET_ALL_TRADE_AND_AUCTION_ELEMENTS, "", NULL );
		}
		m_Init	=	true;
	}
	
	void SetVirtualSafeItems( ParamsReadContext v_ParamsReadContext )
	{
		Param1<ref array<ref UC_F_ItemInfo>>	v_Param1;
		
		m_VirtualSafeItems	=	new array<ref UC_F_ItemInfo>;
		v_Param1 			=	new Param1<ref array<ref UC_F_ItemInfo>>( m_VirtualSafeItems );
		v_ParamsReadContext.Read( v_Param1 );
		m_VirtualSafeItems	=	v_Param1.param1;
		JsonFileLoader<array<ref UC_F_ItemInfo>>.JsonSaveFile( "$profile:VirtualBox.json", m_VirtualSafeItems );
	}
	
	private void ParseIniJson( ParamsReadContext v_ParamsReadContext )
	{
		array<ref UC_F_INI_JSON>				v_UC_F_INI_JSONS	=	new array<ref UC_F_INI_JSON>;
		Param1<ref array<ref UC_F_INI_JSON>>	v_Param1		=	new Param1<ref array<ref UC_F_INI_JSON>>( v_UC_F_INI_JSONS );
		string								v_PacketIdValue	=	"";
		
		v_ParamsReadContext.Read( v_Param1 );
		if ( v_UC_F_INI_JSONS.Count() <= 0 )
		{
			return;
		}
		v_PacketIdValue	=	v_UC_F_INI_JSONS[ 0 ].GetValue();
		v_UC_F_INI_JSONS.Remove( 0 );
		switch ( v_PacketIdValue )
		{
			case "CLIENT_SETTINGS":
				ParseSettings( v_UC_F_INI_JSONS );
			break;
			case "NPCS":
				ParseNPCs( v_UC_F_INI_JSONS );
			break;
			case "NPCS_ID":
				ParseNPCsId( v_UC_F_INI_JSONS );
			break;
		}
	}
	
	private void ParseSettings( array<ref UC_F_INI_JSON> v_UC_F_INI_JSONS )
	{
		for ( int v_I = 0; v_I < v_UC_F_INI_JSONS.Count(); v_I++ )
		{
			switch ( v_UC_F_INI_JSONS[ v_I ].GetSection() )
			{
				case "AUCTION":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_AUCTION_MAX_CELL":
							UC_INT_AUCTION_MAX_CELL					=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_AUCTION_TAX_PRICE":
							UC_INT_AUCTION_TAX_PRICE				=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_AUCTION_MAX_DAMAGE_OBJECT_TO_ADD":
							UC_INT_AUCTION_MAX_DAMAGE_OBJECT_TO_ADD	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_AUCTION_FIXED_TAX_PRICE_VEHICLE":
							UC_INT_AUCTION_FIXED_TAX_PRICE_VEHICLE	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;
				case "CACHES":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_ARRAY_STRING_NEED_ITEMS_TO_CREATE_CACHES":
							UC_ARRAY_STRING_NEED_ITEMS_TO_CREATE_CACHES		=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "CASH":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_CASH_TYPE_LENGTH":
							UC_INT_CASH_TYPE_LENGTH		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_ARRAY_STRING_CASH_NOMINALS":
							UC_ARRAY_STRING_CASH_NOMINALS	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}				
				break;
				case "CODE_LOCK":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_USE_CODELOCK_ACTION_IN_CUSTOM_MODS":
							UC_BOOL_USE_CODELOCK_ACTION_IN_CUSTOM_MODS	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_INT_CODELOCK_MAX_CHARS":
							UC_INT_CODELOCK_MAX_CHARS					=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}				
				break;
				case "COMPASS":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_ARRAY_COMPASS_CLASSNAMES":
							UC_ARRAY_COMPASS_CLASSNAMES				=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_BOOL_SHOW_LEFT_TOP_CORNER_COMPASS":
							UC_BOOL_SHOW_LEFT_TOP_CORNER_COMPASS	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}				
				break;
				case "DEBUG":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_SERVER_NAME":
							UC_SERVER_NAME			=	v_UC_F_INI_JSONS[ v_I ].GetValue();
						break;
						case "UC_SERVER_IP_AND_PORT":
							UC_SERVER_IP_AND_PORT	=	v_UC_F_INI_JSONS[ v_I ].GetValue();
						break;
					}				
				break;
				case "ESP":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_FIND_OBJECTS_RADIUS":
							UC_INT_FIND_OBJECTS_RADIUS	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_BOOL_SHOW_NPCS_NAME_WITHOUT_SAFE_ZONES":
							UC_BOOL_SHOW_NPCS_NAME_WITHOUT_SAFE_ZONES	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_BOOL_SHOW_NPCS_NAME_IN_SAFE_ZONES":
							UC_BOOL_SHOW_NPCS_NAME_IN_SAFE_ZONES	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_BOOL_SHOW_PLAYERS_NAME_IN_SAFE_ZONES":
							UC_BOOL_SHOW_PLAYERS_NAME_IN_SAFE_ZONES	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}				
				break;		
				case "FRACTIONS":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_FRACTIONS_CREATE_BY_MONEY_PRICE":
							UC_INT_FRACTIONS_CREATE_BY_MONEY_PRICE		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_CREATE_BY_DONAT_PRICE":
							UC_INT_FRACTIONS_CREATE_BY_DONAT_PRICE		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_MAX_MEMBERS":
							UC_INT_FRACTIONS_MAX_MEMBERS				=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_MIN_NAME_LENGTH":
							UC_INT_FRACTIONS_MIN_NAME_LENGTH			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_MAX_NAME_LENGTH":
							UC_INT_FRACTIONS_MAX_NAME_LENGTH			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_MAX_RESPAWN_POINTS":
							UC_INT_FRACTIONS_MAX_RESPAWN_POINTS			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_FRACTIONS_RESPAWN_POINT_COST_DONAT":
							UC_INT_FRACTIONS_RESPAWN_POINT_COST_DONAT	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_BOOL_FRACTIONS_SHOW_ESP_MEMBERS":
							UC_BOOL_FRACTIONS_SHOW_ESP_MEMBERS			=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_INT_FRACTIONS_SHOW_ESP_MEMBERS_DISTANCE":
							UC_INT_FRACTIONS_SHOW_ESP_MEMBERS_DISTANCE	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_BOOL_FRACTIONS_SHOW_MAP_MEMBERS":
							UC_BOOL_FRACTIONS_SHOW_MAP_MEMBERS			=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_INT_FRACTIONS_SHOW_MAP_MEMBERS_DISTANCE":
							UC_INT_FRACTIONS_SHOW_MAP_MEMBERS_DISTANCE	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}					
				break;
				case "GROUPMESSENGER":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_GROUPMESSENGER_MAX_FRIENDS_IN_GROUP":
							UC_INT_GROUPMESSENGER_MAX_FRIENDS_IN_GROUP		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_BOOL_GROUPMESSENGER_SHOW_NAME_IN_3D":
							UC_BOOL_GROUPMESSENGER_SHOW_NAME_IN_3D			=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_INT_GROUPMESSENGER_SHOW_NAME_IN_3D_DISTANCE":
							UC_INT_GROUPMESSENGER_SHOW_NAME_IN_3D_DISTANCE	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;
				case "KPK":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_KPK_STRING_NEED_ITEM_TO_OPEN_CLASSNAMES":
							UC_KPK_STRING_NEED_ITEM_TO_OPEN_CLASSNAMES	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_KPK_BOOL_SHOW_FULL_MENU_IF_USE_HOT_KEY":
							UC_KPK_BOOL_SHOW_FULL_MENU_IF_USE_HOT_KEY	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}
				break;
				case "LOCKPICK":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_LOCKPICK_TIME":
							UC_INT_LOCKPICK_TIME		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_LOCKPICK_CHANCE":
							UC_INT_LOCKPICK_CHANCE		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;
				case "MAP":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_MAP_MAX_DYNAMIC_MARKERS":
							UC_INT_MAP_MAX_DYNAMIC_MARKERS		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_STRING_ARRAY_MAP_NEED_ITEMS":
							UC_STRING_ARRAY_MAP_NEED_ITEMS		=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "MONEY":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_MONEY_FIND_PLAYERS_RADIUS":
							UC_INT_MONEY_FIND_PLAYERS_RADIUS	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;
				case "MINI_MAP":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_MINI_MAP_SHOW_MINI_MAP":
							UC_BOOL_MINI_MAP_SHOW_MINI_MAP	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_ARRAY_MINI_MAP_DEVICES":
							UC_ARRAY_MINI_MAP_DEVICES		=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "NOTIFICATIONS":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_NOTIFY_TIME":
							UC_INT_NOTIFY_TIME	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;
				case "NO_DEPLOY_TERRITORY":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_ARRAY_OF_STRING_NO_DEPLOY_TERRITORY_EXCLUDE":
							UC_ARRAY_OF_STRING_NO_DEPLOY_TERRITORY_EXCLUDE	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_ARRAY_OF_STRING_NO_DEPLOY_TERRITORY_EXCLUDE_UIDS":
							UC_ARRAY_OF_STRING_NO_DEPLOY_TERRITORY_EXCLUDE_UIDS	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "POLE_PLOT":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_POLE_PLOT_USE":
							UC_BOOL_POLE_PLOT_USE					=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_INT_POLE_PLOT_DEPLOY_TIME":
							UC_INT_POLE_PLOT_DEPLOY_TIME			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_POLE_PLOT_DISMANTLE_TIME":
							UC_INT_POLE_PLOT_DISMANTLE_TIME			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_POLE_PLOT_RADIUS":
							UC_INT_POLE_PLOT_RADIUS					=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_ARRAY_OF_STRING_POLE_PLOT_EXCLUDE":
							UC_ARRAY_OF_STRING_POLE_PLOT_EXCLUDE	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "PVP_ZONES":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_PVP_ZONES_DISABLE_THIRD_PERSON":
							UC_BOOL_PVP_ZONES_DISABLE_THIRD_PERSON	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}
				break;
				case "RADIATION_ZONES":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_RADIATION_ZONE_SHOW_HUD":
							UC_BOOL_RADIATION_ZONE_SHOW_HUD	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
							m_Ultima_Radiation_Zones.ShowWidget();
						break;
						case "UC_BOOL_RADIATION_ZONE_MESSAGES":
							UC_BOOL_RADIATION_ZONE_MESSAGES	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_BOOL_RADIATION_ZONE_FIND_GEIREG_IN_HANDS":
							UC_BOOL_RADIATION_ZONE_FIND_GEIREG_IN_HANDS	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_TSTRINGARRAY_RADIATION_ZONE_GEIGERS":
							UC_TSTRINGARRAY_RADIATION_ZONE_GEIGERS	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_BOOL_RADIATION_ZONE_GEIGER_SWITCHED":
							UC_BOOL_RADIATION_ZONE_GEIGER_SWITCHED	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_BOOL_RADIATION_ZONE_GEIGER_NEED_BATTERY":
							UC_BOOL_RADIATION_ZONE_GEIGER_NEED_BATTERY	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}					
				break;
				case "RADIATION_ZONES_COMPENSATION_ITEM":
					m_Ultima_Radiation_Zones.AddCompensationItem( v_UC_F_INI_JSONS[ v_I ] );
				break;
				case "RESPAWN_MONITOR":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_RESPAWN_MONITOR_MENU_TIME_TO_CLOSE":
							UC_RESPAWN_MONITOR_MENU_TIME_TO_CLOSE		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_RESPAWN_MONITOR_LAST_DEATH_POINTS_COUNT":
							UC_RESPAWN_MONITOR_LAST_DEATH_POINTS_COUNT	=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
					}
				break;			
				case "SAFE_ZONES":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_SAFE_ZONES_ALLOW_SUICIDE":
							UC_BOOL_SAFE_ZONES_ALLOW_SUICIDE	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}
				break;
				case "SAFE_CONTAINERS":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_ARRAY_STRING_SAFE_CONTAINER_EXCLUDE_ITEMS":
							UC_ARRAY_STRING_SAFE_CONTAINER_EXCLUDE_ITEMS	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "TRADE_DONAT":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_BOOL_TRADE_DONAT_USE_ALL_MAP_BY_KEY":
							UC_BOOL_TRADE_DONAT_USE_ALL_MAP_BY_KEY	=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
					}
				break;
				case "VIRTUAL_BOX":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_VIRTUAL_BOX_FIND_RADIUS_FOR_HK":
							UC_INT_VIRTUAL_BOX_FIND_RADIUS_FOR_HK		=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_ARRAY_VIRTUAL_BOX_OBJECTS_FOR_HK":
							UC_ARRAY_VIRTUAL_BOX_OBJECTS_FOR_HK			=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_ARRAY_STRING_VIRTUAL_BOX_EXCLUDE_ITEMS":
							UC_ARRAY_STRING_VIRTUAL_BOX_EXCLUDE_ITEMS	=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
				case "VIRTUAL_GARAGE":
					switch ( v_UC_F_INI_JSONS[ v_I ].GetKey() )
					{
						case "UC_INT_VIRTUAL_GARAGE_MAXIMUN_CAPACITY":
							UC_INT_VIRTUAL_GARAGE_MAXIMUN_CAPACITY				=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_VIRTUAL_GARAGE_PRICE":
							UC_INT_VIRTUAL_GARAGE_PRICE							=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_INT_VIRTUAL_GARAGE_FIND_RADIUS_FOR_HK":
							UC_INT_VIRTUAL_GARAGE_FIND_RADIUS_FOR_HK			=	v_UC_F_INI_JSONS[ v_I ].GetValue().ToInt();
						break;
						case "UC_BOOL_VIRTUAL_GARAGE_INSTALL_WITH_INVENTORY":
							UC_BOOL_VIRTUAL_GARAGE_INSTALL_WITH_INVENTORY		=	v_UC_F_INI_JSONS[ v_I ].GetValueAsBool();
						break;
						case "UC_ARRAY_VIRTUAL_GARAGE_OBJECTS_FOR_HK":
							UC_ARRAY_VIRTUAL_GARAGE_OBJECTS_FOR_HK				=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
						case "UC_ARRAY_VIRTUAL_GARAGE_OBJECTS_DENY":
							UC_ARRAY_VIRTUAL_GARAGE_OBJECTS_DENY				=	v_UC_F_INI_JSONS[ v_I ].GetValuesAsStringArray();
						break;
					}
				break;
			}
		}
	}
	
	private void ParseNPCs( array<ref UC_F_INI_JSON> v_UC_F_INI_JSONS )
	{
		m_UC_Auction.ParseINIJSON( v_UC_F_INI_JSONS );
		m_UC_KPK.ParseINIJSON( v_UC_F_INI_JSONS );
		m_UC_Virtual_Box.ParseINIJSON( v_UC_F_INI_JSONS );
		m_UC_Virtual_Garage.ParseINIJSON( v_UC_F_INI_JSONS );
		m_Ultima_Bank.ParseINIJSON( v_UC_F_INI_JSONS );
		m_Ultima_Fractions.ParseINIJSON( v_UC_F_INI_JSONS );
		m_Ultima_Trade_Donat.ParseINIJSON( v_UC_F_INI_JSONS );
		m_Ultima_Trade.ParseINIJSON( v_UC_F_INI_JSONS );
	}
	
	private void ParseNPCsId( array<ref UC_F_INI_JSON> v_UC_F_INI_JSONS )
	{
		m_UC_Auction.ParseId( v_UC_F_INI_JSONS );
		m_UC_KPK.ParseId( v_UC_F_INI_JSONS );
		m_UC_Virtual_Box.ParseId( v_UC_F_INI_JSONS );
		m_UC_Virtual_Garage.ParseId( v_UC_F_INI_JSONS );
		m_Ultima_Bank.ParseId( v_UC_F_INI_JSONS );
		m_Ultima_Fractions.ParseId( v_UC_F_INI_JSONS );
		m_Ultima_Trade_Donat.ParseId( v_UC_F_INI_JSONS );
		m_Ultima_Trade.ParseId( v_UC_F_INI_JSONS );			
	}

	void OnRPC( PlayerIdentity v_PlayerIdentity, int v_GamePacketID, ParamsReadContext v_ParamsReadContext )
	{
		if ( !IsPlayerExist() )
		{
			return;
		}
		if ( ( GetGame().IsServer() && GetGame().IsMultiplayer() ) || !GetGame().IsMultiplayer() )
		{
			return;
		}
		switch ( v_GamePacketID )
		{
			case ULTIMA_INT_PACKET_ID_MOD:
				ParsePCK_Game( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_TRADE_ELEMENTS:
				m_Ultima_Trade.AddAllTradeElements( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_TRADE_DONAT_ELEMENTS:
				m_Ultima_Trade_Donat.AddAllTradeDonatElements( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_AUCTION_ELEMENTS:
				m_UC_Auction.AddAllAuctionElements( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_TRADE_ELEMENT:
				ParsePCK_Trade( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_TRADE_DONAT_ELEMENT:
				ParsePCK_TradeDonat( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_AUCTION_ELEMENT:
				ParsePCK_Auction( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_JSON:
				SetVirtualSafeItems( v_ParamsReadContext );
			break;
			case ULTIMA_INT_PACKET_ID_MOD_JSON_INI:
				ParseIniJson( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_SKILLS:
				m_UC_Skills.AddAllSkillsElements( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_RESPAWN_POINTS:
				m_Ultima_Respawn_Monitor.AddAllPoints( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_LOCATIONS:
				UC_Locations.AddAllLocations( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_SOUND_ZONES:
				m_UC_Sound_Zones.AddAllSoundZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_RADIATION_ZONES:
				m_Ultima_Radiation_Zones.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_SAFE_ZONES:
				m_Ultima_SafeZones.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_MAP_MARKERS:
				Ultima_Map_Menu.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_PVP_ZONES:
				m_Ultima_PVP_Zones.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_PVE_ZONES:
				m_Ultima_PVE_Zones.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_VIRTUAL_BOX_TYPES:
				UC_Virtual_Box.AddAllTypes( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_ZONES:
				m_UC_Zones.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_FRACTIONS_EXCLUDE_RESPAWN_POSITIONS:
				m_Ultima_Fractions.AddAllExcludeRespawnPositions( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_FRACTION_ITEMS:
				m_Ultima_Fractions.AddAllItems( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_NO_DEPLOY_TERRITORYS:
				m_UC_No_Deploy_Territorys.AddAllZones( v_ParamsReadContext );
			break;
			case UC_INT_PACKET_ID_MOD_NO_DEPLOY_TERRITORYS_EXCLUDE:
				m_UC_No_Deploy_Territorys.AddAllExcludes( v_ParamsReadContext );
			break;
		}
	}
	
	void ParsePCK_Trade( ParamsReadContext v_ParamsReadContext )
	{
		Param1<Ultima_Trade_Element>	v_Param1				=	new Param1<Ultima_Trade_Element>( NULL );
		Ultima_Trade_Element			v_Ultima_Trade_Element	=	NULL;
		
		v_ParamsReadContext.Read( v_Param1 );
		v_Ultima_Trade_Element	=	v_Param1.param1;
		m_Ultima_Trade.AddTradeElement( v_Ultima_Trade_Element );
	}
	
	void ParsePCK_TradeDonat( ParamsReadContext v_ParamsReadContext )
	{
		Param1<Ultima_Trade_Donat_Element>	v_Param1						=	new Param1<Ultima_Trade_Donat_Element>( NULL );
		Ultima_Trade_Donat_Element			v_Ultima_Trade_Donat_Element	=	NULL;
		
		v_ParamsReadContext.Read( v_Param1 );
		v_Ultima_Trade_Donat_Element	=	v_Param1.param1;
		m_Ultima_Trade_Donat.AddTradeElement( v_Ultima_Trade_Donat_Element );
	}
	
	void ParsePCK_Auction( ParamsReadContext v_ParamsReadContext )
	{
		Param1<Ultima_Auction_Allow_Element>	v_Param1					=	new Param1<Ultima_Auction_Allow_Element>( NULL );
		Ultima_Auction_Allow_Element			v_Ultima_Auction_Allow_Element	=	NULL;
		
		v_ParamsReadContext.Read( v_Param1 );
		v_Ultima_Auction_Allow_Element	=	v_Param1.param1;
		m_UC_Auction.AddAuctionElement( v_Ultima_Auction_Allow_Element );
	}
	
	void ParsePCK_Game( ParamsReadContext v_ParamsReadContext )
	{
		int									v_RequestID	=	-1;
		int									v_PacketID	=	-1;
		string								v_strData	=	"";
		Object								v_Object	=	NULL;		
		Param4<int, int, string, Object>	v_Param4	=	new Param4<int, int, string, Object>( -1, -1, "", NULL );
		
		v_ParamsReadContext.Read( v_Param4 );
		v_RequestID	=	v_Param4.param1;
		v_PacketID	=	v_Param4.param2;
		v_strData	=	v_Param4.param3;
		v_Object	=	v_Param4.param4;
		if ( ULTIMA_INT_DEBUG_LEVEL > 3 )
		{
			UC_F_StaticFunctions.PrintDebug( string.Format( "[ Ultima_Manager ]: [ ParsePCK_Game ]: v_RequestID: %1, v_PacketID: %2, v_strData: %3, v_Object: %4.", v_RequestID, v_PacketID, v_strData, v_Object ) );
		}
		switch ( v_RequestID )
		{
			case ULTIMA_INT_REQUEST_MANAGER:
				ParseRequest( v_PacketID, v_strData, v_Object );
			break;
			case ULTIMA_INT_REQUEST_RESPAWN_MONITOR:
				if ( m_Ultima_Respawn_Monitor )
				{
					m_Ultima_Respawn_Monitor.ParseRequest( v_PacketID, v_strData, v_Object );
				}
			break;			
			case ULTIMA_INT_REQUEST_TRADE:
				if ( m_Ultima_Trade )
				{
					m_Ultima_Trade.ParseRequest( v_PacketID, v_strData, v_Object );
				}
			break;
			case ULTIMA_INT_REQUEST_TRADE_DONAT:
				if ( m_Ultima_Trade_Donat )
				{
					m_Ultima_Trade_Donat.ParseRequest( v_PacketID, v_strData, v_Object );
				}
			break;
			case UC_INT_REQUEST_AUCTION:
				if ( m_UC_Auction )
				{
					m_UC_Auction.ParseRequest( v_PacketID, v_strData, v_Object );
				}			
			break;
			case UC_INT_REQUEST_VIRTUAL_GARAGE:
				if ( m_UC_Virtual_Garage )
				{
					m_UC_Virtual_Garage.ParseRequest( v_PacketID, v_strData, v_Object );
				}			
			break;
			case ULTIMA_INT_REQUEST_BANK:
				if ( m_Ultima_Bank )
				{
					m_Ultima_Bank.ParseRequest( v_PacketID, v_strData, v_Object );
				}
			break;
			case ULTIMA_INT_REQUEST_FRACTIONS:
			if ( m_Ultima_Fractions )
			{
				m_Ultima_Fractions.ParseRequest( v_PacketID, v_strData, v_Object );
			}
			break;
			case ULTIMA_INT_REQUEST_MONEY:
				if ( v_PacketID == ULTIMA_INT_STC_PCK_MONEY_RENEW )
				{
					if ( m_UC_KPK.Get_UC_KPK_Menu() )
					{
						if ( m_UC_KPK.Get_UC_KPK_Menu().Get_Ultima_Money_Menu() )
						{
							m_UC_KPK.Get_UC_KPK_Menu().Get_Ultima_Money_Menu().Renew();
						}
					}
				}
			break;
			case ULTIMA_INT_REQUEST_CODELOCK:
				if ( m_Ultima_CodeLock )
				{
					m_Ultima_CodeLock.ParseRequest( v_PacketID, v_strData, v_Object );
				}
			break;
			case ULTIMA_INT_REQUEST_MAP:
				Ultima_Map_Menu.ParseRequest( v_PacketID, v_strData, v_Object );
			break;
			case UC_INT_REQUEST_GROUPMESSENGER:
				m_UC_GroupMessenger.ParseRequest( v_PacketID, v_strData );
			break;
			case UC_INT_REQUEST_VIRTUAL_BOX:
				m_UC_Virtual_Box.ParseRequest( v_PacketID, v_strData, v_Object );
			break;
			case UC_INT_REQUEST_RADIATION_ZONES:
				m_Ultima_Radiation_Zones.ParseRequest( v_PacketID, v_strData, v_Object );
			break;
			case UC_INT_REQUEST_SKILLS:
				m_UC_Skills.SetSkillValue( v_strData );
			break;
		}
	}
	
	void ParseRequest( int PckId, string v_strData, Object v_Object )
	{
		switch ( PckId )
		{
			case UC_INT_STC_PCK_UID:
				m_UID	=	v_strData;
			break;
			case ULTIMA_INT_STC_PCK_MONEY_CASH:
				SetCash( v_strData.ToInt() );
			break;
			case ULTIMA_INT_STC_PCK_MONEY_BANK:
				SetBank( v_strData.ToInt() );
			break;
			case ULTIMA_INT_STC_PCK_MONEY_DONAT:
				SetDonat( v_strData.ToInt() );
			break;
			case ULTIMA_INT_STC_PCK_MONEY_BANK_MAX_VALUE:
				SetBankMaxValue( v_strData.ToInt() );
			break;
			case UC_INT_STC_PCK_KILLS_ZOMBIES:
				m_KillsZombies	=	v_strData.ToInt();
			break;
			case UC_INT_STC_PCK_KILLS_HUMANS:
				m_KillsHumans	=	v_strData.ToInt();
			break;
			case UC_INT_STC_PCK_REPUTATION:
				m_Reputation	=	v_strData.ToInt();
			break;
			case UC_INT_STC_PCK_MISSION_TIME:
				m_MissionTime	=	v_strData;
			break;
			case UC_INT_STC_PCK_TIME_TO_RESTART:
				m_TimeToRestart	=	v_strData;
			break;
			case UC_INT_STC_PCK_NOTIFY:
				SetNotifyMessage( v_strData );				
			break;
			case UC_INT_STC_PCK_INIT:
				Init();
			break;
			case UC_INT_STC_PCK_ID_PLAYERS_DATA_CLEAR:
				m_Ultima_Players	=	{};
			break;
			case UC_INT_STC_PCK_ID_PLAYERS_DATA:
				SetPlayersData( v_strData);
			break;
			case ULTIMA_INT_STC_PACKET_ID_EJECT_VEHICLE:
				EjectFromVehicle();
			break;
			case UC_INT_STC_PCK_UPDATE_COMBAT_EXIT_TIMER:
				SetCombatExitTimer( v_strData );
			break;
		}		
	}
	
	private void UpdateCombatExitTimer()
	{
		m_CombatExitTimer--;
		if ( m_CombatExitTimer <= 0 )
		{
			if ( m_CombatExitRootWidget.IsVisible() )
			{
				m_CombatExitRootWidget.Show( false );
			}
		}
		else
		{
			m_CombatExitTextWidget.SetText( m_CombatExitTimer.ToString() ); 
			if ( !m_CombatExitRootWidget.IsVisible() )
			{
				m_CombatExitRootWidget.Show( true );
			}
		}
	}
	
	private void SetCombatExitTimer( string v_strData )
	{
		m_CombatExitTimer	=	v_strData.ToInt();
	}
	
	int GetCombatExitTimer()
	{
		return m_CombatExitTimer;
	}
	
	void EjectFromVehicle()
	{
		HumanCommandVehicle	v_HumanCommandVehicle;
		Car					v_Car;
		PlayerBase 			v_Player;
		ActionManagerClient v_ActionManagerClient;
		ActionTarget 		v_ActionTarget;
		TStringArray		v_Doors					=	{ "DoorsDriver", "DoorsCoDriver", "DoorsHood", "DoorsTrunk", "Cargo1", "Cargo2", "DoorsCargo1", "DoorsCargo2" };	
		int					v_I;
		
		v_Player = PlayerBase.Cast( GetGame().GetPlayer() );
		if ( !v_Player )
		{
			return;
		}
		v_HumanCommandVehicle	=	v_Player.GetCommand_Vehicle();
		if ( !v_HumanCommandVehicle )
		{
			return;
		}
		v_Car	=	Car.Cast( v_HumanCommandVehicle.GetTransport() );
		if ( !v_Car )
		{
			return;
		}
		if ( !GetGame().IsMultiplayer() )
		{
			for ( v_I = 0; v_I < v_Doors.Count(); v_I++ )
			{
				v_Car.SetAnimationPhase( v_Doors[ v_I ], 1.0 );
			}
			v_Car.Update();
			v_Car.Synchronize();
		}
		v_ActionManagerClient	=	ActionManagerClient.Cast( v_Player.GetActionManager() );
		v_ActionTarget			=	new ActionTarget( v_Car, null, -1, vector.Zero, -1.0 );
		v_ActionManagerClient.PerformActionStart( v_Player.GetActionManager().GetAction( ActionGetOutTransport ), v_ActionTarget, null );
	}

	void SetPlayersData( string v_strData )
	{
		TStringArray	v_strArrayPlayer	=	{};
		int				v_I					=	0;

		v_strData.Split( ",", v_strArrayPlayer );
		m_Ultima_Players.Insert( new Ultima_Player( v_strArrayPlayer[ 0 ], v_strArrayPlayer[ 1 ], NULL, 0, v_strArrayPlayer[ 2 ], v_strArrayPlayer[ 3 ] ) );
	}
	
	void SetNotifyMessage( string v_strData )
	{
		TStringArray	v_strNotify	=	{};
		
		v_strData.Split( "|", v_strNotify );
		AddNotifyMessage( v_strNotify[ 0 ], v_strNotify[ 1 ], v_strNotify[ 2 ].ToInt(), v_strNotify[ 3 ] );
	}
	
	void OnKeyRelease ( int v_Key )
	{
		switch ( v_Key )
		{
			case KeyCode.KC_LSHIFT:
				m_SHIFT	=	false;
			break;
			case KeyCode.KC_RSHIFT:
				m_SHIFT	=	false;
			break;
			case KeyCode.KC_LCONTROL:
				m_CTRL	=	false;
			break;
			case KeyCode.KC_RCONTROL:
				m_CTRL	=	false;
			break;
			case KeyCode.KC_LMENU:
				m_ALT	=	false;
			break;
			case KeyCode.KC_RMENU:
				m_ALT	=	false;
			break;
		}
	}
	
	void SetKeyState( int v_Key )
	{
		switch ( v_Key )
		{
			case KeyCode.KC_LSHIFT:
				m_SHIFT	=	true;
			break;
			case KeyCode.KC_RSHIFT:
				m_SHIFT	=	true;
			break;
			case KeyCode.KC_LCONTROL:
				m_CTRL	=	true;
			break;
			case KeyCode.KC_RCONTROL:
				m_CTRL	=	true;
			break;
			case KeyCode.KC_LMENU:
				m_ALT	=	true;
			break;
			case KeyCode.KC_RMENU:
				m_ALT	=	true;
			break;
		}
	}
	
	void CloseModWindow()
	{
		if ( !GetGame().GetUIManager().GetMenu() )
		{
			return;
		}
		if ( !m_UC_KPK.Get_UC_KPK_Menu() )
		{
			return;
		}
		GetGame().GetUIManager().Back();
	}
	
	void OnKeyPress( int v_Key )
	{
		if ( !m_Init )
		{
			return;
		}
		if ( !IsPlayerExist() )
		{
			return;
		}
		if ( v_Key == KeyCode.KC_ESCAPE )
		{
			CloseModWindow();
		}
		SetKeyState( v_Key );

		if ( m_UC_KPK.Get_UC_KPK_Menu() )
		{
			if ( m_UC_KPK.Get_UC_KPK_Menu().Get_UC_GroupMessenger_Menu() )
			{
				if ( ( v_Key == 28 ) || ( v_Key == 156 ) )
				{
					m_UC_KPK.Get_UC_KPK_Menu().Get_UC_GroupMessenger_Menu().SendMessage();
				}
			}
		}

		
		/*
		if ( !m_CTRL )
		{
			return;
		}
		switch ( v_Key )
		{
			case  	37:
				m_UC_Auction.OpenMenu();
			break;
		}
		*/
		
	}
	
	void EOnFrame( IEntity other, float timeSlice )
	{
		//	Отключено опускание оружия. теперь не проходит урон.
		//m_Ultima_PVP_Zones.EOnFrame();
		//m_Ultima_PVE_Zones.EOnFrame();
	}
	
	bool IsAutoRun()
	{
		return m_IsAutorun;
	}
	
	void SwitchAutoRun()
	{
		m_IsAutorun	=	!m_IsAutorun;
		if ( !m_IsAutorun )
		{
			m_AutoRunLastSpeed	=	0;
			m_Player.GetInputController().OverrideMovementSpeed( false, 0 );
			m_Player.GetInputController().OverrideMovementAngle( false, 1 );
			UC_F_StaticFunctions.SendPacket( ULTIMA_INT_PACKET_ID_MOD, ULTIMA_INT_REQUEST_MANAGER, UC_INT_STC_PCK_ID_AUTORUN, "0|0", NULL ); 
		}
	}
	
	void UpdateAutoRun()
	{
		string	v_PckData;
		int		v_AutoRunSpeed;
		
		if ( !m_IsAutorun )
		{
			return;
		}
		if( m_Player.GetStaminaHandler().GetStamina() <= 0 )
        {
			v_AutoRunSpeed	=	DayZPlayerConstants.MOVEMENTIDX_RUN;
		}
		else
		{
			if( m_Player.GetStaminaHandler().GetStamina() > 20 )
			{
				v_AutoRunSpeed	=	DayZPlayerConstants.MOVEMENTIDX_SPRINT;
			}
			else
			{
				v_AutoRunSpeed = m_AutoRunLastSpeed;
			}
		}
		if ( v_AutoRunSpeed != m_AutoRunLastSpeed )
		{
			v_PckData	=	string.Format( "1|%1", v_AutoRunSpeed );
			m_Player.GetInputController().OverrideMovementSpeed( true, v_AutoRunSpeed );
			m_Player.GetInputController().OverrideMovementAngle( true, 1 );
			UC_F_StaticFunctions.SendPacket( ULTIMA_INT_PACKET_ID_MOD, ULTIMA_INT_REQUEST_MANAGER, UC_INT_STC_PCK_ID_AUTORUN, v_PckData, NULL );
        }
	}
	
	void OnUpdate( float timeslice )
	{
		if ( !m_Init )
		{
			return;
		}
		if ( !IsPlayerExist() )
		{
			return;
		}
	}
	
	bool IsPlayerRestrainedOrShock()
	{
		if ( m_Player.IsUnconscious() )
		{
			return true;
		}
		if ( m_Player.IsRestrained() )
		{
			return true;
		}
		return false;
	}
	
	void Update()
	{
		if ( !m_Init )
		{
			return;
		}
		if ( !IsPlayerExist() )
		{
			return;
		}
		if ( m_Ultima_Notifys )
		{
			m_Ultima_Notifys.Update();
		}
		if ( ( GetGame().GetTime() - m_TimeStamp ) > 1000 )
		{
			/*
			Material	cv_Material		=	GetGame().GetWorld().GetMaterial("graphics/materials/postprocess/glow");
			float 		cv_RGBA[4]		=	{0, 0, 0, 0};
			//PPEffects.SetVignette( 1, 0, 0, 0 );
			GetGame().SetEVUser( 3.3 );
			cv_RGBA[4]		=	{ 5, 0, 1.7, 0 };
			cv_Material.SetParam( "OverlayColor", cv_RGBA );
			cv_Material.SetParam( "OverlayFactor", -0.95 );
			*/
			
			m_TimeStamp	=	GetGame().GetTime();
			m_Seconds++;
			if ( m_UC_KPK.Get_UC_KPK_Menu() )
			{
				if ( m_UC_KPK.Get_UC_KPK_Menu().Get_Ultima_Respawn_Monitor_Menu() )
				{
					m_UC_KPK.Get_UC_KPK_Menu().Get_Ultima_Respawn_Monitor_Menu().Timer();
				}
				if ( IsPlayerRestrainedOrShock() )
				{
					CloseModWindow();
				}
			}
			m_UC_Zones.Update();
			m_Ultima_SafeZones.Update();
			m_Ultima_PVP_Zones.Update();
			m_Ultima_PVE_Zones.Update();
			m_UC_KPK.Update();
			m_Ultima_Radiation_Zones.OnUpdate();
			m_UC_Sound_Zones.Update();
			UpdateAutoRun();
			m_Ultima_Fractions.Update();
			UpdateCombatExitTimer();
		}
	}
	
}

ref Ultima_Manager	Ultima_ManagerGlobal;