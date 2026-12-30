#ifndef PYLOSGAME_H
#define PYLOSGAME_H

#include <vector>

/// What is at a place. This is also used for the two players
enum class Marble { none, first, second };

/// In an advanced game, lines are important too
enum class GameType { basic, advanced };

/// A place in the pyramid. The lowest layer is 0 and has 4 x 4 places,
/// the highest layer is 3 and has 1 place.
/// The marble at (x, y) rests on the marbles from (x, y) to (x + 1, y + 1)
struct Place
{
  int layer;
  int x;
  int y;
};

bool operator==(const Place& lhs, const Place& rhs);

/// All places in the pyramid, from the lowest to the highest layer
std::vector<Place> get_all_places();

/// The rules of Pylos
class PylosGame
{
public:
  /// The number of marbles of each player
  static constexpr int n_marbles{15};

  explicit PylosGame(const GameType type = GameType::basic);

  /// Can the current player move this marble to a higher layer?
  bool can_lift(const Place& from) const;
  bool can_move(const Place& from, const Place& to) const;

  /// Can the current player place a new marble here?
  bool can_place(const Place& place) const;

  /// Can the current player remove these one or two marbles?
  bool can_remove(const std::vector<Place>& places) const;

  void do_move(const Place& from, const Place& to);
  void do_place(const Place& place);
  void do_remove(const std::vector<Place>& places);

  /// Whose turn is it?
  Marble get_current_player() const { return m_current_player; }

  Marble get_marble(const Place& place) const;

  /// The number of marbles that a player can still place
  int get_n_left(const Marble player) const;

  /// The player that has won, if any
  Marble get_winner() const;

  /// Must the current player remove one or two marbles?
  bool must_remove() const { return m_must_remove; }

private:
  Marble m_current_player;
  std::vector<Marble> m_marbles;
  bool m_must_remove;
  GameType m_type;

  /// The current player has put a marble here
  void finish_move(const Place& place);

  /// Does this marble complete a square, or, in an advanced game, a line?
  bool has_formation(const Place& place) const;

  /// Is there no marble that rests on this one?
  bool is_free(const Place& place) const;

  /// Would a marble be stable here?
  bool is_stable(const Place& place) const;

  /// Do all these places have a marble of this player?
  bool is_owned(const std::vector<Place>& places, const Marble player) const;

  void set_marble(const Place& place, const Marble marble);
};

Marble get_other(const Marble player);

#endif // PYLOSGAME_H
