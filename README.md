Petris - A puzzle game of shapely pets for the Casio Loopy
===========

Build your favorite pets in all shapes and sizes, keep ahead of dropping pieces and make it to the next level!

Petris is a home-brew 2D puzzle game for the Casio Loopy console. It will run on original hardware and some emulators.
- (For the previous Game Boy Color color version see it's [itch.io page](https://bbbbbr.itch.io/petris)

https://github.com/user-attachments/assets/6481ac8c-ac21-4017-9a3e-2dc95b883dc3

##### In-Game Controls
- D-Pad Left/Right: Move piece left and right
- D-Pad Down: Accelerate piece down
- D-Pad Up: Hard drop piece
- A Button: Open print screen to sticker menu
- B Button: Show pet lengths
- C/D Buttons: Rotate piece Left/Right
- Left/Right Shoulder Buttons: Rotate piece Left/Right
- Start: Pause

##### Project Status
This game is a work in progress, it is not yet done!
- The current state is: getting closer to a release. Music and general polish are the two main things left.

##### Credits
* Code and most assets hand-made by me (bbbbbr). No AI graphics, code, etc
* Pet Borders other than the frog: Ariel M. Vasquez
* Minimal Loopy project template by [Kasamikona](https://github.com/kasamikona/loopy-homebrew-template)
* Music: (TBD)
* Font: BoldPixels by [YukiPixels](https://yukipixels.itch.io/boldpixels)

### Download the ROM
The game can be downloaded at: https://bbbbbr.itch.io/petris-casio-loopy

### What to Play it on
- Run it on the Casio Loopy hardware if you have a flash cartridge such as the [Floopy Drive](https://ko-fi.com/s/f8fc120017)
- It is known to work on the Loopy core for MiSTer and the CLoopy emulator.
  - Note: both of the above emulators used AI in their development.
- Other emulators may also work, others lack support for interrupts and other features required by the game.

##### Game Types
Try out a variety gameplay modes with different incentives and strategies:
* **Long Pet**: Complete progressively longer pets to reach the next level.
* **Tails Cleanup**: Clear all tails off the screen per level
* **Crunch-up**: Keep ahead as the screen crunches upward and new pets appear
* **Level Up**: Classic level-up style
* **Marathon**: For the long distance player

You can read the [Instruction Manual](/info/Manual.md) for full details about game play.

##### Head-to-Head 2 Player
(TBD) Two players can compete over Game Boy Link Cable (CGB and GBA) in all game types.
 * Send crunch-ups to your opponent when you complete long pets or level-up. The last player standing wins the match.

##### Difficulty Settings
A range of difficulty levels make it suitable for all players, from relaxing to hectic:
 * Easy / Normal / Hard / Expert / Beast

##### Other Options and features
 * Visual hinting for drop location/etc can be turned on/off
 * Saved settings and High Scores
 * Optional blocking of diagonals on the D-Pad if enabled (cross-talk is common on the Loopy gamepad)
 * Pet borders default to changing every 5 levels along with the color scheme, or they can be set to a specific one if you have a favorite.
 * Print game screen to the loopy sticker ("seal") printer at almost any time
  * (TBD) Choose from multiple sound tracks
 
##### Tools and Resources Used
Documentation:
* [Loopy Hardware Megadoc](https://docs.google.com/document/d/1pdENQW1TpfwI13OxSud_IjoWcnCqHppCCFDhUVSScKc),
* [SH7020/SH7021 Hardware Manual](https://www.renesas.com/en/document/mah/superh-risc-engine-sh7020-and-sh7021-hd6437020-hd6477021-hd6437021-hd6417021?r=1054661)

Hardware:
* [Floopy Drive](https://github.com/partlyhuman/floopydrive) (flash cart)

Emulators:
* [LoopyMSE](https://github.com/LoopyMSE/LoopyMSE/)
* [Web CLoopy](https://gameblabla.github.io/casloopy/)
* [MiSTer Loopy core](https://github.com/MiSTer-devel/Loopy_MiSTer)

Tools:
* [Wonderful Toolchain](https://wonderful.asie.pl/)
* [png2asset fork for Loopy](https://github.com/bbbbbr/png2asset_casioloopy)
* [png2reducedrgb](https://github.com/bbbbbr/png2reducedrgb)
* [tilepalquant](https://github.com/bbbbbr/tilepalquant)

