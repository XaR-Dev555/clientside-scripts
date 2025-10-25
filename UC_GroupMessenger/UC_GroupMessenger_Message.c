class UC_GroupMessenger_Message
{
	private string m_DateTime; // формат: "MM.DD HH:MM"
	private string m_From;
	private string m_Text;
	private int    m_Whom;
	//============================= AVA =========================================
	private string m_AvaName;
	void SetAvaName(string a) { m_AvaName = a; }
	string GetAvaName()       { return m_AvaName; }
	// Храним UTC-секунды только для антидубля и возможной сортировки
	private int    m_TsSec;

	// Конструктор
	void UC_GroupMessenger_Message(string dateTime, string from, string text, int whom)
	{
		m_DateTime = dateTime;
		m_From     = from;
		m_Text     = text;
		m_Whom     = whom;
		m_TsSec    = 0; 
	}

	// Совместимость со старым кодом (раньше вызывали GetTime())
	string GetTime()
	{
		return m_DateTime;
	}

	// Новый явный геттер даты-времени
	string GetDateTime()
	{
		return m_DateTime;
	}

	// Опционально — если нужно обновить текстовую дату/время
	void SetDateTime(string dt)
	{
		m_DateTime = dt;
	}

	string GetFrom() { return m_From; }
	string GetText() { return m_Text; }
	int    GetWhom() { return m_Whom; }

	// Храним именно UTC-секунды
	int GetTsMs() // историческое имя метода — возвращаем секунды
	{
		return m_TsSec;
	}

	int GetTsSec()
	{
		return m_TsSec;
	}

	void SetTsMs(int ts)
	{
		const int MIN_VALID_UNIX = 946684800;   // 2000-01-01
		const int MAX_VALID_UNIX = 3000000000;  // ~2065

		int v = ts;
		// если пришли миллисекунды — делим
		if (v > MAX_VALID_UNIX) v = v / 1000;

		// если вышли за рамки — подставим «сейчас»
		if (v < MIN_VALID_UNIX || v > MAX_VALID_UNIX)
		{
			string d; string t; int nowSec;
			UC_Time.NowUtcStrings(d, t, nowSec);
			v = nowSec;
		}
		m_TsSec = v;
	}
}
