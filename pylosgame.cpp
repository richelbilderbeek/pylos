#include "pylosgame.h"

#include <algorithm>
#include <cassert>

namespace {

int get_layer_size(const int layer)
{
  return 4 - layer;
}

bool is_valid(const Place& place)
{
  const int size{get_layer_size(place.layer)};
  const bool is_x_valid{place.x >= 0 && place.x < size};
  const bool is_y_valid{place.y >= 0 && place.y < size};
  return is_x_valid && is_y_valid;
}

int to_index(const Place& place)
{
  assert(is_valid(place));
  const std::vector<int> first_indices{0, 16, 25, 29};
  return first_indices[place.layer] + (place.y * get_layer_size(place.layer)) + place.x;
}

/// The 2 x 2 places from this one to the bottom-right
std::vector<Place> get_square(const Place& top_left)
{
  std::vector<Place> square;
  for (int i = 0; i != 4; ++i)
  {
    square.push_back({top_left.layer, top_left.x + (i % 2), top_left.y + (i / 2)});
  }
  return square;
}

/// The horizontal or vertical line through this place
std::vector<Place> get_line(const Place& place, const bool is_horizontal)
{
  std::vector<Place> line;
  for (int i = 0; i != get_layer_size(place.layer); ++i)
  {
    line.push_back(is_horizontal ? Place{place.layer, i, place.y} : Place{place.layer, place.x, i});
  }
  return line;
}

} // namespace

bool operator==(const Place& lhs, const Place& rhs)
{
  return lhs.layer == rhs.layer && lhs.x == rhs.x && lhs.y == rhs.y;
}

std::vector<Place> get_all_places()
{
  std::vector<Place> places;
  for (int layer = 0; layer != 4; ++layer)
  {
    const int size{get_layer_size(layer)};
    for (int i = 0; i != size * size; ++i) places.push_back({layer, i % size, i / size});
  }
  return places;
}

Marble get_other(const Marble player)
{
  return player == Marble::first ? Marble::second : Marble::first;
}

PylosGame::PylosGame(const GameType type)
  : m_current_player{Marble::first},
    m_marbles(30, Marble::none),
    m_must_remove{false},
    m_type{type}
{
}

bool PylosGame::can_lift(const Place& from) const
{
  const std::vector<Place> places{get_all_places()};
  return std::any_of(places.begin(), places.end(), [&](const Place& to) { return can_move(from, to); });
}

bool PylosGame::can_move(const Place& from, const Place& to) const
{
  if (m_must_remove) return false;
  if (to.layer <= from.layer) return false;
  if (get_marble(from) != m_current_player) return false;
  if (!is_free(from)) return false;
  // The marble cannot rest on itself
  PylosGame next{*this};
  next.set_marble(from, Marble::none);
  return next.is_stable(to);
}

bool PylosGame::can_place(const Place& place) const
{
  if (m_must_remove) return false;
  if (get_n_left(m_current_player) == 0) return false;
  return is_stable(place);
}

bool PylosGame::can_remove(const std::vector<Place>& places) const
{
  if (!m_must_remove) return false;
  if (places.empty() || places.size() > 2) return false;
  // Remove the highest marble first, as it can rest on the other one
  std::vector<Place> sorted{places};
  std::sort(sorted.begin(), sorted.end(), [](const Place& lhs, const Place& rhs) { return lhs.layer > rhs.layer; });
  PylosGame next{*this};
  for (const Place& place: sorted)
  {
    if (next.get_marble(place) != m_current_player) return false;
    if (!next.is_free(place)) return false;
    next.set_marble(place, Marble::none);
  }
  return true;
}

void PylosGame::do_move(const Place& from, const Place& to)
{
  assert(can_move(from, to));
  set_marble(from, Marble::none);
  finish_move(to);
}

void PylosGame::do_place(const Place& place)
{
  assert(can_place(place));
  finish_move(place);
}

void PylosGame::do_remove(const std::vector<Place>& places)
{
  assert(can_remove(places));
  for (const Place& place: places) set_marble(place, Marble::none);
  m_must_remove = false;
  m_current_player = get_other(m_current_player);
}

void PylosGame::finish_move(const Place& place)
{
  set_marble(place, m_current_player);
  m_must_remove = has_formation(place);
  if (!m_must_remove) m_current_player = get_other(m_current_player);
}

Marble PylosGame::get_marble(const Place& place) const
{
  return m_marbles[to_index(place)];
}

int PylosGame::get_n_left(const Marble player) const
{
  return n_marbles - static_cast<int>(std::count(m_marbles.begin(), m_marbles.end(), player));
}

Marble PylosGame::get_winner() const
{
  const Marble top{get_marble({3, 0, 0})};
  if (top != Marble::none) return top;
  if (m_must_remove || get_n_left(m_current_player) != 0) return Marble::none;
  // The current player has no marbles left, so he/she must move one up
  const std::vector<Place> places{get_all_places()};
  const bool can_do_something{std::any_of(places.begin(), places.end(), [this](const Place& place) { return can_lift(place); })};
  return can_do_something ? Marble::none : get_other(m_current_player);
}

bool PylosGame::has_formation(const Place& place) const
{
  const Marble player{get_marble(place)};
  for (int i = 0; i != 4; ++i)
  {
    const Place top_left{place.layer, place.x - (i % 2), place.y - (i / 2)};
    if (is_owned(get_square(top_left), player)) return true;
  }
  if (m_type == GameType::basic || place.layer > 1) return false;
  const bool has_row{is_owned(get_line(place, true), player)};
  const bool has_column{is_owned(get_line(place, false), player)};
  return has_row || has_column;
}

bool PylosGame::is_free(const Place& place) const
{
  for (const Place& above: get_square({place.layer + 1, place.x - 1, place.y - 1}))
  {
    if (is_valid(above) && get_marble(above) != Marble::none) return false;
  }
  return true;
}

bool PylosGame::is_owned(const std::vector<Place>& places, const Marble player) const
{
  return std::all_of(places.begin(), places.end(),
    [&](const Place& place) { return is_valid(place) && get_marble(place) == player; });
}

bool PylosGame::is_stable(const Place& place) const
{
  if (get_marble(place) != Marble::none) return false;
  if (place.layer == 0) return true;
  const std::vector<Place> below{get_square({place.layer - 1, place.x, place.y})};
  return std::all_of(below.begin(), below.end(),
    [this](const Place& other) { return get_marble(other) != Marble::none; });
}

void PylosGame::set_marble(const Place& place, const Marble marble)
{
  m_marbles[to_index(place)] = marble;
}
