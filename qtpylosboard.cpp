#include "qtpylosboard.h"

#include <algorithm>
#include <cmath>

#include <QMouseEvent>
#include <QPainter>
#include <QRadialGradient>

namespace {

const QColor board_color(64, 64, 64);

/// Draw a disc, of which the color changes from the middle to the edge
QPixmap draw_disc(const int size, const QGradientStops& stops)
{
  QPixmap pixmap(size, size);
  pixmap.fill(Qt::transparent);
  QPainter painter(&pixmap);
  painter.setRenderHint(QPainter::Antialiasing);
  const double middle{size / 2.0};
  QRadialGradient gradient(middle, middle, middle);
  gradient.setStops(stops);
  painter.setPen(Qt::NoPen);
  painter.setBrush(gradient);
  painter.drawEllipse(QPointF(middle, middle), middle, middle);
  return pixmap;
}

} // namespace

QPixmap draw_hole(const int size)
{
  return draw_disc(size, {{0.0, board_color}, {1.0, Qt::black}});
}

QPixmap draw_marble(const int size, const QColor& color)
{
  return draw_disc(size, {{0.0, Qt::black}, {1.0, color}});
}

QPixmap draw_ring(const int size, const QColor& color)
{
  return draw_disc(size, {{0.0, Qt::transparent}, {0.79, Qt::transparent}, {0.8, Qt::black}, {1.0, color}});
}

QPixmap draw_selected_marble(const int size, const QColor& color)
{
  const QColor edge(127 + (color.red() / 2), 127 + (color.green() / 2), 127 + (color.blue() / 2));
  return draw_disc(size, {{0.0, QColor(127, 127, 127)}, {1.0, edge}});
}

Theme get_black_white()
{
  return Theme{QColor(255, 255, 255), QColor(96, 96, 96)};
}

Theme get_red_blue()
{
  return Theme{QColor(255, 0, 0), QColor(0, 0, 255)};
}

QtPylosBoard::QtPylosBoard(QWidget * parent)
  : QWidget(parent),
    m_theme{get_red_blue()}
{
  setMinimumSize(200, 200);
  setMouseTracking(true);
}

bool QtPylosBoard::can_click(const Place& place) const
{
  if (is_selected(place)) return true;
  if (m_game.must_remove())
  {
    std::vector<Place> selected{m_selected};
    selected.push_back(place);
    return m_game.can_remove(selected);
  }
  if (!m_selected.empty()) return m_game.can_move(m_selected[0], place);
  return m_game.can_place(place) || m_game.can_lift(place);
}

void QtPylosBoard::click(const Place& place)
{
  if (m_game.must_remove())
  {
    toggle(place);
  }
  else if (is_selected(place))
  {
    m_selected.clear();
  }
  else if (!m_selected.empty())
  {
    m_game.do_move(m_selected[0], place);
    m_selected.clear();
  }
  else if (m_game.can_place(place))
  {
    m_game.do_place(place);
  }
  else
  {
    m_selected.push_back(place);
  }
  show_change();
}

std::optional<Place> QtPylosBoard::find_place(const QPointF& mouse) const
{
  std::optional<Place> closest;
  double closest_distance{get_marble_size() / 2.0};
  for (const Place& place: get_all_places())
  {
    const QPointF difference{get_center(place) - mouse};
    const double distance{std::hypot(difference.x(), difference.y())};
    if (distance < closest_distance && can_click(place))
    {
      closest = place;
      closest_distance = distance;
    }
  }
  return closest;
}

QPointF QtPylosBoard::get_center(const Place& place) const
{
  const double size{get_marble_size()};
  // The board is in the middle of the widget
  const QPointF top_left((width() / 2.0) - (2.0 * size), (height() / 2.0) - (2.0 * size));
  // Each layer is half a marble more to the bottom-right
  const double offset{0.5 + (0.5 * place.layer)};
  return top_left + (QPointF(place.x + offset, place.y + offset) * size);
}

QColor QtPylosBoard::get_color(const Marble player) const
{
  return m_theme[player == Marble::first ? 0 : 1];
}

double QtPylosBoard::get_marble_size() const
{
  return std::min(width(), height()) / 4.0;
}

bool QtPylosBoard::is_selected(const Place& place) const
{
  return std::find(m_selected.begin(), m_selected.end(), place) != m_selected.end();
}

void QtPylosBoard::leaveEvent(QEvent *)
{
  m_hovered.reset();
  update();
}

void QtPylosBoard::mouseMoveEvent(QMouseEvent * event)
{
  m_hovered = find_place(event->position());
  update();
}

void QtPylosBoard::mousePressEvent(QMouseEvent * event)
{
  if (event->button() == Qt::RightButton)
  {
    if (can_remove()) remove();
    return;
  }
  const std::optional<Place> place{find_place(event->position())};
  if (place) click(*place);
}

void QtPylosBoard::paintEvent(QPaintEvent *)
{
  QPainter painter(this);
  painter.fillRect(rect(), board_color);
  const int size{static_cast<int>(get_marble_size())};
  const auto draw = [&](const Place& place, const QPixmap& pixmap)
  {
    painter.drawPixmap(get_center(place) - QPointF(size / 2.0, size / 2.0), pixmap);
  };
  const QPixmap hole{draw_hole(size)};
  // From the lowest to the highest layer
  for (const Place& place: get_all_places())
  {
    const Marble marble{m_game.get_marble(place)};
    if (place.layer == 0) draw(place, hole);
    if (is_selected(place)) draw(place, draw_selected_marble(size, get_color(marble)));
    else if (marble != Marble::none) draw(place, draw_marble(size, get_color(marble)));
    if (m_hovered == place) draw(place, draw_ring(size, get_color(m_game.get_current_player())));
  }
}

void QtPylosBoard::remove()
{
  m_game.do_remove(m_selected);
  m_selected.clear();
  show_change();
}

void QtPylosBoard::show_change()
{
  m_hovered.reset();
  update();
  emit game_changed();
  if (m_game.get_winner() != Marble::none) emit game_ended();
}

void QtPylosBoard::start(const GameType type, const Theme& theme)
{
  m_game = PylosGame(type);
  m_theme = theme;
  m_selected.clear();
  show_change();
}

void QtPylosBoard::toggle(const Place& place)
{
  const auto selected = std::find(m_selected.begin(), m_selected.end(), place);
  if (selected == m_selected.end())
  {
    m_selected.push_back(place);
    return;
  }
  m_selected.erase(selected);
  // The other marble may be below this one, so that it cannot be removed anymore
  if (!can_remove()) m_selected.clear();
}
