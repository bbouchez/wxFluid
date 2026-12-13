/*
 *  wxFluidMainFrame.cpp
 *  wxFluid Synthesizer
 *  wxFluid main frame class
 *
 * Copyright (c) 2025 Benoit BOUCHEZ
 * License : MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:

 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.

 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 */

#include "wxFluidMainFrame.h"
#include "wxFluidApp.h"
#include "fluidsynth.h"
#ifdef __TARGET_WIN__
#include "rtaudio.h"
#endif
#include "AudioConfigurationDialog.h"
#include "MIDIConfigurationDialog.h"
#include "SynthClass.h"
#include "SFPresetManager.h"

// the application icon (under Windows it is in resources and even
// though we could still include the XPM here it would be unused)
#ifdef __TARGET_LINUX__
#ifndef wxHAS_IMAGES_IN_RESOURCES
//    #include "../Images/wxfluid_icon.xpm"
#endif
#endif

#define ID_VOLUME_KNOB			1000
#define ID_MIXER_CONTROLLER		1030

// On Linux and MacOS, the front panel controls can not have the background bitmap as parent
// The control position is then given relative to main window, so we have to offset them
#ifdef __TARGET_WIN__
#define OffsetXPanel		0
#define OffsetYPanel		0
#else
#define OffsetXPanel		15
#define OffsetYPanel		5
#endif

//! Global bitmaps
wxBitmap* KnobBitmap;
wxBitmap* ToggleBitmapOff;
wxBitmap* ToggleBitmapOn;
wxBitmap* WaveBitmapTri;
wxBitmap* WaveBitmapSine;
wxBitmap* IconBitmap;

bool ConfigChanged;

wxBEGIN_EVENT_TABLE(wxFluidMainFrame, wxFrame)
EVT_KNOB_CHANGE(ID_VOLUME_KNOB, wxFluidMainFrame::OnVolumeKnob)
EVT_LINEARCONTROLLER(ID_MIXER_CONTROLLER, wxFluidMainFrame::OnMixerController)
wxEND_EVENT_TABLE()

wxIMPLEMENT_APP(wxFluidApp);

CwxFluidSynth* GSynth;

wxFluidMainFrame::wxFluidMainFrame (wxWindow* parent) : CMainFrame (parent)
{
	wxWindow* ControlParent;
	FILE* LastPresetFile;
	unsigned char FileNameBuffer[1024];
	wxFileName FileName;
	size_t ReadSize;
	int Channel;

#ifdef __TARGET_LINUX__
//	SetIcon(wxICON(wxfluid_icon));
#endif

	this->PresetFileName = "";
	ConfigChanged = false;
	GSynth = new CwxFluidSynth();
	if (GSynth == 0)
	{
		wxMessageBox("Can not create wxFluid engine", "Fatal error", wxOK + wxICON_STOP);
		this->Destroy();
		return;
	}

    GSynth->LoadEngineConfiguration();

    GSynth->CreateFluidEngine();            // Must be done after loading engine configuration as it uses the configuration parameters
    if (GSynth->synth == 0)
    {
        wxMessageBox("Can not create synthesis engine", "Fatal error", wxOK + wxICON_ERROR);
        // Question : is it safe to continue running wxFluid with synth not created ?
    }

#ifdef __TARGET_MAC__
    this->BackgroundBitmap->SetBitmap(wxBitmap("main_background", wxBITMAP_TYPE_PNG_RESOURCE));
#endif
#ifdef __TARGET_WIN__
	this->BackgroundBitmap->SetBitmap(wxBitmap("main_background", wxBITMAP_TYPE_PNG_RESOURCE));
#endif
#ifdef __TARGET_LINUX__
	this->BackgroundBitmap->SetBitmap(wxBitmap("images/main_background.png", wxBITMAP_TYPE_PNG));
#endif

	// On Linux and Mac OS platform, a wxBitmap can not be used as a parent for the controls
#ifdef __TARGET_WIN__
    ControlParent = this->BackgroundBitmap;
#else
    ControlParent = this;
#endif

	this->VolumeKnob = new wxAnimKnob(ControlParent, ID_VOLUME_KNOB, KnobBitmap, 66, 128, wxPoint(35+OffsetXPanel, 115+OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);

	for (Channel = 0; Channel < 16; Channel++)
	{
		this->VolumeSlider[Channel] = new wxSimpleLinearController(ControlParent, ID_MIXER_CONTROLLER, wxPoint((145 + OffsetXPanel) + (Channel*50), 10 + OffsetYPanel), wxSize(15, 160), wxBORDER_NONE);
		this->VolumeSlider[Channel]->SetHorizontalDirection(false);
		this->VolumeSlider[Channel]->ShowCurrent(false);
		this->VolumeSlider[Channel]->ShowLimits(false);
		this->VolumeSlider[Channel]->SetRangeVal(0, 127);
		this->VolumeSlider[Channel]->SetValue(127);

		this->BalanceSlider[Channel] = new wxSimpleLinearController(ControlParent, ID_MIXER_CONTROLLER, wxPoint((165 + OffsetXPanel) + (Channel * 50), 10 + OffsetYPanel), wxSize(15, 160), wxBORDER_NONE);
		this->BalanceSlider[Channel]->SetHorizontalDirection(false);
		this->BalanceSlider[Channel]->ShowCurrent(false);
		this->BalanceSlider[Channel]->ShowLimits(false);
		this->BalanceSlider[Channel]->SetRangeVal(0, 127);
		this->BalanceSlider[Channel]->SetValue(64);
	}

	this->VirtualKeyboard = new CVirtualKeyboard(this, GSynth);
	this->InternalFXControl = new CInternalFXControl(this, GSynth);

	// Check if we find the file with last preset name
	if (wxFileExists("lastpreset.dat"))
	{
		LastPresetFile = fopen("lastpreset.dat", "rt");
		if (LastPresetFile != 0)
		{  // The file contains the full path to the wxFluid preset file
			ReadSize = fread(&FileNameBuffer[0], 1, 1024, LastPresetFile);
			if (ReadSize > 0)
			{
				if (ReadSize >= 1024)
					ReadSize = 1023;
				FileNameBuffer[ReadSize] = 0;		// Force the string to be terminated, just in case the file is corrupted
				this->PresetFileName = FileNameBuffer;

				GSynth->LoadPresetFile(this->PresetFileName);
				FileName = this->PresetFileName;
				this->SetTitle("wxFluid - " + FileName.GetName());
			}

			fclose(LastPresetFile);
		}
	}

	this->BuildSoundFontIndexList();
	this->UpdateFrontPanel();		// Do it even if there is no preset file to load, to show default values

#ifdef __TARGET_LINUX__
	this->SetSize(980, 450);
#endif // __TARGET_LINUX__
#ifdef __TARGET_MAC__
    this->SetClientSize(980, 340);
#endif

    RefreshTimer.Start(100);
}  // wxFluidMainFrame::wxFluidPMainFrame
// -----------------------------------------------------

// Quit command by menu (not button on top bar)
void wxFluidMainFrame::OnQuit(wxCommandEvent& WXUNUSED(event))
{
    Close(true);
}  // wxFluidMainFrame::OnQuit
// -----------------------------------------------------

// Click on close icon on top bar or request to close the window sent by OnQuit
void wxFluidMainFrame::OnClose(wxCloseEvent& event)
{
	if (ConfigChanged)
	{
		if (wxMessageBox("Current preset configuration is not saved.\nAre you sure you want to quit ?", "Closing wxFluid", wxYES_NO + wxNO_DEFAULT + wxICON_WARNING) != wxYES)
		{
			event.Veto(true);
			return;
		}
	}

	delete VirtualKeyboard;
	VirtualKeyboard = 0;

	//delete this->MIDIControllers;
	//this->MIDIControllers = 0;

	delete GSynth;
	GSynth = 0;

	RefreshTimer.Stop();
	this->Destroy();
}  // wxFluidMainFrame::OnClose
// -----------------------------------------------------

void wxFluidMainFrame::OnAbout(wxCommandEvent& WXUNUSED(event))
{
    AboutDialog* Dialog = 0;
	wxString AppVersionStr;
	wxString FluidSynthVersionStr;
	int major, minor, micro;

	Dialog = new AboutDialog(this);

	if (Dialog)
	{
		Dialog->ImageLogo->SetBitmap(*IconBitmap);
		AppVersionStr = "Version "+wxString::Format("%d", WXFLUID_VERSION) + "." + wxString::Format("%d", WXFLUID_REVISION) + "." + wxString::Format("%d", WXFLUID_SUBREVISION);
		Dialog->AppVersion->SetLabel (AppVersionStr);
		fluid_version(&major, &minor, &micro);
		FluidSynthVersionStr = "Using FluidSynth engine V" + wxString::Format("%d", major) + "." + wxString::Format("%d", minor) + "." + wxString::Format("%d", micro);
		Dialog->FluidSynthVersion->SetLabel(FluidSynthVersionStr);
		Dialog->ShowModal();
		delete Dialog;
	}
}  // wxFluidMainFrame::OnAbout
// -----------------------------------------------------

void wxFluidMainFrame::OnRefreshTimer(wxTimerEvent& WXUNUSED(event))
{
    int SessionStatus;
    bool SessionHasClosed;

	// Refresh volume and balance sliders
	// The slider code checks if value has been changed from previous cycle, to avoid graphical update if value is not changed
	for (int Channel = 0; Channel < 16; Channel++)
	{
		this->VolumeSlider[Channel]->SetValue(GSynth->ChannelVolume[Channel]);
		this->BalanceSlider[Channel]->SetValue(GSynth->ChannelBalance[Channel]);
	}

    // Display connection status for RTP-MIDI / Network MIDI 2.0
    if (GSynth->Config.NetworkMIDIMode == MIDI_NETWORK_RTP)
    {
        if (GSynth->RTPMIDIHandler)
        {
            SessionStatus = GSynth->RTPMIDIHandler->getSessionStatus();
            SessionHasClosed = GSynth->RTPMIDIHandler->RemotePeerHasRefusedSession();
            switch (SessionStatus)
            {
                case 0 :
                    this->StatusBar->SetStatusText("RTP-MIDI : device disconnected");
                    break;
                case 1 :
                    this->StatusBar->SetStatusText("RTP-MIDI : inviting remote device...");
                    if (SessionHasClosed)
                    {
                        this->StatusBar->SetStatusText("RTP-MIDI : remote device closed connection or refuse it...");
                    }
                    break;
                case 2 :
                    this->StatusBar->SetStatusText("RTP-MIDI : waiting for remote connection");
                    break;
                case 3 :
                    this->StatusBar->SetStatusText("RTP-MIDI : connected");
                    break;
                default :
                    this->StatusBar->SetStatusText("RTP-MIDI has an unknown status !");
            }
        }
    }
    else if (GSynth->Config.NetworkMIDIMode == MIDI_NETWORK_UMP)
    {
        if (GSynth->NetUMPHandler)
        {
            SessionStatus = GSynth->NetUMPHandler->GetSessionStatus();
            SessionHasClosed = GSynth->NetUMPHandler->RemotePeerClosedSession();
            switch (SessionStatus)
            {
                case 0 :
                    this->StatusBar->SetStatusText("Network MIDI 2.0 : Session closed / Waiting invitation");
                    break;
                case 1 :
                    this->StatusBar->SetStatusText("Network MIDI 2.0 : inviting remote device...");
                    if (SessionHasClosed)
                    {
                        this->StatusBar->SetStatusText("Network MIDI 2.0 : remote device closed connection or refuse it...");
                    }
                    break;
                case 2 :
                    this->StatusBar->SetStatusText("Network MIDI 2.0 : Waiting for invitation");
                    break;
                case 3 :
                    this->StatusBar->SetStatusText("Network MIDI 2.0 : connected");
                    break;
                default : this->StatusBar->SetStatusText("Network MIDI 2.0 : Unknown status !");
            }
        }
    }
}  // wxFluidMainFrame::OnRefreshTimer
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuClearPresets(wxCommandEvent& WXUNUSED(event))
{
    if (ConfigChanged)
    {
        if (wxMessageBox("Presets configuration has not been saved!\nAre you sure you want to clear current presets ?", "Clear presets", wxYES_NO+wxNO_DEFAULT+wxICON_WARNING)!=wxYES)
            return;
    }

    ConfigChanged = false;
	GSynth->ClearPresets();
	this->SetTitle("wxFluid");
	this->PresetFileName = "";		// This will force to call Save As if we try to save
	this->BuildSoundFontIndexList();
	this->UpdateFrontPanel();
}  // wxFluidMainFrame::OnMenuClearPresets
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuLoadPresets(wxCommandEvent& WXUNUSED(event))
{
	wxFileName FileName;
	FILE* LastPresetFile;

	if (ConfigChanged)
    {
        if (wxMessageBox("Presets configuration has not been saved!\nAre you sure you want to load new presets ?", "Load presets", wxYES_NO+wxNO_DEFAULT+wxICON_WARNING)!=wxYES)
            return;
    }

	wxFileDialog dialog(this, wxT("Load wxFluid presets"), wxEmptyString, wxEmptyString, wxT("wxFluid presets (*.wxf)|*.wxf;*.WXF"), wxFD_OPEN + wxFD_FILE_MUST_EXIST);
	if (dialog.ShowModal() == wxID_OK)
	{
		this->PresetFileName = dialog.GetPath();
		GSynth->LoadPresetFile(this->PresetFileName);

		ConfigChanged = false;
		FileName = this->PresetFileName;
		this->SetTitle("wxFluid - " + FileName.GetName());
		this->BuildSoundFontIndexList();
		this->UpdateFrontPanel();

		// Save the current preset filename so it will be loaded automatically next time wxFluid starts
		LastPresetFile = fopen("lastpreset.dat", "wt");
		if (LastPresetFile != 0)
		{  // The file contains the full path to the wxFluid preset file
			fprintf(LastPresetFile, "%s", this->PresetFileName.ToUTF8().data());
			fclose(LastPresetFile);
		}
	}
}  // wxFluidMainFrame::OnMenuLoadPresets
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuSavePresets(wxCommandEvent& event)
{
	if (this->PresetFileName != "")
	{  // Preset file name is known
        ConfigChanged = false;
		GSynth->SavePresetConfiguration(this->PresetFileName);
	}
	else
	{  // Filename is not defined : force the dialog "Save as" to open
		this->OnMenuSavePresetsAs(event);
	}
}  // wxFluidMainFrame::OnMenuSaveSound
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuSavePresetsAs(wxCommandEvent& WXUNUSED(event))
{
	wxFileName FileName;
	FILE* LastPresetFile;

	wxFileDialog dialog(this, wxT("Save wxFluid presets"), wxEmptyString, wxEmptyString, wxT("wxFluid presets (*.wxf)|*.wxf;*.WXF"), wxFD_SAVE);
	if (dialog.ShowModal() == wxID_OK)
	{
		this->PresetFileName = dialog.GetPath();
		GSynth->SavePresetConfiguration(this->PresetFileName);

        ConfigChanged = false;
		FileName = this->PresetFileName;
		this->SetTitle("wxFluid - " + FileName.GetName());

		// Save the current preset filename so it will be loaded automatically next time wxFluid starts
		LastPresetFile = fopen("lastpreset.dat", "wt");
		if (LastPresetFile != 0)
		{  // The file contains the full path to the wxFluid preset file
			fprintf(LastPresetFile, "%s", this->PresetFileName.ToUTF8().data());
			fclose(LastPresetFile);
		}
	}
}  // wxFluidMainFrame::OnMenuSavePresetsAs
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuConfigureAudio(wxCommandEvent& WXUNUSED(event))
{
	CAudioEngineConfigDialog* Dialog;

	Dialog = new CAudioEngineConfigDialog(this, &GSynth->Config);
	if (Dialog)
	{
		if (Dialog->ShowModal() == wxID_OK)
		{
			// Configuration has been changed : FluidSynth instance must be restarted
			wxMessageBox("wxFluid configuration has been changed.\nThe synthesizer will now restart", "Configuration changed", wxOK + wxICON_INFORMATION);
			GSynth->SaveEngineConfiguration();
			GSynth->StopSynth();
			GSynth->CreateFluidEngine();
		}
		delete Dialog;
	}
}  // wxFluidMainFrame::OnMenuConfigureAudio
// -----------------------------------------------------

void wxFluidMainFrame::OnMenuConfigureMIDI(wxCommandEvent& WXUNUSED(event))
{
	CFluidMIDIConfigDialog* Dialog;

	Dialog = new CFluidMIDIConfigDialog(this, &GSynth->Config);
	if (Dialog)
	{
		if (Dialog->ShowModal() == wxID_OK)
		{  // Configuration has changed : we need only to restart the MIDI interface
			GSynth->StopMIDI();
			GSynth->SaveEngineConfiguration();
			wxMessageBox("wxFluid MIDI configuration has been changed.\nRestarting MIDI interface...", "Configuration changed", wxOK + wxICON_INFORMATION);
			GSynth->StartMIDI();
		}
		delete Dialog;
	}
}  // wxFluidMainFrame::OnMenuConfigureMIDI
// -----------------------------------------------------

void wxFluidMainFrame::OnViewVirtualKeyboard(wxCommandEvent& WXUNUSED(event))
{
	if (this->VirtualKeyboard)
	{
		// The Hide/Show trick allows to put back the frame in front
		this->VirtualKeyboard->Hide();
		this->VirtualKeyboard->Show();
	}
}  // wxFluidMainFrame::OnViewVirtualKeyboard
// -----------------------------------------------------

void wxFluidMainFrame::OnViewInternalFX(wxCommandEvent& WXUNUSED(event))
{
	if (this->InternalFXControl)
	{
		this->InternalFXControl->Hide();
		this->InternalFXControl->Show();
	}
}  // wxFluidMainFrame::OnViewInternalFX
// -----------------------------------------------------

void wxFluidMainFrame::OnConfigureSoundFontsPresets(wxCommandEvent& WXUNUSED(event))
{
	CSoundFontPresetManager* Dialog;

	Dialog = new CSoundFontPresetManager(this, GSynth);
	if (Dialog)
	{
		if (Dialog->ShowModal() == wxID_OK)
			GSynth->ReloadPresetsFromConfigData();
		delete Dialog;
		this->BuildSoundFontIndexList();		// In case we have loaded / unloaded SoundFonts in this Dialog
		this->UpdateFrontPanel();
	}
}  // wxFluidMainFrame::OnConfigureSoundFontsPresets
// -----------------------------------------------------

void wxFluidMainFrame::UpdateChannelDisplay(unsigned int Channel)
{
	int SFIndex;

	this->FillSoundFontSelector();

	SFIndex = GSynth->SoundFontSlotForMIDIChannel[Channel];
	if (SFIndex == -1)
	{  // No SoundFont selected for this channel : disable the edition widgets and display default values
		this->ChannelSoundFontSelector->SetSelection(0);		// Displays "No SoundFont selected"
		this->ChannelBankEdit->SetValue("0/0");
		this->ChannelBankEdit->Enable(false);
		this->ChannelPresetSelection->Clear();
		this->ChannelPresetSelection->Append("No preset selected");
		this->ChannelPresetSelection->SetSelection(0);			// Needed to display the zntry we have just created
		this->ChannelPresetSelection->Enable(false);
		return;
	}

	// A SoundFont is selected for this channel : display selected bank and preset
	// Scan the list of loaded soundfonts to find matching index in the list
	for (unsigned int i = 0; i < this->TotalSFChoices; i++)
	{
		if (this->SFIndexChoice[i] == SFIndex)
			this->ChannelSoundFontSelector->SetSelection(i + 1);		// Display SoundFont name for this channel
	}

	this->DisplayBankNumber(Channel);
	this->FillPresetSelector(Channel);

	this->ChannelBankEdit->Enable(true);
	this->ChannelPresetSelection->Enable(true);
}  // wxFluidMainFrame::UpdateChannelDisplay
// -----------------------------------------------------

void wxFluidMainFrame::BuildSoundFontIndexList(void)
{
	wxFileName FileName;

	this->TotalSFChoices = 0;

	for (int i = 0; i < MAX_SOUND_FONTS; i++)
	{
		if (GSynth->FontID[i] != -1)  // Only take loaded SoundFonts into account, as we will need it to retrieve the preset names
		{
			FileName = GSynth->SoundFontFilePath[i];
			SFNameChoice[TotalSFChoices] = FileName.GetName();
			SFIndexChoice[TotalSFChoices] = i;
			this->TotalSFChoices += 1;
		}
	}
}  // wxFluidMainFrame::BuildSoundFontIndexList
// -----------------------------------------------------

void wxFluidMainFrame::FillSoundFontSelector(void)
{
	this->ChannelSoundFontSelector->Clear();
	this->ChannelSoundFontSelector->Append("No SoundFont selected");		// Set this as first item

	if (this->TotalSFChoices > 0)
	{
		for (unsigned int i = 0; i < TotalSFChoices; i++)
		{
			this->ChannelSoundFontSelector->Append(this->SFNameChoice[i]);
		}
	}
}  // wxFluidMainFrame::FillSoundFontSelector
// -----------------------------------------------------

void wxFluidMainFrame::FillPresetSelector(unsigned int Channel)
{
	int SFIndex;
	unsigned int PresetNumber;
	wxString Name;
	fluid_sfont_t* sfont;
	fluid_preset_t* preset;
	int SelectionIndex = -1;

	this->TotalPresetsForDisplayedChannel = 0;

	this->ChannelPresetSelection->Clear();
	this->ChannelPresetSelection->Append("No preset selected");
	this->ChannelPresetSelection->SetSelection(0);		// Displays default text

	// If there is no soundfont loaded for the channel or if soundfont was not loaded, no preset can be displayed
	SFIndex = GSynth->SoundFontSlotForMIDIChannel[Channel];
	if (SFIndex == -1) return;		// No sound font selected for this channel : can not create a preset list
	if (GSynth->FontID[SFIndex] == -1) return;

	// Fill preset list
	this->ChannelPresetSelection->Clear();

	sfont = fluid_synth_get_sfont_by_id(GSynth->synth, GSynth->FontID[SFIndex]);
	for (PresetNumber = 0; PresetNumber < 128; PresetNumber++)
	{
		preset = fluid_sfont_get_preset(sfont, GSynth->PresetBank[Channel], PresetNumber);
		if (preset != nullptr)
		{
			// Add the preset number in front of the name to provide the MIDI program number to use
			const char* name = fluid_preset_get_name(preset);

			Name = wxString::Format("(%03d) ", PresetNumber + 1) + name;
			this->PresetNameForDisplayedChannel[this->TotalPresetsForDisplayedChannel] = Name;
			this->PresetProgNumberForDisplayedChannel[this->TotalPresetsForDisplayedChannel] = PresetNumber;
			this->ChannelPresetSelection->Append(Name);

			if (GSynth->ProgNumber[Channel] == PresetNumber)
				SelectionIndex = this->TotalPresetsForDisplayedChannel;

			this->TotalPresetsForDisplayedChannel += 1;
		}
	}

	// Display a default selector if there is no presets available
	if (this->TotalPresetsForDisplayedChannel == 0)
	{
		this->ChannelPresetSelection->Append("No preset selected");
		this->ChannelPresetSelection->SetSelection(0);		// Display default text
		return;
	}

	// Set wxChoice selection to currently loaded preset in the channel
	this->ChannelPresetSelection->SetSelection(SelectionIndex);
}  // wxFluidMainFrame::FillPresetSelector
// -----------------------------------------------------

void wxFluidMainFrame::DisplayBankNumber(unsigned int Channel)
{
	int BankLSB, BankMSB;

	BankLSB = GSynth->PresetBank[Channel] & 0xFF;
	BankMSB = GSynth->PresetBank[Channel] >> 8;
	this->ChannelBankEdit->SetValue(wxString::Format("%d", BankMSB) + "/" + wxString::Format("%d", BankLSB));
}  // wxFluidMainFrame::DisplayBankNumber
// -----------------------------------------------------

void wxFluidMainFrame::OnChannelChoice(wxCommandEvent& WXUNUSED(event))
{
	int MIDIChannel;

	MIDIChannel = this->ChannelChoice->GetSelection();
	this->UpdateChannelDisplay(MIDIChannel);
}  // wxFluidMainFrame::OnChannelChoice
// -----------------------------------------------------

void wxFluidMainFrame::OnChannelSoundFontSelection(wxCommandEvent& WXUNUSED(event))
{
	wxString Value;
	int Channel;

	Channel = this->ChannelChoice->GetSelection();
	if (Channel < 0) return;

	// We can not get the soundfont index directly from the choices
	// We need to look for the font name
	Value = this->ChannelSoundFontSelector->GetStringSelection();

	for (int i = 0; i < MAX_SOUND_FONTS; i++)
	{
		if (Value == SFNameChoice[i])
		{
			GSynth->SoundFontSlotForMIDIChannel[Channel] = this->SFIndexChoice[i];
		}
	}

	// SoundFont is changed : use first preset by default
	this->FillPresetSelector(Channel);
	if (this->TotalPresetsForDisplayedChannel == 0) return;    // Avoid the call to SetSelection below

	this->ChannelPresetSelection->SetSelection(0);
	this->ChannelBankEdit->Enable(true);
	this->ChannelBankEdit->SetValue("0/0");
	GSynth->PresetBank[Channel] = 0;
	this->ChannelPresetSelection->Enable(true);
	this->LoadSelectedPresetInSynth(Channel);

	ConfigChanged = true;
}  // wxFluidMainFrame::OnChannelSoundFontSelection
// -----------------------------------------------------

void wxFluidMainFrame::OnChannelBankEdit(wxCommandEvent& WXUNUSED(event))
{
	wxString Value;
	int Channel;
	wxString MSBString;
	wxString LSBString;
	int MSBTest, LSBTest;
	int BankTest;

	Channel = this->ChannelChoice->GetSelection();
	if (Channel < 0) return;

	Value = this->ChannelBankEdit->GetValue();
	if (Value == "")
	{
		GSynth->PresetBank[Channel] = 0;
		this->DisplayBankNumber(Channel);
	}
	else if (Value.Find('/') > 0)
	{  // Separator found : format is MSB / LSB
		MSBString = Value.BeforeFirst('/');
		LSBString = Value.AfterFirst('/');

		MSBTest = wxAtoi(MSBString);
		LSBTest = wxAtoi(LSBString);
		if ((MSBTest < 0) || (MSBTest > 128) || (LSBTest < 0) || (LSBTest > 128))
		{
			this->DisplayBankNumber(Channel);
			wxMessageBox("Invalid bank number", "Error", wxOK + wxICON_EXCLAMATION);
			return;
		}
		GSynth->PresetBank[Channel] = (MSBTest << 8) + LSBTest;
	}
	else
	{  // Bank number entered directly
		BankTest = wxAtoi(Value);
		if ((BankTest < 0) || (BankTest > 16383))
		{
			this->DisplayBankNumber(Channel);
			wxMessageBox("Invalid bank number", "Error", wxOK + wxICON_EXCLAMATION);
			return;
		}
		GSynth->PresetBank[Channel] = BankTest;
	}

	this->FillPresetSelector(Channel);
	ConfigChanged = true;
}  // wxFluidMainFrame::OnChannelBankEdit
// -----------------------------------------------------

void wxFluidMainFrame::OnChannelPresetSelection(wxCommandEvent& WXUNUSED(event))
{
	int Channel;

	Channel = this->ChannelChoice->GetSelection();
	if (Channel < 0) return;

	this->LoadSelectedPresetInSynth(Channel);

	ConfigChanged = true;
}  // wxFluidMainFrame::OnChannelPresetSelection
// -----------------------------------------------------

void wxFluidMainFrame::LoadSelectedPresetInSynth(int Channel)
{
	wxString Value;
	wxString PresetNumStr;
	int SFIndex;

	// As the MIDI program number is included in the string, we extract the number from the name string and use it to know the preset number
	Value = this->ChannelPresetSelection->GetStringSelection();
	PresetNumStr = Value.SubString(1, 3);
	GSynth->ProgNumber[Channel] = wxAtoi(PresetNumStr) - 1;
	SFIndex = GSynth->SoundFontSlotForMIDIChannel[Channel];
	fluid_synth_program_select(GSynth->synth, Channel, GSynth->FontID[SFIndex], GSynth->PresetBank[Channel], GSynth->ProgNumber[Channel]);
}  // wxFluidMainFrame::LoadSelectedPresetInSynth
// -----------------------------------------------------

void wxFluidMainFrame::OnVolumeKnob(wxCommandEvent& WXUNUSED(event))
{
    ConfigChanged = true;
    GSynth->SetVolume (this->VolumeKnob->GetValue());
}  // wxFluidMainFrame::OnVolumeKnob
// -----------------------------------------------------

void wxFluidMainFrame::UpdateFrontPanel(void)
{
	int Channel;

	this->VolumeKnob->SetValue(GSynth->VolumeControl);

	if (this->InternalFXControl)
		InternalFXControl->UpdatePanel();

	for (Channel = 0; Channel < 16; Channel++)
	{
		this->VolumeSlider[Channel]->SetValue(GSynth->ChannelVolume[Channel]);
		this->BalanceSlider[Channel]->SetValue(GSynth->ChannelBalance[Channel]);
	}

	this->UpdateChannelDisplay(this->ChannelChoice->GetSelection());
}  // wxFluidMainFrame::UpdateFrontPanel
// -----------------------------------------------------

void wxFluidMainFrame::OnMixerController(wxCommandEvent& event)
{
	int Channel;
	wxObject* Sender = event.GetEventObject();

	for (Channel = 0; Channel < 16; Channel++)
	{
		if (Sender == this->VolumeSlider[Channel])
		{
			GSynth->SetChannelVolume(Channel, this->VolumeSlider[Channel]->GetValue());
		}

		if (Sender == this->BalanceSlider[Channel])
		{
			GSynth->SetChannelBalance(Channel, this->BalanceSlider[Channel]->GetValue());
		}
	}
}  // wxFluidMainFrame::OnMixerController
// -----------------------------------------------------
