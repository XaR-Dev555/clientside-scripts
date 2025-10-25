//	АБВ
class UC_Action_KPK_CB : ActionContinuousBaseCB 
{
    override void CreateActionComponent() 
	{
		m_ActionData.m_ActionComponent = new CAContinuousTime( 1 );
	}
}