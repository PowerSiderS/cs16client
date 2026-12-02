#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "game.h"

#include "mod_none.h"

namespace sv {

void CMod_None::CheckMapConditions()
{
	CBaseModDefault::CheckMapConditions();
}

void CMod_None::UpdateGameMode(CBasePlayer *pPlayer)
{
	MESSAGE_BEGIN(MSG_ONE, gmsgGameMode, NULL, pPlayer->edict());
	WRITE_BYTE(1); // teamplay
	MESSAGE_END();
}

}
