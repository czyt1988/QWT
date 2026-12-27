/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include <QwtPlot>

class QwtInterval;

namespace QwtExamples
{
namespace Rescaler
{

class RectItem;

class Plot : public QwtPlot
{
    Q_OBJECT

public:
    Plot(QWidget* parent, const QwtInterval&);
    virtual void updateLayout() override;

    void setRectOfInterest(const QRectF&);

Q_SIGNALS:
    void resized(double xRatio, double yRatio);

private:
    RectItem* m_rectItem;
};

}
}
