#ifndef QTPYLOSBOARD_H
#define QTPYLOSBOARD_H

#include <array>
#include <optional>
#include <vector>

#include <QColor>
#include <QPixmap>
#include <QWidget>

#include "pylosgame.h"

/// The colors of the first and second player
using Theme = std::array<QColor, 2>;

/// Red and blue, or white and dark grey
Theme get_red_blue();
Theme get_black_white();

/// Draw a marble that is dark in the middle
QPixmap draw_marble(const int size, const QColor& color);

/// Draw a hole in the board
QPixmap draw_hole(const int size);

/// Draw a marble that is selected
QPixmap draw_selected_marble(const int size, const QColor& color);

/// Draw a ring, that shows where the mouse is
QPixmap draw_ring(const int size, const QColor& color);

/// Shows the board. Click to place, move or select a marble
class QtPylosBoard : public QWidget
{
  Q_OBJECT

public:
  explicit QtPylosBoard(QWidget * parent = nullptr);

  /// Can the selected marbles be removed?
  bool can_remove() const { return m_game.can_remove(m_selected); }

  /// The center of a place on the widget
  QPointF get_center(const Place& place) const;
  const PylosGame& get_game() const { return m_game; }

  /// The width of a marble
  double get_marble_size() const;

  /// The marbles that are selected to be moved or removed
  const std::vector<Place>& get_selected() const { return m_selected; }

  /// Remove the selected marbles
  void remove();
  QSize sizeHint() const override { return QSize(480, 480); }
  void start(const GameType type, const Theme& theme);

signals:
  /// There is a new game, or something has been done in the game
  void game_changed();

  /// There is a winner
  void game_ended();

protected:
  void leaveEvent(QEvent * event) override;
  void mouseMoveEvent(QMouseEvent * event) override;
  void mousePressEvent(QMouseEvent * event) override;
  void paintEvent(QPaintEvent * event) override;

private:
  PylosGame m_game;

  /// The place below the mouse where the player can do something
  std::optional<Place> m_hovered;
  std::vector<Place> m_selected;
  Theme m_theme;

  /// Can the player do something here?
  bool can_click(const Place& place) const;

  /// Do what the player can do here
  void click(const Place& place);

  /// Find the closest place where the player can do something
  std::optional<Place> find_place(const QPointF& mouse) const;
  QColor get_color(const Marble player) const;
  bool is_selected(const Place& place) const;

  /// Something has been done in the game
  void show_change();

  /// Select a marble for removal, or undo this
  void toggle(const Place& place);
};

#endif // QTPYLOSBOARD_H
