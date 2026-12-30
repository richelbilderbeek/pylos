#include "qtpyloswindow.h"

#include <memory>

#include <QHBoxLayout>
#include <QIcon>
#include <QKeyEvent>
#include <QLabel>
#include <QPainter>
#include <QTextBrowser>
#include <QVBoxLayout>

namespace {

const QString courier{"'Courier New', 'Liberation Mono', monospace"};

/// Create a widget that is owned by its parent
template <class T, class... Args> T * create_widget(Args&&... args)
{
  return std::make_unique<T>(std::forward<Args>(args)...).release();
}

QLabel * create_label(const QString& text, const QString& name, QWidget * const page)
{
  QLabel * const label{create_widget<QLabel>(text, page)};
  label->setAlignment(Qt::AlignCenter);
  label->setObjectName(name);
  page->layout()->addWidget(label);
  return label;
}

QPushButton * create_button(const QString& text, QWidget * const page)
{
  QPushButton * const button{create_widget<QPushButton>(text, page)};
  page->layout()->addWidget(button);
  return button;
}

/// Show a sentence of the instructions, with its picture
QString to_html(const QString& text, const QString& picture)
{
  return "<p>" + text + "</p><p align=\"center\"><img src=\":/images/" + picture + "\" width=\"200\"/></p>";
}

} // namespace

QtPylosMenuButton::QtPylosMenuButton(const QString& text, QWidget * parent)
  : QPushButton(text, parent)
{
  setMinimumHeight(68);
}

void QtPylosMenuButton::paintEvent(QPaintEvent * event)
{
  QPushButton::paintEvent(event);
  QPainter painter(this);
  const QPixmap hole(":/images/sprite_hole.png");
  const QPixmap first(":/images/sprite_player1.png");
  const QPixmap second(":/images/sprite_player2.png");
  const int y{(height() - hole.height()) / 2};
  painter.drawPixmap(0, y, underMouse() ? first : hole);
  painter.drawPixmap(width() - hole.width(), y, underMouse() ? second : hole);
}

QtPylosWindow::QtPylosWindow(QWidget * parent)
  : QStackedWidget(parent),
    m_is_advanced{false},
    m_is_red_blue{true}
{
  setWindowTitle("Pylos");
  setWindowIcon(QIcon(":/images/R.png"));
  setStyleSheet(
    "QStackedWidget { background: rgb(64, 64, 64); }"
    "QLabel { color: white; font: 14px sans-serif; }"
    "QLabel#title { font: bold 80px " + courier + "; }"
    "QLabel#status { font: bold 16px " + courier + "; }"
    "QPushButton { border: none; color: white; font: 24px " + courier + "; }"
    "QPushButton:disabled { color: gray; }"
    "QPushButton:hover { background: rgb(80, 80, 80); }"
    "QtPylosMenuButton, QtPylosMenuButton:hover { background: transparent; font: bold 36px " + courier + "; }"
    "QTextBrowser { background: rgb(64, 64, 64); border: none; color: white; font: 16px sans-serif; }"
  );
  create_menu_page();
  create_board_page();
  create_winner_page();
  create_instructions_page();
  create_about_page();
  resize(522, 586);
  show_menu();
}

void QtPylosWindow::add_menu_button(QWidget * const page)
{
  QPushButton * const button{create_button("&Menu", page)};
  connect(button, &QPushButton::clicked, this, &QtPylosWindow::show_menu);
}

void QtPylosWindow::create_about_page()
{
  m_about_page = create_page();
  create_label("Pylos", "title", m_about_page);
  create_label(
    "<p><b>Pylos " + get_version() + "</b></p>"
    "<p>(C) 2010-2026 Richèl Bilderbeek</p>"
    "<p>https://richelbilderbeek.github.io/pylos</p>"
    "<p>License: GPL 3.0</p>"
    "<p><b>History</b></p>"
    "<p>2010-09-22: version 1.0: initial release version<br/>"
    "2012-05-28: version 2.0: improved version<br/>"
    "2014-01-30: version 2.1: improved self-tests<br/>"
    "2026-12-30: version 3.0: shows how many marbles are left</p>", "text", m_about_page);
  add_menu_button(m_about_page);
}

void QtPylosWindow::create_board_page()
{
  m_board_page = create_page();
  m_status = create_label("", "status", m_board_page);
  m_board = create_widget<QtPylosBoard>(m_board_page);
  m_board_page->layout()->addWidget(m_board);
  m_board->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  m_button_remove = create_button("&Remove", m_board_page);
  connect(m_button_remove, &QPushButton::clicked, m_board, &QtPylosBoard::remove);
  connect(m_board, &QtPylosBoard::game_changed, this, &QtPylosWindow::show_status);
  connect(m_board, &QtPylosBoard::game_ended, this, &QtPylosWindow::show_winner);
}

void QtPylosWindow::create_instructions_page()
{
  m_instructions_page = create_page();
  QTextBrowser * const text{create_widget<QTextBrowser>(m_instructions_page)};
  text->setHtml(
    to_html("The goal of Pylos is to be the one to place the top marble...", "PylosGoal1.png")
    + to_html("...or to let the opponent run out of marbles. Each player has 15 marbles.", "PylosGoal2.png")
    + to_html("Every move, a player must either place a new marble at a stable position...", "PylosPlace.png")
    + to_html("...or move one of his/her own marbles to a stable position on a higher level. Click on the marble to select it.", "PylosMove.png")
    + to_html("If, on any layer, a 2x2 square of one's own marbles is formed...", "PylosSquare.png")
    + to_html("...or, in an advanced game only, a straight line is formed on one of the lowest two layers...", "PylosLine.png")
    + to_html("...a player must remove one of his/her marbles from a free position (that is: no other marbles rest on it)...", "PylosRemove1.png")
    + to_html("...or two of his/her marbles. Click on one or two marbles to select these. Then click 'Remove' or the right mouse button.", "PylosRemove2.png")
  );
  m_instructions_page->layout()->addWidget(text);
  add_menu_button(m_instructions_page);
}

void QtPylosWindow::create_menu_page()
{
  m_menu_page = create_page();
  create_label("Pylos", "title", m_menu_page);
  m_button_type = create_button("", m_menu_page);
  m_button_theme = create_button("", m_menu_page);
  const auto add_button = [this](const QString& text)
  {
    QtPylosMenuButton * const button{create_widget<QtPylosMenuButton>(text, m_menu_page)};
    m_menu_page->layout()->addWidget(button);
    return button;
  };
  QPushButton * const button_start{add_button("&Start")};
  QPushButton * const button_instructions{add_button("&Instructions")};
  QPushButton * const button_about{add_button("&About")};
  QPushButton * const button_quit{add_button("&Quit")};
  connect(m_button_type, &QPushButton::clicked, this, [this]() { m_is_advanced = !m_is_advanced; show_settings(); });
  connect(m_button_theme, &QPushButton::clicked, this, [this]() { m_is_red_blue = !m_is_red_blue; show_settings(); });
  connect(button_start, &QPushButton::clicked, this, &QtPylosWindow::start);
  connect(button_instructions, &QPushButton::clicked, this, [this]() { setCurrentWidget(m_instructions_page); });
  connect(button_about, &QPushButton::clicked, this, [this]() { setCurrentWidget(m_about_page); });
  connect(button_quit, &QPushButton::clicked, this, &QtPylosWindow::close);
#ifdef Q_OS_WASM
  // A web page cannot be quit
  button_quit->hide();
#endif
  show_settings();
}

QWidget * QtPylosWindow::create_page()
{
  QWidget * const page{create_widget<QWidget>(this)};
  page->setLayout(create_widget<QVBoxLayout>());
  addWidget(page);
  return page;
}

void QtPylosWindow::create_winner_page()
{
  m_winner_page = create_page();
  create_label("Victory!", "title", m_winner_page);
  m_winner_picture = create_label("", "picture", m_winner_page);
  QPushButton * const button_again{create_button("A&gain", m_winner_page)};
  connect(button_again, &QPushButton::clicked, this, &QtPylosWindow::start);
  add_menu_button(m_winner_page);
}

Theme QtPylosWindow::get_theme() const
{
  return m_is_red_blue ? get_red_blue() : get_black_white();
}

QString QtPylosWindow::get_version()
{
  return "3.0";
}

void QtPylosWindow::keyPressEvent(QKeyEvent * event)
{
  if (event->key() == Qt::Key_Escape) show_menu();
  else QStackedWidget::keyPressEvent(event);
}

void QtPylosWindow::show_menu()
{
  setCurrentWidget(m_menu_page);
}

void QtPylosWindow::show_settings()
{
  m_button_type->setText(m_is_advanced ? "Game type: advanced" : "Game type: basic");
  m_button_theme->setText(m_is_red_blue ? "Theme: red & blue" : "Theme: black & white");
  // Else, the ampersand is seen as a shortcut
  m_button_theme->setText(m_button_theme->text().replace("&", "&&"));
}

void QtPylosWindow::show_status()
{
  const PylosGame& game{m_board->get_game()};
  const QString first{m_is_red_blue ? "Red" : "White"};
  const QString second{m_is_red_blue ? "Blue" : "Black"};
  const QString player{game.get_current_player() == Marble::first ? first : second};
  const QString action{game.must_remove() ? " must remove 1 or 2 marbles" : " places or moves a marble"};
  const QString left{QString("Marbles left: %1 %2, %3 %4")
    .arg(first).arg(game.get_n_left(Marble::first)).arg(second).arg(game.get_n_left(Marble::second))};
  m_status->setText(player + action + "\n" + left);
  m_button_remove->setEnabled(m_board->can_remove());
}

void QtPylosWindow::show_winner()
{
  const Marble winner{m_board->get_game().get_winner()};
  m_winner_picture->setPixmap(draw_marble(200, get_theme()[winner == Marble::first ? 0 : 1]));
  setCurrentWidget(m_winner_page);
}

void QtPylosWindow::start()
{
  m_board->start(m_is_advanced ? GameType::advanced : GameType::basic, get_theme());
  setCurrentWidget(m_board_page);
}
