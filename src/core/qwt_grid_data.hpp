/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 2024   ChenZongYan <czy.t@163.com>
 *****************************************************************************/
#ifndef QWT_GRID_DATA_HPP
#define QWT_GRID_DATA_HPP

#include <vector>
#include <algorithm>
#include <limits>
#include <cmath>
#include <cassert>
#include <stdexcept>

#include "qwt_math.h"

/**
 * @class QwtGridData
 *
 * @brief A generic container class for storing 2D grid data and providing resampling methods.
 *
 * @details This template class encapsulates a 2D table with x-axis and y-axis data.
 * It supports three resampling methods: Nearest Neighbor, Bilinear Interpolation, and Bicubic Interpolation.
 * The container types for the axes and data are templated to allow flexibility.
 *
 * The value matrix uses the row-major layout used by QwtMatrixRasterData, Qwt3D,
 * NumPy and MATLAB:
 *
 *     value[row][column] == value at (xAxis[column], yAxis[row])
 *
 * The outer dimension stores rows (one per y value), the inner dimension stores
 * columns (one per x value). xAxis.size() is the number of columns and
 * yAxis.size() is the number of rows.
 *
 * | row\col | xAxis[0] | xAxis[1] | ... | xAxis[m] |
 * +---------+----------+----------+-----+----------+
 * | yAxis[n]|   ...    |   ...    | ... |   ...    |
 * | ...     |   ...    |   ...    | ... |   ...    |
 * | yAxis[1]|   ...    |   ...    | ... |   ...    |
 * | yAxis[0]|   ...    |   ...    | ... |   ...    |
 *
 * **Example Usage**:
 *
 * Example using `std::vector`:
 * @code
 * std::vector<double> xAxis = {0, 1, 2, 3};
 * std::vector<double> yAxis = {0, 1, 2};
 * std::vector<std::vector<double>> data = {
 *     {1, 2, 3, 4},     // row yAxis[0]
 *     {5, 6, 7, 8},     // row yAxis[1]
 *     {9, 10, 11, 12}   // row yAxis[2]
 * };
 *
 * // Create an instance with bilinear interpolation
 * QwtGridData<double> gridData(xAxis, yAxis, data, QwtGridData<double>::BilinearInterpolation);
 *
 * // Query the value at (1.5, 1.5)
 * double value = gridData(1.5, 1.5);
 * std::cout << "Value at (1.5, 1.5): " << value << std::endl;
 * @endcode
 *
 * Example using `QVector`:
 * @code
 * QVector<double> xAxis = {0, 1, 2, 3};
 * QVector<double> yAxis = {0, 1, 2};
 * QVector<QVector<double>> data = {
 *     {1, 2, 3, 4},
 *     {5, 6, 7, 8},
 *     {9, 10, 11, 12}
 * };
 *
 * // Create an instance with bicubic interpolation
 * using QwtQVectorGridData = QwtGridData< double, QVector< double >, QVector< double >, QVector< double >, QVector<
 * QVector< double > > >; QwtQVectorGridData gridData(xAxis, yAxis, data, QwtQVectorGridData::BicubicInterpolation);
 *
 * // Query the value at (1.5, 1.5)
 * double value = gridData(1.5, 1.5);
 * qDebug() << "Value at (1.5, 1.5):" << value;
 * @endcode
 *
 * @tparam T The type of the values stored in the grid.
 * @tparam XContainer The container type for the x-axis values (default: std::vector).
 * @tparam YContainer The container type for the y-axis values (default: same as XContainer).
 * @tparam DataColumn The container type for a single column in the data matrix (default: same as XContainer).
 * @tparam DataContainer The container type for the entire data matrix (default: same as XContainer).
 */
template< typename T,
          typename XContainer    = std::vector< T >,
          typename YContainer    = std::vector< T >,
          typename DataColumn    = std::vector< T >,
          typename DataContainer = std::vector< DataColumn > >
class QwtGridData
{
public:
    using value_type          = T;              ///< @brief Type of the stored values
    using x_container_type    = XContainer;     ///< @brief Type of the x-axis container
    using y_container_type    = YContainer;     ///< @brief Type of the y-axis container
    using data_column_type    = DataColumn;     ///< @brief Type of a single column in the data matrix
    using data_container_type = DataContainer;  ///< @brief Type of the data matrix
    using size_type           = typename DataColumn::size_type;
    /**
     * @brief Enumeration for resampling methods.
     *
     * Defines the available resampling methods:
     * - NearestNeighbour: Nearest neighbor interpolation.
     * - BilinearInterpolation: Bilinear interpolation.
     * - BicubicInterpolation: Hermite bicubic interpolation.
     */
    enum ResampleMode
    {
        NearestNeighbour,
        BilinearInterpolation,
        BicubicInterpolation
    };

    /**
     * @brief Default constructor.
     *
     * Initializes an empty QwtGridData object.
     */
    QwtGridData()
        : m_mode(NearestNeighbour), m_xMin(0.0), m_xMax(0.0), m_yMin(0.0), m_yMax(0.0), m_dataMin(0.0), m_dataMax(0.0)
    {
    }

    /**
     * @brief Constructor with initial data.
     *
     * Initializes the object with x-axis, y-axis, and data matrix.
     *
     * @param xAxis The x-axis values.
     * @param yAxis The y-axis values.
     * @param data The 2D data matrix.
     * @param mode The resampling mode to use.
     */
    QwtGridData(const x_container_type& xAxis,
                const y_container_type& yAxis,
                const data_container_type& data,
                ResampleMode mode = NearestNeighbour)
        : m_xAxis(xAxis), m_yAxis(yAxis), m_data(data), m_mode(mode)
    {
        validate();
        findValueRange();
        m_xMin = m_xAxis.front();
        m_xMax = m_xAxis.back();
        m_yMin = m_yAxis.front();
        m_yMax = m_yAxis.back();
    }

    /**
     * @brief Set new x-axis, y-axis, and data matrix.
     *
     * The data matrix is row-major: data[row][column] is the value at
     * (xAxis[column], yAxis[row]). data.size() must equal yAxis.size() and
     * data.at(row).size() must equal xAxis.size().
     *
     * If the axes are not sorted in ascending order they are sorted together
     * with the value matrix, so row/column i always belongs to axis[i].
     *
     * @param xAxis The x-axis values (one per column).
     * @param yAxis The y-axis values (one per row).
     * @param data The 2D data matrix, indexed as data[row][column].
     */
    void setValue(const x_container_type& xAxis, const y_container_type& yAxis, const data_container_type& data)
    {
        m_xAxis = xAxis;
        m_yAxis = yAxis;
        m_data  = data;
        validate();
        findValueRange();
        m_xMin = m_xAxis.front();
        m_xMax = m_xAxis.back();
        m_yMin = m_yAxis.front();
        m_yMax = m_yAxis.back();
    }

    /**
     * @brief Operator to query value at (x, y).
     *
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @return The interpolated or nearest value.
     */
    T operator()(T x, T y) const
    {
        return value(x, y);
    }

    /**
     * @brief operator []
     *
     * Queries value at the given (x, y) coordinates.
     *
     * @param xy,std::pair<x,y>
     * @return The interpolated or nearest value.
     */
    T operator[](const std::pair< T, T >& xy) const
    {
        return value(xy.first, xy.second);
    }
    /**
     * @brief Query value at (x, y).
     *
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @return The interpolated or nearest value.
     */
    T value(T x, T y) const
    {
        switch (m_mode) {
        case NearestNeighbour:
            return nearestNeighbour(x, y);
        case BilinearInterpolation:
            return bilinearInterpolation(x, y);
        case BicubicInterpolation:
            return bicubicInterpolation(x, y);
        default:
            throw std::runtime_error("Unknown resampling mode.");
        }
    }

    /**
     * @brief Set the resampling mode.
     *
     * @param mode The resampling mode to use.
     */
    void setResampleMode(ResampleMode mode)
    {
        m_mode = mode;
    }

    /**
     * @brief Get the current resampling mode.
     *
     * @return The current resampling mode.
     */
    ResampleMode resampleMode() const
    {
        return m_mode;
    }

    /**
     * @brief Size of x-axis
     * @return
     */
    size_type xSize() const
    {
        return m_xAxis.size();
    }

    /**
     * @brief Size of y-axis
     * @return
     */
    size_type ySize() const
    {
        return m_yAxis.size();
    }

    /**
     * @brief Number of rows in the value matrix (size of the y-axis)
     * @return Number of rows.
     */
    size_type rows() const
    {
        return m_yAxis.size();
    }

    /**
     * @brief Number of columns in the value matrix (size of the x-axis)
     * @return Number of columns.
     */
    size_type columns() const
    {
        return m_xAxis.size();
    }

    /**
     * @brief Size of the value matrix
     * @return Pair of (rows, columns).
     */
    std::pair< size_type, size_type > valueSize() const
    {
        return std::make_pair(rows(), columns());
    }

    /**
     * @brief Value at x-axis index
     * @param ix
     * @return
     */
    T atX(size_type ix) const
    {
        return m_xAxis.at(ix);
    }

    /**
     * @brief Value at y-axis index
     * @param ix
     * @return
     */
    T atY(size_type iy) const
    {
        return m_yAxis.at(iy);
    }

    /**
     * @brief Value at matrix index
     * @param ix Column (x-axis) index.
     * @param iy Row (y-axis) index.
     * @return Value at (xAxis[ix], yAxis[iy]).
     */
    T atValue(size_type ix, size_type iy) const
    {
        return m_data.at(iy).at(ix);
    }

    /**
     * @brief Get the x-axis values.
     *
     * @return The x-axis values.
     */
    const x_container_type& xAxis() const
    {
        return m_xAxis;
    }

    /**
     * @brief Get the y-axis values.
     *
     * @return The y-axis values.
     */
    const y_container_type& yAxis() const
    {
        return m_yAxis;
    }

    /**
     * @brief Get the data matrix.
     *
     * @return The data matrix.
     */
    const data_container_type& data() const
    {
        return m_data;
    }

    /**
     * @brief Check if the object is valid.
     *
     * @return True if valid, false otherwise.
     */
    bool valid() const
    {
        if (m_xAxis.empty() || m_yAxis.empty() || m_data.empty()) {
            return false;
        }
        if (m_yAxis.size() != m_data.size()) {
            return false;
        }
        for (const auto& row : m_data) {
            if (row.size() != m_xAxis.size()) {
                return false;
            }
        }
        if (!std::is_sorted(m_xAxis.begin(), m_xAxis.end())) {
            return false;
        }
        if (!std::is_sorted(m_yAxis.begin(), m_yAxis.end())) {
            return false;
        }
        return true;
    }

    /**
     * @brief Validate the data and normalize the axis order.
     *
     * The dimensions are checked first. If an axis is not in ascending order,
     * the axis and the value matrix are sorted together so that every value
     * keeps its associated x/y coordinate. Duplicate axis values are rejected
     * because they make interpolation ambiguous.
     */
    void validate()
    {
        if (m_xAxis.empty() || m_yAxis.empty() || m_data.empty()) {
            throw std::invalid_argument("Axes or data cannot be empty.");
        }
        if (m_data.size() != m_yAxis.size()) {
            throw std::invalid_argument("Number of rows in data must match y-axis size.");
        }
        for (const auto& row : m_data) {
            if (row.size() != m_xAxis.size()) {
                throw std::invalid_argument("Number of columns in data must match x-axis size.");
            }
        }
        const bool xSorted = std::is_sorted(m_xAxis.begin(), m_xAxis.end());
        const bool ySorted = std::is_sorted(m_yAxis.begin(), m_yAxis.end());
        if (!xSorted || !ySorted) {
            const size_type nx = m_xAxis.size();
            const size_type ny = m_yAxis.size();
            std::vector< size_type > xOrder(nx);
            std::vector< size_type > yOrder(ny);
            for (size_type i = 0; i < nx; ++i)
                xOrder[ i ] = i;
            for (size_type j = 0; j < ny; ++j)
                yOrder[ j ] = j;
            if (!xSorted) {
                std::stable_sort(xOrder.begin(), xOrder.end(), [ this ](size_type a, size_type b) {
                    return m_xAxis[ a ] < m_xAxis[ b ];
                });
            }
            if (!ySorted) {
                std::stable_sort(yOrder.begin(), yOrder.end(), [ this ](size_type a, size_type b) {
                    return m_yAxis[ a ] < m_yAxis[ b ];
                });
            }
            x_container_type newX;
            newX.resize(nx);
            for (size_type i = 0; i < nx; ++i)
                newX[ i ] = m_xAxis[ xOrder[ i ] ];
            y_container_type newY;
            newY.resize(ny);
            for (size_type j = 0; j < ny; ++j)
                newY[ j ] = m_yAxis[ yOrder[ j ] ];
            data_container_type newData;
            newData.resize(ny);
            for (size_type j = 0; j < ny; ++j) {
                newData[ j ].resize(nx);
                for (size_type i = 0; i < nx; ++i)
                    newData[ j ][ i ] = m_data[ yOrder[ j ] ][ xOrder[ i ] ];
            }
            m_xAxis = newX;
            m_yAxis = newY;
            m_data  = newData;
        }
        for (size_type i = 1; i < m_xAxis.size(); ++i) {
            if (!(m_xAxis[ i ] > m_xAxis[ i - 1 ])) {
                throw std::invalid_argument("x-axis values must be strictly increasing.");
            }
        }
        for (size_type j = 1; j < m_yAxis.size(); ++j) {
            if (!(m_yAxis[ j ] > m_yAxis[ j - 1 ])) {
                throw std::invalid_argument("y-axis values must be strictly increasing.");
            }
        }
    }

    T xMin() const
    {
        return m_xMin;
    }
    T xMax() const
    {
        return m_xMax;
    }
    T yMin() const
    {
        return m_yMin;
    }
    T yMax() const
    {
        return m_yMax;
    }
    T dataMin() const
    {
        return m_dataMin;
    }
    T dataMax() const
    {
        return m_dataMax;
    }

public:
    // static pulic function
    /**
     * @brief Find the closest index in a sorted array.
     *
     * @param arr The sorted array.
     * @param val The target value.
     * @return The index of the closest value.
     */
    template< typename Container >
    static size_type findClosestIndex(const Container& arr, T val)
    {
        auto it = std::lower_bound(arr.begin(), arr.end(), val);
        if (it == arr.begin())
            return 0;
        if (it == arr.end())
            return arr.size() - 1;
        size_type idx = std::distance(arr.begin(), it);
        return (std::abs(arr[ idx ] - val) < std::abs(arr[ idx - 1 ] - val)) ? idx : idx - 1;
    }

    /**
     * @brief Find the lower bound index in a sorted array.
     *
     * @param arr The sorted array.
     * @param val The target value.
     * @return The lower bound index.
     */
    template< typename Container >
    static size_type findLowerIndex(const Container& arr, T val)
    {
        auto it = std::lower_bound(arr.begin(), arr.end(), val);
        if (it == arr.begin())
            return 0;
        return std::distance(arr.begin(), it) - 1;
    }

    template< typename V >
    static const V& clamp(const V& value, const V& lo, const V& hi)
    {
        return (value < lo) ? lo : (hi < value) ? hi : value;
    }

protected:
    /**
     * @brief Get the minimum & maximum value in the data matrix.
     *
     *
     * @return std::pair<The minimum value, The maximum value> in the data matrix.*/
    void findValueRange()
    {
        m_dataMin = std::numeric_limits< T >::max();
        m_dataMax = std::numeric_limits< T >::lowest();
        bool found = false;
        for (const auto& column : m_data) {
            for (const auto& val : column) {
                if (qwt_is_nan_or_inf(val))
                    continue;
                m_dataMin = std::min(m_dataMin, val);
                m_dataMax = std::max(m_dataMax, val);
                found = true;
            }
        }
        if (!found) {
            m_dataMin = std::numeric_limits< T >::quiet_NaN();
            m_dataMax = std::numeric_limits< T >::quiet_NaN();
        }
    }

    /**
     * @brief Nearest neighbor interpolation.
     *
     *
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @return The nearest value.
     */
    T nearestNeighbour(T x, T y) const
    {
        size_type xIdx = findClosestIndex(m_xAxis, x);
        size_type yIdx = findClosestIndex(m_yAxis, y);
        return m_data[ yIdx ][ xIdx ];
    }

    /**
     * @brief Bilinear interpolation.
     *
     *
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @return The interpolated value.
     */
    T bilinearInterpolation(T x, T y) const
    {
        if (m_xAxis.size() < 2 || m_yAxis.size() < 2) {
            return nearestNeighbour(x, y);
        }
        size_type x0Idx = findLowerIndex(m_xAxis, x);
        size_type x1Idx = x0Idx + 1;
        size_type y0Idx = findLowerIndex(m_yAxis, y);
        size_type y1Idx = y0Idx + 1;

        T x0 = m_xAxis[ x0Idx ], x1 = m_xAxis[ x1Idx ];
        T y0 = m_yAxis[ y0Idx ], y1 = m_yAxis[ y1Idx ];

        T f00 = m_data[ y0Idx ][ x0Idx ];
        T f10 = m_data[ y0Idx ][ x1Idx ];
        T f01 = m_data[ y1Idx ][ x0Idx ];
        T f11 = m_data[ y1Idx ][ x1Idx ];

        T dx = (x - x0) / (x1 - x0);
        T dy = (y - y0) / (y1 - y0);

        return (1 - dx) * (1 - dy) * f00 + dx * (1 - dy) * f10 + (1 - dx) * dy * f01 + dx * dy * f11;
    }

    /**
     * @brief Perform bicubic interpolation.
     *
     * @details Returns the bicubically interpolated value at the specified (x, y) position.
     * This implementation uses the Hermite bicubic interpolation method.
     *
     * @param x The x-coordinate.
     * @param y The y-coordinate.
     * @return The bicubically interpolated value.
     */
    T bicubicInterpolation(T x, T y) const
    {
        const size_type nx = m_xAxis.size();
        const size_type ny = m_yAxis.size();
        if (nx < 3 || ny < 3) {
            return bilinearInterpolation(x, y);
        }

        // Find surrounding x indices
        auto xIt = std::lower_bound(m_xAxis.begin(), m_xAxis.end(), x);
        size_type x0, x1, x2, x3;
        T xWeight;

        if (xIt == m_xAxis.begin()) {
            x0      = 0;
            x1      = 0;
            x2      = 1;
            x3      = 2;
            xWeight = 0.0;
        } else if (xIt == m_xAxis.end()) {
            x0      = nx - 3;
            x1      = nx - 2;
            x2      = nx - 1;
            x3      = nx - 1;
            xWeight = 1.0;
        } else {
            const size_type ix = static_cast< size_type >(xIt - m_xAxis.begin());
            x2                 = ix;
            x1                 = ix - 1;
            x0                 = (x1 > 0) ? x1 - 1 : 0;
            x3                 = (x2 + 1 < nx) ? x2 + 1 : nx - 1;
            xWeight = static_cast< T >(x - m_xAxis[ x1 ]) / (m_xAxis[ x2 ] - m_xAxis[ x1 ]);
        }

        // Find surrounding y indices
        auto yIt = std::lower_bound(m_yAxis.begin(), m_yAxis.end(), y);
        size_type y0, y1, y2, y3;
        T yWeight;

        if (yIt == m_yAxis.begin()) {
            y0      = 0;
            y1      = 0;
            y2      = 1;
            y3      = 2;
            yWeight = 0.0;
        } else if (yIt == m_yAxis.end()) {
            y0      = ny - 3;
            y1      = ny - 2;
            y2      = ny - 1;
            y3      = ny - 1;
            yWeight = 1.0;
        } else {
            const size_type iy = static_cast< size_type >(yIt - m_yAxis.begin());
            y2                 = iy;
            y1                 = iy - 1;
            y0                 = (y1 > 0) ? y1 - 1 : 0;
            y3                 = (y2 + 1 < ny) ? y2 + 1 : ny - 1;
            yWeight = static_cast< T >(y - m_yAxis[ y1 ]) / (m_yAxis[ y2 ] - m_yAxis[ y1 ]);
        }

        // The Hermite stencil needs four distinct neighbours in both
        // directions. At the borders the one-sided stencil is incomplete, so
        // fall back to bilinear interpolation instead of dividing by zero.
        if (x0 == x1 || x1 == x2 || x2 == x3 || y0 == y1 || y1 == y2 || y2 == y3) {
            return bilinearInterpolation(x, y);
        }

        // Hermite basis functions
        auto h00 = [](T t) { return (1 + 2 * t) * (1 - t) * (1 - t); };
        auto h10 = [](T t) { return t * (1 - t) * (1 - t); };
        auto h01 = [](T t) { return t * t * (3 - 2 * t); };
        auto h11 = [](T t) { return t * t * (t - 1); };

        // Interpolate in x direction for each y position
        T values[ 4 ][ 4 ];
        for (int i = 0; i < 4; ++i) {
            // Get the four x values for the current y row
            const size_type row = y0 + static_cast< size_type >(i);
            T v[ 4 ];
            v[ 0 ] = m_data[ row ][ x0 ];
            v[ 1 ] = m_data[ row ][ x1 ];
            v[ 2 ] = m_data[ row ][ x2 ];
            v[ 3 ] = m_data[ row ][ x3 ];

            // Interpolate in x direction
            values[ 0 ][ i ] = h00(xWeight) * v[ 1 ]
                               + h10(xWeight) * (m_xAxis[ x2 ] - m_xAxis[ x1 ])
                                     * ((v[ 2 ] - v[ 1 ]) / (m_xAxis[ x2 ] - m_xAxis[ x1 ])
                                        + (v[ 2 ] - v[ 1 ] - (v[ 1 ] - v[ 0 ]) / (m_xAxis[ x1 ] - m_xAxis[ x0 ]))
                                              / (m_xAxis[ x2 ] - m_xAxis[ x0 ]) * (m_xAxis[ x2 ] - m_xAxis[ x1 ]))
                               + h01(xWeight) * v[ 2 ]
                               + h11(xWeight) * (m_xAxis[ x2 ] - m_xAxis[ x1 ])
                                     * ((v[ 2 ] - v[ 1 ]) / (m_xAxis[ x2 ] - m_xAxis[ x1 ])
                                        + (v[ 3 ] - v[ 2 ] - (v[ 2 ] - v[ 1 ]) / (m_xAxis[ x2 ] - m_xAxis[ x1 ]))
                                              / (m_xAxis[ x3 ] - m_xAxis[ x1 ]) * (m_xAxis[ x2 ] - m_xAxis[ x1 ]));
        }

        // Interpolate in y direction
        T v[ 4 ];
        v[ 0 ] = values[ 0 ][ 0 ];
        v[ 1 ] = values[ 0 ][ 1 ];
        v[ 2 ] = values[ 0 ][ 2 ];
        v[ 3 ] = values[ 0 ][ 3 ];

        return h00(yWeight) * v[ 1 ]
               + h10(yWeight) * (m_yAxis[ y2 ] - m_yAxis[ y1 ])
                     * ((v[ 2 ] - v[ 1 ]) / (m_yAxis[ y2 ] - m_yAxis[ y1 ])
                        + (v[ 2 ] - v[ 1 ] - (v[ 1 ] - v[ 0 ]) / (m_yAxis[ y1 ] - m_yAxis[ y0 ]))
                              / (m_yAxis[ y2 ] - m_yAxis[ y0 ]) * (m_yAxis[ y2 ] - m_yAxis[ y1 ]))
               + h01(yWeight) * v[ 2 ]
               + h11(yWeight) * (m_yAxis[ y2 ] - m_yAxis[ y1 ])
                     * ((v[ 2 ] - v[ 1 ]) / (m_yAxis[ y2 ] - m_yAxis[ y1 ])
                        + (v[ 3 ] - v[ 2 ] - (v[ 2 ] - v[ 1 ]) / (m_yAxis[ y2 ] - m_yAxis[ y1 ]))
                              / (m_yAxis[ y3 ] - m_yAxis[ y1 ]) * (m_yAxis[ y2 ] - m_yAxis[ y1 ]));
    }

private:
    x_container_type m_xAxis;  ///< x-axis values
    y_container_type m_yAxis;  ///< y-axis values
    /**
     * @brief The 2D data matrix
     *
     * Row-major layout: m_data[row][column] stores the value at
     * (xAxis[column], yAxis[row]). The outer dimension has yAxis.size()
     * entries, each inner dimension has xAxis.size() entries.
     */
    data_container_type m_data;
    ResampleMode m_mode;                                     ///< @brief Current resampling mode
    T m_xMin, m_xMax, m_yMin, m_yMax, m_dataMin, m_dataMax;  ///< @brief Bounds of the grid
};

#endif  // QWT_GRID_DATA_HPP
