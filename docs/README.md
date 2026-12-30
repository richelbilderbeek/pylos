# Pylos

Pylos is a version of the board game Pylos (also called Pyraos),
for two players,
and one of [Richèl Bilderbeek's games](https://richelbilderbeek.github.io/games).

![Pylos, version 3.0](screenshots/Pylos_3_0.png)

- [Play it in your browser](play.md)
  or at [itch.io](https://richelbilderbeek.itch.io/pylos)
- [Download the Windows version](https://richelbilderbeek.github.io/pylos/pylos_windows.zip): unzip it and run `pylos.exe`
- [Download the Debian package](https://richelbilderbeek.github.io/pylos/pylos.deb), for Debian 13 and Ubuntu 24.04 or newer:
  see [how to install it](#install-on-debian-and-ubuntu)
- [Build the game](build.md)

## How to play

Each player has 15 marbles.

### Goal

Be the one to place the top marble...

![Goal: place the top marble](PylosGoal1.png)

...or let the opponent run out of marbles.
A player without marbles can still move his/her marbles up.
When that cannot be done, he/she has lost.

![Goal: the opponent runs out of marbles](PylosGoal2.png)

### Moves

Every move, a player must either place a new marble
at a stable position...

![Place a marble](PylosPlace.png)

...or move one of his/her own marbles to
a stable position on a higher level.
Click on the marble to select it.

![Move a marble](PylosMove.png)

### Removing marbles

If, on any layer, a 2x2 square of one's own marbles is formed...

![A 2x2 square](PylosSquare.png)

...or, in an advanced game only, a straight line is formed
on one of the lowest two layers...

![A line](PylosLine.png)

...a player must remove one of his/her marbles
from a free position (that is: no other marbles rest on it)...

![Remove one marble](PylosRemove1.png)

...or two of his/her marbles.

![Remove two marbles](PylosRemove2.png)

Click on one or two marbles to select these.
Then click 'Remove' or the right mouse button.

## Install on Debian and Ubuntu

Download and install the package:

```bash
wget https://richelbilderbeek.github.io/pylos/pylos.deb
sudo apt install ./pylos.deb
```

Then start Pylos from the menu, or run `pylos`.
To remove it again, run `sudo apt remove pylos`.
