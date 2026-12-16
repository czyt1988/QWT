/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2026   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#ifndef TEST_GRID_RASTER_DATA_H
#define TEST_GRID_RASTER_DATA_H

#include <QObject>
#include <QTest>
#include <QCoreApplication>

/**
 * @brief Tests for QwtGridRasterData
 * @details Covers the row-major matrix layout, resampling, axis sorting,
 *          dimension validation and the out-of-range behaviour.
 */
class TestGridRasterData : public QObject
{
    Q_OBJECT

private slots:
    /// v[row][column] = v[y][x], matching QwtMatrixRasterData and NumPy
    void rowMajorLayout();

    /// Nearest, bilinear and bicubic resampling
    void resampling();

    /// Values outside the axis intervals are NaN
    void outOfRangeReturnsNaN();

    /// Unsorted axes are reordered together with their values
    void unsortedAxesAreSortedWithValues();

    /// Duplicate and mismatched dimensions are rejected
    void invalidInputRejected();
};

#endif  // TEST_GRID_RASTER_DATA_H
