# Mine DS Multiworld

## What is it?

### Fork of Mine DS

To be somewhat inaccurate, this project is a glorified ROM hack of Mine DS by Matthew Scholefield, modifying the source code of the game and recompiling it with the new features. Building off version 0.4.1 of the vanilla game, we built our modified version of the latest and most feature packed version.

### First step for a Mine DS overhaul

While this project is specifically called Multiworld, this is only the first of at least 3 phases in overhauling Mine DS and striving to breathe life into this sleeper pick of a game. After this phase of the project(which adds multiple world saves, the ability to import vanilla worlds, and the ability to name your worlds), I plan to add DSi functionality to the game, such that you can play this on a 3DS in Twilight menu using DSi mode and unlock the full 16 MB RAM and 133 MHz CPU of DSi mode instead of being locked to 4 MB RAM and 67 MHz CPU in regular DS mode. This paves the way for the 3rd and possibly final phase of the project: adding mod capabilities to Mine DS. After all, what gave Minecraft such evergreen popularity was, besides the multiplayer, the amount of fan made mods and addons, spicing up the gameplay between the yearly updates. I was thinking a 3 layered mod menu with increasing mod complexity. I was also thinking that, for more complex mods like new dimensions, we could employ the 16 MB RAM of DSi mode, while less complex mods would be available for regular DS users.

## Installation

### Real hardware on DS or DSi

#### Flashcart (DS or DS Lite or DSi)
* Download the current release of Mine DS Multiworld
* Copy Mine-DS-Multiworld.nds and the data folder onto the root of your flashcart's microSD card, merging with any existing data folder
* Boot your flashcart and launch Mine-DS-Multiworld.nds; flashcarts automatically run homebrew in DS mode
* Enjoy!

#### DSi (TWiLight Menu++ via SD card)
* Put the Mine-DS-Multiworld.nds file in the folder on your SD card where your DS Roms are so Twilight menu can see all of them. It does not really matter where it is besides that
* Boot up TWiLight Menu++, press Y when hovering over the game, and set Run in to DS mode and ARM9 CPU Speed to 67 mhz NTR
* Enjoy!



### Real hardware on 3DS

* Download the current release of Mine DS Multiworld
* Put the Mine-DS-Multiworld.nds file in the folder on your SD card where your DS Roms are so Twilight menu can see all of them. It does not really matter where it is besides that
* Copy the data folder onto the root of your SD card. It is perfectly normal for it to merge with any data folder already there.
* Boot up Twilight menu, press y when hovering over the game, and change Run in to DS mode and ARM9 CPU Speed to 67mhz NTR
* Enjoy!

### MelonDS on PC

* Install the latest release of MelonDS
* From the top menu, select Config, then Emu settings, then DLDI from the menu that pops up
* Make sure that SD card image is dldi.bin, image size is 256 MB, and that, once you create a folder that you wish to act as your virtual SD card, you turn off Read only SD and turn on Sync SD to folder
* Copy the data folder from the release into the folder you have made your virtual SD card
* Clicking ok and exiting out of that menu, select File from the top menu, then Open ROM..., then find and select Mine-DS-Multiworld.nds
* Enjoy!

## Why is it?

### Love of the game

I stumbled upon this game after researching legal Minecraft like games, particularly 2D Minecraft ones, and none blew me away like this. The options for creative and survival, full on progression, crafting, combat, and the ability to place and break blocks in both the main ground and the background made this the 2D Minecraft game. Adding the options for multiple worlds, including importing vanilla worlds, would make an already great game even better.

### Room for improvement

While it is the best 2D Minecraft like game, Mine DS does have its flaws, however understandable they are. The inability to change between creative and survival, the lack of mobs, the inability to switch menu tabs when the inventory is on the top screen, a lack of beds, and more left this game with significant potential for greatness. Adding multiple world saves would be the first big leap in turning that potential into reality.


## Credit where credit is due

### Vibe coding
Being fully upfront, I heavily relied on vibe coding and ai assistance(particularly the ai overviews on google) to code this. I am not a person who knows how to code, and I frankly have little desire to do so. With that being said, if someone who has actual coding knowledge would like to help with the project or take the reins for improving it, I would be more than happy to grant your request.

### Giving credit for the music

Although it is a stunning remix of Minecraft's soundtrack, the background music bundled with vanilla Mine DS does technically violate the copyrighted status of said music(unless they got permission to use it or for some other unforseen reason). With that being said, I have chosen to bundle in a song that has a more permissive license while still fitting the vibe. I ended up choosing Pacific by Riyhsal, of which I have attributed right below:
* Song: Pacific
* Composer: Riyhsal
* Website: https://open.spotify.com/artist/2UgXTpXlHjf8Vs5B7GV7d1
* License: Creative Commons (BY 3.0) https://creativecommons.org/licenses/by/3.0/
* Music powered by BreakingCopyright: https://breakingcopyright.com

For reference, this song is not included as part of the game, but is distributed separately as a wav that the game reads and plays, which is why this project is under a GPL-3.0 rather than a CC BY 3.0 license. Also, I did convert the mp3 of the song into 22,050 Hz Mono IMA ADPCM WAV and boosted the volume so it would sound good on a DS or 3DS.

### Credit for the base game

This project is a modified version of the homebrew game Mine DS by Matthew Scholefield, LukeSilva, and ray. Given the stipulations under their GPL-3.0 license, I am obliged to license this project under the GNU General Public License, or GPL-3.0. You can find their Github repository at https://github.com/MatthewScholefield/mine-ds, and you can find the modified source code of the game at https://github.com/ReverendHeretic/Mine-DS-Supercharged/tree/multiworld
