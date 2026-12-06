//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose:		Pistol - hand gun
//
// $NoKeywords: $
//=============================================================================//

#include "cbase.h"
#include "npcevent.h"
#include "basehlcombatweapon.h"
#include "basecombatcharacter.h"
#include "ai_basenpc.h"
#include "player.h"
#include "gamerules.h"
#include "in_buttons.h"
#include "soundent.h"
#include "game.h"
#include "vstdlib/random.h"
#include "gamestats.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

#define	PISTOL_FASTEST_REFIRE_TIME		0.1f
#define	PISTOL_FASTEST_DRY_REFIRE_TIME	0.22f

#define	PISTOL_ACCURACY_SHOT_PENALTY_PRIMARY	0.3f
#define	PISTOL_ACCURACY_SHOT_PENALTY_SECONDARY	0.5f

#define	PISTOL_ACCURACY_DECAY_TIME_PRIMARY		0.15f
#define	PISTOL_ACCURACY_DECAY_TIME_SECONDARY	0.1f

#define	PISTOL_ACCURACY_MAXIMUM_PENALTY_TIME	10.0f

//ConVar	pistol_use_new_accuracy( "pistol_use_new_accuracy", "1" );
ConVar sk_pistol_can_secondary_attack("sk_pistol_can_secondary_attack", "1" );
extern ConVar hl2r_bullet_tracer_freq;
extern ConVar hl2r_new_screenshake_effects;

//-----------------------------------------------------------------------------
// CWeaponPistol
//-----------------------------------------------------------------------------
class CWeaponPistol : public CBaseHLCombatWeapon
{
	DECLARE_DATADESC();

public:
	DECLARE_CLASS( CWeaponPistol, CBaseHLCombatWeapon );

	CWeaponPistol(void);

	DECLARE_SERVERCLASS();

	void	Precache( void );
	void	ItemPostFrame( void );
	void	ItemPreFrame( void );
	void	ItemBusyFrame( void );

	void	PostFirePrimaryShot( void );
	void	PostFireSecondaryShot( void );

	bool	SecondaryUsesPrimaryAmmo( void ) { return true; }
	WeaponSound_t GetSecondaryWeaponSound( void ) { return SINGLE; }

	bool	Reload();
	void	AddViewKick( void );
	void	DryFire( void );
	int		GetNpcAttackAnimEvent( void ) { return EVENT_WEAPON_PISTOL_FIRE; }

	void	UpdatePenaltyTime( void );

	int		CapabilitiesGet( void ) { return bits_CAP_WEAPON_RANGE_ATTACK1; }
	Activity	GetPrimaryAttackActivity( void );
	Activity	GetSecondaryAttackActivity( void );
	/*
	virtual const Vector& GetBulletSpread( void )
	{		
		// Handle NPCs first
		static Vector npcCone;
		npcCone = VECTOR_CONE_3DEGREES;
		
		if ( GetOwner() && GetOwner()->IsNPC() )
			return npcCone;
			
		static Vector cone;
		cone = VECTOR_CONE_1DEGREES;
		return cone;
	}
	*/
#ifndef USE_NEW_PROFICIENCY_SYSTEM
	virtual int		GetMinBurst(){ return 2;}
	virtual int		GetMaxBurst(){ return 4;}
	virtual float	GetMinRestTime(){ return 0.6; };
	virtual float	GetMaxRestTime(){ return 1.0; };
#endif
	/*
	virtual float GetFireRate( void ) 
	{
		return 0.17f; 
	}
	*/
	DECLARE_ACTTABLE();

private:
	float	m_flLastAttackTime;

	float	m_flAccuracyPenalty;
	float	m_flAccuracyPenaltyDecayTime;

//	int		m_nNumShotsFired;
	int		m_nFireMode;
};


IMPLEMENT_SERVERCLASS_ST(CWeaponPistol, DT_WeaponPistol)
END_SEND_TABLE()

LINK_ENTITY_TO_CLASS( weapon_pistol, CWeaponPistol );
PRECACHE_WEAPON_REGISTER( weapon_pistol );

BEGIN_DATADESC( CWeaponPistol )

	DEFINE_FIELD( m_flLastAttackTime,		FIELD_TIME ),
	DEFINE_FIELD( m_flAccuracyPenalty,		FIELD_FLOAT ),
	DEFINE_FIELD( m_flAccuracyPenaltyDecayTime,		FIELD_FLOAT ),
//	DEFINE_FIELD( m_nNumShotsFired,			FIELD_INTEGER ),
	DEFINE_FIELD( m_nFireMode,			FIELD_INTEGER ),

END_DATADESC()

acttable_t	CWeaponPistol::m_acttable[] = 
{
	{ ACT_IDLE,						ACT_IDLE_PISTOL,				true },
	{ ACT_IDLE_ANGRY,				ACT_IDLE_ANGRY_PISTOL,			true },
	{ ACT_RANGE_ATTACK1,			ACT_RANGE_ATTACK_PISTOL,		true },
	{ ACT_RELOAD,					ACT_RELOAD_PISTOL,				true },
	{ ACT_WALK_AIM,					ACT_WALK_AIM_PISTOL,			true },
	{ ACT_RUN_AIM,					ACT_RUN_AIM_PISTOL,				true },
	{ ACT_GESTURE_RANGE_ATTACK1,	ACT_GESTURE_RANGE_ATTACK_PISTOL,true },
	{ ACT_RELOAD_LOW,				ACT_RELOAD_PISTOL_LOW,			false },
	{ ACT_RANGE_ATTACK1_LOW,		ACT_RANGE_ATTACK_PISTOL_LOW,	false },
	{ ACT_COVER_LOW,				ACT_COVER_PISTOL_LOW,			false },
	{ ACT_RANGE_AIM_LOW,			ACT_RANGE_AIM_PISTOL_LOW,		false },
	{ ACT_GESTURE_RELOAD,			ACT_GESTURE_RELOAD_PISTOL,		false },
	{ ACT_WALK,						ACT_WALK_PISTOL,				false },
	{ ACT_RUN,						ACT_RUN_PISTOL,					false },
};


IMPLEMENT_ACTTABLE( CWeaponPistol );

//-----------------------------------------------------------------------------
// Purpose: Constructor
//-----------------------------------------------------------------------------
CWeaponPistol::CWeaponPistol( void )
{
	m_flAccuracyPenalty = 0.0f;

	m_fMinRange1		= 0;
	m_fMaxRange1		= 1000;

	m_bFiresUnderwater	= true;
	m_bAltFiresUnderwater = true;
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::Precache( void )
{
	BaseClass::Precache();
}

//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
void CWeaponPistol::DryFire( void )
{
	WeaponSound( EMPTY );
	SendWeaponAnim( ACT_VM_DRYFIRE );

	m_flNextPrimaryAttack		= gpGlobals->curtime + SequenceDuration();
	m_flNextSecondaryAttack		= gpGlobals->curtime + SequenceDuration();
}

//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
void CWeaponPistol::PostFirePrimaryShot( void )
{
	CBasePlayer *pOwner = ToBasePlayer( GetOwner() );
	if ( pOwner == NULL )
	    return;

	BaseClass::PostFirePrimaryShot();

	// Register a muzzleflash for the AI
	pOwner->SetMuzzleFlashTime( gpGlobals->curtime + 0.5 );
	CSoundEnt::InsertSound( SOUND_COMBAT, GetAbsOrigin(), SOUNDENT_VOLUME_PISTOL, 0.1, GetOwner() );

	m_nFireMode = FIREMODE_SEMI;
	m_flLastAttackTime = gpGlobals->curtime;

	m_flAccuracyPenalty += (PISTOL_ACCURACY_SHOT_PENALTY_PRIMARY * 0.75);
	m_flAccuracyPenaltyDecayTime = gpGlobals->curtime + PISTOL_ACCURACY_DECAY_TIME_PRIMARY;
}
//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::PostFireSecondaryShot( void )
{
	if ( !sk_pistol_can_secondary_attack.GetBool() )
		return;
	
	CBasePlayer *pOwner = ToBasePlayer( GetOwner() );
	if ( pOwner == NULL )
	    return;

	// Register a muzzleflash for the AI
	pOwner->SetMuzzleFlashTime( gpGlobals->curtime + 0.5 );
	CSoundEnt::InsertSound( SOUND_COMBAT, GetAbsOrigin(), SOUNDENT_VOLUME_PISTOL, 0.1, GetOwner() );

	m_nFireMode = FIREMODE_FULLAUTO;
	m_flLastAttackTime = gpGlobals->curtime;

	// Add an accuracy penalty which can move past our maximum penalty time if we're really spastic
	m_flAccuracyPenalty += (PISTOL_ACCURACY_SHOT_PENALTY_PRIMARY * 0.75);
	m_flAccuracyPenaltyDecayTime = gpGlobals->curtime + PISTOL_ACCURACY_DECAY_TIME_PRIMARY;
}
//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
bool CWeaponPistol::Reload()
{
	m_flAccuracyPenalty = 0.0f;
//	WeaponSound(RELOAD);

	return BaseClass::Reload();
}
//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::UpdatePenaltyTime( void )
{
	CBasePlayer *pOwner = ToBasePlayer( GetOwner() );

	if ( pOwner == NULL )
		return;
	
	if ( pOwner->m_nButtons & IN_ATTACK )
		return;
	
	if ( pOwner->m_nButtons & IN_ATTACK2 )
		return;
	
	// Check our penalty time decay
	if ( m_flAccuracyPenaltyDecayTime < gpGlobals->curtime )
	{
		m_flAccuracyPenalty -= (gpGlobals->frametime * 20);
		m_flAccuracyPenalty = clamp( m_flAccuracyPenalty, 0.0f, PISTOL_ACCURACY_MAXIMUM_PENALTY_TIME );
	}
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::ItemPreFrame( void )
{
	UpdatePenaltyTime();

	BaseClass::ItemPreFrame();
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::ItemBusyFrame( void )
{
	UpdatePenaltyTime();

	BaseClass::ItemBusyFrame();
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
void CWeaponPistol::ItemPostFrame( void )
{
	CBasePlayer *pOwner = ToBasePlayer( GetOwner() );
	if ( pOwner == NULL )
		return;

	if ( (pOwner->m_nButtons & IN_ATTACK) && m_flNextPrimaryAttack < gpGlobals->curtime && m_iClip1 <= 0 && !m_bInReload )
	{
		if (!m_bFireOnEmpty)
			DryFire();

		HandleFireOnEmpty();
	}

	if ( (pOwner->m_nButtons & IN_ATTACK2) && m_flNextSecondaryAttack < gpGlobals->curtime && m_iClip1 <= 0 && !m_bInReload )
	{
		if (!m_bFireOnEmpty)
			DryFire();

		HandleFireOnEmpty();
	}

	BaseClass::ItemPostFrame();
}

//-----------------------------------------------------------------------------
// Purpose: 
// Output : int
//-----------------------------------------------------------------------------
Activity CWeaponPistol::GetPrimaryAttackActivity( void )
{
/*	if ( m_nNumShotsFired < 1 )
		return ACT_VM_PRIMARYATTACK;

	if ( m_nNumShotsFired < 5 )
		return ACT_VM_RECOIL1;

	if ( m_nNumShotsFired < 10 )
		return ACT_VM_RECOIL2;
*/
	return ACT_VM_RECOIL3;
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
Activity CWeaponPistol::GetSecondaryAttackActivity( void )
{
	return ACT_VM_RECOIL3;
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CWeaponPistol::AddViewKick( void )
{
	CBasePlayer *pPlayer  = ToBasePlayer( GetOwner() );
	
	if ( pPlayer == NULL )
		return;

	pPlayer->ViewPunchScale(0.75);

	QAngle	viewPunch;
	if ( m_nFireMode == FIREMODE_SEMI )
	{
		viewPunch.x = -0.37f;
		viewPunch.y = random->RandomFloat( -0.1f,  0.1f );
		viewPunch.z = 0.0f;
	
  		//Find how far into our accuracy degradation we are
		float limit = PISTOL_ACCURACY_MAXIMUM_PENALTY_TIME;
		float scale = 7.5;
	
		float duration = MIN( m_flAccuracyPenalty, limit );
		float kickPerc = duration / (limit / scale);
	
		viewPunch.x *= (1.0f + kickPerc);
		viewPunch.y *= (1.0f + ( kickPerc * 0.5 ));
	}
	else
	{
		viewPunch.x = -0.6f;
		viewPunch.y = random->RandomFloat( -0.1f,  0.1f );
		viewPunch.z = 0.0f;
	
  		//Find how far into our accuracy degradation we are
		float limit = PISTOL_ACCURACY_MAXIMUM_PENALTY_TIME;
		float scale = 10;
	
		float duration = MIN( m_flAccuracyPenalty, limit );
		float kickPerc = duration / (limit / scale);
	
		viewPunch.x *= (1.0f + kickPerc);
		viewPunch.y *= (1.0f + ( kickPerc * 2 ));
	}

	//Add it to the view punch
	pPlayer->ViewPunch( viewPunch );

	float limit = PISTOL_ACCURACY_MAXIMUM_PENALTY_TIME;
	float flShakeMult = RemapVal( m_flAccuracyPenalty, 0.0f, limit, 0.2f, 1.0f);

	if ( hl2r_new_screenshake_effects.GetBool() )
		UTIL_ScreenShake( pPlayer->GetAbsOrigin(), 6.0f * flShakeMult, 150.0, 0.25, 128, SHAKE_START );
}
