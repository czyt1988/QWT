/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include "../../common/qwt_example_window.h"

class QwtPlotRescaler;
class QLabel;

namespace QwtExamples
{
namespace Rescaler
{

class Plot;

class MainWindow : public QwtExampleWindow
{
    Q_OBJECT

  public:
    enum RescaleMode
    {
        KeepScales,
        Fixed,
        Expanding,
        Fitting
    };

    explicit MainWindow( QWidget* parent = nullptr );

  private Q_SLOTS:
    void setRescaleMode( int );
    void showRatio( double, double );

  private:
    QWidget* createPanel( QWidget* );
    Plot* createPlot( QWidget* );

    QwtPlotRescaler* m_rescaler;
    QLabel* m_rescaleInfo;

    Plot* m_plot;
};

}
}
