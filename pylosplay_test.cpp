// Tests that play many random games and test the text output
#include <cstdlib>
#include <iostream>
#include <sstream>

#include <boost/shared_ptr.hpp>
#include <boost/test/unit_test.hpp>

#include "pylosboard.h"
#include "pyloscoordinat.h"
#include "pyloscurrentmovestate.h"
#include "pylosgame.h"
#include "pylosmenudialog.h"
#include "pylosmove.h"
#include "pylosmustremovestate.h"
#include "pyloswinner.h"
#include "textcanvas.h"

using namespace ribi;
using namespace ribi::pylos;

namespace {

///Collects std::cout
struct CoutCatcher
{
  CoutCatcher() : m_out{}, m_old{std::cout.rdbuf(m_out.rdbuf())} {}
  CoutCatcher(const CoutCatcher&) = delete;
  CoutCatcher& operator=(const CoutCatcher&) = delete;
  ~CoutCatcher() { std::cout.rdbuf(m_old); }
  std::string Get() const { return m_out.str(); }
  private:
  std::ostringstream m_out;
  std::streambuf * const m_old;
};

template <class T>
std::string ToText(const T& t)
{
  std::stringstream s;
  s << t;
  return s.str();
}

} //~namespace

BOOST_AUTO_TEST_CASE(pylos_random_games_are_played_to_the_end)
{
  std::srand(42);
  for (int i = 0; i != 50; ++i)
  {
    const boost::shared_ptr<Board> basic(CreateBasicBoard().release());
    const boost::shared_ptr<Board> advanced(CreateAdvancedBoard().release());
    BOOST_CHECK(PlayRandomGame(i % 2 ? basic : advanced) != Winner::none);
    BOOST_CHECK(PlayRandomPylosGame(i % 2 ? advanced : basic) != Winner::none);
  }
  BOOST_CHECK(PlayRandomGame() != Winner::none);
  BOOST_CHECK(PlayRandomPylosGame() != Winner::none);
}

BOOST_AUTO_TEST_CASE(pylos_things_can_be_written_as_text)
{
  BOOST_CHECK(!ToText(*CreateBasicBoard()).empty());
  BOOST_CHECK(!CreateBasicBoard()->ToStr().empty());
  BOOST_CHECK_EQUAL(CreateBasicBoard()->GetLayerSize(0), 4);
  BOOST_CHECK_EQUAL(CreateBasicBoard()->GetLayerSize(3), 1);
  BOOST_CHECK(!ToText(GetRandomCoordinat()).empty());
  BOOST_CHECK_EQUAL(ToStr(Winner::player1), "player1");
  BOOST_CHECK_EQUAL(ToStr(Winner::player2), "player2");
  BOOST_CHECK_EQUAL(ToStr(Winner::none), "none");
  BOOST_CHECK_EQUAL(ToText(MustRemoveState::player1), "player1");
  BOOST_CHECK_EQUAL(ToText(MustRemoveState::player2), "player2");
  BOOST_CHECK_EQUAL(ToText(MustRemoveState::no), "no");
}

BOOST_AUTO_TEST_CASE(pylos_text_canvas_draws_text)
{
  TextCanvas c(5, 3);
  BOOST_CHECK_EQUAL(c.GetWidth(), 5);
  BOOST_CHECK_EQUAL(c.GetHeight(), 3);
  c.PutText(1, 1, "abc");
  c.PutText(-1, 0, "xyz"); //Only partly on the canvas
  c.PutChar(4, 2, '!');
  c.PutChar(9, 9, '?'); //Off the canvas
  BOOST_CHECK_EQUAL(c.GetChar(1, 1), 'a');
  BOOST_CHECK_EQUAL(c.GetChar(4, 2), '!');
  BOOST_CHECK(c.IsInRange(0, 0));
  BOOST_CHECK(!c.IsInRange(5, 0));
  BOOST_CHECK(!c.IsInRange(0, 3));
  BOOST_CHECK(!c.IsInRange(-1, 0));
  BOOST_CHECK(!c.IsInRange(0, -1));
  TextCanvas d(c.ToStrings(), CanvasCoordinatSystem::screen);
  BOOST_CHECK(c == d);
  d.Clear();
  BOOST_CHECK(c != d);
  d.PutCanvas(0, 0, c);
  BOOST_CHECK_EQUAL(d.ToString(), c.ToString());
  d.SetCoordinatSystem(CanvasCoordinatSystem::graph);
  d.PutChar(0, 0, '#'); //In a graph, (0,0) is at the bottom-left
  BOOST_CHECK(!ToText(d).empty());
  BOOST_CHECK(!TextCanvas::GetVersion().empty());
}

BOOST_AUTO_TEST_CASE(pylos_menu_dialog_shows_a_board)
{
  pylos::MenuDialog d;
  CoutCatcher c;
  BOOST_CHECK_EQUAL(d.Execute({ "pylos" }), 0);
  BOOST_CHECK_EQUAL(d.Execute({ "pylos", "--nonsense" }), 1);
  BOOST_CHECK_EQUAL(d.Execute({ "pylos", "--about" }), 0);
  BOOST_CHECK_EQUAL(d.Execute({ "pylos", "--history" }), 0);
  BOOST_CHECK(!c.Get().empty());
}

BOOST_AUTO_TEST_CASE(pylos_moves_are_written_and_read)
{
  const boost::shared_ptr<Game> g{CreateBasicGame()};
  const std::vector<Move> moves{g->GetAllPossibleMoves()};
  BOOST_CHECK(!moves.empty());
  for (const Move& m: moves)
  {
    BOOST_CHECK_EQUAL(ToText(m), m.ToStr());
    BOOST_CHECK(g->GetBoard()->CanDo(m.ToStr(), g->GetCurrentTurn()));
  }
  BOOST_CHECK(!g->GetBoard()->CanDo("(a,b,c)", g->GetCurrentTurn())); //Not a coordinat
}

BOOST_AUTO_TEST_CASE(pylos_current_move_state_knows_the_kind_of_move)
{
  CurrentMoveState s;
  BOOST_CHECK(s.IsMoveUnknown());
  s.SetMoveSet(Coordinat(0, 0, 0));
  BOOST_CHECK(s.IsMovePlace());
  BOOST_CHECK(!s.IsMoveMove());
  BOOST_CHECK(!ToText(s).empty());
  s.Restart();
  s.SetMoveTransfer(Coordinat(0, 0, 0), Coordinat(1, 0, 0));
  BOOST_CHECK(s.IsMoveMove());
  BOOST_CHECK(!s.IsMovePlace());
}

BOOST_AUTO_TEST_CASE(pylos_moves_are_written_like_they_are_read)
{
  for (const std::string& s: {
    std::string("(0,0,0)"),
    std::string("(0,0,0)->(1,0,0)"),
    std::string("(0,0,0) !(0,1,1)"),
    std::string("(0,0,0) !(1,1,1) !(0,1,1)"),
    std::string("(0,0,0)->(1,0,0) !(1,1,1) !(0,1,1)")
  })
  {
    BOOST_CHECK_EQUAL(Move(s).ToStr(), s);
  }
}

BOOST_AUTO_TEST_CASE(pylos_random_games_are_shown_after_each_move)
{
  for (int seed = 0; seed != 10; ++seed)
  {
    std::srand(seed);
    PlayRandomGame();
    PlayRandomPylosGame();
    const boost::shared_ptr<Game> g{seed % 2 ? CreateBasicGame() : CreateAdvancedGame()};
    while (g->GetWinner() == Winner::none)
    {
      const std::vector<Move> moves{g->GetAllPossibleMoves()};
      g->Do(moves[std::rand() % moves.size()]);
      BOOST_CHECK(!ToText(*g->GetBoard()->ToTextCanvas()).empty());
    }
  }
}
