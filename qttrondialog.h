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
#ifndef QTTRONDIALOG_H
#define QTTRONDIALOG_H

#include <QDialog>

namespace tron {

/// A dialog that is shown without starting a nested event loop
/// (as is done by QDialog::exec), as these do not work in the browser version
class QtTronDialog : public QDialog
{
  Q_OBJECT

public:
  explicit QtTronDialog(QWidget * parent = nullptr, const Qt::WindowFlags flags = Qt::WindowFlags())
    : QDialog(parent, flags)
  {
  #ifdef Q_OS_WASM
    //The web page is the window: no title bar
    setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);
  #endif
  }

  /// Show the dialog, which deletes itself when it is closed
  void Open()
  {
    setAttribute(Qt::WA_DeleteOnClose);
    open();
  }
};

} //~namespace tron

#endif // QTTRONDIALOG_H
