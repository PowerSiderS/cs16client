#pragma once

#ifndef CLIENT_DLL
typedef struct edict_s edict_t;
typedef struct entvars_s entvars_t;
#endif

template<class T> struct type_identity { using type = T; };

#ifdef CLIENT_DLL
#define DECLEAR_ENTITY_CLASS(DLLClassName)
#define LINK_ENTITY_TO_CLASS(mapClassName, DLLClassName)
#else
namespace sv {
int MoE_EntityFactory(edict_t* pent, const char* szName);

struct EntityMetaData
{
	int DeclearLine;
	const char* ClassName;
	void(* GetClassPtr)(entvars_t*);
};

template<class T> int REMEMBER_TO_ADD_IN_cbase_typelist_h_() { return 2; }
}

#define DECLEAR_ENTITY_CLASS(DLLClassName) \
	class DLLClassName; \
	template int REMEMBER_TO_ADD_IN_cbase_typelist_h_<DLLClassName>(); \
	extern EntityMetaData GetEntityMetaDataFor(type_identity<DLLClassName>); 
#define LINK_ENTITY_TO_CLASS(mapClassName, DLLClassName) \
	extern "C" EXPORT void mapClassName(entvars_t *pev) { GetClassPtr<DLLClassName>(pev); } \
	extern template int REMEMBER_TO_ADD_IN_cbase_typelist_h_<DLLClassName>(); \
	EntityMetaData GetEntityMetaDataFor(type_identity<DLLClassName>) { return { REMEMBER_TO_ADD_IN_cbase_typelist_h_<DLLClassName>(), #mapClassName, &mapClassName }; }
#endif
