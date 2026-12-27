/*****************************************************************************
 * Qwt Polar Examples - Copyright (C) 2008   Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "SettingsEditor.h"

#include <QCheckBox>
#include <QGroupBox>
#include <QLayout>

namespace QwtExamples
{
namespace Polardemo
{

SettingsEditor::SettingsEditor( QWidget* parent )
    : QFrame( parent )
{
    const int margin = 20;

    QGroupBox* axesBox = new QGroupBox( QObject::tr( "Axes" ), this );
    QVBoxLayout* axesBoxLayout = new QVBoxLayout( axesBox );
    axesBoxLayout->setContentsMargins( margin, margin, margin, margin );

    for ( int i = PlotSettings::AxisBegin;
        i <= PlotSettings::Logarithmic; i++ )
    {
        m_checkBox[i] = new QCheckBox( axesBox );
        axesBoxLayout->addWidget( m_checkBox[i] );
    }

    QGroupBox* gridBox = new QGroupBox( QObject::tr( "Grids" ), this );
    QVBoxLayout* gridBoxLayout = new QVBoxLayout( gridBox );
    gridBoxLayout->setContentsMargins( margin, margin, margin, margin );

    for ( int scaleId = 0; scaleId < QwtPolar::ScaleCount; scaleId++ )
    {
        int idx = PlotSettings::MajorGridBegin + scaleId;
        m_checkBox[idx] = new QCheckBox( gridBox );
        gridBoxLayout->addWidget( m_checkBox[idx] );

        idx = PlotSettings::MinorGridBegin + scaleId;
        m_checkBox[idx] = new QCheckBox( gridBox );
        gridBoxLayout->addWidget( m_checkBox[idx] );
    }
    gridBoxLayout->addStretch( 10 );

    QGroupBox* otherBox = new QGroupBox( QObject::tr( "Other" ), this );
    QVBoxLayout* otherBoxLayout = new QVBoxLayout( otherBox );
    otherBoxLayout->setContentsMargins( margin, margin, margin, margin );

    for ( int i = PlotSettings::Logarithmic + 1;
        i < PlotSettings::NumFlags; i++ )
    {
        m_checkBox[i] = new QCheckBox( otherBox );
        otherBoxLayout->addWidget( m_checkBox[i] );
    }
    otherBoxLayout->addStretch( 10 );

    QVBoxLayout* layout = new QVBoxLayout( this );
    layout->addWidget( axesBox );
    layout->addWidget( gridBox );
    layout->addWidget( otherBox );
    layout->addStretch( 10 );

    for ( int i = 0; i < PlotSettings::NumFlags; i++ )
    {
        m_checkBox[i]->setText( label( i ) );
        connect( m_checkBox[i], SIGNAL(clicked()), this, SLOT(edited()) );
    }
}

void SettingsEditor::showSettings( const PlotSettings& settings )
{
    blockSignals( true );
    for ( int i = 0; i < PlotSettings::NumFlags; i++ )
        m_checkBox[i]->setChecked( settings.flags[i] );

    blockSignals( false );
    updateEditor();
}

PlotSettings SettingsEditor::settings() const
{
    PlotSettings s;
    for ( int i = 0; i < PlotSettings::NumFlags; i++ )
        s.flags[i] = m_checkBox[i]->isChecked();
    return s;
}

void SettingsEditor::edited()
{
    updateEditor();
    Q_EMIT edited( settings() );
}

void SettingsEditor::updateEditor()
{
    for ( int scaleId = 0; scaleId < QwtPolar::ScaleCount; scaleId++ )
    {
        m_checkBox[PlotSettings::MinorGridBegin + scaleId]->setEnabled(
            m_checkBox[PlotSettings::MajorGridBegin + scaleId]->isChecked() );
    }
}

QString SettingsEditor::label( int flag ) const
{
    switch( flag )
    {
        case PlotSettings::MajorGridBegin + QwtPolar::ScaleAzimuth:
            return QObject::tr( "Azimuth" );

        case PlotSettings::MajorGridBegin + QwtPolar::ScaleRadius:
            return QObject::tr( "Radius" );

        case PlotSettings::MinorGridBegin + QwtPolar::ScaleAzimuth:
            return QObject::tr( "Azimuth Minor" );

        case PlotSettings::MinorGridBegin + QwtPolar::ScaleRadius:
            return QObject::tr( "Radius Minor" );

        case PlotSettings::AxisBegin + QwtPolar::AxisAzimuth:
            return QObject::tr( "Azimuth" );

        case PlotSettings::AxisBegin + QwtPolar::AxisLeft:
            return QObject::tr( "Left" );

        case PlotSettings::AxisBegin + QwtPolar::AxisRight:
            return QObject::tr( "Right" );

        case PlotSettings::AxisBegin + QwtPolar::AxisTop:
            return QObject::tr( "Top" );

        case PlotSettings::AxisBegin + QwtPolar::AxisBottom:
            return QObject::tr( "Bottom" );

        case PlotSettings::AutoScaling:
            return QObject::tr( "Auto Scaling" );

        case PlotSettings::Inverted:
            return QObject::tr( "Inverted" );

        case PlotSettings::Logarithmic:
            return QObject::tr( "Logarithmic" );

        case PlotSettings::Antialiasing:
            return QObject::tr( "Antialiasing" );

        case PlotSettings::CurveBegin + PlotSettings::Spiral:
            return QObject::tr( "Spiral Curve" );

        case PlotSettings::CurveBegin + PlotSettings::Rose:
            return QObject::tr( "Rose Curve" );
    }

    return QString();
}

#include "moc_SettingsEditor.cpp"

}
}

