//	ÀÁÂ
class UC_Action_KPK_F: ActionInteractBase 
{

	void UC_Action_KPK_F()
	{
		m_CommandUID	=	DayZPlayerConstants.CMD_ACTIONMOD_OPENDOORFW;
		m_StanceMask	=	DayZPlayerConstants.STANCEMASK_CROUCH | DayZPlayerConstants.STANCEMASK_ERECT;
		m_Text			=	Widget.TranslateString( "#STR_UC_ACTION_KPK" );
	}
	
	override void CreateConditionComponents()  
	{	
		m_ConditionItem		=	new CCINone();
		m_ConditionTarget	=	new CCTCursor();
	}
	
	override bool ActionCondition( PlayerBase player, ActionTarget target, ItemBase item )
	{	
		if ( !GetGame().IsMultiplayer() || GetGame().IsClient() )
		{
			PlayerBase	v_Player	=	PlayerBase.Cast( target.GetObject() );
			if ( v_Player )
			{
				if ( v_Player.Ultima_GetNPCType() == ULTIMA_NPC_TYPE_KPK )
				{
					return true;
				}
			}
			ItemBase	v_ItemBase	=	ItemBase.Cast( target.GetObject() );
			if ( v_ItemBase )
			{
				if ( v_ItemBase.Ultima_GetNPCType() == ULTIMA_NPC_TYPE_KPK )
				{
					return true;
				}
			}
			BuildingBase	v_BuildingBase	=	BuildingBase.Cast( target.GetObject() );
			if ( v_BuildingBase )
			{
				if ( v_BuildingBase.Ultima_GetNPCType() == ULTIMA_NPC_TYPE_KPK )
				{
					return true;
				}
			}			
			return false;
		}
		return true; 
	}
	
	override void OnEndClient( ActionData action_data )
	{
		super.OnEndClient( action_data );

		if ( !Ultima_ManagerGlobal )
		{
			return;
		}
		Ultima_ManagerGlobal.Get_UC_KPK().ShowMenu( UC_CONST_INT_MENU_PDA );
	}

}