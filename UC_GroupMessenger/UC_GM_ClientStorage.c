class UC_GM_ClientStorage
{
	private static const string ROOT = "$profile:XRMODS";
	private static const string DIR  = ROOT + "/XRPDAMESSEAGES";
	private static const string SETTINGS_FN = DIR + "/pdachat_settings.json";
	private static const string AVATAR_DIR  = "Ultima/scripts/4_World/Ultima/Ultima_Notify/images";

	private static const int AVATAR_COUNT = 38; 

	private static ref map<string, int> s_AvatarIndexByUID = null;
	static bool s_Anon = false;
	static bool s_Notifys = true;

	// ---------- SETTINGS ----------
	static void EnsureSettings()
	{
		if (s_AvatarIndexByUID) return;
		s_AvatarIndexByUID = new map<string, int>();

		ref UC_GM_ClientSettingsDTO dto = new UC_GM_ClientSettingsDTO();
		if (FileExist(SETTINGS_FN))
		{
			JsonFileLoader<UC_GM_ClientSettingsDTO>.JsonLoadFile(SETTINGS_FN, dto);
		}

		if (dto && dto.uidIndex) s_AvatarIndexByUID = dto.uidIndex;
		else s_AvatarIndexByUID = new map<string, int>();

		if (dto)
		{
			s_Anon    = dto.anon;
			s_Notifys = dto.notifys;
		}
	}

	static void SaveSettings()
	{
		EnsureSettings();
		ref UC_GM_ClientSettingsDTO dto = new UC_GM_ClientSettingsDTO();
		dto.version  = 1;
		dto.uidIndex = s_AvatarIndexByUID;
		dto.anon     = s_Anon;
		dto.notifys  = s_Notifys;
		JsonFileLoader<UC_GM_ClientSettingsDTO>.JsonSaveFile(SETTINGS_FN, dto);
	}

	// ---------- AVATAR CATALOG ----------
	static int GetAvatarCatalogCount()
	{
		return AVATAR_COUNT;
	}

	static string GetAvatarNameByIndex(int idx)
	{
		int n = AVATAR_COUNT;
		if (n <= 0) return "icon_notify.edds";
		if (idx < 0) idx = 0;
		if (idx >= n) idx = n - 1;
		return string.Format("%1.edds", idx + 1); // 0 -> 1.edds
	}

	static string GetAvatarPathByIndex(int idx)
	{
		return AVATAR_DIR + "/" + GetAvatarNameByIndex(idx);
	}

	static void SetAvatarIndex(string uid, int idx)
	{
		EnsureSettings();
		int n = AVATAR_COUNT;
		if (n <= 0) return;
		if (idx < 0) idx = 0;
		if (idx >= n) idx = n - 1;
		s_AvatarIndexByUID.Set(uid, idx);
		SaveSettings();
	}

	static int GetAvatarIndex(string uid)
	{
		EnsureSettings();
		if (!s_AvatarIndexByUID) return 0;
		if (!s_AvatarIndexByUID.Contains(uid)) return 0;
		return s_AvatarIndexByUID.Get(uid);
	}

	static string GetAvatarFor(string uid)
	{
		if (!uid || uid == "") return "anonimava.edds";
		int idx = GetAvatarIndex(uid);
		return GetAvatarNameByIndex(idx);
	}

	// ---------- FLAGS ----------
	static void SetAnonEnabled(bool v)   { EnsureSettings(); s_Anon = v; SaveSettings(); }
	static bool GetAnonEnabled()         { EnsureSettings(); return s_Anon; }

	static void SetNotifyEnabled(bool v) { EnsureSettings(); s_Notifys = v; SaveSettings(); }
	static bool GetNotifyEnabled()       { EnsureSettings(); return s_Notifys; }

	// ---------- Helpers ----------
	static string ResolveAvatarNameFor(string uid, bool anonFlag)
	{
		if (anonFlag) return "anonimava.edds";
		return GetAvatarNameByIndex(GetAvatarIndex(uid));
	}

	static string ResolveAvatarPathFor(string uid, bool anonFlag)
	{
		return AVATAR_DIR + "/" + ResolveAvatarNameFor(uid, anonFlag);
	}
}

class UC_GM_ClientSettingsDTO
{
	int version;
	bool anon;
	bool notifys;
	ref map<string, int> uidIndex;

	void UC_GM_ClientSettingsDTO()
	{
		version = 1;
		anon = false;
		notifys = true;
		uidIndex = new map<string, int>();
	}
}
