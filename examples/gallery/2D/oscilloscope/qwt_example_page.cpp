/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#include "MainWindow.h"
#include "SamplingThread.h"

#include "../../common/qwt_example_page.h"

#include <QHideEvent>
#include <QShowEvent>
#include <QVBoxLayout>

namespace QwtExamples
{
namespace Oscilloscope
{

class Page : public QWidget
{
  public:
    explicit Page( QWidget* parent = nullptr )
        : QWidget( parent )
        , m_window( new MainWindow( this ) )
        , m_samplingThread( new SamplingThread( this ) )
    {
        QVBoxLayout* layout = new QVBoxLayout( this );
        layout->setContentsMargins( 0, 0, 0, 0 );
        layout->addWidget( m_window );

        m_samplingThread->setFrequency( m_window->frequency() );
        m_samplingThread->setAmplitude( m_window->amplitude() );
        m_samplingThread->setInterval( m_window->signalInterval() );

        connect( m_window, &MainWindow::frequencyChanged,
            m_samplingThread, &SamplingThread::setFrequency );
        connect( m_window, &MainWindow::amplitudeChanged,
            m_samplingThread, &SamplingThread::setAmplitude );
        connect( m_window, &MainWindow::signalIntervalChanged,
            m_samplingThread, &SamplingThread::setInterval );

        setAutoFillBackground( true );
        setPalette( QPalette( Qt::darkGray ) );

        m_window->start();
    }

    ~Page() override
    {
        stopSampling();
    }

  protected:
    void showEvent( QShowEvent* event ) override
    {
        QWidget::showEvent( event );

        if ( !m_samplingThread->isRunning() )
            m_samplingThread->start();
    }

    void hideEvent( QHideEvent* event ) override
    {
        stopSampling();
        QWidget::hideEvent( event );
    }

  private:
    void stopSampling()
    {
        if ( m_samplingThread->isRunning() ) {
            m_samplingThread->stop();
            m_samplingThread->wait( 1000 );
        }
    }

    MainWindow* m_window;
    SamplingThread* m_samplingThread;
};

QWidget* createPage( QWidget* parent )
{
    Page* page = new Page( parent );
    page->resize( 800, 400 );
    return page;
}

}
}

QWT_EXAMPLE_PAGE(
    "2d/oscilloscope", "Oscilloscope", "Instruments & Controls",
    "examples/gallery/2D/oscilloscope/", QwtExampleFeature::Plot | QwtExampleFeature::Widgets,
    QwtExamples::Oscilloscope::createPage, nullptr, nullptr, true )
