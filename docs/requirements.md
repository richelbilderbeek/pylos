<!-- markdownlint-disable MD013 --><!-- Tables cannot be split up over lines, hence will break 80 characters per line -->

# Requirements

These are the requirements of Pylos.
The status of a requirement is 'Done' or 'To do'.
Its proof links to the proof that it is done, or to its GitHub issue.

## 1. Requirements

The requirements of these requirements.

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R1.1 | All requirements are kept in `docs/requirements.md`, in a table for each section | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L205) |
| R1.1.1 | A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof' | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L213) |
| R1.1.2 | The status of a requirement is 'Done' or 'To do' | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L222) |
| R1.1.3 | The 'Proof' column links to one or more pieces of proof that the requirement is done: a test in the code, a screenshot or a GitHub issue that has been closed with success | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L231) |
| R1.1.4 | The pieces of proof are numbered, e.g. '1, 2, 3' | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L245) |
| R1.1.5 | The proof for a requirement with the 'To do' status always links to a GitHub issue | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L258) |
| R1.2 | Each requirement has a number, `Ra.b`, where `a` is its section and `b` its place in the section (and `Ra.b.c` for a part of a requirement) | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L267) |
| R1.2.1 | Each requirement that is done, and can be tested by code, is tested by one minimal test, of which the documentation says which requirement it tests, such as `/// Tests R1.2: ...` | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L277) |
| R1.3 | The section headings are numbered successively, starting at 1, such as '1. Requirements'. The requirements of a section start with the number of their section, such as `R1.`, and are numbered successively, as are their parts | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L292) |
| R1.4 | When a requirement mentions another section, such as [the screen](#4-screen) or [the website](#8-website), it links to that section | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L317) |

## 2. Game

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R2.1 | Pylos is a version of the board game Pylos (also called Pyraos), for two players | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L343) |
| R2.2 | The goal is to place the top marble or to let the other player run out of marbles | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L349) |
| R2.3 | The game is played by clicking with the mouse | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L366) |
| R2.4 | The goal of the game is to be simple and fun and not too serious | Done | [1](screenshots/Pylos_3_0.png) |

## 3. Rules

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R3.1 | Each player has 15 marbles. The first player (red or white) starts, after which the players take turns | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L376) |
| R3.2 | In a turn, a player can place a new marble at a stable position: in a hole of the board or on four marbles | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L395), [2](PylosPlace.png) |
| R3.3 | Or, a player can move one of his/her own marbles, on which no marble rests, to a stable position on a higher layer | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L413), [2](PylosMove.png) |
| R3.4 | A player that forms a 2x2 square of his/her own marbles must remove one or two of his/her own marbles, on which no marble rests | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L436), [2](PylosSquare.png) |
| R3.5 | In an advanced game, this also holds for a straight line of marbles across one of the lowest two layers | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L481), [2](PylosLine.png) |
| R3.6 | Marbles that are removed can be placed again | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L506) |
| R3.7 | The player that places the top marble wins | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L515), [2](PylosGoal1.png) |
| R3.8 | A player that has no marbles left loses when, in his/her turn, no marble can be moved up | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L524), [2](PylosGoal2.png) |

## 4. Screen

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R4.1 | The game starts with a menu that has the buttons 'Start', 'Instructions', 'About' and 'Quit'. The button below the mouse has marbles at its sides | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L542), [2](screenshots/PylosMenu_3_0.png) |
| R4.2 | In the menu, one can choose the game type (basic or advanced) and the theme (red and blue or black and white) | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L572), [2](screenshots/PylosMenu_3_0.png) |
| R4.3 | A ring shows where the player can do something, at the place that is closest to the mouse | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L597), [2](screenshots/Pylos_3_0.png) |
| R4.4 | Clicking on a marble selects it, to move or remove it. Selected marbles are faded. Clicking on it again undoes this | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L627), [2](screenshots/PylosRemove_3_0.png) |
| R4.5 | Selected marbles are removed by clicking 'Remove' or by the right mouse button | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L675) |
| R4.6 | The text above the board shows whose turn it is, what this player must do and how many marbles each player has left | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L701), [2](screenshots/Pylos_3_0.png) |
| R4.7 | Marbles on a higher layer are drawn over those on a lower layer, and more to the bottom-right | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L725), [2](screenshots/Pylos_3_0.png) |
| R4.8 | The board is square and scales to the size of the window | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L740) |
| R4.9 | At the end, the marble of the winner is shown. Then, one can play again or go back to the menu | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L756), [2](screenshots/PylosWinner_3_0.png) |
| R4.10 | 'Instructions' describes the rules, with pictures | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L796), [2](screenshots/PylosInstructions_3_0.png) |
| R4.11 | Pressing Escape goes back to the menu | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L812) |
| R4.12 | 'About' shows the version of the game, its history and its license | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L827), [2](screenshots/PylosAbout_3_0.png) |

## 5. Technical

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R5.1 | The code is at <https://github.com/richelbilderbeek/pylos> | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L841) |
| R5.2 | Written in C++17 | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L847) |
| R5.3 | The game uses Qt 6 | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L853) |
| R5.4 | The game is free software, with the GPL 3.0 license | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L860) |
| R5.5 | Pylos has a 100% code coverage | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L867) |
| R5.6 | Each requirement that can be tested by code, must be tested by code. Such requirements provide proof by a direct link to the test with which the requirement is tested | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L886) |

## 6. Platforms and release

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R6.1 | The game is cross-platform: it runs on Linux and Windows | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L900) |
| R6.2 | The Windows version can be downloaded and runs without installing Qt | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L907) |
| R6.3 | The game can be played in a web browser | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L914) |
| R6.4 | The game can be played on [itch.io](https://richelbilderbeek.itch.io/pylos) | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L921) |
| R6.5 | Every change to the game is uploaded to itch.io automatically | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L927) |
| R6.6 | The game can be downloaded as a Debian package, for Debian 13 and Ubuntu 24.04 or newer | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L934) |

## 7. Continuous integration

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R7.1 | A CI script checks that the game builds and that its tests pass | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L942) |
| R7.2 | A CI script checks that the code coverage is 100% | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L949) |
| R7.3 | A CI script checks that the desktop versions start and keep running | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L955) |
| R7.4 | A CI script checks that the browser version works, by playing it in a browser | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L961) |
| R7.5 | A CI script checks the style of all Markdown files | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L967) |
| R7.6 | A CI script checks the spelling of all Markdown files | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L973) |
| R7.7 | A CI script checks for broken links | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L979) |
| R7.8 | A CI script checks that the Debian package installs, runs and uninstalls on clean Debian and Ubuntu systems | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L985) |
| R7.9 | The game's code coverage is displayed as a badge in the root `README.md` file | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L996) |

## 8. Website

| ID | Requirement | Status | Proof |
| ---- | ------------- | -------- | ------- |
| R8.1 | There is a Zensical website about the game, that is updated by a CI script | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1004) |
| R8.2 | The 'Play' page has the game, playable in the browser | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1011) |
| R8.3 | The 'Devlog' page has the posts of the devlog on itch.io, newest first | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1018) |
| R8.4 | The visitors of each page are counted with GoatCounter, without using cookies | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1026) |
| R8.5 | The website has a page called 'Screenshots', which shows screenshots of new features in later releases | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1033), [2](screenshots/Pylos_3_0.png) |
| R8.6 | The website of the game matches the theme of the game and uses in-game sprites as elements of that theme | Done | [1](https://github.com/richelbilderbeek/pylos/blob/main/pylos_test.cpp#L1050), [2](screenshots/website.png) |
| R8.7 | Upon a new release, the devlog post is posted to LinkedIn | To do | [1](https://github.com/richelbilderbeek/pylos/issues/2) |

<!-- markdownlint-enable MD013 -->
