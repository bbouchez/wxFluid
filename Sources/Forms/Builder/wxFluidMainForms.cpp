///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-0-g80c4cb6)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxFluidMainForms.h"

///////////////////////////////////////////////////////////////////////////

CMainFrame::CMainFrame( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	MainMenuBar = new wxMenuBar( 0 );
	FileMenu = new wxMenu();
	wxMenuItem* MenuClearPresets;
	MenuClearPresets = new wxMenuItem( FileMenu, wxID_ANY, wxString( wxT("Clear Presets") ) + wxT('\t') + wxT("Ctrl+N"), wxEmptyString, wxITEM_NORMAL );
	FileMenu->Append( MenuClearPresets );

	wxMenuItem* MenuLoadPresets;
	MenuLoadPresets = new wxMenuItem( FileMenu, wxID_ANY, wxString( wxT("Load Presets") ) + wxT('\t') + wxT("Ctrl+O"), wxEmptyString, wxITEM_NORMAL );
	FileMenu->Append( MenuLoadPresets );

	FileMenu->AppendSeparator();

	wxMenuItem* MenuSavePresets;
	MenuSavePresets = new wxMenuItem( FileMenu, wxID_ANY, wxString( wxT("Save Presets") ) + wxT('\t') + wxT("Ctrl+S"), wxEmptyString, wxITEM_NORMAL );
	FileMenu->Append( MenuSavePresets );

	wxMenuItem* MenuSavePresetsAs;
	MenuSavePresetsAs = new wxMenuItem( FileMenu, wxID_ANY, wxString( wxT("Save Presets As...") ) , wxEmptyString, wxITEM_NORMAL );
	FileMenu->Append( MenuSavePresetsAs );

	FileMenu->AppendSeparator();

	wxMenuItem* FileExitMenu;
	FileExitMenu = new wxMenuItem( FileMenu, wxID_ANY, wxString( wxT("Exit") ) , wxEmptyString, wxITEM_NORMAL );
	FileMenu->Append( FileExitMenu );

	MainMenuBar->Append( FileMenu, wxT("&File") );

	ViewMenu = new wxMenu();
	wxMenuItem* ViewVirtualKeyboardPanel;
	ViewVirtualKeyboardPanel = new wxMenuItem( ViewMenu, wxID_ANY, wxString( wxT("Virtual keyboard") ) + wxT('\t') + wxT("Ctrl+K"), wxEmptyString, wxITEM_NORMAL );
	ViewMenu->Append( ViewVirtualKeyboardPanel );

	wxMenuItem* ViewInternalFXMenu;
	ViewInternalFXMenu = new wxMenuItem( ViewMenu, wxID_ANY, wxString( wxT("FluidSynth Internal Effects") ) , wxEmptyString, wxITEM_NORMAL );
	ViewMenu->Append( ViewInternalFXMenu );

	MainMenuBar->Append( ViewMenu, wxT("&View") );

	OptionsMenu = new wxMenu();
	wxMenuItem* MenuConfigureAudio;
	MenuConfigureAudio = new wxMenuItem( OptionsMenu, wxID_ANY, wxString( wxT("Audio Configuration") ) , wxEmptyString, wxITEM_NORMAL );
	OptionsMenu->Append( MenuConfigureAudio );

	wxMenuItem* MenuConfigureMIDI;
	MenuConfigureMIDI = new wxMenuItem( OptionsMenu, wxID_ANY, wxString( wxT("MIDI Configuration") ) , wxEmptyString, wxITEM_NORMAL );
	OptionsMenu->Append( MenuConfigureMIDI );

	MainMenuBar->Append( OptionsMenu, wxT("&Options") );

	HelpMenu = new wxMenu();
	wxMenuItem* HelpAboutMenu;
	HelpAboutMenu = new wxMenuItem( HelpMenu, wxID_ANY, wxString( wxT("&About") ) + wxT('\t') + wxT("F1"), wxEmptyString, wxITEM_NORMAL );
	HelpMenu->Append( HelpAboutMenu );

	MainMenuBar->Append( HelpMenu, wxT("&Help") );

	this->SetMenuBar( MainMenuBar );

	wxBoxSizer* TopSizer;
	TopSizer = new wxBoxSizer( wxVERTICAL );

	BackgroundBitmap = new wxStaticBitmap( this, wxID_ANY, wxNullBitmap, wxDefaultPosition, wxSize( 950,200 ), 0 );
	BackgroundBitmap->SetMinSize( wxSize( 950,200 ) );
	BackgroundBitmap->SetMaxSize( wxSize( 950,200 ) );

	TopSizer->Add( BackgroundBitmap, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	wxBoxSizer* ChannelSizer;
	ChannelSizer = new wxBoxSizer( wxHORIZONTAL );

	wxStaticBoxSizer* ChannelEditSizer;
	ChannelEditSizer = new wxStaticBoxSizer( new wxStaticBox( this, wxID_ANY, wxEmptyString ), wxHORIZONTAL );

	wxFlexGridSizer* fgSizer1;
	fgSizer1 = new wxFlexGridSizer( 2, 4, 0, 0 );
	fgSizer1->SetFlexibleDirection( wxBOTH );
	fgSizer1->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText9 = new wxStaticText( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxT("Channel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText9->Wrap( -1 );
	fgSizer1->Add( m_staticText9, 0, wxALL, 5 );

	m_staticText10 = new wxStaticText( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxT("SoundFont"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText10->Wrap( -1 );
	fgSizer1->Add( m_staticText10, 0, wxALL, 5 );

	m_staticText11 = new wxStaticText( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxT("Bank"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText11->Wrap( -1 );
	fgSizer1->Add( m_staticText11, 0, wxALL, 5 );

	m_staticText12 = new wxStaticText( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxT("Preset"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText12->Wrap( -1 );
	fgSizer1->Add( m_staticText12, 0, wxALL, 5 );

	wxString ChannelChoiceChoices[] = { wxT("1"), wxT("2"), wxT("3"), wxT("4"), wxT("5"), wxT("6"), wxT("7"), wxT("8"), wxT("9"), wxT("10"), wxT("11"), wxT("12"), wxT("13"), wxT("14"), wxT("15"), wxT("16") };
	int ChannelChoiceNChoices = sizeof( ChannelChoiceChoices ) / sizeof( wxString );
	ChannelChoice = new wxChoice( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, ChannelChoiceNChoices, ChannelChoiceChoices, 0 );
	ChannelChoice->SetSelection( 0 );
	ChannelChoice->SetMinSize( wxSize( 50,-1 ) );

	fgSizer1->Add( ChannelChoice, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxString ChannelSoundFontSelectorChoices[] = { wxT("No SoundFont selected") };
	int ChannelSoundFontSelectorNChoices = sizeof( ChannelSoundFontSelectorChoices ) / sizeof( wxString );
	ChannelSoundFontSelector = new wxChoice( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, ChannelSoundFontSelectorNChoices, ChannelSoundFontSelectorChoices, 0 );
	ChannelSoundFontSelector->SetSelection( 0 );
	ChannelSoundFontSelector->SetMinSize( wxSize( 300,-1 ) );

	fgSizer1->Add( ChannelSoundFontSelector, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	ChannelBankEdit = new wxTextCtrl( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxT("0/0"), wxDefaultPosition, wxDefaultSize, wxTE_CENTER|wxTE_PROCESS_ENTER );
	fgSizer1->Add( ChannelBankEdit, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxString ChannelPresetSelectionChoices[] = { wxT("Default preset") };
	int ChannelPresetSelectionNChoices = sizeof( ChannelPresetSelectionChoices ) / sizeof( wxString );
	ChannelPresetSelection = new wxChoice( ChannelEditSizer->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, ChannelPresetSelectionNChoices, ChannelPresetSelectionChoices, 0 );
	ChannelPresetSelection->SetSelection( 0 );
	ChannelPresetSelection->SetMinSize( wxSize( 300,-1 ) );

	fgSizer1->Add( ChannelPresetSelection, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	ChannelEditSizer->Add( fgSizer1, 1, wxEXPAND, 5 );


	ChannelSizer->Add( ChannelEditSizer, 1, wxEXPAND|wxRIGHT|wxLEFT, 5 );


	TopSizer->Add( ChannelSizer, 1, wxEXPAND, 5 );

	BtnConfigureSounds = new wxButton( this, wxID_ANY, wxT("SoundFont selection"), wxDefaultPosition, wxDefaultSize, 0 );
	TopSizer->Add( BtnConfigureSounds, 0, wxALL, 5 );


	this->SetSizer( TopSizer );
	this->Layout();
	StatusBar = this->CreateStatusBar( 1, wxSTB_SIZEGRIP, wxID_ANY );
	RefreshTimer.SetOwner( this, RefreshTimer.GetId() );

	this->Centre( wxBOTH );

	// Connect Events
	this->Connect( wxEVT_CLOSE_WINDOW, wxCloseEventHandler( CMainFrame::OnClose ) );
	FileMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuClearPresets ), this, MenuClearPresets->GetId());
	FileMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuLoadPresets ), this, MenuLoadPresets->GetId());
	FileMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuSavePresets ), this, MenuSavePresets->GetId());
	FileMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuSavePresetsAs ), this, MenuSavePresetsAs->GetId());
	FileMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnQuit ), this, FileExitMenu->GetId());
	ViewMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnViewVirtualKeyboard ), this, ViewVirtualKeyboardPanel->GetId());
	ViewMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnViewInternalFX ), this, ViewInternalFXMenu->GetId());
	OptionsMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuConfigureAudio ), this, MenuConfigureAudio->GetId());
	OptionsMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnMenuConfigureMIDI ), this, MenuConfigureMIDI->GetId());
	HelpMenu->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( CMainFrame::OnAbout ), this, HelpAboutMenu->GetId());
	ChannelChoice->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelChoice ), NULL, this );
	ChannelSoundFontSelector->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelSoundFontSelection ), NULL, this );
	ChannelBankEdit->Connect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( CMainFrame::OnChannelBankEdit ), NULL, this );
	ChannelPresetSelection->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelPresetSelection ), NULL, this );
	BtnConfigureSounds->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CMainFrame::OnConfigureSoundFontsPresets ), NULL, this );
	this->Connect( RefreshTimer.GetId(), wxEVT_TIMER, wxTimerEventHandler( CMainFrame::OnRefreshTimer ) );
}

CMainFrame::~CMainFrame()
{
	// Disconnect Events
	this->Disconnect( wxEVT_CLOSE_WINDOW, wxCloseEventHandler( CMainFrame::OnClose ) );
	ChannelChoice->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelChoice ), NULL, this );
	ChannelSoundFontSelector->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelSoundFontSelection ), NULL, this );
	ChannelBankEdit->Disconnect( wxEVT_COMMAND_TEXT_ENTER, wxCommandEventHandler( CMainFrame::OnChannelBankEdit ), NULL, this );
	ChannelPresetSelection->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( CMainFrame::OnChannelPresetSelection ), NULL, this );
	BtnConfigureSounds->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CMainFrame::OnConfigureSoundFontsPresets ), NULL, this );
	this->Disconnect( RefreshTimer.GetId(), wxEVT_TIMER, wxTimerEventHandler( CMainFrame::OnRefreshTimer ) );

}

AboutDialog::AboutDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* container;
	container = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* sizer;
	sizer = new wxBoxSizer( wxVERTICAL );

	ImageLogo = new wxStaticBitmap( this, wxID_ANY, wxNullBitmap, wxDefaultPosition, wxSize( 278,253 ), 0 );
	sizer->Add( ImageLogo, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	name = new wxStaticText( this, wxID_ANY, wxT("wxFluid"), wxDefaultPosition, wxDefaultSize, wxALIGN_CENTER_HORIZONTAL );
	name->Wrap( -1 );
	name->SetFont( wxFont( 18, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxEmptyString ) );

	sizer->Add( name, 0, wxBOTTOM|wxEXPAND, 10 );

	AppVersion = new wxStaticText( this, wxID_ANY, wxT("Application Version"), wxDefaultPosition, wxDefaultSize, 0 );
	AppVersion->Wrap( -1 );
	sizer->Add( AppVersion, 0, wxBOTTOM|wxALIGN_CENTER_HORIZONTAL, 5 );

	FluidSynthVersion = new wxStaticText( this, wxID_ANY, wxT("FluidSynth engine version"), wxDefaultPosition, wxDefaultSize, 0 );
	FluidSynthVersion->Wrap( -1 );
	sizer->Add( FluidSynthVersion, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	m_staticText6 = new wxStaticText( this, wxID_ANY, wxT("wxFluid is built with :"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText6->Wrap( -1 );
	sizer->Add( m_staticText6, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	wxcredit = new wxStaticText( this, wxID_ANY, wxT("- wxWidgets 3.2"), wxDefaultPosition, wxDefaultSize, 0 );
	wxcredit->Wrap( -1 );
	sizer->Add( wxcredit, 0, wxBOTTOM|wxALIGN_CENTER_HORIZONTAL, 5 );

	rtmidicredit = new wxStaticText( this, wxID_ANY, wxT("- RtMidi 6.0.0"), wxDefaultPosition, wxDefaultSize, 0 );
	rtmidicredit->Wrap( -1 );
	sizer->Add( rtmidicredit, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	rtaudiocredit = new wxStaticText( this, wxID_ANY, wxT("- RtAudio 6.0.1"), wxDefaultPosition, wxDefaultSize, 0 );
	rtaudiocredit->Wrap( -1 );
	sizer->Add( rtaudiocredit, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	sizer->Add( 0, 0, 1, wxEXPAND, 5 );

	copyright = new wxStaticText( this, wxID_ANY, wxT("Copyright Benoit BOUCHEZ (BEB)"), wxDefaultPosition, wxDefaultSize, 0 );
	copyright->Wrap( -1 );
	sizer->Add( copyright, 0, wxALIGN_CENTER_HORIZONTAL|wxBOTTOM, 10 );

	BtnClose = new wxButton( this, wxID_CANCEL, wxT("Close"), wxDefaultPosition, wxDefaultSize, 0 );
	sizer->Add( BtnClose, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	container->Add( sizer, 1, wxEXPAND, 5 );


	this->SetSizer( container );
	this->Layout();

	this->Centre( wxBOTH );
}

AboutDialog::~AboutDialog()
{
}
