#include <nds.h>
#include <maxmod9.h>
#include "sounds.h"
#include "nifi.h"
#include "blockID.h"
#include "blocks.h"
#include "mining.h"
#include "files.h"
#include "Config.h"
#include <stdio.h>
#include <dswifi9.h>

#include "general.h"
#include "audio/audio.h"

#define SFX_CACHE_SIZE 16

int soundsPos = 0;
int loadedSounds[SFX_CACHE_SIZE];
mm_sfxhand loadedHandles[SFX_CACHE_SIZE];
bool soundBankReady = false;

Music loadedMusic = MUSIC_NONE;
bool streamOpen = false;
bool reqStreamClose = false;

FILE *file = nullptr;
WaveInfo w;

void stopStream()
{
	if (!streamOpen)
		return;
	mmStreamClose();
	if (file != nullptr)
	{
		fclose(file);
		file = nullptr;
	}
	streamOpen = false;
	loadedMusic = MUSIC_NONE;
	reqStreamClose = false;
}

bool streamIsOpen()
{
	if (reqStreamClose)
	{
		reqStreamClose = false;
		stopStream();
	}
	return streamOpen;
}

s16 volumeFunc(s16 orig, u16 factor)
{
	s32 n = (s32) orig * factor;
	s16 r = n / 25;
	return r;
}

mm_word stream(mm_word length, mm_addr dest, mm_stream_formats format)
{
	s16* d = (s16*) dest;
	uint req = 0;
	while (req < length)
	{
		if (w.dataSize < w.blockAlign)
		{
			stopStream();
			return length;
		}
		*d++ = volumeFunc((s16) getADCM(file, &w), getGlobalSettings()->musicVolume);
		req++;
	}
	return length;
}

void playStreamSong()
{
	if (streamOpen)
		return;
	int ret = parseWave(file, &w);
	if (ret)
		return;
	ADCMReset();
	mm_stream musicStream;
	musicStream.buffer_length = 1024;
	musicStream.callback = stream;
	musicStream.timer = MM_TIMER1;
	musicStream.manual = true;

	musicStream.sampling_rate = w.sampleRate;
	musicStream.format = MM_STREAM_16BIT_MONO;
	mmStreamOpen(&musicStream);
	mmStreamUpdate();
	mmStreamUpdate();
	streamOpen = true;
}

void initSound(void)
{
	for (int i = 0; i < SFX_CACHE_SIZE; ++i)
	{
		loadedSounds[i] = SOUND_NONE;
		loadedHandles[i] = 0;
	}

	const char *sbPath = nullptr;
	FILE *f = fopen("fat:/data/Mine-DS-Multiworld/soundbank.bin", "rb");
	if (f)
	{
		fclose(f);
		sbPath = "fat:/data/Mine-DS-Multiworld/soundbank.bin";
	}
	else
	{
		f = fopen("fat:/data/Mine-DS/soundbank.bin", "rb");
		if (f)
		{
			fclose(f);
			sbPath = "fat:/data/Mine-DS/soundbank.bin";
		}
	}

	if (!sbPath)
		return;

#pragma GCC diagnostic ignored "-Wwrite-strings"
	mmInitDefault((char*)sbPath);
#pragma GCC diagnostic pop
	soundBankReady = true;
}

static int loadSoundSlot(int sfx)
{
	if (!soundBankReady || sfx <= SOUND_NONE || sfx >= MSL_NSAMPS)
		return -1;

	for (int i = 0; i < SFX_CACHE_SIZE; ++i)
	{
		if (loadedSounds[i] == sfx)
			return i;
	}

	int slot = soundsPos;
	if (loadedSounds[slot] != SOUND_NONE)
	{
		if (loadedHandles[slot] != 0)
		{
			mmEffectCancel(loadedHandles[slot]);
			loadedHandles[slot] = 0;
		}
		mmUnloadEffect((mm_word)loadedSounds[slot]);
	}

	loadedSounds[slot] = sfx;
	loadedHandles[slot] = 0;
	soundsPos = (soundsPos + 1) & (SFX_CACHE_SIZE - 1);
	mmLoadEffect((mm_word)sfx);
	return slot;
}

int getBlockPanning(int x, int camX)
{
	int p = (16 * (x - ((camX + 256 / 2) / 16)) + camX % 16) + 256 / 2 + 1;
	if (p < 0) return 0;
	if (p > 255) return 255;
	return p;
}

void playSound(Sound sfx, mm_byte volume, mm_byte panning)
{
	int slot = loadSoundSlot(sfx);
	if (slot < 0)
		return;

	mm_sound_effect mobSound = {};
	mobSound.id = (mm_word) sfx;
	mobSound.rate = 1024;
	mobSound.handle = 0;
	mobSound.volume = (mm_byte) volumeFunc(volume, getGlobalSettings()->sfxVolume);
	mobSound.panning = panning;
	loadedHandles[slot] = mmEffectEx(&mobSound);
}

int getSfx(int blockID, SoundType sound)
{
	bool r = (rand() % 2) != 0;
	SoundAudio audio = getBlockAudio(blockID);
	bool step = (sound == SOUND_TYPE_STEP);
	switch (audio)
	{
	case SOUND_SNOW:   return step ? (r ? SFX_STEP_SNOW_1 : SFX_STEP_SNOW_2)     : (r ? SFX_DIG_SNOW_1 : SFX_DIG_SNOW_2);
	case SOUND_STONE:  return step ? (r ? SFX_STEP_STONE_1 : SFX_STEP_STONE_2)   : (r ? SFX_DIG_STONE_1 : SFX_DIG_STONE_2);
	case SOUND_CLOTH:  return step ? (r ? SFX_STEP_CLOTH_1 : SFX_STEP_CLOTH_2)   : (r ? SFX_DIG_CLOTH_1 : SFX_DIG_CLOTH_2);
	case SOUND_WOOD:   return step ? (r ? SFX_STEP_WOOD_1 : SFX_STEP_WOOD_2)     : (r ? SFX_DIG_WOOD_1 : SFX_DIG_WOOD_2);
	case SOUND_GRAVEL: return step ? (r ? SFX_STEP_GRAVEL_1 : SFX_STEP_GRAVEL_2) : (r ? SFX_DIG_GRAVEL_1 : SFX_DIG_GRAVEL_2);
	case SOUND_SAND:   return step ? (r ? SFX_STEP_SAND_1 : SFX_STEP_SAND_2)     : (r ? SFX_DIG_SAND_1 : SFX_DIG_SAND_2);
	case SOUND_GRASS:  return step ? (r ? SFX_STEP_GRASS_1 : SFX_STEP_GRASS_2)   : (r ? SFX_DIG_GRASS_1 : SFX_DIG_GRASS_2);
	case SOUND_LADDER: return step ? (r ? SFX_STEP_LADDER_1 : SFX_STEP_LADDER_2) : (r ? SFX_DIG_WOOD_1 : SFX_DIG_WOOD_2);
	default: return -1;
	}
}

void playBlockSfx(int blockID, SoundType type, mm_byte volume, mm_byte panning)
{
	if (!soundBankReady || blockID == AIR)
		return;
	int sfxID = getSfx(blockID, type);
	int slot = loadSoundSlot(sfxID);
	if (slot < 0)
		return;

	mm_sound_effect blockSound = {};
	blockSound.id = (mm_word) sfxID;
	blockSound.rate = 1024;
	blockSound.handle = 0;
	blockSound.volume = (mm_byte) volumeFunc(volume, getGlobalSettings()->sfxVolume);
	blockSound.panning = panning;
	loadedHandles[slot] = mmEffectEx(&blockSound);
}

void playSoundNifi(Sound sfx)
{
	int slot = loadSoundSlot(sfx);
	if (slot < 0)
		return;
	loadedHandles[slot] = mmEffect((mm_word)sfx);
}

void playMusic(Music song)
{
	if (song == MUSIC_NONE)
		return;

	if (song != loadedMusic)
	{
		stopMusic();
		if (file != nullptr)
		{
			fclose(file);
			file = nullptr;
		}
		file = fopen("fat:/data/Mine-DS-Multiworld/soundtrack.wav", "rb");
		if (!file)
			file = fopen("fat:/data/Mine-DS/soundtrack.wav", "rb");
		if (file != nullptr)
		{
			playStreamSong();
			loadedMusic = MUSIC_STREAM;
		}
		else
		{
			loadedMusic = MUSIC_NONE;
		}
	}
}

void stopMusic(void)
{
	if (loadedMusic == MUSIC_NONE)
		return;

	stopStream();
	loadedMusic = MUSIC_NONE;
}
