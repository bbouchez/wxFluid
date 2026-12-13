/*
 *  SynthClass.h
 *  wxFluid Synthesizer
 *  Definition of CwxFluidSynth class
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

#ifndef __SYNTHCLASS_H__
#define __SYNTHCLASS_H__

#include "wx/wxprec.h"
#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#ifdef __TARGET_MAC__
#include "/opt/local/include/fluidsynth.h"
#else
#include "fluidsynth.h"
#endif
#include "wxFluidAppConfig.h"
#include "RtMidi.h"
#include "RtAudio.h"
#include "RTP_MIDI.h"
#include "NetUMP.h"
#include "CThread.h"
#include "SystemSleep.h"

#define WINDOWS_WASAPI_DRIVER		0
#define WINDOWS_ASIO_DRIVER			1

#define LINUX_JACK_DRIVER			0
#define LINUX_ALSA_DRIVER			1

#define MIDI_NETWORK_OFF			0
#define MIDI_NETWORK_RTPMIDI		1
#define MIDI_NETWORK_NETUMP			2

// Default values for reverb and chorus
#define DEFAULT_VOLUME              0.33f
#define DEFAULT_REVERB_ROOM_SIZE    0.5f
#define DEFAULT_REVERB_DAMPING      0.0f
#define DEFAULT_REVERB_WIDTH        0.6f
#define DEFAULT_REVERB_LEVEL        0.0f
#define DEFAULT_CHORUS_NUMBER       0.5f
#define DEFAULT_CHORUS_SPEED        0.15f
#define DEFAULT_CHORUS_DEPTH        0.5f
#define DEFAULT_CHORUS_LEVEL        0.0f

//! Maximum number of SF2 files that can be loaded in the engine
#define MAX_SOUND_FONTS				16

typedef struct {
	// Audio parameters
	unsigned int AudioDriverType;
	wxString AudioDeviceName;
	//unsigned int AudioPeriods;			// Removed in V3.0 as RtAudio does not use it
	unsigned int AudioBufferSize;
	bool ExclusiveWasapi;
	unsigned int SampleRate;
	// TODO : add sample format (16 bits, float)

	// MIDI parameters
	bool UseMIDIInput;					// Only for system MIDI
	wxString MIDIInputName;
	unsigned int MIDIChannels;
	unsigned int ProgChangeMode;		// 0 : GM, 1 : GS, 2 : MMA, 3 : XG
	unsigned int NetworkMIDIMode;		// 0 : no network MIDI, 1 : RTP-MIDI, 2 : NetUMP
	bool IsSessionInitiator;
	unsigned int RemoteDeviceIP;
	unsigned short LocalUDPPort;		// UDP port RTP-MIDI and Network UMP
	unsigned short RemoteUDPPort;		// UDP port of remote device when wxFluid is session initiator

	// Synth parameters
	unsigned int SynthStereoPairs;
	unsigned int SynthAudioGroups;
	unsigned int SynthMaxPolyphony;
} TWXFLUIDCONFIG;

class CwxFluidSynth {
public:
	CwxFluidSynth(void);
	~CwxFluidSynth();

	int CreateFluidEngine(void);
	void StopSynth(void);

	//! System MIDI callback
	void RTMIDICallback(std::vector< unsigned char > *message);
    //! RTP-MIDI callback
    void ProcessRTPMIDI(unsigned int DataSize, unsigned char* DataBlock);
    //! NetUMP callback
    void ProcessNetUMP(uint32_t* DataBlock);
	//! Audio processing callback
	void ProcessAudio(void* outputBuffer, unsigned int nBufferFrames);

	TWXFLUIDCONFIG Config;
	fluid_synth_t* synth;

	//! SoundFont identification
	// WARNING : SoundFont slot number IS NOT the SFID
	// Each slot contains SoundFont path and SFID if the SoundFont has been loaded correctly
	int FontID[MAX_SOUND_FONTS];							// -1 if SoundFont has not been loaded correctly (initialized when SF is loaded)
	wxString SoundFontFilePath[MAX_SOUND_FONTS];			// SF path is saved in the preset file

	// Preset management : one preset per MIDI channel
	int SoundFontSlotForMIDIChannel[16];					
	unsigned int PresetBank[16];							// MIDI Bank MSB + LSB : 0..16383
	unsigned int ProgNumber[16];							// MIDI Program Number : 0..127

	// Volume / Balance per channel
	unsigned int ChannelVolume[16];
	unsigned int ChannelBalance[16];
    
    // Images of controls on panel
    float VolumeControl;
    bool ReverbControlOn;
    float ReverbRoomSizeControl;
    float ReverbDampingControl;
    float ReverbWidthControl;
    float ReverbLevelControl;
    bool ChorusControlOn;
    int ChorusNumberControl;
    float ChorusSpeedControl;
    float ChorusDepthControl;
    float ChorusLevelControl;
	bool ChorusWaveTriangle;

	bool PresetConfigurationChanged;

	//! Load a SoundFont file in the engine
	//\! returns SoundFont ID
	int LoadSoundFont(wxString& SFPath, unsigned int Position);
	//! Unload the soundfont loaded in the indicated slot
	void UnloadSoundFont(unsigned int Position, bool ClearNameInConfig);

	// Methods to adjust font panel parameters
	void SetVolume(float Volume);
	void SetReverbState(bool ControlValue);
	void SetReverbRoomSize(float Size);
	void SetReverbDamping(float Damping);
	void SetReverbWidth(float Width);
	void SetReverbLevel(float Level);

	void SetChorusState(bool ControlValue);
	void SetChorusNumber(unsigned int Number);
	void SetChorusSpeed(float Speed);
	void SetChorusDepth(float Depth);
	void SetChorusLevel(float Level);
	void SetChorusWave(bool IsTriangle);

	void SetChannelVolume(unsigned int Channel, int Volume);
	void SetChannelBalance(unsigned int Channel, int Balance);

	int SaveEngineConfiguration(void);
	int LoadEngineConfiguration(void);

	int SavePresetConfiguration(wxString PresetFileName);

	//! Stop all notes, unload all soundfonts and set front panel commands to default
	void ClearPresets(void);
	//! Load a presets file into synth (loads soundfonts and initialize all channels)
	void LoadPresetFile(wxString PresetFileName);
	//! Reload all soundfonts and presets from current configuration data (not from file)
	// Used mainly to solve the issue when configuration is changed from the Preset dialog (engine does not reload presets properly after a SoundFont change)
	void ReloadPresetsFromConfigData(void);

	//! Start MIDI processing based on configuration parameters
	void StartMIDI(void);
	//! Stop the MIDI communication handlers
	void StopMIDI(void);

	//! Starts realtime audio engine
	int StartAudioEngine(void);
	//! Stop audio realtime thread
	void StopAudioEngine(void);

	//! Method to call every millisecond to run RTP-MIDI and Network UMP communication in background
	void RunNetworkMIDI(void);
    
    //! These two members must be public in order to get the connection status for the GUI
    CRTP_MIDI* RTPMIDIHandler;
    CNetUMPHandler* NetUMPHandler;
private:
	fluid_settings_t* settings;
	//fluid_audio_driver_t* adriver;
	RtMidiIn* MIDIInput;
	CThread* NetMIDIThread;
	RtAudio* AudioOutput;
    
    //! Send MIDI1.0 message from communication modules to synth engine
    void SendMIDI1ToFluid (uint8_t* MIDIMsg);

	//! Load preset data into memory but does not load soundfonts and does not initialize channels
	int LoadPresetConfiguration(wxString& PresetFileName);

	//! Unload all SoundFonts from the synth engine
	void UnloadAllSoundFonts(bool ClearNameInConfig);
};

#endif
