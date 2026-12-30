# The Tron Collection

The Tron Collection has two Tron games
for 2 to 20 players on one keyboard.
It is one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![The Tron Collection, version 1.1](screenshots/ClassicTron_1_1.png)

- [Play it in your browser](play.md)
  or at [itch.io](https://richelbilderbeek.itch.io/the-tron-collection)
- [Download the Windows version](https://richelbilderbeek.github.io/tron_collection/tron_collection_windows.zip): unzip it and run `tron_collection.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/tron_collection/tron_collection.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Build the game](build.md)

## The games

- Classic Tron: players move up, down, left or right
- Super Tron: players turn in steps of `360/n` degrees,
  where `n` is set by the 'Angles' slider

## How to play

The goal is to have as many wins and as few losses as possible:
let the other players bump into your trail!

1. Click on Classic Tron or Super Tron
2. Choose the number of players, the speed, the size and shape of the world
   and if bumping into your own trail hurts
3. Click 'Calibrate': each player presses a key to turn left,
   a key to turn right and then picks a color.
   Players that pick the same color are a team
4. Click 'Start'
5. Press Escape to see the losses and wins of each player

What you bump into                |What happens
----------------------------------|-----------------------------------------------------------
The trail of another player       |You lose a point, the other player wins one
Your own trail, if this hurts     |You lose a point
The edge of a flat world          |You lose a point and turn back

After each bump, the trail that was bumped into is wiped.
At the edge, this is your own trail.

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/tron_collection/tron_collection.deb
sudo apt install ./tron_collection.deb
```

Then start The Tron Collection from the menu, or run `tron_collection`.
To remove it again, run `sudo apt remove tron-collection`.
