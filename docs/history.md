# History

Pylos is programmed in [C++](https://github.com/richelbilderbeek/Cpp)
using the [Qt Creator](https://github.com/richelbilderbeek/cpp/blob/master/content/CppQtCreator.md) IDE
and uses the [Boost](https://github.com/richelbilderbeek/cpp/blob/master/content/CppBoost.md), [Qt](https://github.com/richelbilderbeek/cpp/blob/master/content/CppQt.md)
and [STL](https://github.com/richelbilderbeek/cpp/blob/master/content/CppStl.md) libraries.

## Bugs to fix

If a player places his/her last marble, he/she has lost the game.
This is true, except when this last marble enables the player
to remove one or two marbles.
The game does not allow the player to remove these marbles,
but states the victory of the other player.
