#include "pylosmustremovestate.h"

#include <cassert>
#include <iostream>
#include <stdexcept>

#include "pylosplayer.h"

ribi::pylos::MustRemoveState ribi::pylos::ToMustRemoveState(const Player& player)
{
  switch (player)
  {
    case Player::player1: return MustRemoveState::player1;
    default: break;
  }
  assert(player == Player::player2);
  return MustRemoveState::player2;
}

std::string ribi::pylos::ToStr(const MustRemoveState state)
{
  switch (state)
  {
    case MustRemoveState::player1: return "player1";
    case MustRemoveState::player2: return "player2";
    default: break;
  }
  assert(state == MustRemoveState::no);
  return "no";
}

bool ribi::pylos::operator!(const MustRemoveState& state)
{
  return state == MustRemoveState::no;
}

std::ostream& ribi::pylos::operator<<(std::ostream& os, const MustRemoveState s) noexcept
{
  os << ToStr(s);
  return os;
}
