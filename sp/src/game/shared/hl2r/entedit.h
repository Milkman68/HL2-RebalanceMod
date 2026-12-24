#ifndef entedit
#define entedit
#ifdef _WIN32
#pragma once
#endif
	void RefreshEnteditFiles( void );
	void RunEnteditOnEntity( CBaseEntity *pEntity );

#ifndef CLIENT_DLL
	void RunEntAddOnMap( const char* pMapName );
#endif
#endif