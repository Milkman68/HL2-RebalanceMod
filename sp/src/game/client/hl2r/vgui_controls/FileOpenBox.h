#ifndef FILEOPENBOX_H
#define FILEOPENBOX_H
#ifdef _WIN32
#pragma once
#endif

#include <vgui_controls/QueryBox.h>
namespace vgui
{
//-----------------------------------------------------------------------------
// Purpose: Creates A Message box with a question in it and yes/no buttons
//-----------------------------------------------------------------------------
class FileOpenBox : public QueryBox
{
	DECLARE_CLASS_SIMPLE( FileOpenBox, QueryBox );

public:
	FileOpenBox(const char *title, const char *queryText, Panel *parent = NULL );
	FileOpenBox(const wchar_t *wszTitle, const wchar_t *wszQueryText, Panel *parent = NULL);

	void SetOkButtonOpensExplorer( bool bSet ) { bOpenOnOK = bSet; }
	void SetCancelButtonOpensExplorer( bool bSet ) { bOpenOnCancel = bSet; }
	void SetTargetExplorerDirectory( const char *pDirectory ) { Q_strcpy(szDirectory, pDirectory); }

protected:
	virtual void OnCommand(const char *command);

private:
	bool bOpenOnOK;
	bool bOpenOnCancel;
	char szDirectory[MAX_PATH];
};

}
#endif // FILEOPENBOX_H
