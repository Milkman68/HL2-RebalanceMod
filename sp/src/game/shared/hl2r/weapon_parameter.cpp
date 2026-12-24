#include "cbase.h"
#include "weapon_parameter.h"

//-----------------------------------------------------------------------------
// WeaponParameterInfo_t:
//-----------------------------------------------------------------------------
static WeaponParameterInfo_t WpnParamInfo[] =
{
	// General Parameters
	{ TYPE_INT,			1,		"firecount" },
	{ TYPE_FLOAT,		1,		"fireinterval" },
	{ TYPE_FLOAT,		1,		"fireinterval_semiauto" },
	{ TYPE_BOOL,		1,		"fireinterval_add_animtime" },
	{ TYPE_FLOAT,		1,		"firerate" },
	{ TYPE_INT,			1,		"bullets" },
	{ TYPE_INT,			1,		"ammo_drain" },
	{ TYPE_BOOL,		1,		"ammo_drain_per_attack" },
	{ TYPE_BOOL,		1,		"sound_per_attack" },
	{ TYPE_VECTOR3,		1,		"spreadcone" },

	// Viewpunch Parameters
	{ TYPE_VECTOR8,		1,		"viewpunch" },
	{ TYPE_VECTOR8,		1,		"viewpunch_max" },
	{ TYPE_FLOAT,		1,		"viewpunch_penalty_percent" },
	{ TYPE_FLOAT,		1,		"viewpunch_penalty_length" },
	{ TYPE_FLOAT,		1,		"viewpunch_curve" },
	{ TYPE_FLOAT,		1,		"viewpunch_curve_penalty_decay_time" },

	{ TYPE_VECTOR4,		1,		"viewsnap" },
	{ TYPE_VECTOR4,		1,		"viewsnap_max" },
	{ TYPE_FLOAT,		1,		"viewshake_scale" },

	// Misc Parameters
	{ TYPE_FLOAT,		1,		"charge_time" },
	{ TYPE_FLOAT,		1,		"timer" },
	{ TYPE_FLOAT,		1,		"range" },
	{ TYPE_FLOAT,		1,		"projectile_speed" },

	// Shotgun Parameters
	{ TYPE_BOOL,		1,		"needspump" },
	{ TYPE_FLOAT,		1,		"pump_delay" },

	// NPC Parameters
	{ TYPE_BOOL,		1,		"prevent_empty_ammo" },

	// Last index
	{ TYPE_NONE, 0, "" },
};


WeaponParameterInfo_t GetWeaponParameterInfo( const char *name )
{
	int i = 0;
	while ( WpnParamInfo[i].type != TYPE_NONE )
	{
		if ( !Q_stricmp( WpnParamInfo[i].name, name ) )
		{
			return WpnParamInfo[i];
		}
		i++;
	}

	DevMsg("Failed to get WeaponParameterInfo for name: [%s]\n", name);
	return WpnParamInfo[i];
}

WeaponParameterInfo_t GetWeaponParameterInfo( int index )
{
	int i = 0;
	while ( WpnParamInfo[i].type != TYPE_NONE )
	{
		if ( i == index )
		{
			return WpnParamInfo[i];
		}
		i++;
	}

	DevMsg("Failed to get WeaponParameterInfo for index: [%i]\n", index);
	return WpnParamInfo[i];
}

//-----------------------------------------------------------------------------
// WeaponParameter_t:
//-----------------------------------------------------------------------------

WeaponParameter_t::WeaponParameter_t(eWeaponParamValueType inittype, const char *initname, int initmaxvalues)
{
	type = inittype;
	V_strcpy(name, initname);
	maxvalues = initmaxvalues;
	ptr = nullptr;

	switch(type)
	{
	case TYPE_BOOL:
		ptr = new bool[maxvalues];
		break;
	case TYPE_INT:
		ptr = new int[maxvalues];
		break;
	case TYPE_FLOAT:
		ptr = new float[maxvalues];
		break;
	case TYPE_VECTOR2:
		ptr = new Vector2D[maxvalues];
		break;
	case TYPE_VECTOR3:
		ptr = new Vector[maxvalues];
		break;
	case TYPE_VECTOR4:
		ptr = new Vector4D[maxvalues];
		break;
	case TYPE_VECTOR6:
		ptr = new WpnVector6[maxvalues];
		break;
	case TYPE_VECTOR8:
		ptr = new WpnVector8[maxvalues];
		break;
	}

	if(ptr != nullptr)
		InitValues();
}

void WeaponParameter_t::InitValues()
{
	switch(type)
	{
	case TYPE_BOOL:
		for(int i = 0; i < maxvalues; i++)
			((bool*)ptr)[i] = false;
		break;
	case TYPE_INT:
		for(int i = 0; i < maxvalues; i++)
			((int*)ptr)[i] = -1;
		break;
	case TYPE_FLOAT:
		for(int i = 0; i < maxvalues; i++)
			((float*)ptr)[i] = -1.0f;
		break;
	case TYPE_VECTOR2:
		for(int i = 0; i < maxvalues; i++)
			((Vector2D*)ptr)[i] = vec2_origin;
		break;
	case TYPE_VECTOR3:
		for(int i = 0; i < maxvalues; i++)
			((Vector*)ptr)[i] = vec3_origin;
		break;
	case TYPE_VECTOR4:
		for(int i = 0; i < maxvalues; i++)
			((Vector4D*)ptr)[i] = vec4_origin;
		break;
	case TYPE_VECTOR6:
		for(int i = 0; i < maxvalues; i++)
		{
			((WpnVector6*)ptr)[i].vec1 = vec3_origin;
			((WpnVector6*)ptr)[i].vec2 = vec3_origin;
		}
		break;
	case TYPE_VECTOR8:
		for(int i = 0; i < maxvalues; i++)
		{
			((WpnVector8*)ptr)[i].vec1 = vec4_origin;
			((WpnVector8*)ptr)[i].vec2 = vec4_origin;
		}
		break;
	}
}

void WeaponParameter_t::CopyValues(WeaponParameter_t *parameter)
{
	switch(type)
	{
	case TYPE_BOOL:
		for(int i = 0; i < maxvalues; i++)
			((bool*)ptr)[i] = ((bool*)parameter->ptr)[i];
		break;
	case TYPE_INT:
		for(int i = 0; i < maxvalues; i++)
			((int*)ptr)[i] = ((int*)parameter->ptr)[i];
		break;
	case TYPE_FLOAT:
		for(int i = 0; i < maxvalues; i++)
			((float*)ptr)[i] = ((float*)parameter->ptr)[i];
		break;
	case TYPE_VECTOR2:
		for(int i = 0; i < maxvalues; i++)
			((Vector2D*)ptr)[i] = ((Vector2D*)parameter->ptr)[i];
		break;
	case TYPE_VECTOR3:
		for(int i = 0; i < maxvalues; i++)
			((Vector*)ptr)[i] = ((Vector*)parameter->ptr)[i];
		break;
	case TYPE_VECTOR4:
		for(int i = 0; i < maxvalues; i++)
			((Vector4D*)ptr)[i] = ((Vector4D*)parameter->ptr)[i];
		break;
	case TYPE_VECTOR6:
		for(int i = 0; i < maxvalues; i++)
		{
			((WpnVector6*)ptr)[i].vec1 = ((WpnVector6*)parameter->ptr)[i].vec1;
			((WpnVector6*)ptr)[i].vec2 = ((WpnVector6*)parameter->ptr)[i].vec2;
		}
		break;
	case TYPE_VECTOR8:
		for(int i = 0; i < maxvalues; i++)
		{
			((WpnVector8*)ptr)[i].vec1 = ((WpnVector8*)parameter->ptr)[i].vec1;
			((WpnVector8*)ptr)[i].vec2 = ((WpnVector8*)parameter->ptr)[i].vec2;
		}
		break;
	}
}

void WeaponParameter_t::Debug()
{
	DevMsg("Type is: (%i)\nName is (%s)\nMaxvalues is (%i)\n",type,name,maxvalues);

	if(type == TYPE_BOOL)
	{
		for(int i = 0; i < maxvalues; i++)
		{
			if(((bool*)ptr)[i] == false)
				DevMsg("ptr is (false)\n");
			else
				DevMsg("ptr is (true)\n");
		}
	}
	if(type == TYPE_INT)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%i)\n",((int*)ptr)[i]);
	}
	if(type == TYPE_FLOAT)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f)\n",((float*)ptr)[i]);
	}
	if(type == TYPE_VECTOR2)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f, %f)\n",((Vector2D*)ptr)[i].x,((Vector2D*)ptr)[i].y);
	}
	if(type == TYPE_VECTOR3)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f, %f, %f)\n",
				((Vector*)ptr)[i].x,((Vector*)ptr)[i].y,((Vector*)ptr)[i].z);
	}
	if(type == TYPE_VECTOR4)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f, %f, %f, %f)\n",((Vector4D*)ptr)[i].x,((Vector4D*)ptr)[i].y,((Vector4D*)ptr)[i].z,((Vector4D*)ptr)[i].w);
	}
	if(type == TYPE_VECTOR6)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f, %f, %f, %f, %f, %f)\n",
				((WpnVector6*)ptr)[i].vec1.x,((WpnVector6*)ptr)[i].vec1.y,((WpnVector6*)ptr)[i].vec1.z,
				((WpnVector6*)ptr)[i].vec2.x,((WpnVector6*)ptr)[i].vec2.y,((WpnVector6*)ptr)[i].vec2.z);
	}
	if(type == TYPE_VECTOR8)
	{
		for(int i = 0; i < maxvalues; i++)
			DevMsg("ptr is (%f, %f, %f, %f, %f, %f, %f, %f)\n",
				((WpnVector8*)ptr)[i].vec1.x,((WpnVector8*)ptr)[i].vec1.y,((WpnVector8*)ptr)[i].vec1.z,((WpnVector8*)ptr)[i].vec1.w,
				((WpnVector8*)ptr)[i].vec2.x,((WpnVector8*)ptr)[i].vec2.y,((WpnVector8*)ptr)[i].vec2.z,((WpnVector8*)ptr)[i].vec2.w);
	}
	DevMsg("\n");
}
//-----------------------------------------------------------------------------
// WeaponParameterList_t:
//-----------------------------------------------------------------------------
void WeaponParameterList_t::Init()
{
	m_ParameterList = new CUtlVector<WeaponParameter_t *>;
	m_ParameterList->AddToTail( new WeaponParameter_t(TYPE_NONE, "none", -1) );
}

int WeaponParameterList_t::GetParameterIndex(eWeaponParamValueType type, const char *name)
{
	int iListSize = m_ParameterList->Count();
	for(int i = 0; i < iListSize; i++)
	{
		// Check if this value is the one we're looking for
		if( !Q_stricmp( m_ParameterList->Element(i)->name, name )
			&& m_ParameterList->Element(i)->type == type)
		{
			return i;
		}
	}

	return WPNDATA_INVALID;
}

void WeaponParameterList_t::CopyList(WeaponParameterList_t *newlist)
{
	CUtlVector<WeaponParameter_t *> *list = newlist->m_ParameterList;

	// Copy all primary values by default to our npc values.
	for(int i = 0; i < list->Count(); i++)
	{
		WeaponParameter_t *copiedParameter = new WeaponParameter_t(list->Element(i)->type, list->Element(i)->name, list->Element(i)->maxvalues);

		// HACK!! This is scary as CUtlVector's aren't meant to do this, but i think it should be fine as its a small function?
		copiedParameter->CopyValues(list->Element(i));
		m_ParameterList->AddToTail(copiedParameter);

		// HACKHACK! Again... we need to add and remove invalid parameters.
		m_ParameterList->AddToTail( new WeaponParameter_t(TYPE_NONE, "none", -1));
	}

	// Manually remove all invalid elements.
	for( int i = 0; i < m_ParameterList->Count(); i++)
	{
		if ( m_ParameterList->Element(i)->type == TYPE_NONE )
			m_ParameterList->Remove(i);
	}
}

ConVar weapon_parameter_debug( "weapon_parameter_debug", "0", FCVAR_REPLICATED );
void WeaponParameterList_t::Debug(const char *listname)
{
	if ( !weapon_parameter_debug.GetBool() )
		return;

	DevMsg("START OF DEBUGSECTION FOR [%s]\nCount is [%i]\nValues are:\n\n",listname,m_ParameterList->Count());
	for(int i = 0; i < m_ParameterList->Count(); i++)
		m_ParameterList->Element(i)->Debug();

	DevMsg("END OF DEBUGSECTION FOR [%s]\n\n\n",listname);
}