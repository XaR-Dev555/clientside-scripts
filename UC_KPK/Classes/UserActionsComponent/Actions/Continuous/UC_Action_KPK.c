//	АБВ
class UC_Action_KPK: ActionContinuousBase 
{
	
	void UC_Action_KPK()
	{
		m_CallbackClass	=	UC_Action_KPK_CB;
	}
	
	override void CreateConditionComponents()  
	{	
		m_ConditionItem		=	new CCINone;
		m_ConditionTarget	=	new CCTObject( UAMaxDistances.DEFAULT );
		m_CommandUID		=	DayZPlayerConstants.CMD_GESTUREMOD_POINTSELF;
	}

	override bool HasTarget()
	{
		return true;
	}
    
    override string GetText()
    {
		return Widget.TranslateString( "#STR_UC_ACTION_KPK" );
	}
	
	override void OnFinishProgressClient( ActionData action_data )
	{
		super.OnFinishProgressClient( action_data );
		
		if ( !Ultima_ManagerGlobal )
		{
			return;
		}
		Ultima_ManagerGlobal.Get_UC_KPK().ShowMenu( UC_CONST_INT_MENU_PDA );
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

}