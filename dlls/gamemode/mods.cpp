#include "extdll.h"
#include "util.h"
#include "cbase.h"
#include "player.h"
#include "mods.h"
#include "mod_none.h"

namespace sv {

DLL_GLOBAL IBaseMod *g_pModRunning = nullptr;

void InstallBteMod(const char *name)
{
	g_pModRunning = new CMod_None;
}

}
