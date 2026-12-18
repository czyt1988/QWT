#include "test_plot_title_visibility.h"

// Qt
#include <QCoreApplication>
#include <QImage>
#include <QTest>

// Qwt
#include "qwt_figure.h"
#include "qwt_plot.h"
#include "qwt_plot_layout.h"
#include "qwt_plot_renderer.h"
#include "qwt_pyplot.h"
#include "qwt_text_label.h"

namespace
{
const QSize PLOT_SIZE(480, 320);

void finishLayout(QwtPlot* plot)
{
    plot->resize(PLOT_SIZE);
    QCoreApplication::processEvents();
    plot->updateLayout();
    QCoreApplication::processEvents();
}

void configurePlot(QwtPlot* plot, const QString& title)
{
    plot->setTitle(title);
    plot->setCanvasBackground(Qt::white);
    plot->setAxisScale(QwtAxis::XBottom, 0.0, 10.0);
    plot->setAxisScale(QwtAxis::YLeft, 0.0, 5.0);
    plot->updateAxes();
    finishLayout(plot);
}

QImage renderPlot(QwtPlot* plot)
{
    QImage image(640, 480, QImage::Format_ARGB32_Premultiplied);
    image.fill(Qt::white);

    QwtPlotRenderer renderer;
    renderer.renderTo(plot, image);
    return image;
}
}

void TestPlotTitleVisibility::testDefaultVisible()
{
    QwtPlot plot;
    QVERIFY(plot.isTitleVisible());

    configurePlot(&plot, QStringLiteral("Named plot"));

    QVERIFY(plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("Named plot"));
    QVERIFY(!plot.plotLayout()->titleRect().isEmpty());
    QVERIFY(plot.titleLabel()->isVisibleTo(&plot));
}

void TestPlotTitleVisibility::testHiddenTitleKeepsTextAndFreesLayoutSpace()
{
    QwtPlot plot;
    configurePlot(&plot, QStringLiteral("Plot name"));

    const QRectF visibleTitleRect  = plot.plotLayout()->titleRect();
    const QRectF visibleCanvasRect = plot.plotLayout()->canvasRect();
    const QSize visibleHint        = plot.minimumSizeHint();

    QwtPlot untitled;
    configurePlot(&untitled, QString());

    plot.setTitleVisible(false);
    finishLayout(&plot);

    QVERIFY(!plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("Plot name"));
    QVERIFY(!plot.titleLabel()->isVisibleTo(&plot));
    QVERIFY(plot.plotLayout()->titleRect().isEmpty());
    QVERIFY(plot.plotLayout()->canvasRect().top() < visibleCanvasRect.top());
    QVERIFY(plot.minimumSizeHint().height() < visibleHint.height());

    // A hidden title must lay out exactly like a plot without a title.
    QCOMPARE(plot.plotLayout()->canvasRect(), untitled.plotLayout()->canvasRect());
    QCOMPARE(plot.minimumSizeHint(), untitled.minimumSizeHint());

    plot.setTitleVisible(true);
    finishLayout(&plot);

    QVERIFY(plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("Plot name"));
    QVERIFY(plot.titleLabel()->isVisibleTo(&plot));
    QCOMPARE(plot.plotLayout()->titleRect(), visibleTitleRect);
    QCOMPARE(plot.plotLayout()->canvasRect(), visibleCanvasRect);
    QCOMPARE(plot.minimumSizeHint(), visibleHint);
}

void TestPlotTitleVisibility::testTitleChangeWhileHidden()
{
    QwtPlot plot;
    configurePlot(&plot, QStringLiteral("First name"));
    plot.setTitleVisible(false);
    finishLayout(&plot);

    plot.setTitle(QStringLiteral("Second name"));
    finishLayout(&plot);

    QVERIFY(!plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("Second name"));
    QVERIFY(!plot.titleLabel()->isVisibleTo(&plot));
    QVERIFY(plot.plotLayout()->titleRect().isEmpty());

    plot.setTitleVisible(true);
    finishLayout(&plot);

    QVERIFY(plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("Second name"));
    QVERIFY(plot.titleLabel()->isVisibleTo(&plot));
    QVERIFY(!plot.plotLayout()->titleRect().isEmpty());
}

void TestPlotTitleVisibility::testRendererOmitsHiddenTitle()
{
    QwtPlot named;
    configurePlot(&named, QStringLiteral("Hidden title"));

    QwtPlot untitled;
    configurePlot(&untitled, QString());

    named.setTitleVisible(false);
    finishLayout(&named);

    const QImage hiddenImage   = renderPlot(&named);
    const QImage untitledImage = renderPlot(&untitled);

    QVERIFY2(hiddenImage == untitledImage,
             "A hidden title must neither be painted nor reserve layout space in an exported plot");

    named.setTitleVisible(true);
    finishLayout(&named);

    const QImage visibleImage = renderPlot(&named);
    QVERIFY2(visibleImage != untitledImage, "A visible title must be painted in an exported plot");
}

void TestPlotTitleVisibility::testPyPlotWrapper()
{
    QwtPlot plot;
    QwtPyPlot pyPlot(&plot);

    pyPlot.setTitle(QStringLiteral("PyPlot name"));
    pyPlot.setTitleVisible(false);
    finishLayout(&plot);

    QVERIFY(!plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("PyPlot name"));
    QVERIFY(!plot.titleLabel()->isVisibleTo(&plot));

    pyPlot.setTitleVisible(true);
    finishLayout(&plot);

    QVERIFY(plot.isTitleVisible());
    QCOMPARE(plot.title().text(), QStringLiteral("PyPlot name"));
    QVERIFY(plot.titleLabel()->isVisibleTo(&plot));
}

void TestPlotTitleVisibility::testFigureAlignmentFollowsTitleVisibility()
{
    QwtFigure figure;
    figure.enableGrid(1, 2);

    QwtPlot* titled = new QwtPlot;
    configurePlot(titled, QStringLiteral("Visible title"));

    QwtPlot* hidden = new QwtPlot;
    configurePlot(hidden, QStringLiteral("Hidden title"));
    hidden->setTitleVisible(false);

    // No axes: the title is the only layout-relevant content, so the figure must
    // still be notified when its visibility changes.
    for (int axisPos = 0; axisPos < QwtAxis::AxisPositions; ++axisPos) {
        titled->setAxisVisible(axisPos, false);
        hidden->setAxisVisible(axisPos, false);
    }

    figure.addAxes(titled, 0, 0);
    figure.addAxes(hidden, 0, 1);
    figure.resize(800, 400);
    figure.show();
    figure.applyAllAxisAlignments(false);
    QTest::qWait(20);

    // The visible title of the first member sets the top inset of the whole row.
    QVERIFY(titled->plotLayout()->minCanvasInset(QwtAxis::XTop) > 0.0);
    QCOMPARE(hidden->plotLayout()->minCanvasInset(QwtAxis::XTop), titled->plotLayout()->minCanvasInset(QwtAxis::XTop));

    // Hiding the remaining title must release the shared top inset automatically.
    titled->setTitleVisible(false);
    QTRY_VERIFY_WITH_TIMEOUT(titled->plotLayout()->minCanvasInset(QwtAxis::XTop) == 0.0, 2000);

    QCOMPARE(hidden->plotLayout()->minCanvasInset(QwtAxis::XTop), 0.0);
    QVERIFY(hidden->plotLayout()->titleRect().isEmpty());

    // Restoring the title must raise the shared top inset of the row again.
    titled->setTitleVisible(true);
    QTRY_VERIFY_WITH_TIMEOUT(titled->plotLayout()->minCanvasInset(QwtAxis::XTop) > 0.0, 2000);
    QCOMPARE(hidden->plotLayout()->minCanvasInset(QwtAxis::XTop), titled->plotLayout()->minCanvasInset(QwtAxis::XTop));
    QVERIFY(!titled->plotLayout()->titleRect().isEmpty());
    QVERIFY(hidden->plotLayout()->titleRect().isEmpty());
}

QTEST_MAIN(TestPlotTitleVisibility)
