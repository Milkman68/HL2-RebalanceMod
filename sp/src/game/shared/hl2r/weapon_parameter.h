#ifndef hl2r_weaponvalues
#define hl2r_weaponvalues
#ifdef _WIN32
#pragma once
#endif

#include "cbase.h"

#define WPNDATA_INVALID -1

enum eWeaponParamValueType
{
	TYPE_NONE = 0,
	TYPE_BOOL,
	TYPE_INT,
	TYPE_FLOAT,
	TYPE_VECTOR2,
	TYPE_VECTOR3,
	TYPE_VECTOR4,
	TYPE_VECTOR6,
	TYPE_VECTOR8,
};


class WeaponParameter_t
{
public:
	WeaponParameter_t(eWeaponParamValueType inittype, const char *initname, int initmaxvalues);
	void					InitValues();
	void					CopyValues(WeaponParameter_t *table);
	void					Debug();

public:
	void					*ptr;
	eWeaponParamValueType	type;
	char					name[48];
	int						maxvalues;
};

class WeaponParameterList_t
{
public:
	void					Init();

	int						GetParameterIndex(eWeaponParamValueType type, const char *name);
	template <typename T> T GetParameterValue(int index,int valueindex) { return ((T*)m_ParameterList->Element(index)->ptr)[valueindex]; }
	void					CopyList(WeaponParameterList_t *newlist);

	void					Debug(const char *listname);

public:
	CUtlVector<WeaponParameter_t *> *m_ParameterList;
};

struct WpnVector6
{
	Vector		vec1;
	Vector		vec2;
};

struct WpnVector8
{
	Vector4D		vec1;
	Vector4D		vec2;
};

struct WeaponParameterInfo_t
{
	eWeaponParamValueType	type;
	int						maxvalues;
	const char				*name;
};
WeaponParameterInfo_t GetWeaponParameterInfo( int index );
WeaponParameterInfo_t GetWeaponParameterInfo( const char *name );

#endif