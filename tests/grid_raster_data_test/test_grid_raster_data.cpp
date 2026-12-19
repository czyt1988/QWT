/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#include "test_grid_raster_data.h"

#include "qwt_grid_raster_data.h"

#include <QVector>

#include <cmath>
#include <memory>
#include <stdexcept>

namespace
{

std::unique_ptr< QwtGridRasterData > makeGrid()
{
    std::unique_ptr< QwtGridRasterData > grid(new QwtGridRasterData());
    const QVector< double > x { 0.0, 1.0, 2.0, 3.0 };
    const QVector< double > y { 0.0, 1.0, 2.0 };
    const QVector< QVector< double > > values {
        { 1.0, 2.0, 3.0, 4.0 },    // row y = 0
        { 5.0, 6.0, 7.0, 8.0 },    // row y = 1
        { 9.0, 10.0, 11.0, 12.0 }  // row y = 2
    };
    grid->setValue(x, y, values);
    return grid;
}

}  // namespace

void TestGridRasterData::rowMajorLayout()
{
    const std::unique_ptr< QwtGridRasterData > grid = makeGrid();

    QCOMPARE(grid->xSize(), 4);
    QCOMPARE(grid->ySize(), 3);
    QCOMPARE(grid->numColumns(), 4);
    QCOMPARE(grid->numRows(), 3);
    QCOMPARE(grid->valueSize().first, 3);
    QCOMPARE(grid->valueSize().second, 4);

    // data[row][column] -> (x, y)
    QCOMPARE(grid->atValue(0, 0), 1.0);
    QCOMPARE(grid->atValue(3, 0), 4.0);
    QCOMPARE(grid->atValue(0, 1), 5.0);
    QCOMPARE(grid->atValue(3, 2), 12.0);
    QCOMPARE(grid->atX(2), 2.0);
    QCOMPARE(grid->atY(1), 1.0);
}

void TestGridRasterData::resampling()
{
    std::unique_ptr< QwtGridRasterData > grid = makeGrid();

    grid->setResampleMode(QwtGridRasterData::NearestNeighbour);
    QCOMPARE(grid->value(0.0, 0.0), 1.0);
    QCOMPARE(grid->value(3.0, 2.0), 12.0);
    QCOMPARE(grid->value(1.1, 1.1), 6.0);

    grid->setResampleMode(QwtGridRasterData::BilinearInterpolation);
    QCOMPARE(grid->value(0.5, 0.0), 1.5);
    QCOMPARE(grid->value(0.5, 0.5), 3.5);
    QCOMPARE(grid->value(2.5, 2.0), 11.5);
    QCOMPARE(grid->value(3.0, 2.0), 12.0);

    // Bicubic is exact for a linear function; the border falls back to bilinear
    QwtGridRasterData bicubic;
    QVector< double > x { 0.0, 1.0, 2.0, 3.0, 4.0 };
    QVector< double > y { 0.0, 1.0, 2.0, 3.0, 4.0 };
    QVector< QVector< double > > values(5);
    for (int row = 0; row < 5; ++row) {
        values[ row].resize(5);
        for (int col = 0; col < 5; ++col) {
            values[ row ][ col ] = col + 10.0 * row;
        }
    }
    bicubic.setValue(x, y, values);
    bicubic.setResampleMode(QwtGridRasterData::BicubicInterpolation);
    QCOMPARE(bicubic.value(1.5, 1.5), 16.5);
    QCOMPARE(bicubic.value(2.25, 2.5), 27.25);
    QVERIFY(std::isfinite(bicubic.value(0.5, 0.5)));
    QVERIFY(std::isfinite(bicubic.value(3.5, 3.5)));
}

void TestGridRasterData::outOfRangeReturnsNaN()
{
    const std::unique_ptr< QwtGridRasterData > grid = makeGrid();

    QVERIFY(std::isnan(grid->value(-0.1, 0.0)));
    QVERIFY(std::isnan(grid->value(3.1, 0.0)));
    QVERIFY(std::isnan(grid->value(0.0, -0.1)));
    QVERIFY(std::isnan(grid->value(0.0, 2.1)));
}

void TestGridRasterData::unsortedAxesAreSortedWithValues()
{
    QwtGridRasterData grid;
    const QVector< double > x { 2.0, 0.0, 1.0 };
    const QVector< double > y { 1.0, 0.0 };
    // Values are f(x, y) = x + 10 * y in the original axis order
    const QVector< QVector< double > > values {
        { 12.0, 10.0, 11.0 },  // y = 1, x = 2, 0, 1
        { 2.0, 0.0, 1.0 }      // y = 0, x = 2, 0, 1
    };
    grid.setValue(x, y, values);

    QCOMPARE(grid.atX(0), 0.0);
    QCOMPARE(grid.atX(1), 1.0);
    QCOMPARE(grid.atX(2), 2.0);
    QCOMPARE(grid.atY(0), 0.0);
    QCOMPARE(grid.atY(1), 1.0);

    QCOMPARE(grid.atValue(0, 0), 0.0);
    QCOMPARE(grid.atValue(1, 0), 1.0);
    QCOMPARE(grid.atValue(2, 0), 2.0);
    QCOMPARE(grid.atValue(0, 1), 10.0);
    QCOMPARE(grid.atValue(2, 1), 12.0);
}

void TestGridRasterData::invalidInputRejected()
{
    QwtGridRasterData grid;

    bool threw = false;
    try {
        // An empty grid has no axes and no values
        grid.setValue(QVector< double >(), QVector< double >(), QVector< QVector< double > >());
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    QVERIFY(threw);

    threw = false;
    try {
        grid.setValue({ 0.0, 0.0, 1.0 }, { 0.0, 1.0 }, { { 1.0, 2.0, 3.0 }, { 4.0, 5.0, 6.0 } });
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    QVERIFY(threw);

    threw = false;
    try {
        // Two rows expected (y.size() == 2), only one provided
        grid.setValue({ 0.0, 1.0, 2.0 }, { 0.0, 1.0 }, { { 1.0, 2.0, 3.0 } });
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    QVERIFY(threw);

    threw = false;
    try {
        // Three columns expected, only two provided
        grid.setValue({ 0.0, 1.0, 2.0 }, { 0.0, 1.0 }, { { 1.0, 2.0 }, { 3.0, 4.0 } });
    } catch (const std::invalid_argument&) {
        threw = true;
    }
    QVERIFY(threw);
}

QTEST_APPLESS_MAIN(TestGridRasterData)
#include "test_grid_raster_data.moc"
