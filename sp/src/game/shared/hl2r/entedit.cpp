#include "cbase.h"
#include "hl2r/entedit.h"
#include "hl2r/hl2r_utils.h"
#include "filesystem.h"
#ifndef CLIENT_DLL
#include "mapentities.h"
#endif

#define ENTEDIT_MAX_KEY 128

// Map entity add system.
ConVar entadd_enable( "entadd_enable", "1", FCVAR_REPLICATED );

// I would honestly like to make this better, but given how the options system works,
// (which i don't really think is built for stuff like this) this is a good enough solution for now
#define MAX_ENTEDIT_CONVARS 10
ConVar entedit_file_1( "entedit_file_1",	"1", FCVAR_REPLICATED );
ConVar entedit_file_2( "entedit_file_2",	"0", FCVAR_REPLICATED );
ConVar entedit_file_3( "entedit_file_3",	"0", FCVAR_REPLICATED );
ConVar entedit_file_4( "entedit_file_4",	"0", FCVAR_REPLICATED );
ConVar entedit_file_5( "entedit_file_5",	"0", FCVAR_REPLICATED );
ConVar entedit_file_6( "entedit_file_6",	"0", FCVAR_REPLICATED );
ConVar entedit_file_7( "entedit_file_7",	"0", FCVAR_REPLICATED );
ConVar entedit_file_8( "entedit_file_8",	"0", FCVAR_REPLICATED );
ConVar entedit_file_9( "entedit_file_9",	"0", FCVAR_REPLICATED );
ConVar entedit_file_10( "entedit_file_10",	"0", FCVAR_REPLICATED );


ConVar entedit_enable( "entedit_enable", "1", FCVAR_REPLICATED );
ConVar entedit_debug( "entedit_debug", "0", FCVAR_REPLICATED );

enum eConnectorType
{
	CONNECTOR_AND = 0,
	CONNECTOR_OR,
};

enum eLastHeaderState
{
	STATE_NONE = 0,
	STATE_SUCCESSFUL,
	STATE_FAILED
};

struct EnteditConditionsBlock_t
{
	CUtlVector<bool> conditions;	// Conditions within this block
	CUtlVector<eConnectorType> connectors;

	bool AllConditionsTrue()
	{
		bool bRetAnd = true;
		bool bRetOr = false;

		for (int i = 0; i < conditions.Count(); i++)
		{
			int iConnectorIndex = i - 1;
			if ( iConnectorIndex == -1 )
			{
				if ( !conditions[i] )
					bRetAnd = false;
			}
			else if ( connectors.IsValidIndex(iConnectorIndex) && connectors[iConnectorIndex] == CONNECTOR_AND )
			{
				// If a single AND is false then all are false.
				if ( !conditions[i] )
					bRetAnd = false;
			}
			else if ( connectors.IsValidIndex(iConnectorIndex) && connectors[iConnectorIndex] == CONNECTOR_OR )
			{	
				// If a single OR is true then all are true.
				if ( conditions[i] )
					bRetOr = true;
			}
			else
			{
				Error("Warning! Entedit header token has invalid number of connectors!\n");
			}
		}

		return bRetAnd || bRetOr;
	}
};

//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool ParseConditional( char *pToken, char *pOperator, char *pRight)
{
	pToken = strtok(NULL, " ");

	// Go to the next token to get the operator
	Q_strcpy(pOperator, pToken);

	pToken = strtok(NULL, " ");

	// Go to the next token to get the right side
	Q_strcpy(pRight, pToken);

	return true;
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool ParseConditional( char *pToken, char *pLeft, char *pOperator, char *pRight)
{
	pToken = strtok(NULL, " ");

	// Go to the next token to get the left side
	Q_strcpy(pLeft, pToken);

	pToken = strtok(NULL, " ");

	// Go to the next token to get the operator
	Q_strcpy(pOperator, pToken);

	pToken = strtok(NULL, " ");

	// Go to the next token to get the right side
	Q_strcpy(pRight, pToken);

	return true;
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool EvaluateConditional( const char *pLeft, const char *pOperator, const char *pRight)
{
	// Partially equal
	if ( !Q_stricmp(pOperator, "=") )
		return V_strstr( pLeft, pRight ) != 0;

	// Fully equal
	if ( !Q_stricmp(pOperator, "==") )
		return !(Q_stricmp( pLeft, pRight ));

	// Not partially equal
	if ( !Q_stricmp(pOperator, "!=") )
		return V_strstr( pLeft, pRight ) == 0;

	// Not fully equal
	if ( !Q_stricmp(pOperator, "!==") )
		return Q_stricmp( pLeft, pRight ) != 0;

	// Lesser than
	if ( !Q_stricmp(pOperator, "<") )
		return atof_advanced(pLeft) < atof_advanced(pRight);

	// Lesser than or equal to
	if ( !Q_stricmp(pOperator, "<=") )
		return atof_advanced(pLeft) <= atof_advanced(pRight);

	// Greater than
	if ( !Q_stricmp(pOperator, ">") )
		return atof_advanced(pLeft) > atof_advanced(pRight);

	// Greater than or equal to
	if ( !Q_stricmp(pOperator, ">=") )
		return atof_advanced(pLeft) >= atof_advanced(pRight);

	return -1;
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool GetKeyConditional(char *pszToken)
{
	if (!Q_stricmp(pszToken, "mapname"))
		return true;

	if (!Q_stricmp(pszToken, "key_get"))
		return true;

	if (V_stristr(pszToken, "rnd_chance"))
		return true;

	return false;
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool EvaluateKeyConditional(char *pszToken, CBaseEntity *pEntity)
{
	if (!Q_stricmp(pszToken, "mapname"))
	{
		char szOperator[4]; char szRight[256];
		ParseConditional(pszToken, szOperator, szRight);
#ifdef CLIENT_DLL
		return EvaluateConditional(engine->GetLevelName(), szOperator, szRight);
#else
		return EvaluateConditional(STRING(gpGlobals->mapname), szOperator, szRight);
#endif
	}

	if (!Q_stricmp(pszToken, "key_get"))
	{
		char szLeft[256]; char szOperator[4]; char szRight[256];
		ParseConditional(pszToken, szLeft, szOperator, szRight);

		if (!Q_stricmp(szLeft, "name") )
			return EvaluateConditional(pEntity->GetDebugName(), szOperator, szRight);

		char szActualKeyValue[ENTEDIT_MAX_KEY];
		if (pEntity->GetKeyValue(szLeft, szActualKeyValue, ENTEDIT_MAX_KEY))
		{
			return EvaluateConditional(szActualKeyValue, szOperator, szRight);
		}
	}

	if (V_stristr(pszToken, "rnd_chance"))
	{
		pszToken = strtok(NULL, " ");
		if (random->RandomInt(0, 100) <= atof(pszToken))
			return true;
	}

	return false;
}

#define MAX_DEPTH 10
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
bool ParseKeyHeader(KeyValues *pVarKey, CBaseEntity *pEntity, int *lastheaderfailed)
{
	// Iterate through all tokens in our key header
	EnteditConditionsBlock_t headerConditions[MAX_DEPTH];
	int iDepth = 0;
	int iMaxDepth = 0;

	char szHeader[256];
	Q_strcpy( szHeader, pVarKey->GetName() );
	for ( char *pszToken = strtok( szHeader, " " ); pszToken != NULL; pszToken = strtok( NULL, " " ))
	{
		if (!Q_stricmp(pszToken, "("))
		{
			iDepth++;
			iMaxDepth++;

			continue;
		}

		if (!Q_stricmp(pszToken, ")"))
		{
			iDepth--;
			headerConditions[iDepth].conditions.AddToTail( headerConditions[iDepth+1].AllConditionsTrue() );
			continue;
		}

		if (!Q_stricmp(pszToken, "&&"))
		{
			headerConditions[iDepth].connectors.AddToTail(CONNECTOR_AND);
			continue;
		}

		if (!Q_stricmp(pszToken, "||"))
		{
			headerConditions[iDepth].connectors.AddToTail(CONNECTOR_OR);
			continue;
		}

		if (!Q_stricmp(pszToken, "else"))
		{
			if ( iDepth > 0 )
				Error("Warning! Entedit header token [else] inside parenthesis block!\n", pszToken);

			if ( *lastheaderfailed == STATE_NONE )
				Error("Warning! Entedit header token has [else] but has no preceding headers!\n", pszToken);

			headerConditions[iDepth].conditions.AddToTail(*lastheaderfailed == STATE_FAILED);
			continue;
		}

		if ( GetKeyConditional(pszToken) )
		{
			headerConditions[iDepth].conditions.AddToTail(EvaluateKeyConditional(pszToken, pEntity));
			continue;
		}

		Error("Warning! Entedit header token [%s] not a valid keword!\n", pszToken);
	}

	if ( iDepth != 0 )
	{
		Error("Warning! Entedit header [%s] has open parenthesis!\n", pVarKey->GetName());
	}
	
	if ( entedit_debug.GetBool() )
	{
		DevMsg("Key is: %s\n", pVarKey->GetName());
		for (int i = iMaxDepth; i >= 0; i-- )
		{
			DevMsg("Key block [%i] is:	", i);
			for (int j = 0; j < headerConditions[i].conditions.Count(); j++ )
			{
				if ( headerConditions[i].conditions[j] )
				{
					DevMsg("TRUE ");
				}
				else
				{
					DevMsg("FALSE ");
				}

				if ( j+1 != headerConditions[i].conditions.Count() )
				{
					if ( headerConditions[i].connectors[j] == CONNECTOR_AND )
					{
						DevMsg("&& ");
					}
					else if ( headerConditions[i].connectors[j] == CONNECTOR_OR )
					{
						DevMsg("|| ");
					}
				}
			}
			DevMsg("\n");
		}
		DevMsg("\n");
	}

	// Keep track of previous headers successes/faliures for the [else] keyword.
	if ( headerConditions[0].conditions.Count() && !headerConditions[0].AllConditionsTrue() )
	{
		*lastheaderfailed = STATE_FAILED;
		return false;
	}

	*lastheaderfailed = STATE_SUCCESSFUL;
	return true;
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
void ParseKey(KeyValues *pVarKey, CBaseEntity *pEntity)
{
	char szModifier[256];
	char szTargetKey[256];

	// Get the modifier and target key from our KeyValues name
	ParseSplitString(pVarKey->GetName(), szModifier, szTargetKey);

	// Find a specified key and convert a specified value to another.
	if ( !Q_stricmp(szModifier, "key_convert" ) )
	{
		char szTargetValue[256];
		char szNewValue[256];

		// Get the target value and new value from our KeyValues string
		ParseSplitString(pVarKey->GetString(), szTargetValue, szNewValue);

		// Check if this key already exists.
		char szActualKeyValue[ENTEDIT_MAX_KEY];
		if ( !pEntity->GetKeyValue(szTargetKey, szActualKeyValue, ENTEDIT_MAX_KEY) )
		{
		//	// If not, just add our desired key to this entity.
		//	pEntData->InsertValue( szTargetKey, szNewValue );
			return;
		}

		// Does this existing key match the one we want to convert from?
		if ( Q_stricmp(szActualKeyValue, szTargetValue) )
			return;

		pEntity->KeyValue( szTargetKey, szNewValue );
		return;
	}

	// Find a specified key and set its value.
	if ( !Q_stricmp(szModifier, "key_set" ) )
	{
		// Get the new value from our KeyValues string
		char szNewValue[256];
		Q_strcpy(szNewValue, pVarKey->GetString());

		// Check if this key already exists.
		char szActualKeyValue[ENTEDIT_MAX_KEY];
		if ( !pEntity->GetKeyValue(szTargetKey, szActualKeyValue, ENTEDIT_MAX_KEY) )
		{

// Gosh i really thought i needed to modify the mapdata to accomplish this.
// not really that mad tho, this is so much less of a headache.

		//	// If not, just add our desired key to this entity.
		//	pEntData->InsertValue( szTargetKey, szNewValue );
			return;
		}

		pEntity->KeyValue( szTargetKey, szNewValue );
		return;
	}

	Error("Couldn't parse [%s] into a valid key modifier string!\n", pVarKey->GetName());
}
//-----------------------------------------------------------------------------
// Purpose:
//-----------------------------------------------------------------------------
void Parse(KeyValues *pData, CBaseEntity *pEntity, int iLastHeaderFailed)
{
	int *lastheaderfailed = new int;
	*lastheaderfailed = iLastHeaderFailed;

	for ( KeyValues *sub = pData->GetFirstSubKey(); sub; sub = sub->GetNextKey() )
	{
		// If we contain a string, we're not a header.
		if ( !Q_stricmp( sub->GetString(), "") )
		{
			if ( ParseKeyHeader(sub, pEntity, lastheaderfailed) )
				Parse(sub, pEntity, *lastheaderfailed);
		}
		else
		{
			ParseKey(sub, pEntity);
		}
	}

	delete lastheaderfailed;
}

static CUtlVectorFixed< KeyValues *, MAX_ENTEDIT_CONVARS>	m_pEntEditFiles;
void RefreshEnteditFiles( void ) 
{
	KeyValues *m_pEntEditManifest = new KeyValues("EntEditManifest");
	m_pEntEditManifest->LoadFromFile( g_pFullFileSystem, "entities\\entedit\\entedit_manifest.txt", "GAME" );
	if ( m_pEntEditManifest == NULL )
		return;

	m_pEntEditFiles.RemoveAll();
	int numfiles = 0;

	for ( KeyValues *pFile = m_pEntEditManifest->GetFirstSubKey(); pFile; pFile = pFile->GetNextKey() )
	{
		for ( int i = 1; i < MAX_ENTEDIT_CONVARS; i++ )
		{
			ConVarRef var( VarArgs_replicated("entedit_file_%i", i) );
			if ( pFile->GetInt() == var.GetInt() )
			{
				char szFileName[64];
				V_strcpy(szFileName, pFile->GetName());

				KeyValues *pEntEditFile = new KeyValues(szFileName);
				pEntEditFile->LoadFromFile( g_pFullFileSystem, VarArgs_replicated("entities\\entedit\\%s", szFileName) );
				m_pEntEditFiles.AddToTail(pEntEditFile);
			}
		}

		if ( numfiles++ > MAX_ENTEDIT_CONVARS )
		{
			Warning("Warning! Too many file entries in entedit_manifest.txt!\n");
			break;
		}
	}
	m_pEntEditManifest->deleteThis();
}

void RunEnteditOnEntity( CBaseEntity *pEntity ) 
{
	for ( int i = 0; i < m_pEntEditFiles.Count(); i++ )
	{
		if ( m_pEntEditFiles.Element(i) != NULL )
			Parse(m_pEntEditFiles.Element(i), pEntity, STATE_NONE);
	}
}

//-----------------------------------------------------------------------------
// Purpose: Entadd system! 
// 
// I would've put this in its own file but its so small that it can
// really just be fit here.
//-----------------------------------------------------------------------------
#ifndef CLIENT_DLL
void RunEntAddOnMap( const char* pMapName )
{
	if ( !entadd_enable.GetBool() )
		return;

	// Load any entedit scripts
	int len = 0;
	char *enteditScript = ReadFileIntoBuffer( VarArgs_replicated("entities\\mapadd\\%s.txt", pMapName), len );

	if ( enteditScript != NULL )
		MapEntity_ParseAllEntities( enteditScript );
	delete [] enteditScript;
}
#endif