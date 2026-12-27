/*****************************************************************************
 * Qwt Polar Examples - Copyright (C) 2008   Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include "../../common/qwt_example_window.h"

class QwtPolarCachePanner;
class QwtPolarMagnifier;

namespace QwtExamples
{
namespace Polardemo
{

class Plot;

class PlotBox : public QWidget
{
    Q_OBJECT

  public:
    PlotBox( QWidget* parent = nullptr );

  private Q_SLOTS:
    void enableZoomMode( bool on );
    void printDocument();
    void exportDocument();

  private:
    Plot* m_plot;
    QwtPolarCachePanner* m_panner;
    QwtPolarMagnifier* m_zoomer;
};

}
}

