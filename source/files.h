#include <string>
#pragma once

#include "world/World.h"
#include "Config.h"


#ifdef NITRO_AND_FAT
#define USE_FAT
#define USE_NITRO
#define SHOULD_SAVE true
#define SHOULD_LOAD true
#define SOUNDBANK_FILENAME "nitro:/soundbank.bin"
#define SOUNDTRACK_FILENAME "nitro:/soundtrack.wav"
#define MINE_DS_FOLDER "fat:/data/Mine-DS-Multiworld/"
#endif

#ifdef JUST_NITRO
#define USE_NITRO
#define SHOULD_SAVE false
#define SHOULD_LOAD false
#define SOUNDBANK_FILENAME "nitro:/soundbank.bin"
#define SOUNDTRACK_FILENAME "nitro:/soundtrack.wav"
#define MINE_DS_FOLDER "nitro:/Mine-DS-Multiworld/"
#endif

#ifdef JUST_FAT
#define USE_FAT
#define SHOULD_SAVE true
#define SHOULD_LOAD true
#define SOUNDBANK_FILENAME "fat:/data/Mine-DS/soundbank.bin"
#define SOUNDTRACK_FILENAME "fat:/data/Mine-DS/soundtrack.wav"
#define MINE_DS_FOLDER "fat:/data/Mine-DS-Multiworld/"
#endif

#define WORLDS_FOLDER	"Worlds/"
#define VANILLA_WORLD_PATH	"fat:/data/Mine-DS/MineWorld.dat"
#define CONTROLS_FILENAME	"MineConfig.cfg"
#define TEXTURE_FOLDER "Textures/"

void initFile(void);
void setCurrentWorldName(const std::string &name);
std::string getCurrentWorldName();
std::string getWorldFilePath(const std::string &name);
bool deleteWorldFile(const std::string &name);
bool vanillaWorldExists();
bool importVanillaWorld(const std::string &newName);
bool saveWorld(World &world);
bool saveConfig(Config *controls);
bool loadWorld(World *&world);
bool loadConfig(Config *controls);
bool loadTexture(const char *fileName);
