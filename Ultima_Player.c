// АБВ
class Ultima_Player
{
	private	string	m_UID			=	"";
	private	string	m_Name			=	"";
	private	Object	m_Object		=	NULL;
	private	int		m_Reputation	=	0;
	private	string	m_Fraction		=	"-";
	private	string	m_NetId			=	"";
	
	void Ultima_Player( string v_UID, string v_Name, Object v_Object, int v_Reputation, string v_Fraction, string v_NetId )
	{
		if ( ULTIMA_INT_DEBUG_LEVEL > 10 )
		{
			UC_F_StaticFunctions.PrintDebug( "[ Ultima_Player ]: Constructor" );
		}
		m_UID			=	v_UID;
		m_Name			=	v_Name;
		m_Object		=	v_Object;
		m_Reputation	=	v_Reputation;
		m_Fraction		=	v_Fraction;
		m_NetId			=	v_NetId;
	}
	
	Object GetObjectByNetId()
	{
		return UC_F_StaticFunctions.GetObjectByStrNetID( m_NetId );
	}
	
	string GetName()
	{
		return m_Name;
	}
	
	string GetUID()
	{
		return m_UID;
	}
	
	PlayerBase GetPlayer()
	{
		if ( !m_Object )
		{
			return NULL;
		}
		PlayerBase v_Player	=	PlayerBase.Cast( m_Object );
		if ( !v_Player )
		{
			return NULL;
		}
		return v_Player;
	}

	vector GetPosition()
	{
		if ( m_Object )
		{
			return m_Object.GetPosition();
		}
		return Vector( 0, 0, 0 );
	}
	
	int GetReputation()
	{
		return m_Reputation;
	}
	
	string GetFraction()
	{
		return m_Fraction;
	}
}