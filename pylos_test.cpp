// The test of each requirement of Pylos, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <functional>
#include <random>
#include <set>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextBrowser>

#include "pylosgame.h"
#include "qtpylosboard.h"
#include "qtpyloswindow.h"

namespace {

/// Read a file in the repository, found from the current folder
QByteArray read_bytes(const QString& filename)
{
  QDir folder{QDir::current()};
  while (!folder.exists("docs/requirements.md"))
  {
    if (!folder.cdUp()) throw std::runtime_error("Run in the repository");
  }
  QFile file{folder.filePath(filename)};
  if (!file.open(QIODevice::ReadOnly))
  {
    throw std::runtime_error("Cannot read " + filename.toStdString());
  }
  return file.readAll();
}

/// Read a text file in the repository
QString read(const QString& filename) { return QString::fromUtf8(read_bytes(filename)); }

/// A row in a table of requirements
struct requirement
{
  QString id;
  QString text;
  QString status;
  QString proof;
};

QList<requirement> read_requirements()
{
  QList<requirement> requirements;
  const QRegularExpression row(R"(^\| (R\d\S*) \| (.*) \| ([^|]*) \| ([^|]*) \|$)");
  for (const QString& line: read("docs/requirements.md").split('\n'))
  {
    const auto match = row.match(line);
    if (match.hasMatch())
    {
      requirements.push_back(
        {match.captured(1), match.captured(2), match.captured(3), match.captured(4)}
      );
    }
  }
  return requirements;
}

/// All first captures of a regular expression in a text
QStringList find_all(const QString& text, const QString& pattern)
{
  QStringList found;
  const QRegularExpression regex(pattern, QRegularExpression::MultilineOption);
  for (const auto& match: regex.globalMatch(text)) found << match.captured(1);
  return found;
}

/// The section headings, without '## '
QStringList read_headings()
{
  return find_all(read("docs/requirements.md"), "^## (.*)$");
}

/// The requirements that cannot be tested by code, for example because these are
/// a matter of taste. These have another kind of proof, such as a closed GitHub issue
const std::set<QString> untestable_requirements{"R2.4"};

/// Where a requirement is tested, as 'filename#Lline'
std::multimap<QString, QString> find_requirement_tests()
{
  std::multimap<QString, QString> tests;
  const QRegularExpression documentation(R"(^ */// Tests (R[\d.]*\d): )");
  const QStringList lines{read("pylos_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "pylos_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

const std::vector<GameType> all_types{GameType::basic, GameType::advanced};

/// Place these marbles, where the players take turns
PylosGame create_game(const std::vector<Place>& places, const GameType type = GameType::basic)
{
  PylosGame game(type);
  for (const Place& place: places) game.do_place(place);
  return game;
}

/// The first player has formed a square with these marbles, the second has the bottom row
const std::vector<Place> square{{0, 0, 0}, {0, 0, 3}, {0, 1, 0}, {0, 1, 3}, {0, 0, 1}, {0, 2, 3}, {0, 1, 1}};

/// The first player has formed a line with these marbles
const std::vector<Place> line{{0, 0, 0}, {0, 1, 1}, {0, 1, 0}, {0, 2, 2}, {0, 2, 0}, {0, 3, 3}, {0, 3, 0}};

/// Do a random thing that can be done. Marbles are moved up when 'likes_moving'
void do_something(PylosGame& game, std::mt19937& rng, const bool likes_moving = false)
{
  std::vector<Place> places{get_all_places()};
  std::shuffle(places.begin(), places.end(), rng);
  if (game.must_remove())
  {
    for (const Place& place: places)
    {
      if (game.can_remove({place})) return game.do_remove({place});
    }
  }
  const bool must_move{game.get_n_left(game.get_current_player()) == 0};
  if (likes_moving || must_move)
  {
    for (const Place& from: places)
    {
      for (const Place& to: places) if (game.can_move(from, to)) return game.do_move(from, to);
    }
  }
  for (const Place& place: places) if (game.can_place(place)) return game.do_place(place);
}

/// Play random games until this is true
PylosGame play_until(const std::function<bool(const PylosGame&)>& is_done, const GameType type = GameType::basic)
{
  std::mt19937 rng(42);
  for (int i = 0; i != 100000; ++i)
  {
    PylosGame game(type);
    while (!is_done(game) && game.get_winner() == Marble::none) do_something(game, rng, i % 2 == 0);
    if (is_done(game)) return game;
  }
  qFatal("No such game");
}

QString to_text(const PylosGame& game)
{
  QString text;
  for (const Place& place: get_all_places()) text += QString(".12")[static_cast<int>(game.get_marble(place))];
  return text;
}

void click(QtPylosBoard& board, const Place& place, const Qt::MouseButton button = Qt::LeftButton)
{
  QTest::mouseClick(&board, button, {}, board.get_center(place).toPoint());
}

void click_all(QtPylosBoard& board, const std::vector<Place>& places)
{
  for (const Place& place: places) click(board, place);
}

/// Get the color at the left edge of a marble
QColor get_edge_color(QtPylosBoard& board, const Place& place)
{
  const QPointF edge{board.get_center(place) - QPointF(0.47 * board.get_marble_size(), 0.0)};
  return board.grab().toImage().pixelColor(edge.toPoint());
}

/// Get a button that is visible, of which the text starts like this
QPushButton * get_button(const QWidget& w, const QString& text)
{
  for (QPushButton * const button: w.findChildren<QPushButton *>())
  {
    if (button->isVisible() && button->text().remove('&').startsWith(text)) return button;
  }
  return nullptr;
}

QString get_text(const QWidget& w)
{
  QString text;
  for (const QLabel * const label: w.findChildren<QLabel *>()) if (label->isVisible()) text += label->text() + "\n";
  return text;
}

} // namespace

class pylos_test : public QObject
{
  Q_OBJECT

private slots:

  /// Tests R1.1: All requirements are kept in `docs/requirements.md`, in a table for each section
  void requirements_are_in_a_table_per_section()
  {
    QVERIFY(!read_requirements().isEmpty());
    const QStringList tables{find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)")};
    QCOMPARE(tables.size(), read_headings().size());
  }

  /// Tests R1.1.1: A table of requirements has the columns 'ID' (such as `R1.1`), 'Requirement' (its text), 'Status' and 'Proof'
  void requirements_tables_have_the_same_columns()
  {
    for (const QString& header: find_all(read("docs/requirements.md"), R"(^(\| ID \|.*)$)"))
    {
      QCOMPARE(header, QString("| ID | Requirement | Status | Proof |"));
    }
  }

  /// Tests R1.1.2: The status of a requirement is 'Done' or 'To do'
  void requirements_have_a_valid_status()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.status == "To do", qPrintable(r.id));
    }
  }

  /// Tests R1.1.3: The proof is a test, a screenshot or a GitHub issue
  void requirements_have_valid_proof()
  {
    const QRegularExpression valid(
      R"(^(https://github\.com/richelbilderbeek/pylos/(blob/main/pylos_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
    );
    for (const requirement& r: read_requirements())
    {
      const QStringList links{find_all(r.proof, R"(\[\d+\]\(([^)]*)\))")};
      QVERIFY2(!links.isEmpty(), qPrintable(r.id));
      for (const QString& link: links) QVERIFY2(valid.match(link).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.1.4: The pieces of proof are numbered, e.g. '1, 2, 3'
  void requirements_proof_is_numbered()
  {
    for (const requirement& r: read_requirements())
    {
      const QStringList numbers{find_all(r.proof, R"(\[([^\]]*)\])")};
      for (int i = 0; i != numbers.size(); ++i)
      {
        QVERIFY2(numbers[i] == QString::number(i + 1), qPrintable(r.id));
      }
    }
  }

  /// Tests R1.1.5: The proof for a requirement with the 'To do' status always links to a GitHub issue
  void requirements_to_do_have_an_issue()
  {
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(r.status == "Done" || r.proof.contains("/issues/"), qPrintable(r.id));
    }
  }

  /// Tests R1.2: Each requirement has a number, `Ra.b` or `Ra.b.c`
  void requirements_have_a_number()
  {
    const QRegularExpression number(R"(^R\d+\.\d+(\.\d+)?$)");
    for (const requirement& r: read_requirements())
    {
      QVERIFY2(number.match(r.id).hasMatch(), qPrintable(r.id));
    }
  }

  /// Tests R1.2.1: Each requirement that is done, and can be tested by code, is tested by one test
  void requirements_are_tested_by_one_test()
  {
    const auto tests = find_requirement_tests();
    std::set<QString> ids;
    for (const requirement& r: read_requirements())
    {
      ids.insert(r.id);
      if (r.status != "Done") continue;
      const std::size_t n_tests{untestable_requirements.count(r.id) ? 0u : 1u};
      QVERIFY2(tests.count(r.id) == n_tests, qPrintable(r.id));
    }
    for (const auto& test: tests) QVERIFY2(ids.count(test.first) == 1, qPrintable(test.first));
  }

  /// Tests R1.3: The sections, requirements and their parts are numbered successively
  void requirements_are_numbered_successively()
  {
    int section{0};
    int place{0};
    int part{0};
    for (const QString& line: read("docs/requirements.md").split('\n'))
    {
      if (line.startsWith("## "))
      {
        ++section;
        place = 0;
        QVERIFY2(line.startsWith(QString("## %1. ").arg(section)), qPrintable(line));
      }
      const QStringList ids{find_all(line, R"(^\| (R\d\S*) \|)")};
      if (ids.isEmpty()) continue;
      const bool is_part{ids[0].count('.') == 2};
      part = is_part ? part + 1 : 0;
      if (!is_part) ++place;
      QString expected{QString("R%1.%2").arg(section).arg(place)};
      if (is_part) expected += QString(".%1").arg(part);
      QCOMPARE(ids[0], expected);
    }
  }

  /// Tests R1.4: When a requirement mentions another section, it links to that section
  void requirements_link_to_other_sections()
  {
    QStringList anchors;
    for (const QString& heading: read_headings())
    {
      anchors << heading.toLower().remove(QRegularExpression("[^a-z0-9 ]")).replace(' ', '-');
    }
    // The names of sections, with the number of that section
    const std::map<QString, QString> names{{"the screen", "R4."}, {"the website", "R8."}};
    for (const requirement& r: read_requirements())
    {
      for (const QString& anchor: find_all(r.text, R"(\]\(#([^)]*)\))"))
      {
        QVERIFY2(anchors.contains(anchor), qPrintable(r.id + ": " + anchor));
      }
      QString without_links{r.text.toLower()};
      without_links.remove(QRegularExpression(R"(\[[^\]]*\]\(#[^)]*\))"));
      for (const auto& name: names)
      {
        if (r.id.startsWith(name.second)) continue;
        QVERIFY2(!without_links.contains(name.first), qPrintable(r.id + ": " + name.first));
      }
    }
  }

  /// Tests R2.1: Pylos is a version of the board game Pylos (also called Pyraos), for two players
  void game_is_pylos()
  {
    QVERIFY(read("docs/README.md").contains("Pylos is a version of the board game Pylos (also called Pyraos),\nfor two players"));
  }

  /// Tests R2.2: The goal is to place the top marble or to let the other player run out of marbles
  void goal_is_the_top_or_marbles()
  {
    // Games end in both ways, for both players and both types of games
    for (const GameType type: all_types)
    {
      for (const Marble winner: { Marble::first, Marble::second })
      {
        for (const bool is_top: { true, false })
        {
          const PylosGame game{play_until([&](const PylosGame& g) { return g.get_winner() == winner && (g.get_marble({3, 0, 0}) == winner) == is_top; }, type)};
          QCOMPARE(game.get_winner(), winner);
        }
      }
    }
  }

  /// Tests R2.3: The game is played by clicking with the mouse
  void game_is_played_with_the_mouse()
  {
    QtPylosBoard board;
    QTest::keyClick(&board, Qt::Key_Space);
    QCOMPARE(to_text(board.get_game()), to_text(PylosGame()));
    click(board, {0, 2, 1});
    QCOMPARE(board.get_game().get_marble({0, 2, 1}), Marble::first);
  }

  /// Tests R3.1: Each player has 15 marbles. The first player starts, after which the players take turns
  void players_have_15_marbles()
  {
    PylosGame game;
    QCOMPARE(static_cast<int>(get_all_places().size()), 2 * 15);
    for (int i = 0; i != 6; ++i)
    {
      const Marble player{i % 2 == 0 ? Marble::first : Marble::second};
      QCOMPARE(game.get_current_player(), player);
      QCOMPARE(game.get_n_left(player), 15 - (i / 2));
      game.do_place({0, i % 4, i / 4});
      QCOMPARE(game.get_n_left(player), 14 - (i / 2));
    }
    // There is never a player that places more marbles
    play_until([](const PylosGame& g) { return g.get_n_left(Marble::first) < 0 || g.get_n_left(Marble::second) == 0; });
    const PylosGame empty_handed{play_until([](const PylosGame& g) { return g.get_n_left(g.get_current_player()) == 0 && !g.must_remove() && g.get_winner() == Marble::none; })};
    for (const Place& place: get_all_places()) QVERIFY(!empty_handed.can_place(place));
  }

  /// Tests R3.2: A player can place a new marble at a stable position: in a hole of the board or on four marbles
  void marbles_are_placed_at_stable_positions()
  {
    PylosGame game;
    for (const Place& place: get_all_places()) QCOMPARE(game.can_place(place), place.layer == 0);
    for (int i = 0; i != 4; ++i)
    {
      QVERIFY(!game.can_place({1, 1, 2}));
      game.do_place({0, 1 + (i % 2), 2 + (i / 2)});
    }
    for (const Place& place: get_all_places())
    {
      const bool is_empty{game.get_marble(place) == Marble::none};
      const bool is_on_four{place == Place{1, 1, 2}};
      QCOMPARE(game.can_place(place), (is_empty && place.layer == 0) || is_on_four);
    }
  }

  /// Tests R3.3: A player can move one of his/her own marbles, on which no marble rests, to a stable position on a higher layer
  void marbles_can_move_up()
  {
    // Four marbles in a square and one next to it
    PylosGame game{create_game({{0, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 1, 1}, {0, 3, 3}, {0, 2, 3}})};
    const Place to{1, 0, 0};
    QVERIFY(game.can_move({0, 3, 3}, to));
    QVERIFY(game.can_lift({0, 3, 3}));
    // Not that of the other player, an empty place, one that is needed, or to the same layer
    QVERIFY(!game.can_move({0, 2, 3}, to));
    QVERIFY(!game.can_move({0, 3, 2}, to));
    QVERIFY(!game.can_move({0, 0, 0}, to));
    QVERIFY(!game.can_move({0, 3, 3}, {0, 3, 2}));
    game.do_move({0, 3, 3}, to);
    QCOMPARE(game.get_marble({0, 3, 3}), Marble::none);
    QCOMPARE(game.get_marble(to), Marble::first);
    QCOMPARE(game.get_current_player(), Marble::second);
    // Not a marble on which a marble rests
    QVERIFY(!game.can_lift({0, 1, 0}));
    // This does not change how many marbles are left
    QCOMPARE(game.get_n_left(Marble::first), 12);
  }

  /// Tests R3.4: A player that forms a 2x2 square of his/her own marbles must remove one or two of his/her own marbles, on which no marble rests
  void square_removes_marbles()
  {
    PylosGame game{create_game(square)};
    QVERIFY(game.must_remove());
    QCOMPARE(game.get_current_player(), Marble::first);
    // Nothing else can be done
    QVERIFY(!game.can_place({0, 3, 0}));
    QVERIFY(!game.can_lift({0, 0, 0}));
    // One or two different marbles of oneself
    QVERIFY(game.can_remove({{0, 0, 0}}));
    QVERIFY(game.can_remove({{0, 0, 0}, {0, 1, 1}}));
    QVERIFY(!game.can_remove({}));
    QVERIFY(!game.can_remove({{0, 0, 0}, {0, 1, 1}, {0, 1, 0}}));
    QVERIFY(!game.can_remove({{0, 0, 0}, {0, 0, 0}}));
    QVERIFY(!game.can_remove({{0, 0, 3}}));
    game.do_remove({{0, 0, 0}, {0, 1, 1}});
    QCOMPARE(to_text(game).count('1'), 2);
    QVERIFY(!game.must_remove());
    QVERIFY(!game.can_remove({{0, 0, 3}}));
    QCOMPARE(game.get_current_player(), Marble::second);
    // A marble and the one it rests on can be removed, in any order
    const auto get_pair = [](const PylosGame& g)
    {
      for (const Place& low: get_all_places())
      {
        for (const Place& high: get_all_places())
        {
          if (low.layer < high.layer && !g.can_remove({low}) && g.can_remove({low, high})) return std::vector<Place>{low, high};
        }
      }
      return std::vector<Place>();
    };
    const PylosGame pyramid{play_until([&](const PylosGame& g) { return !get_pair(g).empty(); })};
    const std::vector<Place> pair{get_pair(pyramid)};
    QVERIFY(pyramid.can_remove({pair[1], pair[0]}));
    // Also on a higher layer
    play_until([](const PylosGame& g)
      {
        if (!g.must_remove()) return false;
        for (int i = 0; i != 4; ++i) if (g.get_marble({2, i % 2, i / 2}) != g.get_current_player()) return false;
        return true;
      });
  }

  /// Tests R3.5: In an advanced game, this also holds for a straight line of marbles across one of the lowest two layers
  void line_removes_marbles()
  {
    QVERIFY(!create_game(line, GameType::basic).must_remove());
    QVERIFY(create_game(line, GameType::advanced).must_remove());
    // Also a vertical line
    std::vector<Place> vertical{line};
    for (Place& place: vertical) std::swap(place.x, place.y);
    QVERIFY(create_game(vertical, GameType::advanced).must_remove());
    // Three marbles are a line on the second layer only
    std::vector<Place> three{line};
    three.pop_back();
    QVERIFY(!create_game(three, GameType::advanced).must_remove());
    const auto has_line = [](const PylosGame& g)
    {
      const auto is_line = [&](const int y)
      {
        for (int x = 0; x != 3; ++x) if (g.get_marble({1, x, y}) != g.get_current_player()) return false;
        return true;
      };
      return g.must_remove() && (is_line(0) || is_line(1) || is_line(2));
    };
    play_until(has_line, GameType::advanced);
  }

  /// Tests R3.6: Marbles that are removed can be placed again
  void removed_marbles_can_be_placed()
  {
    PylosGame game{create_game(square)};
    QCOMPARE(game.get_n_left(Marble::first), 11);
    game.do_remove({{0, 0, 0}, {0, 1, 1}});
    QCOMPARE(game.get_n_left(Marble::first), 13);
  }

  /// Tests R3.7: The player that places the top marble wins
  void top_marble_wins()
  {
    const PylosGame game{play_until([](const PylosGame& g) { return g.get_marble({3, 0, 0}) != Marble::none; })};
    QCOMPARE(game.get_winner(), game.get_marble({3, 0, 0}));
    // The pyramid below it is complete
    QCOMPARE(to_text(game).count('.'), 0);
  }

  /// Tests R3.8: A player that has no marbles left loses when, in his/her turn, no marble can be moved up
  void player_without_marbles_loses()
  {
    for (const bool can_move_up: { true, false })
    {
      const PylosGame game{play_until([&](const PylosGame& g)
        {
          const std::vector<Place> places{get_all_places()};
          const bool can_lift{std::any_of(places.begin(), places.end(), [&](const Place& place) { return g.can_lift(place); })};
          return g.get_n_left(g.get_current_player()) == 0 && !g.must_remove() && g.get_marble({3, 0, 0}) == Marble::none && can_lift == can_move_up;
        })};
      QCOMPARE(game.get_winner(), can_move_up ? Marble::none : get_other(game.get_current_player()));
    }
    // Placing the last marble is fine when one can remove marbles
    const PylosGame lucky{play_until([](const PylosGame& g) { return g.must_remove() && g.get_n_left(g.get_current_player()) == 0; })};
    QCOMPARE(lucky.get_winner(), Marble::none);
  }

  /// Tests R4.1: The game starts with a menu that has the buttons 'Start', 'Instructions', 'About' and 'Quit'. The button below the mouse has marbles at its sides
  void game_starts_with_a_menu()
  {
    QtPylosWindow window;
    window.show();
    const auto count_colors = [](QPushButton& button)
    {
      const QImage image{button.grab().toImage()};
      int n{0};
      for (int x = 0; x != image.width(); ++x)
      {
        const QColor color{image.pixelColor(x, image.height() / 2)};
        if (color.red() > 200 && color.blue() < 50) n |= 1;
        if (color.blue() > 200 && color.red() < 50) n |= 2;
      }
      return n;
    };
    for (const QString text: { "Start", "Instructions", "About", "Quit" })
    {
      QPushButton * const button{get_button(window, text)};
      QVERIFY2(button, qPrintable(text));
      QCOMPARE(count_colors(*button), 0);
      button->setAttribute(Qt::WA_UnderMouse);
      QCOMPARE(count_colors(*button), 3);
      button->setAttribute(Qt::WA_UnderMouse, false);
    }
    get_button(window, "Quit")->click();
    QVERIFY(!window.isVisible());
  }

  /// Tests R4.2: In the menu, one can choose the game type (basic or advanced) and the theme (red and blue or black and white)
  void type_and_theme_can_be_chosen()
  {
    QtPylosWindow window;
    window.show();
    QtPylosBoard& board{*window.findChild<QtPylosBoard *>()};
    for (int i = 0; i != 3; ++i)
    {
      const bool is_changed{i == 1};
      QVERIFY(get_button(window, is_changed ? "Game type: advanced" : "Game type: basic"));
      QVERIFY(get_button(window, is_changed ? "Theme: black  white" : "Theme: red  blue"));
      get_button(window, "Start")->click();
      click_all(board, line);
      QCOMPARE(board.get_game().must_remove(), is_changed);
      const QColor first{get_edge_color(board, {0, 0, 0})};
      const QColor second{get_edge_color(board, {0, 1, 1})};
      QCOMPARE(first.green() > 200, is_changed);
      QVERIFY(first.red() > 200);
      QCOMPARE(second.blue() > 200, !is_changed);
      QTest::keyClick(&window, Qt::Key_Escape);
      get_button(window, "Game type")->click();
      get_button(window, "Theme")->click();
    }
  }

  /// Tests R4.3: A ring shows where the player can do something, at the place that is closest to the mouse
  void ring_shows_the_place()
  {
    QtPylosBoard board;
    board.resize(400, 400);
    const Place place{0, 2, 1};
    const auto move = [&](const QPointF& mouse)
    {
      QMouseEvent event(QEvent::MouseMove, mouse, mouse, Qt::NoButton, Qt::NoButton, Qt::NoModifier);
      QCoreApplication::sendEvent(&board, &event);
    };
    QVERIFY(get_edge_color(board, place).red() < 50);
    move(board.get_center(place) + QPointF(20, 20));
    QVERIFY(get_edge_color(board, place).red() > 100);
    // Between four holes there is no place that is close enough
    move(board.get_center(place) + QPointF(50, 50));
    QVERIFY(get_edge_color(board, place).red() < 50);
    // The ring has the color of the current player. It cannot do something with a marble of the other
    click(board, {0, 0, 0});
    move(board.get_center(place));
    QVERIFY(get_edge_color(board, place).blue() > 100);
    move(board.get_center({0, 0, 0}));
    QVERIFY(get_edge_color(board, {0, 0, 0}).blue() < 50);
    // No ring when the mouse is somewhere else
    move(board.get_center(place));
    QEvent leave(QEvent::Leave);
    QCoreApplication::sendEvent(&board, &leave);
    QVERIFY(get_edge_color(board, place).blue() < 50);
  }

  /// Tests R4.4: Clicking on a marble selects it, to move or remove it. Selected marbles are faded. Clicking on it again undoes this
  void marbles_can_be_selected()
  {
    QtPylosBoard board;
    board.resize(400, 400);
    // To move it
    const Place from{0, 3, 3};
    click_all(board, {{0, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 1, 1}, from, {0, 2, 3}});
    const auto is_faded = [&](const Place& place) { return board.grab().toImage().pixelColor(board.get_center(place).toPoint()).lightness() > 100; };
    for (const bool is_selected: { true, false, true })
    {
      click(board, from);
      QCOMPARE(is_faded(from), is_selected);
      QCOMPARE(board.get_selected().size(), is_selected ? std::size_t{1} : std::size_t{0});
    }
    // Clicking on a place where it cannot go does nothing
    click(board, {0, 3, 1});
    QCOMPARE(board.get_selected().size(), std::size_t{1});
    click(board, {1, 0, 0});
    QCOMPARE(board.get_game().get_marble({1, 0, 0}), Marble::first);
    QVERIFY(board.get_selected().empty());
    // To remove these
    board.start(GameType::basic, get_red_blue());
    click_all(board, square);
    click(board, {0, 0, 0});
    click(board, {0, 1, 1});
    QVERIFY(is_faded({0, 0, 0}) && is_faded({0, 1, 1}));
    // Not a third
    click(board, {0, 1, 0});
    QCOMPARE(board.get_selected().size(), std::size_t{2});
    click(board, {0, 0, 0});
    QVERIFY(!is_faded({0, 0, 0}) && is_faded({0, 1, 1}));
    click(board, {0, 1, 1});
    QVERIFY(board.get_selected().empty());
    // When the marble that rests on the other is not selected anymore, the other is neither.
    // Red has a square at the top-left and a marble on it
    board.start(GameType::basic, get_red_blue());
    click_all(board, square);
    click(board, {0, 0, 0});
    click(board, {0, 0, 0}, Qt::RightButton);
    click_all(board, {{0, 3, 1}, {0, 0, 0}});
    QVERIFY(board.get_game().must_remove());
    click(board, {0, 1, 1});
    click(board, {0, 1, 1}, Qt::RightButton);
    click_all(board, {{0, 1, 1}, {1, 0, 0}, {0, 3, 3}, {0, 1, 2}, {0, 2, 1}, {1, 0, 1}, {1, 1, 2}, {1, 1, 0}});
    QVERIFY(board.get_game().get_marble({1, 0, 0}) == Marble::first);
  }

  /// Tests R4.5: Selected marbles are removed by clicking 'Remove' or by the right mouse button
  void selected_marbles_can_be_removed()
  {
    QtPylosWindow window;
    window.show();
    QtPylosBoard& board{*window.findChild<QtPylosBoard *>()};
    for (const bool use_button: { true, false })
    {
      get_button(window, "Start")->click();
      const QPushButton& button{*get_button(window, "Remove")};
      click_all(board, square);
      // Nothing is selected yet
      QVERIFY(!button.isEnabled());
      click(board, {0, 0, 0}, Qt::RightButton);
      QCOMPARE(to_text(board.get_game()).count('1'), 4);
      click(board, {0, 0, 0});
      QVERIFY(button.isEnabled());
      if (use_button) get_button(window, "Remove")->click();
      else click(board, {0, 3, 1}, Qt::RightButton);
      QCOMPARE(to_text(board.get_game()).count('1'), 3);
      QVERIFY(!button.isEnabled());
      QVERIFY(board.get_selected().empty());
      QTest::keyClick(&window, Qt::Key_Escape);
    }
  }

  /// Tests R4.6: The text above the board shows whose turn it is, what this player must do and how many marbles each player has left
  void text_shows_the_status()
  {
    QtPylosWindow window;
    window.show();
    QtPylosBoard& board{*window.findChild<QtPylosBoard *>()};
    for (const bool is_red_blue: { true, false })
    {
      const QString first{is_red_blue ? "Red" : "White"};
      const QString second{is_red_blue ? "Blue" : "Black"};
      get_button(window, "Start")->click();
      QVERIFY(get_text(window).startsWith(first + " places or moves a marble\nMarbles left: " + first + " 15, " + second + " 15"));
      click_all(board, {square.begin(), square.end() - 1});
      QVERIFY(get_text(window).startsWith(first + " places or moves a marble\nMarbles left: " + first + " 12, " + second + " 12"));
      click(board, square.back());
      QVERIFY(get_text(window).startsWith(first + " must remove 1 or 2 marbles\nMarbles left: " + first + " 11, " + second + " 12"));
      click(board, square.back());
      get_button(window, "Remove")->click();
      QVERIFY(get_text(window).startsWith(second + " places or moves a marble\nMarbles left: " + first + " 12, " + second + " 12"));
      QTest::keyClick(&window, Qt::Key_Escape);
      get_button(window, "Theme")->click();
    }
  }

  /// Tests R4.7: Marbles on a higher layer are drawn over those on a lower layer, and more to the bottom-right
  void higher_marbles_are_on_top()
  {
    QtPylosBoard board;
    board.resize(400, 400);
    for (int layer = 0; layer != 4; ++layer)
    {
      QCOMPARE(board.get_center({layer, 0, 0}), QPointF(50.0 * (layer + 1), 50.0 * (layer + 1)));
    }
    // A red marble on two red and two blue ones
    click_all(board, {{0, 0, 0}, {0, 1, 0}, {0, 0, 1}, {0, 1, 1}, {1, 0, 0}});
    QVERIFY(get_edge_color(board, {1, 0, 0}).red() > 200);
    QVERIFY(board.grab().toImage().pixelColor(100, 100).lightness() < 20);
  }

  /// Tests R4.8: The board is square and scales to the size of the window
  void board_scales()
  {
    for (const QSize& size: { QSize(300, 300), QSize(800, 500), QSize(300, 600) })
    {
      QtPylosBoard board;
      board.resize(size);
      const int smallest{std::min(size.width(), size.height())};
      QCOMPARE(board.get_marble_size(), smallest / 4.0);
      QCOMPARE(board.get_center({1, 1, 1}), QPointF(size.width() / 2.0, size.height() / 2.0));
      click(board, {0, 3, 3});
      QCOMPARE(board.get_game().get_marble({0, 3, 3}), Marble::first);
      QVERIFY(get_edge_color(board, {0, 3, 3}).red() > 200);
    }
  }

  /// Tests R4.9: At the end, the marble of the winner is shown. Then, one can play again or go back to the menu
  void winner_is_shown()
  {
    QtPylosWindow window;
    window.show();
    get_button(window, "Start")->click();
    QtPylosBoard& board{*window.findChild<QtPylosBoard *>()};
    std::mt19937 rng(42);
    std::set<QString> winners;
    for (int i = 0; i != 200 && winners.size() < 2; ++i)
    {
      while (!get_text(window).contains("Victory!"))
      {
        // Click on something, and remove marbles when that can be done
        const std::vector<Place> places{get_all_places()};
        click(board, places[rng() % places.size()]);
        if (board.can_remove()) get_button(window, "Remove")->click();
      }
      const Marble winner{board.get_game().get_winner()};
      QVERIFY(winner != Marble::none);
      const QLabel * const picture{window.findChild<QLabel *>("picture")};
      const QColor color{picture->pixmap().toImage().pixelColor(5, 100)};
      QCOMPARE(color.red() > 200, winner == Marble::first);
      QCOMPARE(color.blue() > 200, winner == Marble::second);
      winners.insert(color.name());
      get_button(window, "Again")->click();
      QVERIFY(board.isVisible());
      QCOMPARE(to_text(board.get_game()), to_text(PylosGame()));
    }
    QCOMPARE(winners.size(), std::size_t{2});
    while (!get_text(window).contains("Victory!"))
    {
      const std::vector<Place> places{get_all_places()};
      click(board, places[rng() % places.size()]);
      if (board.can_remove()) get_button(window, "Remove")->click();
    }
    get_button(window, "Menu")->click();
    QVERIFY(get_button(window, "Start"));
  }

  /// Tests R4.10: 'Instructions' describes the rules, with pictures
  void instructions_have_pictures()
  {
    QtPylosWindow window;
    window.show();
    get_button(window, "Instructions")->click();
    const QTextBrowser& text{*window.findChild<QTextBrowser *>()};
    QVERIFY(text.isVisible());
    QVERIFY(text.toPlainText().contains("place the top marble"));
    const QStringList pictures{find_all(text.toHtml(), R"(<img src=\"([^\"]*)\")")};
    QCOMPARE(pictures.size(), 8);
    for (const QString& picture: pictures) QVERIFY2(!QImage(picture).isNull(), qPrintable(picture));
    get_button(window, "Menu")->click();
    QVERIFY(!text.isVisible());
  }

  /// Tests R4.11: Pressing Escape goes back to the menu
  void escape_goes_back_to_the_menu()
  {
    QtPylosWindow window;
    window.show();
    for (const QString page: { "Start", "Instructions", "About" })
    {
      get_button(window, page)->click();
      QTest::keyClick(&window, Qt::Key_X);
      QVERIFY(!get_button(window, page));
      QTest::keyClick(&window, Qt::Key_Escape);
      QVERIFY(get_button(window, page));
    }
  }

  /// Tests R4.12: 'About' shows the version of the game, its history and its license
  void about_shows_the_version()
  {
    QtPylosWindow window;
    window.show();
    get_button(window, "About")->click();
    const QString text{get_text(window)};
    const QString version{QtPylosWindow::get_version()};
    QVERIFY(text.contains("Pylos " + version));
    QVERIFY(text.contains("version " + version + ":"));
    QVERIFY(text.contains("version 1.0:"));
    QVERIFY(text.contains("GPL 3.0"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/pylos>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/pylos\""));
  }

  /// Tests R5.2: Written in C++17
  void code_is_cpp17()
  {
    QCOMPARE(__cplusplus / 100, 2017L);
  }

  /// Tests R5.3: The game uses Qt 6
  void game_uses_qt6()
  {
    QCOMPARE(QT_VERSION_MAJOR, 6);
    QVERIFY(read("pylos.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: Pylos has a 100% code coverage
  void code_coverage_is_complete()
  {
    // No line of the code is excluded from being measured
    QDir folder{QDir::current()};
    while (!folder.exists("docs/requirements.md")) QVERIFY(folder.cdUp());
    for (const QString& filename: folder.entryList({"*.cpp", "*.h"}))
    {
      if (filename.endsWith("_test.cpp")) continue;
      QVERIFY2(!read(filename).contains("_EXCL_"), qPrintable(filename));
      QVERIFY2(!read(".github/workflows/check_build.yaml").contains(filename), qPrintable(filename));
    }
    const QString script{read(".github/workflows/check_build.yaml")};
    for (const QString text: { "--fail-under-line 100", "--fail-under-branch 100", "start_and_close_game.sh" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R5.6: The proof of a requirement that is tested by code is a direct link to its test
  void requirements_link_to_their_test()
  {
    const auto tests = find_requirement_tests();
    for (const requirement& r: read_requirements())
    {
      if (r.status != "Done" || untestable_requirements.count(r.id)) continue;
      const auto test = tests.find(r.id);
      QVERIFY2(test != tests.end(), qPrintable(r.id));
      // If this fails, run 'scripts/update_requirements_proof.py'
      QVERIFY2(r.proof.contains("/blob/main/" + test->second + ")"), qPrintable(r.id));
    }
  }

  /// Tests R6.1: The game is cross-platform: it runs on Linux and Windows
  void game_runs_on_linux_and_windows()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_desktop:"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_windows:"));
  }

  /// Tests R6.2: The Windows version can be downloaded and runs without installing Qt
  void windows_version_is_self_contained()
  {
    QVERIFY(read("docs/README.md").contains("pylos_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/pylos.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/pylos"));
  }

  /// Tests R6.5: Every change to the game is uploaded to itch.io automatically
  void game_is_uploaded_to_itch()
  {
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("workflow_run:"));
    QVERIFY(read(".github/workflows/release_itch.yaml").contains("butler push"));
  }

  /// Tests R6.6: The game can be downloaded as a Debian package
  void game_is_a_debian_package()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/pylos/pylos.deb"));
    QVERIFY(read("debian/control").contains("Package: pylos"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: pylos_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 pylos.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./pylos_test"));
  }

  /// Tests R7.2: A CI script checks that the code coverage is 100%
  void ci_checks_coverage()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("Measure code coverage, fail if below 100%"));
  }

  /// Tests R7.3: A CI script checks that the desktop versions start and keep running
  void ci_starts_the_desktop_versions()
  {
    QCOMPARE(read(".github/workflows/build_game.yaml").count("The game must start and keep running"), 2);
  }

  /// Tests R7.4: A CI script checks that the browser version works, by playing it in a browser
  void ci_plays_the_browser_version()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("python scripts/test_play_page.py"));
  }

  /// Tests R7.5: A CI script checks the style of all Markdown files
  void ci_checks_markdown()
  {
    QVERIFY(read(".github/workflows/check_markdown.yaml").contains("markdownlint"));
  }

  /// Tests R7.6: A CI script checks the spelling of all Markdown files
  void ci_checks_spelling()
  {
    QVERIFY(read(".github/workflows/check_spelling.yaml").contains("pyspelling"));
  }

  /// Tests R7.7: A CI script checks for broken links
  void ci_checks_links()
  {
    QVERIFY(read(".github/workflows/check_links.yaml").contains("link-check"));
  }

  /// Tests R7.8: A CI script checks that the Debian package installs, runs and uninstalls
  void ci_checks_the_debian_package()
  {
    const QString script{read(".github/workflows/build_game.yaml")};
    for (const QString text: { "\"debian:13\"", "\"ubuntu:24.04\"", "The package must install",
      "The installed game must run on a screen", "The package must uninstall" })
    {
      QVERIFY2(script.contains(text), qPrintable(text));
    }
  }

  /// Tests R7.9: The game's code coverage is displayed as a badge in the root `README.md` file
  void readme_shows_code_coverage_badge()
  {
    const QString readme{read("README.md")};
    QVERIFY(readme.contains("codecov.io/gh/richelbilderbeek/"));
    QVERIFY(readme.contains("badge.svg"));
  }

  /// Tests R8.1: There is a Zensical website about the game, that is updated by a CI script
  void website_is_updated_by_ci()
  {
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("zensical build"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("actions/deploy-pages"));
  }

  /// Tests R8.2: The 'Play' page has the game, playable in the browser
  void play_page_has_the_game()
  {
    QVERIFY(read("zensical.toml").contains("\"play.md\""));
    QVERIFY(read("docs/play.md").contains("<iframe"));
  }

  /// Tests R8.3: The 'Devlog' page has the posts of the devlog on itch.io, newest first
  void devlog_is_newest_first()
  {
    const QStringList dates{find_all(read("docs/devlog.md"), R"(^(\d{4}-\d{2}-\d{2})\. )")};
    QVERIFY(!dates.isEmpty());
    QVERIFY(std::is_sorted(dates.rbegin(), dates.rend()));
  }

  /// Tests R8.4: The visitors of each page are counted with GoatCounter, without using cookies
  void visitors_are_counted()
  {
    QVERIFY(read("zensical.toml").contains("javascripts/goatcounter.js"));
    QVERIFY(read("docs/javascripts/goatcounter.js").contains("goatcounter.com"));
  }

  /// Tests R8.5: The 'Screenshots' page shows screenshots of new features in later releases
  void screenshots_page_shows_new_features()
  {
    QVERIFY(read("zensical.toml").contains("{ \"Screenshots\" = \"screenshots.md\" }"));
    const QString page{read("docs/screenshots.md")};
    const QStringList versions{find_all(page, R"(^## (Next version|Version \d+\.\d+)$)")};
    QVERIFY(versions.size() > 1);
    // Each version says what is new and shows it
    for (const QString& section: page.split("\n## ").mid(1))
    {
      QVERIFY2(section.contains("\nNew: "), qPrintable(section));
      const QStringList pictures{find_all(section, R"(!\[[^\]]+\]\(([^)]+)\))")};
      QVERIFY2(!pictures.isEmpty(), qPrintable(section));
      for (const QString& picture: pictures) QVERIFY(!read_bytes("docs/" + picture).isEmpty());
    }
  }

  /// Tests R8.6: The website matches the theme of the game and uses in-game sprites
  void website_uses_in_game_sprites()
  {
    QVERIFY(read("zensical.toml").contains("\"stylesheets/pylos.css\""));
    const QString style{read("docs/stylesheets/pylos.css")};
    for (const QString sprite: { "sprite_player1.png", "sprite_player2.png", "sprite_hole.png" })
    {
      QVERIFY2(style.contains("../" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/" + sprite) == read_bytes(sprite), qPrintable(sprite));
    }
    // The color of the board
    QVERIFY(read("qtpylosboard.cpp").contains("board_color(64, 64, 64)"));
    QVERIFY(style.contains("rgb(64 64 64)"));
  }
};

QTEST_MAIN(pylos_test)
#include "pylos_test.moc"
