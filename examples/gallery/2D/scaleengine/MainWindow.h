/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include "../../common/qwt_example_window.h"

namespace QwtExamples
{
namespace Scaleengine
{

class Plot;
class TransformPlot;

class MainWindow : public QwtExampleWindow
{
    Q_OBJECT

  public:
    explicit MainWindow( QWidget* parent = nullptr );

  private:
    Plot* m_plot;
    TransformPlot* m_transformPlot;
};

}
}
