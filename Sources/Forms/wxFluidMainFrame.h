/*
 *  wxFluidMainFrame.h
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

#ifndef __MAINFRAME_H__
#define __MAINFRAME_H__

#include "wx/wxprec.h"
#ifndef WX_PRECOMP
    #include "wx/wx.h"
#endif

#include "wxFluidAppConfig.h"
#include "wxFluidMainForms.h"
#include "VirtualKeyboard.h"
#include "wxAnimKnob.h"
#include "wxOnOffBitmapButton.h"
#include "InternalFXControl.h"
#include "wxSimpleLinearController.h"

extern wxBitmap* KnobBitmap;
extern wxBitmap* ToggleBitmapOff;
extern wxBitmap* ToggleBitmapOn;
extern wxBitmap* WaveBitmapTri;
extern wxBitmap* WaveBitmapSine;
extern wxBitmap* IconBitmap;

class wxFluidMainFrame : public CMainFrame
{
public:
	wxFluidMainFrame (wxWindow* parent);

    // event handlers (these functions should _not_ be virtual)
	void OnClose(wxCloseEvent &event);
	void OnRefreshTimer(wxTimerEvent& event);

    void OnQuit(wxCommandEvent& event);

	void OnMenuClearPresets(wxCommandEvent& event);
	void OnMenuLoadPresets(wxCommandEvent& event);
	void OnMenuSavePresets(wxCommandEvent& event);
	void OnMenuSavePresetsAs(wxCommandEvent& event);

	void OnMenuConfigureAudio(wxCommandEvent& event);
	void OnMenuConfigureMIDI(wxCommandEvent& event);

	void OnViewVirtualKeyboard(wxCommandEvent& event);
	void OnViewInternalFX(wxCommandEvent& event);

	void OnConfigureSoundFontsPresets(wxCommandEvent& event);

	// Channel edition events
	void OnChannelChoice(wxCommandEvent& event);
	void OnChannelSoundFontSelection(wxCommandEvent& event);
	void OnChannelBankEdit(wxCommandEvent& event);
	void OnChannelPresetSelection(wxCommandEvent& event);

	void OnAbout(wxCommandEvent& event);

	//! Refreshes all front panel controls with values in synth engine
	void UpdateFrontPanel(void);

private:
    wxDECLARE_EVENT_TABLE();

	CVirtualKeyboard* VirtualKeyboard;
	CInternalFXControl* InternalFXControl;

	wxString PresetFileName;

	wxAnimKnob* VolumeKnob;

	wxSimpleLinearController* VolumeSlider[16];
	wxSimpleLinearController* BalanceSlider[16];

	// Array to make list of soundfont appear as consecutive (they can be not consecutive in the synth memory)
	unsigned int TotalSFChoices;
	wxString SFNameChoice[MAX_SOUND_FONTS];			// Name without path
	int SFIndexChoice[MAX_SOUND_FONTS];				// Index of SoundFont in synth corresponding to possible choices

	// List of presets for the currently selected channel
	wxString PresetNameForDisplayedChannel[128];		// List of concatenated presets (no spaces between names)
	unsigned int PresetProgNumberForDisplayedChannel[128];		// MIDI Program number for each entry in the preset table
	unsigned int TotalPresetsForDisplayedChannel;

	void OnVolumeKnob(wxCommandEvent& event);
	void OnMixerController(wxCommandEvent& event);

	//! Update all edition controls for indicated channel
	void UpdateChannelDisplay(unsigned int Channel);

	//! Fill internal array with soundfont names (all names are consecutive in the array)
	void BuildSoundFontIndexList(void);
	//! Set contents of wxChoice SoundFont selector for channel
	void FillSoundFontSelector(void);
	//! Display bank number in the MSB/LSB notation
	void DisplayBankNumber(unsigned int Channel);
	//! Set contents of wxChoice preset selector for channel
	void FillPresetSelector(unsigned int Channel);
	//! Load preset selected in wxChoice in the channel
	void LoadSelectedPresetInSynth(int Channel);
};

#endif
