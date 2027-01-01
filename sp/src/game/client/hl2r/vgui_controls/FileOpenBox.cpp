//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: 
// This class is a message box that has two buttons, ok and cancel instead of
// just the ok button of a message box. We use a message box class for the ok button
// and implement another button here.
//
// $NoKeywords: $
//=============================================================================//

#include "cbase.h"
#include <hl2r/vgui_controls/FileOpenBox.h>
#include <vgui_controls/CheckButton.h>
#include <vgui_controls/TextImage.h>
#include <vgui/ISurface.h>
#include "hl2r/hl2r_utils.h"

// memdbgon must be the last include file in a .cpp file!!!
#include <tier0/memdbgon.h>

using namespace vgui;
//-----------------------------------------------------------------------------
// Purpose: Constructor
//-----------------------------------------------------------------------------
FileOpenBox::FileOpenBox(const char *title, const char *queryText, Panel *parent ) : QueryBox(title, queryText, parent) 
{
	bOpenOnOK = false;
	bOpenOnCancel = false;
}

//-----------------------------------------------------------------------------
// Purpose: Constructor
//-----------------------------------------------------------------------------
FileOpenBox::FileOpenBox(const wchar_t *wszTitle, const wchar_t *wszQueryText, Panel *parent ) : QueryBox(wszTitle, wszQueryText, parent)
{
	bOpenOnOK = false;
	bOpenOnCancel = false;
}
//-----------------------------------------------------------------------------
// Purpose: Handles command text from the buttons
//			Deletes self when closed
//-----------------------------------------------------------------------------
void FileOpenBox::OnCommand(const char *command)
{
	if (!stricmp(command, "OK"))
	{
		OnCommand("Close");

		if ( bOpenOnOK )
			OpenDirectoryInFileExplorer(szDirectory);
	}
	else if (!stricmp(command, "Cancel"))
	{
		if ( bOpenOnCancel )
			OpenDirectoryInFileExplorer(szDirectory);
	}
	
	BaseClass::OnCommand(command);
}