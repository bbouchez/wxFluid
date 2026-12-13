/*
 *  InternalFXControl.cpp
 *  wxFluid Synthesizer
 *  Frame to control FluidSynth internal FX engine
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

#include "InternalFXControl.h"

#define ID_VOLUME_KNOB			1000
#define ID_REVERB_ROOM_KNOB		1001
#define ID_REVERB_DAMP_KNOB		1002
#define ID_REVERB_WIDTH_KNOB	1003
#define ID_REVERB_LEVEL_KNOB	1005
#define ID_CHORUS_N_KNOB		1006
#define ID_CHORUS_LEVEL_KNOB	1007
#define ID_CHORUS_SPEED_KNOB	1008
#define ID_CHORUS_DEPTH_KNOB	1009
#define ID_REVERB_ON_OFF		1010
#define ID_CHORUS_ON_OFF		1011
#define ID_CHORUS_WAVE			1012

extern wxBitmap* KnobBitmap;
extern wxBitmap* ToggleBitmapOff;
extern wxBitmap* ToggleBitmapOn;
extern wxBitmap* WaveBitmapTri;
extern wxBitmap* WaveBitmapSine;

extern bool ConfigChanged;

// On Linux and MacOS, the front panel controls can not have the background bitmap as parent
// The control position is then given relative to main window, so we have to offset them
#ifdef __TARGET_WIN__
#define OffsetXPanel		0
#define OffsetYPanel		0
#else
#define OffsetXPanel		15
#define OffsetYPanel		5
#endif

wxBEGIN_EVENT_TABLE(CInternalFXControl, wxFrame)
EVT_KNOB_CHANGE(ID_REVERB_ROOM_KNOB, CInternalFXControl::OnReverbRoomSizeKnob)
EVT_KNOB_CHANGE(ID_REVERB_DAMP_KNOB, CInternalFXControl::OnReverbDampingKnob)
EVT_KNOB_CHANGE(ID_REVERB_WIDTH_KNOB, CInternalFXControl::OnReverbDampingKnob)
EVT_KNOB_CHANGE(ID_REVERB_LEVEL_KNOB, CInternalFXControl::OnReverbLevelKnob)
EVT_KNOB_CHANGE(ID_CHORUS_N_KNOB, CInternalFXControl::OnChorusNKnob)
EVT_KNOB_CHANGE(ID_CHORUS_LEVEL_KNOB, CInternalFXControl::OnChorusLevelKnob)
EVT_KNOB_CHANGE(ID_CHORUS_SPEED_KNOB, CInternalFXControl::OnChorusSpeedKnob)
EVT_KNOB_CHANGE(ID_CHORUS_DEPTH_KNOB, CInternalFXControl::OnChorusDepthKnob)
EVT_BUTTON(ID_REVERB_ON_OFF, CInternalFXControl::OnReverbOnOff)
EVT_BUTTON(ID_CHORUS_ON_OFF, CInternalFXControl::OnChorusOnOff)
EVT_BUTTON(ID_CHORUS_WAVE, CInternalFXControl::OnChorusWave)
wxEND_EVENT_TABLE()

CInternalFXControl::CInternalFXControl(wxWindow* Parent, CwxFluidSynth* FluidSynth) : CFluidInternalFXControlFrame(Parent)
{
	wxWindow* ControlParent;

	this->Synth = FluidSynth;

#ifdef __TARGET_MAC__
	this->BackgroundBitmap->SetBitmap(wxBitmap("background_internal_fx", wxBITMAP_TYPE_PNG_RESOURCE));
#endif
#ifdef __TARGET_WIN__
	this->BackgroundBitmap->SetBitmap(wxBitmap("background_internal_fx", wxBITMAP_TYPE_PNG_RESOURCE));
#endif
#ifdef __TARGET_LINUX__
	this->BackgroundBitmap->SetBitmap(wxBitmap("images/background_internal_fx.png", wxBITMAP_TYPE_PNG));
#endif

	// On Linux and Mac OS platform, a wxBitmap can not be used as a parent for the controls
#ifdef __TARGET_WIN__
	ControlParent = this->BackgroundBitmap;
#else
	ControlParent = this;
#endif

	this->ReverbOnToggle = new wxOnOffBitmapButton(ControlParent, ID_REVERB_ON_OFF, ToggleBitmapOff, ToggleBitmapOn, wxPoint(27 + OffsetXPanel, 61 + OffsetYPanel), wxSize(60, 60), wxBORDER_NONE);
	this->ReverbRoomSizeKnob = new wxAnimKnob(ControlParent, ID_REVERB_ROOM_KNOB, KnobBitmap, 66, 128, wxPoint(97 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ReverbDampingKnob = new wxAnimKnob(ControlParent, ID_REVERB_DAMP_KNOB, KnobBitmap, 66, 128, wxPoint(177 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ReverbWidthKnob = new wxAnimKnob(ControlParent, ID_REVERB_WIDTH_KNOB, KnobBitmap, 66, 128, wxPoint(257 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ReverbLevelKnob = new wxAnimKnob(ControlParent, ID_REVERB_LEVEL_KNOB, KnobBitmap, 66, 128, wxPoint(337 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);

	this->ChorusOnToggle = new wxOnOffBitmapButton(ControlParent, ID_CHORUS_ON_OFF, ToggleBitmapOff, ToggleBitmapOn, wxPoint(447 + OffsetXPanel, 61 + OffsetYPanel), wxSize(60, 60), wxBORDER_NONE);
	this->ChorusNKnob = new wxAnimKnob(ControlParent, ID_CHORUS_N_KNOB, KnobBitmap, 66, 128, wxPoint(517 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ChorusSpeedKnob = new wxAnimKnob(ControlParent, ID_CHORUS_SPEED_KNOB, KnobBitmap, 66, 128, wxPoint(597 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ChorusDepthKnob = new wxAnimKnob(ControlParent, ID_CHORUS_DEPTH_KNOB, KnobBitmap, 66, 128, wxPoint(677 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ChorusLevelKnob = new wxAnimKnob(ControlParent, ID_CHORUS_LEVEL_KNOB, KnobBitmap, 66, 128, wxPoint(757 + OffsetXPanel, 61 + OffsetYPanel), wxSize(66, 66), wxBORDER_NONE);
	this->ChorusWaveToggle = new wxOnOffBitmapButton(ControlParent, ID_CHORUS_WAVE, WaveBitmapSine, WaveBitmapTri, wxPoint(636 + OffsetXPanel, 130 + OffsetYPanel), wxSize(66, 29), wxBORDER_NONE);

}  // CInternalFXControl::CInternalFXControl
// -----------------------------------------------------

void CInternalFXControl::OnClose(wxCloseEvent& WXUNUSED(event))
{
	this->Hide();
}  // CInternalFXControl::OnClose
// -----------------------------------------------------

void CInternalFXControl::OnReverbRoomSizeKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetReverbRoomSize(this->ReverbRoomSizeKnob->GetValue());
}  // CInternalFXControl::OnReverbRoomSizeKnob
// -----------------------------------------------------

void CInternalFXControl::OnReverbDampingKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetReverbDamping(this->ReverbDampingKnob->GetValue());
}  // CInternalFXControl::OnReverbDampingKnob
// -----------------------------------------------------

void CInternalFXControl::OnReverbWidthKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetReverbWidth(this->ReverbWidthKnob->GetValue());
}  // CInternalFXControl::OnReverbWidthKnob
// -----------------------------------------------------

void CInternalFXControl::OnReverbLevelKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetReverbLevel(this->ReverbLevelKnob->GetValue());
}  // CInternalFXControl::OnReverbLevelKnob
// -----------------------------------------------------

void CInternalFXControl::OnChorusNKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusNumber(this->ChorusNKnob->GetValue()*99.0);
}  // CInternalFXControl::OnChorusNKnob
// -----------------------------------------------------

void CInternalFXControl::OnChorusLevelKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusLevel(this->ChorusLevelKnob->GetValue());
}  // CInternalFXControl::OnChorusLevelKnob
// -----------------------------------------------------

void CInternalFXControl::OnChorusSpeedKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusSpeed(this->ChorusSpeedKnob->GetValue());
}  // CInternalFXControl::OnChorusSpeedKnob
// -----------------------------------------------------

void CInternalFXControl::OnChorusDepthKnob(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusDepth(ChorusDepthKnob->GetValue());
}  // CInternalFXControl::OnChorusDepthKnob
// -----------------------------------------------------

void CInternalFXControl::OnReverbOnOff(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetReverbState(this->ReverbOnToggle->GetValue());
}  // CInternalFXControl::OnReverbOnOff
// -----------------------------------------------------

void CInternalFXControl::OnChorusOnOff(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusState(this->ChorusOnToggle->GetValue());
}  // CInternalFXControl::OnChorusOnOff
// -----------------------------------------------------

void CInternalFXControl::OnChorusWave(wxCommandEvent& WXUNUSED(event))
{
	ConfigChanged = true;
	this->Synth->SetChorusWave(this->ChorusWaveToggle->GetValue());
}  // CInternalFXControl::OnChorusWave
// -----------------------------------------------------

void CInternalFXControl::UpdatePanel(void)
{
	this->ReverbOnToggle->SetValue(this->Synth->ReverbControlOn);
	this->ReverbRoomSizeKnob->SetValue(this->Synth->ReverbRoomSizeControl);
	this->ReverbDampingKnob->SetValue(this->Synth->ReverbDampingControl);
	this->ReverbWidthKnob->SetValue(this->Synth->ReverbWidthControl);
	this->ReverbLevelKnob->SetValue(this->Synth->ReverbLevelControl);

	this->ChorusOnToggle->SetValue(this->Synth->ChorusControlOn);
	this->ChorusNKnob->SetValue((float)this->Synth->ChorusNumberControl*0.01f);
	this->ChorusSpeedKnob->SetValue(this->Synth->ChorusSpeedControl);
	this->ChorusDepthKnob->SetValue(this->Synth->ChorusDepthControl);
	this->ChorusLevelKnob->SetValue(this->Synth->ChorusLevelControl);
	this->ChorusWaveToggle->SetValue(this->Synth->ChorusWaveTriangle);
}  // CInternalFXControl::UpdatePanel
// -----------------------------------------------------
