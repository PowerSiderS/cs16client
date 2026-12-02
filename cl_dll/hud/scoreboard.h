#pragma once

class CHudScoreboard : public CHudBase
{
	friend class CHudSpectatorGui;
public:
	int Init(void) override;
	int VidInit(void) override;
	int Draw(float flTime) override;
	void InitHUDData(void) override;

	int DrawPlayers(int xoffset, float listslot, int nameoffset = 0, const char *team = NULL);
	int DrawPlayers(float list_slot, int nameoffset = 0, const char *team = NULL);
	int DrawTeams(float list_slot);
	int DrawScoreboard(float flTime);

	void DeathMsg(int killer, int victim);
	void GetAllPlayersInfo(void);

	CHudUserCmd(ShowScores);
	CHudUserCmd(HideScores);
	CHudUserCmd(ShowScoreboard2);
	CHudUserCmd(HideScoreboard2);

	CHudMsgFunc(ScoreInfo);
	CHudMsgFunc(TeamInfo);
	CHudMsgFunc(TeamScore);
	CHudMsgFunc(HealthInfo);
	CHudMsgFunc(Account);

public:
	int m_iPlayerNum;
	int m_iNumTeams;

private:
	int m_iLastKilledBy;
	int m_fLastKillTime;
	RGBA m_colors;
	bool m_bDrawStroke;
	bool m_bForceDraw;
	bool m_bShowscoresHeld;
};
