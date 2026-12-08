//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose:		Projectile shot from the AR2 
//
// $Workfile:     $
// $Date:         $
//
//-----------------------------------------------------------------------------
// $Log: $
//
// $NoKeywords: $
//=============================================================================//

#ifndef	WEAPONAR2_H
#define	WEAPONAR2_H

#include "basegrenade_shared.h"
#include "basehlcombatweapon.h"

class CWeaponAR2 : public CHLSelectFireMachineGun
{
public:
	DECLARE_CLASS( CWeaponAR2, CHLSelectFireMachineGun );

	CWeaponAR2();

	DECLARE_SERVERCLASS();

	void	ItemPostFrame( void );
	void	Precache( void );
	
	void	PreSecondaryAttack( void );
	void	PostSecondaryAttack( void );
	void	FireSecondaryShot( void );

	int		GetNpcAttackAnimEvent( void )				{ return EVENT_WEAPON_AR2; }
	int		GetSecondaryNpcAttackAnimEvent( void )	{ return EVENT_WEAPON_AR2_ALTFIRE; }
	void	FireSecondaryNpcAttack( CBaseCombatCharacter *pOperator, bool bUseWeaponAngles );

	float	GetFireDurationDecayMult ( void ) { return 100; }

	bool	CanHolster( void );
	bool	Reload( void );

	int		CapabilitiesGet( void ) { return bits_CAP_WEAPON_RANGE_ATTACK1; }

	Activity	GetPrimaryAttackActivity( void );

	ADD_PARAMETER_SECONDARY_ONLY(	ChargeTime,			"charge_time",		float, GetScriptFloat,, true);
	ADD_PARAMETER_SECONDARY_ONLY(	Timer,				"timer",			float, GetScriptFloat,, true);
	ADD_PARAMETER_SECONDARY_ONLY(	ProjectileSpeed,	"projectile_speed",	float, GetScriptFloat,, true);

#ifndef USE_NEW_PROFICIENCY_SYSTEM
	const WeaponProficiencyInfo_t *GetProficiencyValues();
#endif

protected:

	float					m_flDelayedFire;
	bool					m_bShotDelayed;
	int						m_nVentPose;
	
	DECLARE_ACTTABLE();
	DECLARE_DATADESC();
};


#endif	//WEAPONAR2_H
