#ifndef hl2r_utils
#define hl2r_utils
#ifdef _WIN32
#pragma once
#endif

#ifdef CLIENT_DLL
bool	RemoveFilesInDirectory( const char *pDir, const char *pSearch );


enum
{
	OVERRIDE_TARGET_DIR = 0,
	OVERRIDE_START_DIR = 1
};
bool	MoveDirectory(	const char *pDirFolder,
						const char *pDir, 
						const char *pTargetDir, 
						CUtlVector<const char *> *pIgnoreList = NULL, 
						bool bOverrideMode = OVERRIDE_TARGET_DIR );
bool	MoveFilesInDirectory( const char *pDir, 
						const char *pTargetDir, 
						CUtlVector<const char *> *pIgnoreList = NULL, 
						bool bOverrideMode = OVERRIDE_TARGET_DIR );

void	OpenDirectoryInFileExplorer( const char *pDirectory );


const char	*GetSteamAppsDir(void);
#endif
char*		ReadFileIntoBuffer( const char *pFilePath, int &len );
float		atof_advanced( const char *pStr, bool leftdominant = true );
bool		ParseSplitString( const char *pStr, char *pLeft, char *pRight);
char		*VarArgs_replicated( PRINTF_FORMAT_STRING const char *format, ... );
float		UTIL_RandomSign( float val );
#endif