/*
  The Tron Collection, three simple tron games
  Copyright (C) 2008  Richel Bilderbeek

  This program is free software: you can redistribute it and/or modify
  it under the terms of the GNU General Public License as published by
  the Free Software Foundation, either version 3 of the License, or
  (at your option) any later version.

  This program is distributed in the hope that it will be useful,
  but WITHOUT ANY WARRANTY; without even the implied warranty of
  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
  GNU General Public License for more details.

  You should have received a copy of the GNU General Public License
  along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/
// From http://www.richelbilderbeek.nl
#include "qttroncollectionmenudialog.h"

#include <memory>

#include <QHBoxLayout>
#include <QLabel>
#include <QVBoxLayout>

#include "qttrongraphics.h"
#include "qttronmenudialog.h"

tron::QtTronCollectionMenuDialog::QtTronCollectionMenuDialog(QWidget * parent)
  : QtTronDialog(parent)
{
  setWindowTitle(QString::fromUtf8("The Tron Collection (C) 2008 Richèl Bilderbeek"));

  QLabel * const title = std::make_unique<QLabel>("The Tron Collection", this).release();
  title->setAlignment(Qt::AlignCenter);
  QFont f = title->font();
  f.setPointSize(40);
  title->setFont(f);

  QtClickableLabel * const classic = std::make_unique<QtClickableLabel>(this).release();
  classic->setPixmap(QPixmap(":/pics/classic_tron.png"));
  classic->setToolTip("Classic Tron");
  connect(classic, &QtClickableLabel::clicked, this, [this]()
  {
    std::make_unique<QtTronMenuDialog>(GameType::classic, this).release()->Open();
  });

  QtClickableLabel * const super = std::make_unique<QtClickableLabel>(this).release();
  super->setPixmap(QPixmap(":/pics/super_tron.png"));
  super->setToolTip("Super Tron");
  connect(super, &QtClickableLabel::clicked, this, [this]()
  {
    std::make_unique<QtTronMenuDialog>(GameType::super, this).release()->Open();
  });

  //Ultimate Tron was never made
  QLabel * const ultimate = std::make_unique<QLabel>(this).release();
  ultimate->setPixmap(QPixmap(":/pics/ultimate_tron.png"));
  ultimate->setToolTip("Ultimate Tron (not available)");

  QHBoxLayout * const games = std::make_unique<QHBoxLayout>().release();
  for (QLabel * const l : { static_cast<QLabel*>(classic), static_cast<QLabel*>(super), ultimate })
  {
    l->setAlignment(Qt::AlignCenter);
    games->addWidget(l);
  }

  QVBoxLayout * const layout = std::make_unique<QVBoxLayout>(this).release();
  layout->addWidget(title);
  layout->addLayout(games);
}
