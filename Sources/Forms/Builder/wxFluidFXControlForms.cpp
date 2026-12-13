///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxFluidFXControlForms.h"

///////////////////////////////////////////////////////////////////////////

CFluidInternalFXControlFrame::CFluidInternalFXControlFrame( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* TopSizer;
	TopSizer = new wxBoxSizer( wxVERTICAL );

	BackgroundBitmap = new wxStaticBitmap( this, wxID_ANY, wxNullBitmap, wxDefaultPosition, wxSize( 846,170 ), 0 );
	BackgroundBitmap->SetMinSize( wxSize( 846,170 ) );
	BackgroundBitmap->SetMaxSize( wxSize( 846,170 ) );

	TopSizer->Add( BackgroundBitmap, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( TopSizer );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	this->Connect( wxEVT_CLOSE_WINDOW, wxCloseEventHandler( CFluidInternalFXControlFrame::OnClose ) );
}

CFluidInternalFXControlFrame::~CFluidInternalFXControlFrame()
{
	// Disconnect Events
	this->Disconnect( wxEVT_CLOSE_WINDOW, wxCloseEventHandler( CFluidInternalFXControlFrame::OnClose ) );

}
