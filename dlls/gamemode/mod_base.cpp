#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "game.h"
#include "enginecallback.h"

#include "mod_base.h"
#include "player/player_mod_strategy.h"

namespace sv {

void IBaseMod::InstallPlayerModStrategy(CBasePlayer *player)
{
	std::unique_ptr<CPlayerModStrategy_Default> up(new CPlayerModStrategy_Default(player));
	player->m_pModStrategy = std::move(up);
}

}
