#ifndef QTPYLOSWINDOW_H
#define QTPYLOSWINDOW_H

#include <QPushButton>
#include <QStackedWidget>

#include "qtpylosboard.h"

class QLabel;
class QVBoxLayout;

/// A button in the menu, that has a hole at each side.
/// When the mouse is above it, there are marbles in these holes
class QtPylosMenuButton : public QPushButton
{
  Q_OBJECT

public:
  explicit QtPylosMenuButton(const QString& text, QWidget * parent = nullptr);

protected:
  void paintEvent(QPaintEvent * event) override;
};

/// The window of the game, which shows either the menu, the board,
/// who has won, the instructions or information about the game
class QtPylosWindow : public QStackedWidget
{
  Q_OBJECT

public:
  explicit QtPylosWindow(QWidget * parent = nullptr);

  static QString get_version();

protected:
  void keyPressEvent(QKeyEvent * event) override;

private:
  QtPylosBoard * m_board;
  QPushButton * m_button_remove;
  QPushButton * m_button_theme;
  QPushButton * m_button_type;
  bool m_is_advanced;
  bool m_is_red_blue;
  QLabel * m_status;
  QLabel * m_winner_picture;
  QWidget * m_about_page;
  QWidget * m_board_page;
  QWidget * m_instructions_page;
  QWidget * m_menu_page;
  QWidget * m_winner_page;

  /// Add a button to a page that goes back to the menu
  void add_menu_button(QWidget * const page);

  void create_about_page();
  void create_board_page();
  void create_instructions_page();
  void create_menu_page();
  void create_winner_page();

  /// Create a page with a vertical layout
  QWidget * create_page();
  Theme get_theme() const;
  void show_menu();
  void show_settings();
  void show_status();
  void show_winner();
  void start();
};

#endif // QTPYLOSWINDOW_H
