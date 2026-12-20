#include "qwt_simd_argminmax.h"

#include "qwt_simd_runtime.h"

#include <cfloat>
#include <cmath>

#if defined(QWT_SIMD_X86)
Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxSSE42(const double* data, int count);
Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxAVX2(const double* data, int count);
#endif

namespace
{

inline void qwtSimdConsiderCandidate(int index, double value,
                                     int& bestIndex, double& bestValue,
                                     bool findMaximum)
{
    if (index < 0 || !std::isfinite(value))
        return;

    const bool better = findMaximum ? (value > bestValue) : (value < bestValue);
    if (bestIndex < 0 || better
        || (value == bestValue && index < bestIndex)) {
        bestIndex = index;
        bestValue = value;
    }
}

QwtArgMinMaxResult qwtSimdArgMinMaxScalar(const double* data, int count)
{
    if (data == nullptr || count <= 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    int minIdx = -1, maxIdx = -1;
    double minVal = DBL_MAX, maxVal = -DBL_MAX;

    for (int i = 0; i < count; i++) {
        const double value = data[ i ];
        if (!std::isfinite(value))
            continue;

        qwtSimdConsiderCandidate(i, value, minIdx, minVal, false);
        qwtSimdConsiderCandidate(i, value, maxIdx, maxVal, true);
    }

    if (minIdx < 0 || maxIdx < 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

    return { minIdx, maxIdx, minVal, maxVal };
}

}  // namespace

QwtArgMinMaxResult qwtSimdArgMinMax(const double* data, int count)
{
    if (data == nullptr || count <= 0)
        return { -1, -1, DBL_MAX, -DBL_MAX };

#if defined(QWT_SIMD_X86)
    switch (QwtSimd::activeLevel()) {
    case QwtSimd::Avx2:
        return qwtSimdArgMinMaxAVX2(data, count);
    case QwtSimd::Sse42:
        return qwtSimdArgMinMaxSSE42(data, count);
    default:
        break;
    }
#endif

    return qwtSimdArgMinMaxScalar(data, count);
}
