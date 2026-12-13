/*
 *  SFPresetManager.cpp
 *  wxFluid Synthesizer
 *  wxFluid SoundFont and Presets management dialog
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

#include "SFPresetManager.h"

// Columns index on Preset tab
#define SOUNDFONT_COLUMN		0
#define BANK_COLUMN				1
#define PRESET_COLUMN			2

extern bool ConfigChanged;

CSoundFontPresetManager::CSoundFontPresetManager(wxWindow* Parent, CwxFluidSynth* FluidSynth) : CSoundFontPresetManagerDialog(Parent)
{
	this->Synth = FluidSynth;
	this->SelectedSFLine = 0;			// wxGrid selects first line by default when displayed the first time

	for (int i = 0; i < MAX_SOUND_FONTS; i++)
	{
		this->SFGrid->SetReadOnly(i, 0, true);
		this->SFGrid->SetCellValue(i, 0, FluidSynth->SoundFontFilePath[i]);
	}

	this->SelectedMIDIChannel = -1;
#ifndef __TARGET_LINUX__
    // The SetCornerLabelValue is not available on wxGTK 3.0    Sigh....
	this->SFGrid->SetCornerLabelValue("Slot");
#endif // __TARGET_LINUX__

	this->TotalSFChoices = 0;
	for (int i = 0; i < MAX_SOUND_FONTS; i++)
	{
		this->SFNameChoice[i] = "";
		this->SFIndexChoice[i] = -1;
	}

	this->RebuildSoundFontList();

#ifdef __TARGET_LINUX__
	this->SetSize(800, 700);
	this->SFGrid->SetColSize(0, 800);
#endif
}  // CSoundFontPresetManager::CSoundFontPresetManager
// -----------------------------------------------------

void CSoundFontPresetManager::OnBtnLoad(wxCommandEvent& WXUNUSED(event))
{
	this->LoadSoundFontInSlot();
}  // CSoundFontPresetManager::OnBtnLoad
// -----------------------------------------------------

void CSoundFontPresetManager::OnBtnUnload(wxCommandEvent& WXUNUSED(event))
{
	if (this->SelectedSFLine == -1)
	{
		wxMessageBox("Select a SoundFont slot first", "Delete SoundFont", wxOK + wxICON_INFORMATION);
		return;
	}

	// TODO : maybe add a confirmation message box before removing the soundfont

	// Deactivate all channels using the soundfont, as loading a soundfont does not load any preset
	// This forces the user to select a soundfont and a preset, so it is reloaded in the engine
	for (int Channel = 0; Channel < 16; Channel++)
	{
		if (this->Synth->SoundFontSlotForMIDIChannel[Channel] == this->SelectedSFLine)
		{
			this->Synth->SoundFontSlotForMIDIChannel[Channel] = -1;
		}
	}

	ConfigChanged = true;
	this->Synth->PresetConfigurationChanged = true;
	Synth->UnloadSoundFont(SelectedSFLine, true);
	this->SFGrid->SetCellValue(this->SelectedSFLine, 0, "");

	this->RebuildSoundFontList();
}  // CSoundFontPresetManager::OnBtnUnload
// -----------------------------------------------------

void CSoundFontPresetManager::OnClose(wxCloseEvent& WXUNUSED(event))
{
	this->EndModal(wxID_OK);
}  // CSoundFontPresetManager::OnClose
// -----------------------------------------------------

void CSoundFontPresetManager::OnSFGridSelected(wxGridEvent& event)
{
	int Row = event.GetRow();

	this->SelectedSFLine = Row;
}  // CSoundFontPresetManager::OnGridSelected
// -----------------------------------------------------

void CSoundFontPresetManager::OnSFGridDblClick(wxGridEvent& event)
{
	int Row = event.GetRow();

	this->SelectedSFLine = Row;
	this->LoadSoundFontInSlot();
}  // CSoundFontPresetManager::OnSFGridDblClick
// -----------------------------------------------------

void CSoundFontPresetManager::LoadSoundFontInSlot(void)
{
	int SFID;
	wxString FilePath;

	if (this->SelectedSFLine == -1)
	{
		wxMessageBox("Select a SoundFont slot first", "Load SoundFont", wxOK + wxICON_INFORMATION);
		return;
	}

	wxFileDialog dialog(this, wxT("Load SoundFont"), wxEmptyString, wxEmptyString, wxT("SF2 Soundfonts (*.sf2)|*.sf2;*.SF2"), wxFD_OPEN + wxFD_FILE_MUST_EXIST);
	if (dialog.ShowModal() == wxID_OK)
	{
		// If there was already a SoundFont loaded in this slot, unload it
		ConfigChanged = true;
		this->Synth->PresetConfigurationChanged = true;
		Synth->UnloadSoundFont(SelectedSFLine, true);
		this->SFGrid->SetCellValue(this->SelectedSFLine, 0, "");

		FilePath = dialog.GetPath();
		SFID = this->Synth->LoadSoundFont(FilePath, SelectedSFLine);

		// Deactivate all channels using the soundfont, as loading a soundfont does not load any preset
		// This forces the user to select a soundfont and a preset, so it is reloaded in the engine
		for (int Channel = 0; Channel < 16; Channel++)
		{
			if (this->Synth->SoundFontSlotForMIDIChannel[Channel] == this->SelectedSFLine)
			{
				this->Synth->SoundFontSlotForMIDIChannel[Channel] = -1;
			}
		}

		this->RebuildSoundFontList();
		this->SFGrid->SetCellValue(this->SelectedSFLine, 0, FilePath);

		if (SFID <= 0)
		{
			wxMessageBox("Can not load the SoundFont file", "Error", wxOK + wxICON_ERROR);
		}
	}
}  // CSoundFontPresetManager::LoadSoundFontInSlot
// -----------------------------------------------------

void CSoundFontPresetManager::RebuildSoundFontList(void)
{
	wxFileName FileName;

	this->TotalSFChoices = 0;

	for (int i = 0; i < MAX_SOUND_FONTS; i++)
	{
		if (this->Synth->FontID[i] != -1)  // Only take loaded SoundFonts into account, as we will need it to retrieve the preset names
		{
			FileName = this->Synth->SoundFontFilePath[i];
			SFNameChoice[TotalSFChoices] = FileName.GetName();
			SFIndexChoice[TotalSFChoices] = i;
			this->TotalSFChoices += 1;
		}
	}
}  // CSoundFontPresetManager::RebuildSoundFontList
// -----------------------------------------------------
