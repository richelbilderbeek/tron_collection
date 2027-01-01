<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of The Tron Collection.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L215) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L223) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L232) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L241) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L255) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L268) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L277) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L287) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L302) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L327) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | The Tron Collection has two Tron games for 2 to 20 players on one keyboard: Classic Tron and Super Tron | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L353) |
| R2.2 | The goal is to have as many wins and as few losses as possible: let the other players bump into your trail | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L370) |
| R2.3 | Each player uses two keys: one to turn left, one to turn right | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L394) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/ClassicTron_1_1.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | In Classic Tron, the players move up, down, left or right | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L418), [2](screenshots/ClassicTron_1_1.png) |
| R3.2 | In Super Tron, a full turn takes n steps, where n can be chosen from 4 to 50 | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L431), [2](screenshots/SuperTron_1_1.png) |
| R3.3 | The players start around the middle of the world, moving outwards | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L456) |
| R3.4 | Each player leaves a trail in his/her color | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L482), [2](screenshots/ClassicTron_1_1.png) |
| R3.5 | A player that bumps into the trail of another player loses a point, the owner of that trail wins a point. That trail is wiped | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L495) |
| R3.6 | A player that bumps into his/her own trail loses a point and that trail is wiped. One can choose to have own trails do no harm | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L516) |
| R3.7 | In a flat world, a player that bumps into the edge loses a point, his/her trail is wiped and the player turns back | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L538) |
| R3.8 | In a donut-shaped world, a player that leaves at one side comes back at the other side | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L561) |
| R3.9 | Players with the same color are a team: these win and lose points together | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L578) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu, in which one clicks on Classic Tron or Super Tron. It also shows Ultimate Tron, which was never made | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L590), [2](screenshots/TronCollectionMenu_1_1.png) |
| R4.2 | The menu of a game sets the number of players, the speed, and the width and height of the world | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L610), [2](screenshots/ClassicTronMenu_1_1.png) |
| R4.3 | The number of players can also be changed with + and -, the shape of the world with S and if the own color does harm with H | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L640) |
| R4.4 | 'Calibrate' asks each player for a key to turn left, a key to turn right and a color | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L668) |
| R4.5 | A player picks one of twenty colors, by pressing the key below it or by clicking on it | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L704) |
| R4.6 | 'Start' starts the game. This needs a calibration for the current number of players | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L735) |
| R4.7 | The world is stretched over the window | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L755) |
| R4.8 | Pressing Escape ends a game, except when a player uses that key | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L767) |
| R4.9 | After a game, a chart shows the losses and wins of each player. It can be closed after one second, to not close it by accident | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L787), [2](screenshots/Score_1_1.png) |
| R4.10 | 'About' shows when the game was made, its version and its license | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L820), [2](screenshots/About_1_1.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/tron_collection> | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L839) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L845) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L851) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L858) |
| R5.5 | The Tron Collection has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L865) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L884) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L898) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L905) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L912) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/the-tron-collection) | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L919) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L925) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L932) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L940) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L947) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L953) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L959) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L965) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L971) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L977) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L983) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L994) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1002) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1009) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1016) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1024) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1031), [2](screenshots/ClassicTron_1_1.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/tron_collection/blob/main/tron_collection_test.cpp#L1048), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/tron_collection/issues/5) |

<!-- markdownlint-enable MD013 -->
