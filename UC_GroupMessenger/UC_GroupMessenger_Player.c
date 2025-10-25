//	АБВ
class UC_GroupMessenger_Player
{
	private	string	m_UID;
	private	string	m_Name;
	private	bool	m_IsOnline;
	
	void UC_GroupMessenger_Player( string v_UID, string v_Name, bool v_IsOnline = true )
	{
		m_UID		=	v_UID;
		m_Name		=	v_Name;
		m_IsOnline	=	v_IsOnline;
	}
	
	string GetUID()
	{
		return m_UID;
	}
	
	string GetName()
	{
		return m_Name;
	}
	
	bool IsOnline()
	{
		return m_IsOnline;
	}
	
	void SetIsOnline( bool v_IsOnline )
	{
		m_IsOnline	=	v_IsOnline;
	}
}