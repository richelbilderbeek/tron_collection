// The test of each requirement of The Tron Collection, see docs/requirements.md
#include <QtTest>

#include <algorithm>
#include <cmath>
#include <functional>
#include <set>

#include <QDir>
#include <QFile>
#include <QImage>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPointer>
#include <QPushButton>
#include <QRegularExpression>
#include <QSlider>

#include "qttronaboutdialog.h"
#include "qttronchartdialog.h"
#include "qttroncollectionmenudialog.h"
#include "qttrongamedialog.h"
#include "qttrongraphics.h"
#include "qttronmenudialog.h"
#include "qttronpresskeydialog.h"
#include "qttronselectcolordialog.h"
#include "trongame.h"

using namespace tron;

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
  const QStringList lines{read("tron_collection_test.cpp").split('\n')};
  for (int i = 0; i != lines.size(); ++i)
  {
    const auto match = documentation.match(lines[i]);
    if (match.hasMatch())
    {
      tests.insert({match.captured(1), "tron_collection_test.cpp#L" + QString::number(i + 1)});
    }
  }
  return tests;
}

const QRgb red{qRgb(255, 0, 0)};
const QRgb blue{qRgb(0, 0, 255)};
const std::vector<GameType> all_types{GameType::classic, GameType::super};

/// A player in the middle of a pixel, that moves up (0), right (1), down (2) or left (3)
Player create_player(const int x, const int y, const int direction, const QRgb color, const int key_left = Qt::Key_A, const int key_right = Qt::Key_D)
{
  Player p;
  p.x = x + 0.5;
  p.y = y + 0.5;
  p.direction = direction;
  p.angle = direction * std::acos(0.0);
  p.color = color;
  p.key_left = key_left;
  p.key_right = key_right;
  return p;
}

GameSettings create_settings(const GameType type, const bool is_donut = true, const bool is_harmless = false)
{
  GameSettings s;
  s.type = type;
  s.width = 10;
  s.height = 10;
  s.donut_shaped_world = is_donut;
  s.can_walk_through_own_color = is_harmless;
  s.n_angles = 4;
  return s;
}

int count_pixels(const QImage& image, const QRgb color)
{
  int n{0};
  for (int y = 0; y != image.height(); ++y)
  {
    for (int x = 0; x != image.width(); ++x) if (image.pixel(x, y) == color) ++n;
  }
  return n;
}

/// Get the visible child of a type, as closed dialogs are deleted later
template <class T> T * get_visible(const QWidget& parent)
{
  for (T * const child: parent.findChildren<T *>()) if (child->isVisible()) return child;
  return nullptr;
}

QPushButton * get_button(const QWidget& w, const QString& text)
{
  for (QPushButton * const button: w.findChildren<QPushButton *>())
  {
    if (button->text().remove('&') == text) return button;
  }
  qFatal("No button '%s'", qPrintable(text));
}

/// Get a clickable picture by its tool tip or index
void click_picture(QWidget& w, const int index)
{
  QTest::mouseClick(w.findChildren<QtClickableLabel *>()[index], Qt::LeftButton);
}

/// The keys of the players
const std::vector<Qt::Key> keys{Qt::Key_A, Qt::Key_D, Qt::Key_J, Qt::Key_L};

/// Press a key in the dialog that asks for it
bool press_key(QtTronMenuDialog& menu, const Qt::Key key)
{
  if (!QTest::qWaitFor([&]() { return get_visible<QtTronPressKeyDialog>(menu); })) return false;
  QTest::keyClick(get_visible<QtTronPressKeyDialog>(menu), key);
  return true;
}

/// Calibrate two players, where the second has another color
bool calibrate(QtTronMenuDialog& menu)
{
  get_button(menu, "Calibrate")->click();
  for (int i = 0; i != 2; ++i)
  {
    for (int j = 0; j != 2; ++j) if (!press_key(menu, keys[(i * 2) + j])) return false;
    if (!QTest::qWaitFor([&]() { return get_visible<QtTronSelectColorDialog>(menu); })) return false;
    QTest::keyClick(get_visible<QtTronSelectColorDialog>(menu), i == 0 ? Qt::Key_F1 : Qt::Key_1);
  }
  return QTest::qWaitFor([&]() { return get_button(menu, "Start")->isEnabled(); });
}

QString get_all_text(const QWidget& w)
{
  QString text;
  for (const QLabel * const label: w.findChildren<QLabel *>()) text += label->text() + "\n";
  return text;
}

} // namespace

class tron_collection_test : public QObject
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
      R"(^(https://github\.com/richelbilderbeek/tron_collection/(blob/main/tron_collection_test\.cpp#L\d+|issues/\d+)|(screenshots/)?\w+\.png)$)"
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

  /// Tests R2.1: The Tron Collection has two Tron games for 2 to 20 players on one keyboard
  void game_is_for_2_to_20_players()
  {
    QVERIFY(read("docs/README.md").contains("two Tron games\nfor 2 to 20 players on one keyboard"));
    for (const GameType type: all_types)
    {
      QtTronMenuDialog menu(type);
      QCOMPARE(menu.GetNumberOfPlayers(), 2);
      QCOMPARE(menu.GetSettings().type, type);
      menu.SetNumberOfPlayers(1);
      QCOMPARE(menu.GetNumberOfPlayers(), 2);
      menu.SetNumberOfPlayers(20);
      menu.SetNumberOfPlayers(21);
      QCOMPARE(menu.GetNumberOfPlayers(), 20);
    }
  }

  /// Tests R2.2: The goal is to have as many wins and as few losses as possible
  void goal_is_to_win_points()
  {
    QVERIFY(read("docs/README.md").contains("The goal is to have as many wins and as few losses as possible"));
    // Players win and lose points in both games, whatever the settings are
    for (const GameType type: all_types)
    {
      for (int i = 0; i != 4; ++i)
      {
        GameSettings settings{create_settings(type, i % 2 == 0, i / 2 == 0)};
        settings.n_angles = 7;
        std::vector<Player> players{create_player(0, 0, 0, red), create_player(0, 0, 0, blue, Qt::Key_J, Qt::Key_L)};
        PlacePlayers(settings, players);
        Game game(settings, players);
        for (int j = 0; j != 1000; ++j)
        {
          game.PressKey(keys[((j * j * 7) + (j / 5)) % 4]);
          game.Tick();
        }
        for (const Player& player: game.GetPlayers()) QVERIFY(player.n_wins > 0 && player.n_losses > 0);
      }
    }
  }

  /// Tests R2.3: Each player uses two keys: one to turn left, one to turn right
  void players_turn_with_two_keys()
  {
    for (const GameType type: all_types)
    {
      Game game(create_settings(type), {create_player(5, 5, 0, red), create_player(2, 2, 0, blue, Qt::Key_J, Qt::Key_L)});
      const double quarter{std::acos(0.0)};
      const auto is_moving_to = [&](const int player, const int direction)
      {
        const Player& p{game.GetPlayers()[player]};
        return p.direction == direction && std::abs(std::sin(p.angle) - std::sin(direction * quarter)) < 0.01 && std::abs(std::cos(p.angle) - std::cos(direction * quarter)) < 0.01;
      };
      game.PressKey(Qt::Key_A);
      QVERIFY(is_moving_to(0, 3) && is_moving_to(1, 0));
      game.PressKey(Qt::Key_D);
      game.PressKey(Qt::Key_D);
      QVERIFY(is_moving_to(0, 1) && is_moving_to(1, 0));
      game.PressKey(Qt::Key_L);
      QVERIFY(is_moving_to(0, 1) && is_moving_to(1, 1));
      game.PressKey(Qt::Key_X);
      QVERIFY(is_moving_to(0, 1) && is_moving_to(1, 1));
    }
  }

  /// Tests R3.1: In Classic Tron, the players move up, down, left or right
  void classic_tron_has_four_directions()
  {
    const std::vector<QPoint> steps{QPoint(0, -1), QPoint(1, 0), QPoint(0, 1), QPoint(-1, 0)};
    for (int direction = 0; direction != 4; ++direction)
    {
      Game game(create_settings(GameType::classic), {create_player(5, 5, direction, red)});
      game.Tick();
      QCOMPARE(game.GetPlayers()[0].x, 5.5 + steps[direction].x());
      QCOMPARE(game.GetPlayers()[0].y, 5.5 + steps[direction].y());
    }
  }

  /// Tests R3.2: In Super Tron, a full turn takes n steps, where n can be chosen from 4 to 50
  void super_tron_has_n_angles()
  {
    QtTronMenuDialog menu(GameType::super);
    QSlider * const slider{menu.findChildren<QSlider *>().last()};
    for (const int n: { 4, 7, 50 })
    {
      slider->setValue(n);
      QCOMPARE(menu.GetSettings().n_angles, n);
      Game game(menu.GetSettings(), {create_player(50, 50, 0, red)});
      for (int i = 1; i <= n; ++i)
      {
        game.PressKey(Qt::Key_D);
        QCOMPARE(std::cos(game.GetPlayers()[0].angle) > 0.9999, i == n);
      }
      // Up, again
      game.Tick();
      QVERIFY(std::abs(game.GetPlayers()[0].y - 49.5) < 0.01);
    }
    QCOMPARE(slider->minimum(), 4);
    QCOMPARE(slider->maximum(), 50);
    // Classic Tron has no such slider
    QCOMPARE(QtTronMenuDialog(GameType::classic).findChildren<QSlider *>().size(), 3);
  }

  /// Tests R3.3: The players start around the middle of the world, moving outwards
  void players_start_around_the_middle()
  {
    for (const GameType type: all_types)
    {
      GameSettings settings{create_settings(type)};
      settings.width = 300;
      settings.height = 100;
      for (int n = 2; n <= 20; ++n)
      {
        std::vector<Player> players(n);
        PlacePlayers(settings, players);
        for (const Player& p: players)
        {
          const double dx{p.x - 150.0};
          const double dy{p.y - 50.0};
          QVERIFY(std::abs(std::hypot(dx, dy) - 10.0) < 2.0);
          // Outwards
          const std::vector<double> distances{-dy, dx, dy, -dx};
          QVERIFY(distances[p.direction] > 5.0);
          QVERIFY((std::sin(p.angle) * dx) - (std::cos(p.angle) * dy) > 8.0);
        }
      }
    }
  }

  /// Tests R3.4: Each player leaves a trail in his/her color
  void players_leave_a_trail()
  {
    for (const GameType type: all_types)
    {
      Game game(create_settings(type), {create_player(1, 5, 1, red), create_player(8, 2, 2, blue)});
      for (int i = 0; i != 3; ++i) game.Tick();
      for (const int x: { 2, 3, 4 }) QCOMPARE(game.GetImage().pixel(x, 5), red);
      QCOMPARE(count_pixels(game.GetImage(), blue), 3);
      QCOMPARE(count_pixels(game.GetImage(), GetBlack()), 100 - 3 - count_pixels(game.GetImage(), red));
    }
  }

  /// Tests R3.5: A player that bumps into the trail of another player loses a point, the owner wins a point. That trail is wiped
  void bumping_into_another_trail()
  {
    for (const GameType type: all_types)
    {
      // Blue moves down, red moves right into the trail of blue
      Game game(create_settings(type), {create_player(6, 3, 2, blue), create_player(2, 5, 1, red, Qt::Key_J, Qt::Key_L)});
      for (int i = 0; i != 3; ++i) game.Tick();
      QCOMPARE(game.GetImage().pixel(6, 5), blue);
      QCOMPARE(game.GetPlayers()[1].n_losses, 0);
      game.Tick();
      QCOMPARE(game.GetPlayers()[1].n_losses, 1);
      QCOMPARE(game.GetPlayers()[1].n_wins, 0);
      QCOMPARE(game.GetPlayers()[0].n_losses, 0);
      QCOMPARE(game.GetPlayers()[0].n_wins, 1);
      // Only the new place of blue is left
      QCOMPARE(count_pixels(game.GetImage(), blue), 1);
      QCOMPARE(count_pixels(game.GetImage(), red), 4);
    }
  }

  /// Tests R3.6: A player that bumps into his/her own trail loses a point and that trail is wiped. One can choose to have own trails do no harm
  void bumping_into_own_trail()
  {
    for (const GameType type: all_types)
    {
      for (const bool is_harmless: { false, true })
      {
        Game game(create_settings(type, true, is_harmless), {create_player(1, 5, 1, red)});
        for (int i = 0; i != 5; ++i) game.Tick();
        for (int i = 0; i != 3; ++i)
        {
          QCOMPARE(game.GetPlayers()[0].n_losses, 0);
          game.PressKey(Qt::Key_D);
          game.Tick();
        }
        QCOMPARE(game.GetPlayers()[0].n_losses, is_harmless ? 0 : 1);
        QCOMPARE(game.GetPlayers()[0].n_wins, 0);
        QCOMPARE(count_pixels(game.GetImage(), red), is_harmless ? 7 : 1);
      }
    }
  }

  /// Tests R3.7: In a flat world, a player that bumps into the edge loses a point, the trail is wiped and the player turns back
  void flat_world_has_edges()
  {
    for (const GameType type: all_types)
    {
      for (int direction = 0; direction != 4; ++direction)
      {
        Game game(create_settings(type, false), {create_player(5, 5, direction, red)});
        while (game.GetPlayers()[0].n_losses == 0)
        {
          QVERIFY(count_pixels(game.GetImage(), red) < 6);
          game.Tick();
        }
        QCOMPARE(game.GetPlayers()[0].n_losses, 1);
        QCOMPARE(count_pixels(game.GetImage(), red), 1);
        // Back to the middle
        for (int i = 0; i != 2; ++i) game.Tick();
        QCOMPARE(game.GetPlayers()[0].n_losses, 1);
        QVERIFY(std::abs(game.GetPlayers()[0].x - 5.0) + std::abs(game.GetPlayers()[0].y - 5.0) < 4.0);
      }
    }
  }

  /// Tests R3.8: In a donut-shaped world, a player that leaves at one side comes back at the other side
  void donut_world_has_no_edges()
  {
    for (const GameType type: all_types)
    {
      for (int direction = 0; direction != 4; ++direction)
      {
        Game game(create_settings(type), {create_player(5, 5, direction, red)});
        for (int i = 0; i != 10; ++i) game.Tick();
        QCOMPARE(game.GetPlayers()[0].n_losses, 0);
        QVERIFY(std::abs(game.GetPlayers()[0].x - 5.5) < 0.01);
        QVERIFY(std::abs(game.GetPlayers()[0].y - 5.5) < 0.01);
        QCOMPARE(count_pixels(game.GetImage(), red), 10);
      }
    }
  }

  /// Tests R3.9: Players with the same color are a team: these win and lose points together
  void same_color_is_a_team()
  {
    Game game(create_settings(GameType::classic), {create_player(6, 3, 2, blue), create_player(2, 5, 1, red), create_player(0, 0, 2, blue), create_player(1, 9, 0, red)});
    for (int i = 0; i != 4; ++i) game.Tick();
    for (int i = 0; i != 4; ++i)
    {
      QCOMPARE(game.GetPlayers()[i].n_wins, i % 2 == 0 ? 1 : 0);
      QCOMPARE(game.GetPlayers()[i].n_losses, i % 2 == 0 ? 0 : 1);
    }
  }

  /// Tests R4.1: The game starts with a menu, in which one clicks on Classic Tron or Super Tron
  void game_starts_with_a_menu()
  {
    QtTronCollectionMenuDialog collection;
    collection.show();
    for (int i = 0; i != 2; ++i)
    {
      click_picture(collection, i);
      const auto menu = get_visible<QtTronMenuDialog>(collection);
      QVERIFY(menu);
      QCOMPARE(menu->GetSettings().type, all_types[i]);
      menu->close();
    }
    QStringList tips;
    for (const QLabel * const label: collection.findChildren<QLabel *>()) tips << label->toolTip();
    QVERIFY(tips.contains("Ultimate Tron (not available)"));
    QVERIFY(read("docs/history.md").contains("Ultimate Tron was never made"));
    QVERIFY(read("main.cpp").contains("QtTronCollectionMenuDialog w;"));
  }

  /// Tests R4.2: The menu of a game sets the number of players, the speed, and the width and height of the world
  void menu_has_settings()
  {
    QtTronMenuDialog menu(GameType::classic);
    menu.show();
    const auto sliders = menu.findChildren<QSlider *>();
    const auto set = [&](const int percentage) { for (QSlider * const slider: sliders) slider->setValue(percentage); };
    set(0);
    const GameSettings small{menu.GetSettings()};
    const int slow{menu.GetInterval()};
    QVERIFY(get_all_text(menu).contains("Slowest\n") && get_all_text(menu).contains("Smallest\n"));
    std::set<QString> texts;
    for (const int percentage: { 0, 20, 50, 80, 100 })
    {
      set(percentage);
      texts.insert(GetSpeedText(percentage / 100.0));
      texts.insert(GetSizeText(percentage / 100.0));
    }
    QCOMPARE(static_cast<int>(texts.size()), 10);
    QVERIFY(get_all_text(menu).contains("Fastest\n") && get_all_text(menu).contains("Largest\n"));
    QVERIFY(menu.GetInterval() < slow);
    QVERIFY(menu.GetSettings().width > small.width);
    QVERIFY(menu.GetSettings().height > small.height);
    // Minus and plus
    click_picture(menu, 1);
    QCOMPARE(menu.GetNumberOfPlayers(), 3);
    click_picture(menu, 0);
    QCOMPARE(menu.GetNumberOfPlayers(), 2);
  }

  /// Tests R4.3: The number of players can also be changed with + and -, the shape of the world with S and if the own color does harm with H
  void menu_uses_keys()
  {
    QtTronMenuDialog menu(GameType::classic);
    menu.show();
    QTest::keyClick(&menu, Qt::Key_Plus);
    QCOMPARE(menu.GetNumberOfPlayers(), 3);
    QTest::keyClick(&menu, Qt::Key_Minus);
    QCOMPARE(menu.GetNumberOfPlayers(), 2);
    for (const bool is_changed: { true, false })
    {
      QTest::keyClick(&menu, Qt::Key_S);
      QTest::keyClick(&menu, Qt::Key_H);
      QCOMPARE(menu.GetSettings().donut_shaped_world, !is_changed);
      QCOMPARE(menu.GetSettings().can_walk_through_own_color, is_changed);
    }
    // Or by clicking on the pictures
    for (const bool is_first: { true, false })
    {
      click_picture(menu, is_first ? 2 : 3);
      click_picture(menu, is_first ? 4 : 5);
      QCOMPARE(menu.IsDonutShapedWorld(), !is_first);
      QCOMPARE(menu.CanWalkThroughOwnColor(), is_first);
    }
    QTest::keyClick(&menu, Qt::Key_Escape);
    QVERIFY(!menu.isVisible());
  }

  /// Tests R4.4: 'Calibrate' asks each player for a key to turn left, a key to turn right and a color
  void calibrate_asks_keys_and_color()
  {
    QtTronMenuDialog menu(GameType::classic);
    menu.show();
    QVERIFY(calibrate(menu));
    get_button(menu, "Start")->click();
    const std::vector<Player> players{get_visible<QtTronGameDialog>(menu)->GetGame().GetPlayers()};
    QCOMPARE(static_cast<int>(players.size()), 2);
    for (int i = 0; i != 2; ++i)
    {
      QCOMPARE(players[i].key_left, static_cast<int>(keys[i * 2]));
      QCOMPARE(players[i].key_right, static_cast<int>(keys[(i * 2) + 1]));
      QCOMPARE(players[i].color, GetPlayerColor(i * 10));
    }
    // Any key can be used, also Tab and Escape. A key that is held from the previous question is not
    QtTronPressKeyDialog ask("Left or right?");
    ask.show();
    QCOMPARE(get_all_text(ask), QString("Left or right?\n"));
    QSignalSpy spy(&ask, &QtTronPressKeyDialog::KeyPressed);
    QKeyEvent repeat(QEvent::KeyPress, Qt::Key_A, Qt::NoModifier, "a", true);
    QCoreApplication::sendEvent(&ask, &repeat);
    QKeyEvent unknown(QEvent::KeyPress, Qt::Key_unknown, Qt::NoModifier);
    QCoreApplication::sendEvent(&ask, &unknown);
    ask.close();
    QVERIFY(ask.isVisible());
    QCOMPARE(spy.count(), 0);
    for (const Qt::Key key: { Qt::Key_Tab, Qt::Key_Escape })
    {
      ask.show();
      QTest::keyClick(&ask, key);
      QCOMPARE(spy.takeFirst()[0].toInt(), static_cast<int>(key));
      QVERIFY(!ask.isVisible());
    }
  }

  /// Tests R4.5: A player picks one of twenty colors, by pressing the key below it or by clicking on it
  void colors_can_be_picked()
  {
    std::set<QRgb> colors;
    for (int i = 0; i != GetNumberOfColors(); ++i)
    {
      colors.insert(GetPlayerColor(i));
      QVERIFY(GetPlayerColor(i) != GetBlack());
      QtTronSelectColorDialog by_mouse;
      by_mouse.show();
      QCOMPARE(by_mouse.grab().toImage().pixel(20 + (i * 40), 20), GetPlayerColor(i));
      QTest::mouseClick(&by_mouse, Qt::LeftButton, {}, QPoint(20 + (i * 40), 20));
      QCOMPARE(by_mouse.GetColorIndex(), i);
      QtTronSelectColorDialog by_key;
      by_key.show();
      const int key{i < 10 ? Qt::Key_F1 + i : (i == 19 ? static_cast<int>(Qt::Key_0) : Qt::Key_1 + i - 10)};
      QTest::keyClick(&by_key, static_cast<Qt::Key>(key));
      QCOMPARE(by_key.GetColorIndex(), i);
      QVERIFY(!by_key.isVisible());
    }
    QCOMPARE(static_cast<int>(colors.size()), 20);
    // A color must be picked, with a new key press
    QtTronSelectColorDialog d;
    d.show();
    QKeyEvent repeat(QEvent::KeyPress, Qt::Key_1, Qt::NoModifier, "1", true);
    QCoreApplication::sendEvent(&d, &repeat);
    for (const Qt::Key key: { Qt::Key_Escape, Qt::Key_A, Qt::Key_F11 }) QTest::keyClick(&d, key);
    d.close();
    QVERIFY(d.isVisible());
  }

  /// Tests R4.6: 'Start' starts the game. This needs a calibration for the current number of players
  void start_needs_calibration()
  {
    for (const GameType type: all_types)
    {
      QtTronMenuDialog menu(type);
      menu.show();
      QPushButton * const button{get_button(menu, "Start")};
      QVERIFY(!button->isEnabled());
      QVERIFY(calibrate(menu));
      menu.SetNumberOfPlayers(3);
      QVERIFY(!button->isEnabled());
      menu.SetNumberOfPlayers(2);
      QVERIFY(!button->isEnabled());
      QVERIFY(calibrate(menu));
      button->click();
      QCOMPARE(get_visible<QtTronGameDialog>(menu)->GetGame().GetSettings().type, type);
    }
  }

  /// Tests R4.7: The world is stretched over the window
  void world_is_stretched()
  {
    QtTronGameDialog d(create_settings(GameType::classic), {create_player(0, 0, 0, red)}, 10000);
    for (const QSize& size: { QSize(100, 100), QSize(400, 200) })
    {
      d.resize(size);
      // There is one tick at the start, so one of the 10 x 10 squares is red
      QCOMPARE(count_pixels(d.grab().toImage(), red), size.width() * size.height() / 100);
    }
  }

  /// Tests R4.8: Pressing Escape ends a game, except when a player uses that key
  void escape_ends_a_game()
  {
    for (const bool is_used: { false, true })
    {
      QWidget parent;
      QtTronGameDialog d(create_settings(GameType::classic), {create_player(0, 0, 0, red, Qt::Key_A, is_used ? Qt::Key_Escape : Qt::Key_D)}, 1, &parent);
      d.show();
      const int direction{d.GetGame().GetPlayers()[0].direction};
      QTest::keyClick(&d, Qt::Key_A);
      QTest::keyClick(&d, Qt::Key_X);
      QTest::keyClick(&d, Qt::Key_Tab);
      QCOMPARE(d.GetGame().GetPlayers()[0].direction, (direction + 3) % 4);
      QTest::keyClick(&d, Qt::Key_Escape);
      QCOMPARE(d.isVisible(), is_used);
      QCOMPARE(d.GetGame().GetPlayers()[0].direction, is_used ? direction : (direction + 3) % 4);
      d.close();
    }
  }

  /// Tests R4.9: After a game, a chart shows the losses and wins of each player. It can be closed after one second
  void chart_shows_losses_and_wins()
  {
    QWidget parent;
    QtTronGameDialog game(create_settings(GameType::classic), {create_player(0, 0, 0, red)}, 10000, &parent);
    game.show();
    game.close();
    QPointer<QtTronChartDialog> chart(get_visible<QtTronChartDialog>(parent));
    QVERIFY(chart);
    QTest::keyClick(chart, Qt::Key_Escape);
    QVERIFY(chart->isVisible());
    QVERIFY(!get_button(*chart, "Close")->isEnabled());
    QTRY_VERIFY(get_button(*chart, "Close")->isEnabled());
    QTest::keyClick(chart, Qt::Key_Escape);
    QVERIFY(!chart || !chart->isVisible());
    // The bars
    Player loser{create_player(0, 0, 0, red)};
    loser.n_losses = 4;
    loser.n_wins = 2;
    QtTronChartWidget widget({loser, create_player(0, 0, 0, blue)});
    widget.resize(600, 400);
    const QImage image{widget.grab().toImage()};
    const int n_red{count_pixels(image, red) - count_pixels(QtTronChartWidget({create_player(0, 0, 0, red), create_player(0, 0, 0, blue)}).grab().toImage(), red)};
    const int n_green{count_pixels(image, QColor(Qt::darkGreen).rgb())};
    QVERIFY(n_green > 1000);
    QVERIFY(n_red > 1.7 * n_green && n_red < 2.3 * n_green);
    // More wins than losses
    std::swap(loser.n_losses, loser.n_wins);
    QtTronChartWidget winner({loser});
    winner.resize(600, 400);
    QVERIFY(count_pixels(winner.grab().toImage(), QColor(Qt::darkGreen).rgb()) > count_pixels(winner.grab().toImage(), red));
  }

  /// Tests R4.10: 'About' shows when the game was made, its version and its license
  void about_shows_the_version()
  {
    for (const GameType type: all_types)
    {
      QtTronMenuDialog menu(type);
      menu.show();
      get_button(menu, "About")->click();
      const auto about = get_visible<QtTronAboutDialog>(menu);
      QVERIFY(about);
      const QString text{get_all_text(*about)};
      QVERIFY(text.contains(type == GameType::classic ? "January of 2008" : "on the 26th October"));
      QVERIFY(text.contains("Version " + GetVersion()));
      QVERIFY(text.contains("Licenced under GPL 3.0"));
      QVERIFY(about->findChild<QPlainTextEdit *>()->toPlainText().contains("GNU General Public License"));
    }
    QVERIFY(read("docs/screenshots.md").contains("## Version " + GetVersion() + "\n"));
  }

  /// Tests R5.1: The code is at <https://github.com/richelbilderbeek/tron_collection>
  void code_is_on_github()
  {
    QVERIFY(read("zensical.toml").contains("repo_url = \"https://github.com/richelbilderbeek/tron_collection\""));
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
    QVERIFY(read("TronCollection.pro").contains("lessThan(QT_MAJOR_VERSION, 6): error"));
  }

  /// Tests R5.4: The game is free software, with the GPL 3.0 license
  void license_is_gpl3()
  {
    QVERIFY(read("LICENSE").contains("GNU GENERAL PUBLIC LICENSE"));
    QVERIFY(read("LICENSE").contains("Version 3"));
  }

  /// Tests R5.5: The Tron Collection has a 100% code coverage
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
    QVERIFY(read("docs/README.md").contains("tron_collection_windows.zip"));
    QVERIFY(read(".github/workflows/build_game.yaml").contains("keep running without Qt being installed"));
  }

  /// Tests R6.3: The game can be played in a web browser
  void game_can_be_played_in_a_browser()
  {
    QVERIFY(read(".github/workflows/build_game.yaml").contains("build_wasm:"));
    QVERIFY(read("docs/play.md").contains("<iframe src=\"game/tron_collection.html\""));
  }

  /// Tests R6.4: The game can be played on itch.io
  void game_is_on_itch()
  {
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.itch.io/the-tron-collection"));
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
    QVERIFY(read("docs/README.md").contains("https://richelbilderbeek.github.io/tron_collection/tron_collection.deb"));
    QVERIFY(read("debian/control").contains("Package: tron-collection"));
    QVERIFY(read(".github/workflows/create_zensical_website.yaml").contains("name: tron_collection_debian"));
  }

  /// Tests R7.1: A CI script checks that the game builds and that its tests pass
  void ci_builds_and_tests()
  {
    QVERIFY(read(".github/workflows/check_build.yaml").contains("qmake6 TronCollection.pro"));
    QVERIFY(read(".github/workflows/check_build.yaml").contains("./tron_collection_test"));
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
    QVERIFY(read("zensical.toml").contains("\"stylesheets/tron_collection.css\""));
    const QString style{read("docs/stylesheets/tron_collection.css")};
    // The pictures of the menus
    for (const QString sprite: { "classic_tron.png", "super_tron.png", "world_donut.png" })
    {
      QVERIFY2(style.contains("../pics/" + sprite), qPrintable(sprite));
      QVERIFY2(read_bytes("docs/pics/" + sprite) == read_bytes("pics/" + sprite), qPrintable(sprite));
    }
    // The colors of the players
    for (const int i: { 0, 5, 10, 15 }) QVERIFY2(style.contains(QColor(GetPlayerColor(i)).name()), qPrintable(QColor(GetPlayerColor(i)).name()));
  }
};

QTEST_MAIN(tron_collection_test)
#include "tron_collection_test.moc"
