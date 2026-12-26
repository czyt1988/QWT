
/*** Start of inlined file: QWTAmalgamCoreHeaderGlue.h ***/
// Provides an extra indirection for the @remap in QWTAmalgamCore.cpp
#include "QwtCore.h"

/*** End of inlined file: QWTAmalgamCoreHeaderGlue.h ***/

#ifdef _MSC_VER
#pragma push_macro ("_CRT_SECURE_NO_WARNINGS")
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#pragma warning (push)
#pragma warning (disable: 4996) // deprecated POSIX names
#endif


/*** Start of inlined file: qwt_math.cpp ***/
#if QT_VERSION >= 0x050a00
#include <qrandom.h>
#endif

/**
 * @brief Normalize an angle to be in the range [0.0, 2π[
 * @param radians Angle in radians
 * @return Normalized angle in radians
 */
double qwtNormalizeRadians(double radians)
{
	double a = std::fmod(radians, 2.0 * M_PI);
	if (a < 0.0)
		a += 2.0 * M_PI;

	return a;
}

/**
 * @brief Normalize an angle to be in the range [0.0, 360.0[
 * @param degrees Angle in degrees
 * @return Normalized angle in degrees
 */
double qwtNormalizeDegrees(double degrees)
{
	double a = std::fmod(degrees, 360.0);
	if (a < 0.0)
		a += 360.0;

	return a;
}

/**
 * @brief Generate a random 32-bit number
 * @details Uses QRandomGenerator for Qt >= 5.10 and qRand() otherwise
 * @return A 32-bit random quantity
 */
quint32 qwtRand()
{
#if QT_VERSION >= 0x050a00
	return QRandomGenerator::global()->generate();
#else
	return static_cast< quint32 >(qrand());  // [0, RAND_MAX ]
#endif
}

/*** End of inlined file: qwt_math.cpp ***/


/*** Start of inlined file: qwt_simd_argminmax.cpp ***/

/*** Start of inlined file: qwt_simd_runtime.h ***/
#ifndef QWT_SIMD_RUNTIME_H
#define QWT_SIMD_RUNTIME_H

#include <cstdlib>

/*
  Internal SIMD runtime selection shared by the core and plot libraries.
  This header is not installed and is not part of the public API.

  QWT_SIMD_X86 is defined by the build system for x86/x86-64 targets. Without
  it only the scalar path is compiled; the header deliberately does not
  second-guess the build system, because the ISA kernel translation units
  depend on the same decision for their per-file compiler flags.
 */

#if defined(QWT_SIMD_X86)
#if defined(_MSC_VER)
#include <intrin.h>
#elif defined(__GNUC__) || defined(__clang__)
#include <cpuid.h>
#endif
#endif

namespace QwtSimd
{

/*!
  @brief Instruction set levels used by the internal dispatchers.
 */
enum Level
{
	Scalar = 0,
	Sse42  = 1,
	Avx2   = 2
};

/*!
  @brief Human readable name of a SIMD level.
 */
inline const char* levelName(Level level)
{
	switch (level) {
	case Sse42:
		return "sse42";
	case Avx2:
		return "avx2";
	default:
		return "scalar";
	}
}

#if defined(QWT_SIMD_X86)

inline unsigned long long readXcr0()
{
#if defined(_MSC_VER)
	return _xgetbv(0);
#elif defined(__GNUC__) || defined(__clang__)
	unsigned int eax = 0;
	unsigned int edx = 0;
	__asm__ __volatile__("xgetbv" : "=a"(eax), "=d"(edx) : "c"(0));
	return (static_cast< unsigned long long >(edx) << 32) | eax;
#else
	return 0;
#endif
}

inline bool cpuSupports(Level level, bool& avx2)
{
	unsigned int eax = 0, ebx = 0, ecx = 0, edx = 0;

#if defined(_MSC_VER)
	int regs[ 4 ] = { 0, 0, 0, 0 };
	__cpuid(regs, 0);
	const unsigned int maxLeaf = static_cast< unsigned int >(regs[ 0 ]);
	if (maxLeaf < 1)
		return false;

	__cpuid(regs, 1);
	eax = static_cast< unsigned int >(regs[ 0 ]);
	ebx = static_cast< unsigned int >(regs[ 1 ]);
	ecx = static_cast< unsigned int >(regs[ 2 ]);
	edx = static_cast< unsigned int >(regs[ 3 ]);
#else
	if (!__get_cpuid(0, &eax, &ebx, &ecx, &edx))
		return false;
	const unsigned int maxLeaf = eax;
	if (maxLeaf < 1 || !__get_cpuid(1, &eax, &ebx, &ecx, &edx))
		return false;
#endif

	const bool hasSse42 = (ecx & (1u << 20)) != 0;
	const bool hasOsxsave = (ecx & (1u << 27)) != 0;
	const bool hasAvx = (ecx & (1u << 28)) != 0;

	bool hasAvx2 = false;
	if (maxLeaf >= 7 && hasOsxsave && hasAvx) {
		const unsigned long long xcr0 = readXcr0();
		const bool osSavesYmm = (xcr0 & 0x6ull) == 0x6ull;

#if defined(_MSC_VER)
		__cpuidex(regs, 7, 0);
		ebx = static_cast< unsigned int >(regs[ 1 ]);
#else
		if (!__get_cpuid(7, &eax, &ebx, &ecx, &edx))
			ebx = 0;
#endif
		hasAvx2 = osSavesYmm && ((ebx & (1u << 5)) != 0);
	}

	avx2 = hasAvx2;
	if (level == Avx2)
		return hasAvx2;
	if (level == Sse42)
		return hasSse42;
	return true;
}

inline Level detectedHardwareLevel()
{
	bool avx2 = false;
	cpuSupports(Avx2, avx2);
	if (avx2)
		return Avx2;

	bool ignored = false;
	if (cpuSupports(Sse42, ignored))
		return Sse42;
	return Scalar;
}

#else

inline Level detectedHardwareLevel()
{
	return Scalar;
}

#endif

/*!
  @brief Hardware level selected before applying QWT_SIMD_LEVEL.
 */
inline Level hardwareLevel()
{
#if defined(QWT_SIMD_X86)
	static const Level level = detectedHardwareLevel();
	return level;
#else
	return Scalar;
#endif
}

inline int parseLevelText(const char* value)
{
	if (value == nullptr || value[ 0 ] == '\0')
		return -1;

	auto equalsIgnoreCase = [](const char* a, const char* b) {
		while (*a != '\0' && *b != '\0') {
			char ca = *a++;
			char cb = *b++;
			if (ca >= 'A' && ca <= 'Z')
				ca = static_cast< char >(ca - 'A' + 'a');
			if (cb >= 'A' && cb <= 'Z')
				cb = static_cast< char >(cb - 'A' + 'a');
			if (ca != cb)
				return false;
		}
		return *a == '\0' && *b == '\0';
	};

	if (equalsIgnoreCase(value, "scalar"))
		return Scalar;
	if (equalsIgnoreCase(value, "sse42"))
		return Sse42;
	if (equalsIgnoreCase(value, "avx2"))
		return Avx2;
	return -1;
}

inline int forcedLevelFromEnvironment()
{
#if defined(_MSC_VER)
	char* buffer = nullptr;
	size_t length = 0;
	if (_dupenv_s(&buffer, &length, "QWT_SIMD_LEVEL") != 0 || buffer == nullptr)
		return -1;
	const int result = parseLevelText(buffer);
	std::free(buffer);
	return result;
#else
	return parseLevelText(std::getenv("QWT_SIMD_LEVEL"));
#endif
}

/*!
  @brief Active SIMD level, clamped to the hardware capabilities.
  @details QWT_SIMD_LEVEL can force scalar, sse42 or avx2. The environment
		   variable is read once; unsupported requests fall back to the next
		   supported level. This is a diagnostics switch, not public API.
 */
inline Level activeLevel()
{
	static const Level level = []() -> Level {
		const Level hardware = hardwareLevel();
		const int forced = forcedLevelFromEnvironment();
		if (forced < 0)
			return hardware;

		const Level requested = static_cast< Level >(forced);
		return requested < hardware ? requested : hardware;
	}();
	return level;
}

inline const char* activeLevelName()
{
	return levelName(activeLevel());
}

}  // namespace QwtSimd

#endif  // QWT_SIMD_RUNTIME_H

/*** End of inlined file: qwt_simd_runtime.h ***/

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

/*** End of inlined file: qwt_simd_argminmax.cpp ***/


/*** Start of inlined file: qwt_simd_argminmax_sse42.cpp ***/
#include <cfloat>
#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

#if defined(_MSC_VER)
#define QWT_SIMD_SSE42_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define QWT_SIMD_SSE42_NOINLINE __attribute__((noinline))
#else
#define QWT_SIMD_SSE42_NOINLINE
#endif

namespace
{

inline void qwtSimdSseConsider(int index, double value,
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

}  // namespace

/*
  SSE4.2 argmin/argmax over a possibly unaligned double array.

  The body is compiled as a separate translation unit and called only after
  the runtime checked SSE4.2 support. Invalid lanes are masked out before
  updating values and indices, so NaN and infinity can never desynchronise
  the two tracks.
 */
QWT_SIMD_SSE42_NOINLINE Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxSSE42(const double* data, int count)
{
	if (data == nullptr || count <= 0)
		return { -1, -1, DBL_MAX, -DBL_MAX };

	const double positiveInfinity = std::numeric_limits< double >::infinity();
	const double negativeInfinity = -positiveInfinity;

	__m128d minVec    = _mm_set1_pd(positiveInfinity);
	__m128d maxVec    = _mm_set1_pd(negativeInfinity);
	__m128d minIdxVec = _mm_set1_pd(-1.0);
	__m128d maxIdxVec = _mm_set1_pd(-1.0);

	const __m128d dblMax   = _mm_set1_pd(DBL_MAX);
	const __m128d signMask = _mm_set1_pd(-0.0);

	int i = 0;
	for (; count - i >= 2; i += 2) {
		const __m128d values = _mm_loadu_pd(data + i);
		const __m128d absVal = _mm_andnot_pd(signMask, values);
		const __m128d finite = _mm_cmp_pd(absVal, dblMax, _CMP_LE_OQ);
		const __m128d curIdx = _mm_set_pd(static_cast< double >(i + 1),
										  static_cast< double >(i));

		const __m128d cmpMin = _mm_and_pd(finite, _mm_cmp_pd(values, minVec, _CMP_LT_OQ));
		minIdxVec            = _mm_blendv_pd(minIdxVec, curIdx, cmpMin);
		minVec               = _mm_blendv_pd(minVec, values, cmpMin);

		const __m128d cmpMax = _mm_and_pd(finite, _mm_cmp_pd(values, maxVec, _CMP_GT_OQ));
		maxIdxVec            = _mm_blendv_pd(maxIdxVec, curIdx, cmpMax);
		maxVec               = _mm_blendv_pd(maxVec, values, cmpMax);
	}

	double minArr[ 2 ], maxArr[ 2 ], minIdxArr[ 2 ], maxIdxArr[ 2 ];
	_mm_storeu_pd(minArr, minVec);
	_mm_storeu_pd(maxArr, maxVec);
	_mm_storeu_pd(minIdxArr, minIdxVec);
	_mm_storeu_pd(maxIdxArr, maxIdxVec);

	int bestMinIdx = -1, bestMaxIdx = -1;
	double bestMinVal = DBL_MAX, bestMaxVal = -DBL_MAX;

	for (int lane = 0; lane < 2; lane++) {
		qwtSimdSseConsider(static_cast< int >(minIdxArr[ lane ]), minArr[ lane ],
						   bestMinIdx, bestMinVal, false);
		qwtSimdSseConsider(static_cast< int >(maxIdxArr[ lane ]), maxArr[ lane ],
						   bestMaxIdx, bestMaxVal, true);
	}

	for (; i < count; i++) {
		const double value = data[ i ];
		qwtSimdSseConsider(i, value, bestMinIdx, bestMinVal, false);
		qwtSimdSseConsider(i, value, bestMaxIdx, bestMaxVal, true);
	}

	if (bestMinIdx < 0 || bestMaxIdx < 0)
		return { -1, -1, DBL_MAX, -DBL_MAX };

	return { bestMinIdx, bestMaxIdx, bestMinVal, bestMaxVal };
}

#endif  // QWT_SIMD_X86

/*** End of inlined file: qwt_simd_argminmax_sse42.cpp ***/


/*** Start of inlined file: qwt_simd_argminmax_avx2.cpp ***/
#include <cfloat>
#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

#if defined(_MSC_VER)
#define QWT_SIMD_AVX2_NOINLINE __declspec(noinline)
#elif defined(__GNUC__) || defined(__clang__)
#define QWT_SIMD_AVX2_NOINLINE __attribute__((noinline))
#else
#define QWT_SIMD_AVX2_NOINLINE
#endif

namespace
{

inline void qwtSimdAvx2Consider(int index, double value,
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

}  // namespace

/*
  AVX2 implementation of the argmin/argmax scan.

  This translation unit is compiled with AVX2 code generation. The
  dispatcher calls it only after the runtime checked AVX2 and OS YMM state
  support. noinline keeps the AVX2 instructions out of the baseline
  translation unit with link time code generation.

  Non-finite lanes are masked out before both the value and the index
  vectors are updated. Horizontal and tail reductions compare equal values
  by index, which makes all ISA paths agree with the scalar first-index rule.
 */
QWT_SIMD_AVX2_NOINLINE Q_DECL_HIDDEN QwtArgMinMaxResult qwtSimdArgMinMaxAVX2(const double* data, int count)
{
	if (data == nullptr || count <= 0)
		return { -1, -1, DBL_MAX, -DBL_MAX };

	const double positiveInfinity = std::numeric_limits< double >::infinity();
	const double negativeInfinity = -positiveInfinity;

	__m256d minVec    = _mm256_set1_pd(positiveInfinity);
	__m256d maxVec    = _mm256_set1_pd(negativeInfinity);
	__m256d minIdxVec = _mm256_set1_pd(-1.0);
	__m256d maxIdxVec = _mm256_set1_pd(-1.0);

	const __m256d dblMax   = _mm256_set1_pd(DBL_MAX);
	const __m256d signMask = _mm256_set1_pd(-0.0);

	int i = 0;
	for (; count - i >= 4; i += 4) {
		const __m256d values = _mm256_loadu_pd(data + i);
		const __m256d absVal = _mm256_andnot_pd(signMask, values);
		const __m256d finite = _mm256_cmp_pd(absVal, dblMax, _CMP_LE_OQ);
		const __m256d curIdx = _mm256_set_pd(static_cast< double >(i + 3),
											 static_cast< double >(i + 2),
											 static_cast< double >(i + 1),
											 static_cast< double >(i));

		const __m256d cmpMin = _mm256_and_pd(finite, _mm256_cmp_pd(values, minVec, _CMP_LT_OQ));
		minIdxVec            = _mm256_blendv_pd(minIdxVec, curIdx, cmpMin);
		minVec               = _mm256_blendv_pd(minVec, values, cmpMin);

		const __m256d cmpMax = _mm256_and_pd(finite, _mm256_cmp_pd(values, maxVec, _CMP_GT_OQ));
		maxIdxVec            = _mm256_blendv_pd(maxIdxVec, curIdx, cmpMax);
		maxVec               = _mm256_blendv_pd(maxVec, values, cmpMax);
	}

	double minArr[ 4 ], maxArr[ 4 ], minIdxArr[ 4 ], maxIdxArr[ 4 ];
	_mm256_storeu_pd(minArr, minVec);
	_mm256_storeu_pd(maxArr, maxVec);
	_mm256_storeu_pd(minIdxArr, minIdxVec);
	_mm256_storeu_pd(maxIdxArr, maxIdxVec);

	int bestMinIdx = -1, bestMaxIdx = -1;
	double bestMinVal = DBL_MAX, bestMaxVal = -DBL_MAX;

	for (int lane = 0; lane < 4; lane++) {
		qwtSimdAvx2Consider(static_cast< int >(minIdxArr[ lane ]), minArr[ lane ],
							bestMinIdx, bestMinVal, false);
		qwtSimdAvx2Consider(static_cast< int >(maxIdxArr[ lane ]), maxArr[ lane ],
							bestMaxIdx, bestMaxVal, true);
	}

	for (; i < count; i++) {
		const double value = data[ i ];
		qwtSimdAvx2Consider(i, value, bestMinIdx, bestMinVal, false);
		qwtSimdAvx2Consider(i, value, bestMaxIdx, bestMaxVal, true);
	}

	if (bestMinIdx < 0 || bestMaxIdx < 0)
		return { -1, -1, DBL_MAX, -DBL_MAX };

	return { bestMinIdx, bestMaxIdx, bestMinVal, bestMaxVal };
}

#endif  // QWT_SIMD_X86

/*** End of inlined file: qwt_simd_argminmax_avx2.cpp ***/


/*** Start of inlined file: qwt_simd_bounds.cpp ***/

/*** Start of inlined file: qwt_simd_bounds.h ***/
#ifndef QWT_SIMD_BOUNDS_H
#define QWT_SIMD_BOUNDS_H


/*** Start of inlined file: qwt_raw_point_data.h ***/
#ifndef QWT_RAW_POINT_DATA_H
#define QWT_RAW_POINT_DATA_H

#include <climits>
#include <cstddef>
#include <typeinfo>

/*
  Internal, non-owning view onto the contiguous storage of the concrete
  QwtSeriesData<QPointF> point containers.

  The view is valid only while the source series is alive and is not
  modified. It is deliberately not part of the installed public interface.
 */
struct QwtRawPointView
{
	enum Format
	{
		None,
		Aos,
		SoaDouble,
		SoaFloat,
		YOnlyDouble,
		YOnlyFloat
	};

	QwtRawPointView()
		: format(None)
		, points(nullptr)
		, xDouble(nullptr)
		, yDouble(nullptr)
		, xFloat(nullptr)
		, yFloat(nullptr)
		, size(0)
	{
	}

	bool isValid() const
	{
		return format != None;
	}

	bool hasX() const
	{
		return format == Aos || format == SoaDouble || format == SoaFloat;
	}

	bool isFloat() const
	{
		return format == SoaFloat || format == YOnlyFloat;
	}

	Format format;
	const QPointF* points;
	const double* xDouble;
	const double* yDouble;
	const float* xFloat;
	const float* yFloat;
	int size;

	// QwtArraySeriesData::samples() returns an implicitly shared copy. Keeping
	// it here retains the reference while the view is in use without copying
	// the point buffer.
	QVector< QPointF > retainedPoints;
};

inline bool qwtRawPointViewSizeIsValid(size_t size)
{
	return size <= static_cast< size_t >(INT_MAX);
}

// Convenience accessors for cold paths and scalar tails. Hot loops should
// switch on format once and stay inside a typed loop.
inline double qwtRawPointXAt(const QwtRawPointView& view, int index)
{
	switch (view.format) {
	case QwtRawPointView::Aos:
		return view.points[ index ].x();
	case QwtRawPointView::SoaDouble:
		return view.xDouble[ index ];
	case QwtRawPointView::SoaFloat:
		return static_cast< double >(view.xFloat[ index ]);
	default:
		return static_cast< double >(index);
	}
}

inline double qwtRawPointYAt(const QwtRawPointView& view, int index)
{
	switch (view.format) {
	case QwtRawPointView::Aos:
		return view.points[ index ].y();
	case QwtRawPointView::SoaDouble:
	case QwtRawPointView::YOnlyDouble:
		return view.yDouble[ index ];
	case QwtRawPointView::SoaFloat:
	case QwtRawPointView::YOnlyFloat:
		return static_cast< double >(view.yFloat[ index ]);
	default:
		return 0.0;
	}
}

/*!
  @brief Build a raw view for the concrete point data containers.
  @details Only exact dynamic types are accepted. A QwtPointSeriesData
  subclass that overrides sample()/size() must not be treated as an AoS
  array; the same applies to custom subclasses of the SoA containers.
 */
inline QwtRawPointView qwtRawPointView(const QwtSeriesData< QPointF >* series)
{
	QwtRawPointView view;
	if (series == nullptr)
		return view;

	const size_t sampleCount = series->size();
	if (!qwtRawPointViewSizeIsValid(sampleCount))
		return view;

	const std::type_info& type = typeid(*series);
	const int count = static_cast< int >(sampleCount);

	if (type == typeid(QwtPointArrayData< double >)) {
		const QwtPointArrayData< double >* data =
			static_cast< const QwtPointArrayData< double >* >(series);
		view.format  = QwtRawPointView::SoaDouble;
		view.xDouble = data->xData().constData();
		view.yDouble = data->yData().constData();
		view.size    = count;
	} else if (type == typeid(QwtPointArrayData< float >)) {
		const QwtPointArrayData< float >* data =
			static_cast< const QwtPointArrayData< float >* >(series);
		view.format = QwtRawPointView::SoaFloat;
		view.xFloat = data->xData().constData();
		view.yFloat = data->yData().constData();
		view.size   = count;
	} else if (type == typeid(QwtCPointerData< double >)) {
		const QwtCPointerData< double >* data =
			static_cast< const QwtCPointerData< double >* >(series);
		view.format  = QwtRawPointView::SoaDouble;
		view.xDouble = data->xData();
		view.yDouble = data->yData();
		view.size    = count;
	} else if (type == typeid(QwtCPointerData< float >)) {
		const QwtCPointerData< float >* data =
			static_cast< const QwtCPointerData< float >* >(series);
		view.format = QwtRawPointView::SoaFloat;
		view.xFloat = data->xData();
		view.yFloat = data->yData();
		view.size   = count;
	} else if (type == typeid(QwtValuePointData< double >)) {
		const QwtValuePointData< double >* data =
			static_cast< const QwtValuePointData< double >* >(series);
		view.format  = QwtRawPointView::YOnlyDouble;
		view.yDouble = data->yData().constData();
		view.size    = count;
	} else if (type == typeid(QwtValuePointData< float >)) {
		const QwtValuePointData< float >* data =
			static_cast< const QwtValuePointData< float >* >(series);
		view.format = QwtRawPointView::YOnlyFloat;
		view.yFloat = data->yData().constData();
		view.size   = count;
	} else if (type == typeid(QwtCPointerValueData< double >)) {
		const QwtCPointerValueData< double >* data =
			static_cast< const QwtCPointerValueData< double >* >(series);
		view.format  = QwtRawPointView::YOnlyDouble;
		view.yDouble = data->yData();
		view.size    = count;
	} else if (type == typeid(QwtCPointerValueData< float >)) {
		const QwtCPointerValueData< float >* data =
			static_cast< const QwtCPointerValueData< float >* >(series);
		view.format = QwtRawPointView::YOnlyFloat;
		view.yFloat = data->yData();
		view.size   = count;
	} else if (type == typeid(QwtPointSeriesData)) {
		const QwtArraySeriesData< QPointF >* data =
			static_cast< const QwtArraySeriesData< QPointF >* >(series);
		view.retainedPoints = data->samples();
		view.format         = QwtRawPointView::Aos;
		view.points         = view.retainedPoints.constData();
		view.size           = count;
	}

	return view;
}

#endif  // QWT_RAW_POINT_DATA_H

/*** End of inlined file: qwt_raw_point_data.h ***/

/*
  Internal scan result for the mathematical extrema of a raw point view.
  This header is not installed and is not part of the public API.
 */
struct QwtSimdBounds
{
	QwtSimdBounds()
		: valid(false)
		, minX(0.0)
		, maxX(0.0)
		, minY(0.0)
		, maxY(0.0)
	{
	}

	bool valid;
	double minX;
	double maxX;
	double minY;
	double maxY;
};

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsScalar(const QwtRawPointView& view);
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBounds(const QwtRawPointView& view);

#if defined(QWT_SIMD_X86)
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsSSE42(const QwtRawPointView& view);
Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsAVX2(const QwtRawPointView& view);
#endif

#endif  // QWT_SIMD_BOUNDS_H

/*** End of inlined file: qwt_simd_bounds.h ***/

#include <cmath>
#include <limits>

namespace
{

inline void qwtSimdBoundsUpdate(double x, double y,
								bool& valid, double& minX, double& maxX,
								double& minY, double& maxY)
{
	if (!std::isfinite(x) || !std::isfinite(y))
		return;

	if (!valid) {
		valid = true;
		minX = maxX = x;
		minY = maxY = y;
		return;
	}

	if (x < minX)
		minX = x;
	if (x > maxX)
		maxX = x;
	if (y < minY)
		minY = y;
	if (y > maxY)
		maxY = y;
}

}  // namespace

QwtSimdBounds qwtSimdPointBoundsScalar(const QwtRawPointView& view)
{
	QwtSimdBounds bounds;
	if (!view.isValid() || view.size <= 0)
		return bounds;

	bool valid = false;
	double minX = std::numeric_limits< double >::infinity();
	double maxX = -minX;
	double minY = minX;
	double maxY = -minX;

	const int count = view.size;

	switch (view.format) {
	case QwtRawPointView::Aos:
		for (int i = 0; i < count; i++) {
			const QPointF& p = view.points[ i ];
			qwtSimdBoundsUpdate(p.x(), p.y(), valid, minX, maxX, minY, maxY);
		}
		break;
	case QwtRawPointView::SoaDouble:
		for (int i = 0; i < count; i++) {
			qwtSimdBoundsUpdate(view.xDouble[ i ], view.yDouble[ i ],
								valid, minX, maxX, minY, maxY);
		}
		break;
	case QwtRawPointView::SoaFloat:
		for (int i = 0; i < count; i++) {
			qwtSimdBoundsUpdate(static_cast< double >(view.xFloat[ i ]),
								static_cast< double >(view.yFloat[ i ]),
								valid, minX, maxX, minY, maxY);
		}
		break;
	case QwtRawPointView::YOnlyDouble:
		for (int i = 0; i < count; i++) {
			qwtSimdBoundsUpdate(static_cast< double >(i), view.yDouble[ i ],
								valid, minX, maxX, minY, maxY);
		}
		break;
	case QwtRawPointView::YOnlyFloat:
		for (int i = 0; i < count; i++) {
			qwtSimdBoundsUpdate(static_cast< double >(i),
								static_cast< double >(view.yFloat[ i ]),
								valid, minX, maxX, minY, maxY);
		}
		break;
	default:
		break;
	}

	if (valid) {
		bounds.valid = true;
		bounds.minX = minX;
		bounds.maxX = maxX;
		bounds.minY = minY;
		bounds.maxY = maxY;
	}

	return bounds;
}

QwtSimdBounds qwtSimdPointBounds(const QwtRawPointView& view)
{
#if defined(QWT_SIMD_X86)
	switch (QwtSimd::activeLevel()) {
	case QwtSimd::Avx2:
		return qwtSimdPointBoundsAVX2(view);
	case QwtSimd::Sse42:
		return qwtSimdPointBoundsSSE42(view);
	default:
		break;
	}
#endif

	return qwtSimdPointBoundsScalar(view);
}

/*** End of inlined file: qwt_simd_bounds.cpp ***/


/*** Start of inlined file: qwt_simd_bounds_sse42.cpp ***/
#include <cfloat>
#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

namespace
{

struct QwtSseBoundsAccumulator
{
	QwtSseBoundsAccumulator()
		: minX(_mm_set1_pd(std::numeric_limits< double >::infinity()))
		, maxX(_mm_set1_pd(-std::numeric_limits< double >::infinity()))
		, minY(minX)
		, maxY(maxX)
		, anyValid(_mm_setzero_pd())
		, dblMax(_mm_set1_pd(DBL_MAX))
		, signMask(_mm_set1_pd(-0.0))
	{
	}

	inline __m128d finiteMask(__m128d values) const
	{
		return _mm_cmp_pd(_mm_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
	}

	inline void update(__m128d x, __m128d y)
	{
		const __m128d valid = _mm_and_pd(finiteMask(x), finiteMask(y));
		anyValid            = _mm_or_pd(anyValid, valid);

		minX = _mm_blendv_pd(minX, x, _mm_and_pd(valid, _mm_cmp_pd(x, minX, _CMP_LT_OQ)));
		maxX = _mm_blendv_pd(maxX, x, _mm_and_pd(valid, _mm_cmp_pd(x, maxX, _CMP_GT_OQ)));
		minY = _mm_blendv_pd(minY, y, _mm_and_pd(valid, _mm_cmp_pd(y, minY, _CMP_LT_OQ)));
		maxY = _mm_blendv_pd(maxY, y, _mm_and_pd(valid, _mm_cmp_pd(y, maxY, _CMP_GT_OQ)));
	}

	inline bool hasAnyValid() const
	{
		return _mm_movemask_pd(anyValid) != 0;
	}

	inline void merge(double& minXOut, double& maxXOut,
					  double& minYOut, double& maxYOut) const
	{
		double minXArr[ 2 ], maxXArr[ 2 ], minYArr[ 2 ], maxYArr[ 2 ];
		_mm_storeu_pd(minXArr, minX);
		_mm_storeu_pd(maxXArr, maxX);
		_mm_storeu_pd(minYArr, minY);
		_mm_storeu_pd(maxYArr, maxY);

		minXOut = minXArr[ 0 ];
		maxXOut = maxXArr[ 0 ];
		minYOut = minYArr[ 0 ];
		maxYOut = maxYArr[ 0 ];
		for (int lane = 1; lane < 2; lane++) {
			if (minXArr[ lane ] < minXOut)
				minXOut = minXArr[ lane ];
			if (maxXArr[ lane ] > maxXOut)
				maxXOut = maxXArr[ lane ];
			if (minYArr[ lane ] < minYOut)
				minYOut = minYArr[ lane ];
			if (maxYArr[ lane ] > maxYOut)
				maxYOut = maxYArr[ lane ];
		}
	}

	__m128d minX;
	__m128d maxX;
	__m128d minY;
	__m128d maxY;
	__m128d anyValid;
	const __m128d dblMax;
	const __m128d signMask;
};

inline void qwtSseBoundsFinishTail(const QwtRawPointView& view, int from,
								   bool& valid, double& minX, double& maxX,
								   double& minY, double& maxY)
{
	for (int i = from; i < view.size; i++) {
		const double x = qwtRawPointXAt(view, i);
		const double y = qwtRawPointYAt(view, i);
		if (!std::isfinite(x) || !std::isfinite(y))
			continue;

		if (!valid) {
			valid = true;
			minX = maxX = x;
			minY = maxY = y;
		} else {
			if (x < minX)
				minX = x;
			if (x > maxX)
				maxX = x;
			if (y < minY)
				minY = y;
			if (y > maxY)
				maxY = y;
		}
	}
}

inline void qwtSseBoundsFinish(const QwtSseBoundsAccumulator& accumulator, int nextIndex,
							   const QwtRawPointView& view, QwtSimdBounds& result)
{
	bool valid = false;
	double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;
	if (accumulator.hasAnyValid()) {
		valid = true;
		accumulator.merge(minX, maxX, minY, maxY);
	}
	qwtSseBoundsFinishTail(view, nextIndex, valid, minX, maxX, minY, maxY);

	if (valid) {
		result.valid = true;
		result.minX  = minX;
		result.maxX  = maxX;
		result.minY  = minY;
		result.maxY  = maxY;
	}
}

QwtSimdBounds qwtSimdBoundsSseAos(const QwtRawPointView& view)
{
	QwtSseBoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 2; i += 2) {
		const double* p = reinterpret_cast< const double* >(view.points + i);
		const __m128d a = _mm_loadu_pd(p);
		const __m128d b = _mm_loadu_pd(p + 2);
		const __m128d x = _mm_unpacklo_pd(a, b);
		const __m128d y = _mm_unpackhi_pd(a, b);
		accumulator.update(x, y);
	}

	QwtSimdBounds result;
	qwtSseBoundsFinish(accumulator, i, view, result);
	return result;
}

QwtSimdBounds qwtSimdBoundsSseSoaDouble(const QwtRawPointView& view)
{
	QwtSseBoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 2; i += 2) {
		const __m128d x = _mm_loadu_pd(view.xDouble + i);
		const __m128d y = _mm_loadu_pd(view.yDouble + i);
		accumulator.update(x, y);
	}

	QwtSimdBounds result;
	qwtSseBoundsFinish(accumulator, i, view, result);
	return result;
}

QwtSimdBounds qwtSimdBoundsSseSoaFloat(const QwtRawPointView& view)
{
	QwtSseBoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 2; i += 2) {
		const __m128 fx = _mm_castsi128_ps(
			_mm_loadl_epi64(reinterpret_cast< const __m128i* >(view.xFloat + i)));
		const __m128 fy = _mm_castsi128_ps(
			_mm_loadl_epi64(reinterpret_cast< const __m128i* >(view.yFloat + i)));
		accumulator.update(_mm_cvtps_pd(fx), _mm_cvtps_pd(fy));
	}

	QwtSimdBounds result;
	qwtSseBoundsFinish(accumulator, i, view, result);
	return result;
}

}  // namespace

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsSSE42(const QwtRawPointView& view)
{
	if (!view.isValid() || view.size <= 0)
		return QwtSimdBounds();

	switch (view.format) {
	case QwtRawPointView::Aos:
		return qwtSimdBoundsSseAos(view);
	case QwtRawPointView::SoaDouble:
		return qwtSimdBoundsSseSoaDouble(view);
	case QwtRawPointView::SoaFloat:
		return qwtSimdBoundsSseSoaFloat(view);
	default:
		return qwtSimdPointBoundsScalar(view);
	}
}

#endif  // QWT_SIMD_X86

/*** End of inlined file: qwt_simd_bounds_sse42.cpp ***/


/*** Start of inlined file: qwt_simd_bounds_avx2.cpp ***/
#include <cfloat>
#include <cmath>
#include <limits>

#if defined(QWT_SIMD_X86)

#if defined(_MSC_VER)
#include <intrin.h>
#else
#include <x86intrin.h>
#endif

namespace
{

struct QwtAvx2BoundsAccumulator
{
	QwtAvx2BoundsAccumulator()
		: minX(_mm256_set1_pd(std::numeric_limits< double >::infinity()))
		, maxX(_mm256_set1_pd(-std::numeric_limits< double >::infinity()))
		, minY(minX)
		, maxY(maxX)
		, anyValid(_mm256_setzero_pd())
		, dblMax(_mm256_set1_pd(DBL_MAX))
		, signMask(_mm256_set1_pd(-0.0))
	{
	}

	inline __m256d finiteMask(__m256d values) const
	{
		return _mm256_cmp_pd(_mm256_andnot_pd(signMask, values), dblMax, _CMP_LE_OQ);
	}

	inline void update(__m256d x, __m256d y)
	{
		const __m256d valid = _mm256_and_pd(finiteMask(x), finiteMask(y));
		anyValid            = _mm256_or_pd(anyValid, valid);

		minX = _mm256_blendv_pd(minX, x, _mm256_and_pd(valid, _mm256_cmp_pd(x, minX, _CMP_LT_OQ)));
		maxX = _mm256_blendv_pd(maxX, x, _mm256_and_pd(valid, _mm256_cmp_pd(x, maxX, _CMP_GT_OQ)));
		minY = _mm256_blendv_pd(minY, y, _mm256_and_pd(valid, _mm256_cmp_pd(y, minY, _CMP_LT_OQ)));
		maxY = _mm256_blendv_pd(maxY, y, _mm256_and_pd(valid, _mm256_cmp_pd(y, maxY, _CMP_GT_OQ)));
	}

	inline bool hasAnyValid() const
	{
		return _mm256_movemask_pd(anyValid) != 0;
	}

	inline void merge(double& minXOut, double& maxXOut,
					  double& minYOut, double& maxYOut) const
	{
		double minXArr[ 4 ], maxXArr[ 4 ], minYArr[ 4 ], maxYArr[ 4 ];
		_mm256_storeu_pd(minXArr, minX);
		_mm256_storeu_pd(maxXArr, maxX);
		_mm256_storeu_pd(minYArr, minY);
		_mm256_storeu_pd(maxYArr, maxY);

		minXOut = minXArr[ 0 ];
		maxXOut = maxXArr[ 0 ];
		minYOut = minYArr[ 0 ];
		maxYOut = maxYArr[ 0 ];
		for (int lane = 1; lane < 4; lane++) {
			if (minXArr[ lane ] < minXOut)
				minXOut = minXArr[ lane ];
			if (maxXArr[ lane ] > maxXOut)
				maxXOut = maxXArr[ lane ];
			if (minYArr[ lane ] < minYOut)
				minYOut = minYArr[ lane ];
			if (maxYArr[ lane ] > maxYOut)
				maxYOut = maxYArr[ lane ];
		}
	}

	__m256d minX;
	__m256d maxX;
	__m256d minY;
	__m256d maxY;
	__m256d anyValid;
	const __m256d dblMax;
	const __m256d signMask;
};

inline void qwtAvx2BoundsFinishTail(const QwtRawPointView& view, int from,
									bool& valid, double& minX, double& maxX,
									double& minY, double& maxY)
{
	for (int i = from; i < view.size; i++) {
		const double x = qwtRawPointXAt(view, i);
		const double y = qwtRawPointYAt(view, i);
		if (!std::isfinite(x) || !std::isfinite(y))
			continue;

		if (!valid) {
			valid = true;
			minX = maxX = x;
			minY = maxY = y;
		} else {
			if (x < minX)
				minX = x;
			if (x > maxX)
				maxX = x;
			if (y < minY)
				minY = y;
			if (y > maxY)
				maxY = y;
		}
	}
}

inline void qwtAvx2BoundsFinish(const QwtAvx2BoundsAccumulator& accumulator, int nextIndex,
								const QwtRawPointView& view, QwtSimdBounds& result)
{
	bool valid = false;
	double minX = 0.0, maxX = 0.0, minY = 0.0, maxY = 0.0;
	if (accumulator.hasAnyValid()) {
		valid = true;
		accumulator.merge(minX, maxX, minY, maxY);
	}
	qwtAvx2BoundsFinishTail(view, nextIndex, valid, minX, maxX, minY, maxY);

	if (valid) {
		result.valid = true;
		result.minX  = minX;
		result.maxX  = maxX;
		result.minY  = minY;
		result.maxY  = maxY;
	}
}

QwtSimdBounds qwtSimdBoundsAvx2Aos(const QwtRawPointView& view)
{
	QwtAvx2BoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 4; i += 4) {
		const double* p = reinterpret_cast< const double* >(view.points + i);
		const __m256d a = _mm256_loadu_pd(p);
		const __m256d b = _mm256_loadu_pd(p + 4);

		const __m256d unpackLo = _mm256_unpacklo_pd(a, b);
		const __m256d unpackHi = _mm256_unpackhi_pd(a, b);
		const __m256d x = _mm256_permute4x64_pd(unpackLo, 0xD8);
		const __m256d y = _mm256_permute4x64_pd(unpackHi, 0xD8);
		accumulator.update(x, y);
	}

	QwtSimdBounds result;
	qwtAvx2BoundsFinish(accumulator, i, view, result);
	return result;
}

QwtSimdBounds qwtSimdBoundsAvx2SoaDouble(const QwtRawPointView& view)
{
	QwtAvx2BoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 4; i += 4) {
		const __m256d x = _mm256_loadu_pd(view.xDouble + i);
		const __m256d y = _mm256_loadu_pd(view.yDouble + i);
		accumulator.update(x, y);
	}

	QwtSimdBounds result;
	qwtAvx2BoundsFinish(accumulator, i, view, result);
	return result;
}

QwtSimdBounds qwtSimdBoundsAvx2SoaFloat(const QwtRawPointView& view)
{
	QwtAvx2BoundsAccumulator accumulator;
	int i = 0;
	for (; view.size - i >= 4; i += 4) {
		const __m128 fx = _mm_loadu_ps(view.xFloat + i);
		const __m128 fy = _mm_loadu_ps(view.yFloat + i);
		accumulator.update(_mm256_cvtps_pd(fx), _mm256_cvtps_pd(fy));
	}

	QwtSimdBounds result;
	qwtAvx2BoundsFinish(accumulator, i, view, result);
	return result;
}

}  // namespace

Q_DECL_HIDDEN QwtSimdBounds qwtSimdPointBoundsAVX2(const QwtRawPointView& view)
{
	if (!view.isValid() || view.size <= 0)
		return QwtSimdBounds();

	switch (view.format) {
	case QwtRawPointView::Aos:
		return qwtSimdBoundsAvx2Aos(view);
	case QwtRawPointView::SoaDouble:
		return qwtSimdBoundsAvx2SoaDouble(view);
	case QwtRawPointView::SoaFloat:
		return qwtSimdBoundsAvx2SoaFloat(view);
	default:
		return qwtSimdPointBoundsScalar(view);
	}
}

#endif  // QWT_SIMD_X86

/*** End of inlined file: qwt_simd_bounds_avx2.cpp ***/


/*** Start of inlined file: qwt_box_statistics.cpp ***/
#include <algorithm>

QVector< double > QwtBoxStatisticsCalculator::sortData(const QVector< double >& data)
{
	QVector< double > sorted = data;
	std::sort(sorted.begin(), sorted.end());
	return sorted;
}

double QwtBoxStatisticsCalculator::quantile(const QVector< double >& sorted, double p)
{
	if (sorted.isEmpty())
		return 0.0;

	const int n        = sorted.size();
	const double index = p * (n - 1);
	const int lower    = static_cast< int >(std::floor(index));
	const int upper    = static_cast< int >(std::ceil(index));

	if (lower == upper)
		return sorted[ lower ];

	// Linear interpolation
	const double frac = index - lower;
	return sorted[ lower ] + frac * (sorted[ upper ] - sorted[ lower ]);
}

double QwtBoxStatisticsCalculator::median(const QVector< double >& sorted)
{
	return quantile(sorted, 0.5);
}

double QwtBoxStatisticsCalculator::iqr(const QVector< double >& sorted)
{
	return quantile(sorted, 0.75) - quantile(sorted, 0.25);
}

double QwtBoxStatisticsCalculator::mean(const QVector< double >& data)
{
	if (data.isEmpty())
		return 0.0;

	double sum = 0.0;
	int count = 0;
	for (int i = 0; i < data.size(); ++i) {
		if (!qwt_is_nan_or_inf(data[ i ])) {
			sum += data[ i ];
			++count;
		}
	}

	return count > 0 ? sum / count : qQNaN();
}

double QwtBoxStatisticsCalculator::standardDeviation(const QVector< double >& data)
{
	if (data.size() < 2)
		return 0.0;

	double sum = 0.0;
	int count = 0;
	for (int i = 0; i < data.size(); ++i) {
		if (!qwt_is_nan_or_inf(data[ i ])) {
			sum += data[ i ];
			++count;
		}
	}

	if (count < 2)
		return count == 0 ? qQNaN() : 0.0;

	const double m = sum / count;
	double sumSq   = 0.0;
	for (int i = 0; i < data.size(); ++i) {
		if (qwt_is_nan_or_inf(data[ i ]))
			continue;
		const double diff = data[ i ] - m;
		sumSq += diff * diff;
	}

	return std::sqrt(sumSq / (count - 1));
}

/**
 * @brief Compute boxplot statistics from sorted data
 * @details Calculates whisker bounds, quartiles, median, and outlier count
 *          using the specified whisker method.
 * @param[in] position The position value for the resulting sample
 * @param[in] sortedData Pre-sorted data vector
 * @param[in] method Whisker calculation method (default: Tukey)
 * @param[in] coefficient Whisker coefficient (default: 1.5)
 * @return QwtBoxSample containing computed statistics
 */
QwtBoxSample QwtBoxStatisticsCalculator::calculate(double position,
												   const QVector< double >& sortedData,
												   WhiskerMethod method,
												   double coefficient)
{
	if (sortedData.isEmpty())
		return QwtBoxSample(position);

	const double minVal = sortedData.first();
	const double maxVal = sortedData.last();
	const double med    = median(sortedData);
	const double q1     = quantile(sortedData, 0.25);
	const double q3     = quantile(sortedData, 0.75);

	double whiskerLower, whiskerUpper;

	switch (method) {
	case Tukey: {
		const double iqrVal = q3 - q1;
		whiskerLower        = qwtMaxF(minVal, q1 - coefficient * iqrVal);
		whiskerUpper        = qwtMinF(maxVal, q3 + coefficient * iqrVal);
		break;
	}
	case Percentile: {
		whiskerLower = quantile(sortedData, coefficient / 100.0);
		whiskerUpper = quantile(sortedData, 1.0 - coefficient / 100.0);
		break;
	}
	case MinMax: {
		whiskerLower = minVal;
		whiskerUpper = maxVal;
		break;
	}
	case StandardDeviation: {
		const double m  = mean(sortedData);
		const double sd = standardDeviation(sortedData);
		whiskerLower    = qwtMaxF(minVal, m - coefficient * sd);
		whiskerUpper    = qwtMinF(maxVal, m + coefficient * sd);
		break;
	}
	case StandardError: {
		const double m  = mean(sortedData);
		const double sd = standardDeviation(sortedData);
		const double se = sd / std::sqrt(static_cast< double >(sortedData.size()));
		whiskerLower    = qwtMaxF(minVal, m - coefficient * se);
		whiskerUpper    = qwtMinF(maxVal, m + coefficient * se);
		break;
	}
	default: {
		whiskerLower = minVal;
		whiskerUpper = maxVal;
		break;
	}
	}

	QwtBoxSample sample(position, whiskerLower, q1, med, q3, whiskerUpper);
	sample.mean = mean(sortedData);

	// Count outliers
	int outlierCount = 0;
	for (int i = 0; i < sortedData.size(); ++i) {
		if (qwt_is_nan_or_inf(sortedData[ i ]))
			continue;
		if (sortedData[ i ] < whiskerLower || sortedData[ i ] > whiskerUpper)
			outlierCount++;
	}
	sample.outlierCount = outlierCount;

	return sample;
}

/**
 * @brief Compute boxplot statistics from unsorted raw data
 * @details Sorts the data internally and then calculates statistics.
 * @param[in] position The position value for the resulting sample
 * @param[in] rawData Unsorted raw data vector
 * @param[in] method Whisker calculation method (default: Tukey)
 * @param[in] coefficient Whisker coefficient (default: 1.5)
 * @return QwtBoxSample containing computed statistics
 */
QwtBoxSample QwtBoxStatisticsCalculator::calculateFromRaw(double position,
														  const QVector< double >& rawData,
														  WhiskerMethod method,
														  double coefficient)
{
	QVector< double > filtered;
	filtered.reserve(rawData.size());
	for (int i = 0; i < rawData.size(); ++i) {
		if (!qwt_is_nan_or_inf(rawData[ i ]))
			filtered.append(rawData[ i ]);
	}

	QVector< double > sorted = sortData(filtered);
	return calculate(position, sorted, method, coefficient);
}

/**
 * @brief Extract outlier values from sorted data based on box sample
 * @details Identifies all values outside the whisker bounds as outliers.
 * @param[in] sample The box sample containing whisker bounds
 * @param[in] sortedData Pre-sorted data vector
 * @return Vector of outlier values
 */
QVector< double > QwtBoxStatisticsCalculator::extractOutliers(const QwtBoxSample& sample, const QVector< double >& sortedData)
{
	QVector< double > outliers;

	for (int i = 0; i < sortedData.size(); ++i) {
		const double val = sortedData[ i ];
		if (qwt_is_nan_or_inf(val))
			continue;
		if (val < sample.whiskerLower || val > sample.whiskerUpper)
			outliers.append(val);
	}

	return outliers;
}

/**
 * @brief Compute full boxplot statistics including outliers
 * @details Calculates both the box sample and extracts outlier values in one call.
 * @param[in] position The position value for the resulting samples
 * @param[in] rawData Unsorted raw data vector
 * @param[out] sample Output parameter for computed box statistics
 * @param[out] outliers Output parameter for extracted outlier values
 * @param[in] method Whisker calculation method (default: Tukey)
 * @param[in] coefficient Whisker coefficient (default: 1.5)
 */
void QwtBoxStatisticsCalculator::calculateFull(double position,
											   const QVector< double >& rawData,
											   QwtBoxSample& sample,
											   QwtBoxOutlierSample& outliers,
											   WhiskerMethod method,
											   double coefficient)
{
	QVector< double > filtered;
	filtered.reserve(rawData.size());
	for (int i = 0; i < rawData.size(); ++i) {
		if (!qwt_is_nan_or_inf(rawData[ i ]))
			filtered.append(rawData[ i ]);
	}

	QVector< double > sorted = sortData(filtered);
	sample                   = calculate(position, sorted, method, coefficient);

	QVector< double > outlierValues = extractOutliers(sample, sorted);
	outliers                        = QwtBoxOutlierSample(position, std::move(outlierValues));
}
/*** End of inlined file: qwt_box_statistics.cpp ***/


/*** Start of inlined file: qwt_interval.cpp ***/
#include <cmath>

namespace
{
static const struct RegisterQwtInterval
{
	inline RegisterQwtInterval()
	{
		qRegisterMetaType< QwtInterval >();
	}

} qwtRegisterQwtInterval;
}

/**
 * @brief Normalize the limits of the interval
 * @details If maxValue() < minValue() the limits will be inverted.
 */
QwtInterval QwtInterval::normalized() const
{
	if (m_minValue > m_maxValue) {
		return inverted();
	}
	if (m_minValue == m_maxValue && m_borderFlags == ExcludeMinimum) {
		return inverted();
	}

	return *this;
}

/**
 * @brief Invert the interval
 * @details minValue() and maxValue() are swapped, border flags remain unchanged.
 */
QwtInterval QwtInterval::inverted() const
{
	BorderFlags borderFlags = IncludeBorders;

	if (m_borderFlags & ExcludeMinimum)
		borderFlags |= ExcludeMaximum;

	if (m_borderFlags & ExcludeMaximum)
		borderFlags |= ExcludeMinimum;

	return QwtInterval(m_maxValue, m_minValue, borderFlags);
}

/**
 * @brief Test if a value is inside an interval
 * @param[in] value Value to test
 * @return True if value lies inside the boundaries
 */
bool QwtInterval::contains(double value) const
{
	if (!isValid())
		return false;

	if (std::isnan(value))
		return false;

	if ((value < m_minValue) || (value > m_maxValue))
		return false;

	if ((value == m_minValue) && (m_borderFlags & ExcludeMinimum))
		return false;

	if ((value == m_maxValue) && (m_borderFlags & ExcludeMaximum))
		return false;

	return true;
}

/**
 * @brief Test if an interval is inside an interval
 * @param[in] interval Interval to test
 * @return True if interval lies inside the boundaries
 */
bool QwtInterval::contains(const QwtInterval& interval) const
{
	if (!isValid() || !interval.isValid())
		return false;

	if ((interval.m_minValue < m_minValue) || (interval.m_maxValue > m_maxValue))
		return false;

	if (m_borderFlags) {
		if (interval.m_minValue == m_minValue) {
			if ((m_borderFlags & ExcludeMinimum) && !(interval.m_borderFlags & ExcludeMinimum)) {
				return false;
			}
		}

		if (interval.m_maxValue == m_maxValue) {
			if ((m_borderFlags & ExcludeMaximum) && !(interval.m_borderFlags & ExcludeMaximum)) {
				return false;
			}
		}
	}

	return true;
}

/**
 * @brief Unite two intervals
 * @param[in] other Interval to unite with
 * @return Union of this and other
 * @sa intersect()
 */
QwtInterval QwtInterval::unite(const QwtInterval& other) const
{
	/*
	   If one of the intervals is invalid return the other one.
	   If both are invalid return an invalid default interval
	 */
	if (!isValid()) {
		if (!other.isValid())
			return QwtInterval();
		else
			return other;
	}
	if (!other.isValid())
		return *this;

	QwtInterval united;
	BorderFlags flags = IncludeBorders;

	// minimum
	if (m_minValue < other.minValue()) {
		united.setMinValue(m_minValue);
		flags &= m_borderFlags & ExcludeMinimum;
	} else if (other.minValue() < m_minValue) {
		united.setMinValue(other.minValue());
		flags &= other.borderFlags() & ExcludeMinimum;
	} else  // m_minValue == other.minValue()
	{
		united.setMinValue(m_minValue);
		flags &= (m_borderFlags & other.borderFlags()) & ExcludeMinimum;
	}

	// maximum
	if (m_maxValue > other.maxValue()) {
		united.setMaxValue(m_maxValue);
		flags &= m_borderFlags & ExcludeMaximum;
	} else if (other.maxValue() > m_maxValue) {
		united.setMaxValue(other.maxValue());
		flags &= other.borderFlags() & ExcludeMaximum;
	} else  // m_maxValue == other.maxValue() )
	{
		united.setMaxValue(m_maxValue);
		flags &= m_borderFlags & other.borderFlags() & ExcludeMaximum;
	}

	united.setBorderFlags(flags);
	return united;
}

/**
 * @brief Intersect two intervals
 * @param[in] other Interval to intersect with
 * @return Intersection of this and other
 */
QwtInterval QwtInterval::intersect(const QwtInterval& other) const
{
	if (!other.isValid() || !isValid())
		return QwtInterval();

	QwtInterval i1 = *this;
	QwtInterval i2 = other;

	// swap i1/i2, so that the minimum of i1
	// is smaller then the minimum of i2

	if (i1.minValue() > i2.minValue()) {
		qSwap(i1, i2);
	} else if (i1.minValue() == i2.minValue()) {
		if (i1.borderFlags() & ExcludeMinimum)
			qSwap(i1, i2);
	}

	if (i1.maxValue() < i2.minValue()) {
		return QwtInterval();
	}

	if (i1.maxValue() == i2.minValue()) {
		if (i1.borderFlags() & ExcludeMaximum || i2.borderFlags() & ExcludeMinimum) {
			return QwtInterval();
		}
	}

	QwtInterval intersected;
	BorderFlags flags = IncludeBorders;

	intersected.setMinValue(i2.minValue());
	flags |= i2.borderFlags() & ExcludeMinimum;

	if (i1.maxValue() < i2.maxValue()) {
		intersected.setMaxValue(i1.maxValue());
		flags |= i1.borderFlags() & ExcludeMaximum;
	} else if (i2.maxValue() < i1.maxValue()) {
		intersected.setMaxValue(i2.maxValue());
		flags |= i2.borderFlags() & ExcludeMaximum;
	} else  // i1.maxValue() == i2.maxValue()
	{
		intersected.setMaxValue(i1.maxValue());
		flags |= i1.borderFlags() & i2.borderFlags() & ExcludeMaximum;
	}

	intersected.setBorderFlags(flags);
	return intersected;
}

/**
 * @brief Unite this interval with the given interval
 * @param[in] other Interval to be united with
 * @return Reference to this interval
 */
QwtInterval& QwtInterval::operator|=(const QwtInterval& other)
{
	*this = *this | other;
	return *this;
}

/**
 * @brief Intersect this interval with the given interval
 * @param[in] other Interval to be intersected with
 * @return Reference to this interval
 */
QwtInterval& QwtInterval::operator&=(const QwtInterval& other)
{
	*this = *this & other;
	return *this;
}

/**
 * @brief Test if two intervals overlap
 * @param[in] other Interval to test
 * @return True when the intervals are intersecting
 */
bool QwtInterval::intersects(const QwtInterval& other) const
{
	if (!isValid() || !other.isValid())
		return false;

	QwtInterval i1 = *this;
	QwtInterval i2 = other;

	// swap i1/i2, so that the minimum of i1
	// is smaller then the minimum of i2

	if (i1.minValue() > i2.minValue()) {
		qSwap(i1, i2);
	} else if (i1.minValue() == i2.minValue() && i1.borderFlags() & ExcludeMinimum) {
		qSwap(i1, i2);
	}

	if (i1.maxValue() > i2.minValue()) {
		return true;
	}
	if (i1.maxValue() == i2.minValue()) {
		return !((i1.borderFlags() & ExcludeMaximum) || (i2.borderFlags() & ExcludeMinimum));
	}
	return false;
}

/**
 * @brief Symmetrize the interval around a value
 * @details Adjust the limit that is closer to value, so that value becomes
 *          the center of the interval.
 * @param[in] value Center value
 * @return Interval with value as center
 */
QwtInterval QwtInterval::symmetrize(double value) const
{
	if (!isValid())
		return *this;

	const double delta = qMax(qAbs(value - m_maxValue), qAbs(value - m_minValue));

	return QwtInterval(value - delta, value + delta);
}

/**
 * @brief Limit the interval, keeping the border modes
 * @param[in] lowerBound Lower limit
 * @param[in] upperBound Upper limit
 * @return Limited interval
 */
QwtInterval QwtInterval::limited(double lowerBound, double upperBound) const
{
	if (!isValid() || lowerBound > upperBound)
		return QwtInterval();

	double minValue = qMax(m_minValue, lowerBound);
	minValue        = qMin(minValue, upperBound);

	double maxValue = qMax(m_maxValue, lowerBound);
	maxValue        = qMin(maxValue, upperBound);

	return QwtInterval(minValue, maxValue, m_borderFlags);
}

/**
 * @brief Extend the interval
 * @details If value is below minValue(), value becomes the lower limit.
 *          If value is above maxValue(), value becomes the upper limit.
 *          extend() has no effect for invalid intervals.
 * @param[in] value Value to extend with
 * @return Extended interval
 * @sa isValid()
 */
QwtInterval QwtInterval::extend(double value) const
{
	if (!isValid())
		return *this;

	return QwtInterval(qMin(value, m_minValue), qMax(value, m_maxValue), m_borderFlags);
}

/**
 * @brief Extend an interval
 * @param[in] value Value to extend with
 * @return Reference to the extended interval
 * @sa extend()
 */
QwtInterval& QwtInterval::operator|=(double value)
{
	*this = *this | value;
	return *this;
}

#ifndef QT_NO_DEBUG_STREAM

#include <qdebug.h>

QDebug operator<<(QDebug debug, const QwtInterval& interval)
{
	const int flags = interval.borderFlags();

	debug.nospace() << "QwtInterval(" << ((flags & QwtInterval::ExcludeMinimum) ? "]" : "[") << interval.minValue()
					<< "," << interval.maxValue() << ((flags & QwtInterval::ExcludeMaximum) ? "[" : "]") << ")";

	return debug.space();
}

#endif

/*** End of inlined file: qwt_interval.cpp ***/


/*** Start of inlined file: qwt_colormap.cpp ***/
#include <qvector.h>

static inline QRgb qwtHsvToRgb(int h, int s, int v, int a)
{
#if 0
	return QColor::fromHsv( h, s, v, a ).rgb();
#else

	const double vs = v * s / 255.0;
	const int p     = v - qRound(vs);

	switch (h / 60) {
	case 0: {
		const double r = (60 - h) / 60.0;
		return qRgba(v, v - qRound(r * vs), p, a);
	}
	case 1: {
		const double r = (h - 60) / 60.0;
		return qRgba(v - qRound(r * vs), v, p, a);
	}
	case 2: {
		const double r = (180 - h) / 60.0;
		return qRgba(p, v, v - qRound(r * vs), a);
	}
	case 3: {
		const double r = (h - 180) / 60.0;
		return qRgba(p, v - qRound(r * vs), v, a);
	}
	case 4: {
		const double r = (300 - h) / 60.0;
		return qRgba(v - qRound(r * vs), p, v, a);
	}
	case 5:
	default: {
		const double r = (h - 300) / 60.0;
		return qRgba(v, p, v - qRound(r * vs), a);
	}
	}
#endif
}

class QwtLinearColorMap::ColorStops
{
public:
	ColorStops() : m_doAlpha(false)
	{
		m_stops.reserve(256);
	}

	void insert(double pos, const QColor& color);
	QRgb rgb(QwtLinearColorMap::Mode, double pos) const;

	QVector< double > stops() const;
	QVector< QColor > stopsColor() const;

private:
	class ColorStop
	{
	public:
		ColorStop() : pos(0.0), rgb(0) {};

		ColorStop(double p, const QColor& c) : pos(p), rgb(c.rgba())
		{
			r = qRed(rgb);
			g = qGreen(rgb);
			b = qBlue(rgb);
			a = qAlpha(rgb);

			/*
				when mapping a value to rgb we will have to calculate:
				   - const int v = int( ( s1.v0 + ratio * s1.vStep ) + 0.5 );

				Thus adding 0.5 ( for rounding ) can be done in advance
			 */
			r0 = r + 0.5;
			g0 = g + 0.5;
			b0 = b + 0.5;
			a0 = a + 0.5;

			rStep = gStep = bStep = aStep = 0.0;
			posStep                       = 0.0;
		}

		void updateSteps(const ColorStop& nextStop)
		{
			rStep   = nextStop.r - r;
			gStep   = nextStop.g - g;
			bStep   = nextStop.b - b;
			aStep   = nextStop.a - a;
			posStep = nextStop.pos - pos;
		}

		double pos;
		QRgb rgb;
		int r, g, b, a;

		// precalculated values
		double rStep, gStep, bStep, aStep;
		double r0, g0, b0, a0;
		double posStep;
	};

	inline int findUpper(double pos) const;
	QVector< ColorStop > m_stops;
	bool m_doAlpha;
};

void QwtLinearColorMap::ColorStops::insert(double pos, const QColor& color)
{
	// Lookups need to be very fast, insertions are not so important.
	// Anyway, a balanced tree is what we need here. TODO ...

	if (pos < 0.0 || pos > 1.0)
		return;

	int index;
	if (m_stops.size() == 0) {
		index = 0;
		m_stops.resize(1);
	} else {
		index = findUpper(pos);
		if (index == m_stops.size() || qAbs(m_stops[ index ].pos - pos) >= 0.001) {
			m_stops.resize(m_stops.size() + 1);
			for (int i = m_stops.size() - 1; i > index; i--)
				m_stops[ i ] = m_stops[ i - 1 ];
		}
	}

	m_stops[ index ] = ColorStop(pos, color);
	if (color.alpha() != 255)
		m_doAlpha = true;

	if (index > 0)
		m_stops[ index - 1 ].updateSteps(m_stops[ index ]);

	if (index < m_stops.size() - 1)
		m_stops[ index ].updateSteps(m_stops[ index + 1 ]);
}

inline QVector< double > QwtLinearColorMap::ColorStops::stops() const
{
	QVector< double > positions(m_stops.size());
	for (int i = 0; i < m_stops.size(); i++)
		positions[ i ] = m_stops[ i ].pos;
	return positions;
}

inline QVector< QColor > QwtLinearColorMap::ColorStops::stopsColor() const
{
	QVector< QColor > res(m_stops.size());
	for (int i = 0; i < m_stops.size(); i++)
		res[ i ] = QColor(m_stops[ i ].rgb);
	return res;
}

inline int QwtLinearColorMap::ColorStops::findUpper(double pos) const
{
	int index = 0;
	int n     = m_stops.size();

	const ColorStop* stops = m_stops.data();

	while (n > 0) {
		const int half   = n >> 1;
		const int middle = index + half;

		if (stops[ middle ].pos <= pos) {
			index = middle + 1;
			n -= half + 1;
		} else
			n = half;
	}

	return index;
}

inline QRgb QwtLinearColorMap::ColorStops::rgb(QwtLinearColorMap::Mode mode, double pos) const
{
	if (pos <= 0.0)
		return m_stops[ 0 ].rgb;
	if (pos >= 1.0)
		return m_stops[ m_stops.size() - 1 ].rgb;

	const int index = findUpper(pos);
	if (mode == FixedColors) {
		return m_stops[ index - 1 ].rgb;
	} else {
		const ColorStop& s1 = m_stops[ index - 1 ];

		const double ratio = (pos - s1.pos) / (s1.posStep);

		const int r = int(s1.r0 + ratio * s1.rStep);
		const int g = int(s1.g0 + ratio * s1.gStep);
		const int b = int(s1.b0 + ratio * s1.bStep);

		if (m_doAlpha) {
			if (s1.aStep) {
				const int a = int(s1.a0 + ratio * s1.aStep);
				return qRgba(r, g, b, a);
			} else {
				return qRgba(r, g, b, s1.a);
			}
		} else {
			return qRgb(r, g, b);
		}
	}
}

/**
 * @brief Constructor.
 * @param[in] format Format of the color map.
 */
QwtColorMap::QwtColorMap(Format format) : m_format(format)
{
}

/// Destructor.
QwtColorMap::~QwtColorMap()
{
}

/**
 * @brief Set the format of the color map.
 * @param[in] format Format of the color map.
 */
void QwtColorMap::setFormat(Format format)
{
	m_format = format;
}

/**
 * @brief Map a value of a given interval into a color index.
 * @param[in] numColors Number of colors.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a color index.
 * @return Index, between 0 and numColors - 1, or -1 for an invalid value.
 */
uint QwtColorMap::colorIndex(int numColors, double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0;

	const double width = vMax - vMin;
	if (width <= 0.0)
		return 0;

	if (value <= vMin)
		return 0;

	const int maxIndex = numColors - 1;
	if (value >= vMax)
		return maxIndex;

	const double v = maxIndex * ((value - vMin) / width);
	return static_cast< unsigned int >(v + 0.5);
}

/**
 * @brief Build and return a color map of 256 colors.
 * @details The color table is needed for rendering indexed images in combination
 *          with using colorIndex().
 * @return A color table, that can be used for a QImage.
 */
QVector< QRgb > QwtColorMap::colorTable256() const
{
	QVector< QRgb > table(256);

	for (int i = 0; i < 256; i++)
		table[ i ] = rgb(0.0, 256.0, i);

	return table;
}

/**
 * @brief Build and return a color map of arbitrary number of colors.
 * @details The color table is needed for rendering indexed images in combination
 *          with using colorIndex().
 * @param[in] numColors Number of colors.
 * @return A color table.
 */
QVector< QRgb > QwtColorMap::colorTable(int numColors) const
{
	QVector< QRgb > table(numColors);

	const double step = 1.0 / (numColors - 1);
	for (int i = 0; i < numColors; i++)
		table[ i ] = rgb(0.0, 1.0, step * i);

	return table;
}

class QwtLinearColorMap::PrivateData
{
	QWT_DECLARE_PUBLIC(QwtLinearColorMap)
public:
	PrivateData(QwtLinearColorMap* p) : q_ptr(p)
	{
	}

	ColorStops colorStops;
	QwtLinearColorMap::Mode mode;
};

/**
 * @brief Build a color map with two stops at 0.0 and 1.0.
 * @details The color at 0.0 is Qt::blue, at 1.0 it is Qt::yellow.
 * @param[in] format Preferred format of the color map.
 */
QwtLinearColorMap::QwtLinearColorMap(QwtColorMap::Format format) : QwtColorMap(format), QWT_PIMPL_CONSTRUCT
{
	m_data->mode = ScaledColors;

	setColorInterval(Qt::blue, Qt::yellow);
}

/**
 * @brief Build a color map with two stops at 0.0 and 1.0.
 * @param[in] color1 Color used for the minimum value of the value interval.
 * @param[in] color2 Color used for the maximum value of the value interval.
 * @param[in] format Preferred format for the color map.
 */
QwtLinearColorMap::QwtLinearColorMap(const QColor& color1, const QColor& color2, QwtColorMap::Format format)
	: QwtColorMap(format), QWT_PIMPL_CONSTRUCT
{
	m_data->mode = ScaledColors;
	setColorInterval(color1, color2);
}

/// Destructor.
QwtLinearColorMap::~QwtLinearColorMap()
{
}

/**
 * @brief Set the mode of the color map.
 * @details FixedColors means the color is calculated from the next lower color stop.
 *          ScaledColors means the color is calculated by interpolating the colors of the adjacent stops.
 * @param[in] mode Resampling mode.
 * @sa mode()
 */
void QwtLinearColorMap::setMode(Mode mode)
{
	QWT_D(d);
	d->mode = mode;
}

/**
 * @brief Return the mode of the color map.
 * @return Mode of the color map.
 * @sa setMode()
 */
QwtLinearColorMap::Mode QwtLinearColorMap::mode() const
{
	QWT_DC(d);
	return d->mode;
}

/**
 * @brief Set the color range.
 * @details Add stops at 0.0 and 1.0.
 * @param[in] color1 Color used for the minimum value of the value interval.
 * @param[in] color2 Color used for the maximum value of the value interval.
 * @sa color1(), color2()
 */
void QwtLinearColorMap::setColorInterval(const QColor& color1, const QColor& color2)
{
	QWT_D(d);
	d->colorStops = ColorStops();
	d->colorStops.insert(0.0, color1);
	d->colorStops.insert(1.0, color2);
}

/**
 * @brief Add a color stop.
 * @details The value has to be in the range [0.0, 1.0].
 *          F.e. a stop at position 17.0 for a range [10.0,20.0] must be passed as: (17.0 - 10.0) / (20.0 - 10.0).
 * @param[in] value Value between [0.0, 1.0].
 * @param[in] color Color stop.
 */
void QwtLinearColorMap::addColorStop(double value, const QColor& color)
{
	QWT_D(d);
	if (value >= 0.0 && value <= 1.0)
		d->colorStops.insert(value, color);
}

/**
 * @brief Return positions of color stops in increasing order.
 * @return Positions of color stops.
 */
QVector< double > QwtLinearColorMap::stopPos() const
{
	QWT_DC(d);
	return d->colorStops.stops();
}

/**
 * @brief Return the colors of the color stops.
 * @return Colors of color stops.
 */
QVector< QColor > QwtLinearColorMap::stopColors() const
{
	QWT_DC(d);
	return d->colorStops.stopsColor();
}

/**
 * @brief Return the first color of the color range.
 * @return First color of the color range.
 * @sa setColorInterval()
 */
QColor QwtLinearColorMap::color1() const
{
	QWT_DC(d);
	return QColor::fromRgba(d->colorStops.rgb(d->mode, 0.0));
}

/**
 * @brief Return the second color of the color range.
 * @return Second color of the color range.
 * @sa setColorInterval()
 */
QColor QwtLinearColorMap::color2() const
{
	QWT_DC(d);
	return QColor::fromRgba(d->colorStops.rgb(d->mode, 1.0));
}

/**
 * @brief Map a value of a given interval into a RGB value.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a RGB value.
 * @return RGB value for value.
 */
QRgb QwtLinearColorMap::rgb(double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0u;

	QWT_DC(d);
	const double width = vMax - vMin;
	if (width <= 0.0)
		return 0u;

	const double ratio = (value - vMin) / width;
	return d->colorStops.rgb(d->mode, ratio);
}

/**
 * @brief Map a value of a given interval into a color index.
 * @param[in] numColors Size of the color table.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a color index.
 * @return Index, between 0 and 255.
 * @note NaN or Inf values are mapped to 0.
 */
uint QwtLinearColorMap::colorIndex(int numColors, double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0;

	QWT_DC(d);
	const double width = vMax - vMin;
	if (width <= 0.0)
		return 0;

	if (value <= vMin)
		return 0;

	if (value >= vMax)
		return numColors - 1;

	const double v = (numColors - 1) * (value - vMin) / width;
	return static_cast< unsigned int >((d->mode == FixedColors) ? v : v + 0.5);
}

class QwtAlphaColorMap::PrivateData
{
	QWT_DECLARE_PUBLIC(QwtAlphaColorMap)
public:
	PrivateData(QwtAlphaColorMap* p) : q_ptr(p), alpha1(0), alpha2(255)
	{
	}

	int alpha1, alpha2;

	QColor color;
	QRgb rgb;

	QRgb rgbMin;
	QRgb rgbMax;
};

/**
 * @brief Constructor.
 * @details The alpha interval is initialized by 0 to 255.
 * @param[in] color Color of the map.
 * @sa setColor(), setAlphaInterval()
 */
QwtAlphaColorMap::QwtAlphaColorMap(const QColor& color) : QwtColorMap(QwtColorMap::RGB), QWT_PIMPL_CONSTRUCT
{
	setColor(color);
}

/// Destructor.
QwtAlphaColorMap::~QwtAlphaColorMap()
{
}

/**
 * @brief Set the color.
 * @param[in] color Color.
 * @sa color()
 */
void QwtAlphaColorMap::setColor(const QColor& color)
{
	QWT_D(d);
	d->color = color;
	d->rgb   = color.rgb() & qRgba(255, 255, 255, 0);

	d->rgbMin = d->rgb | (d->alpha1 << 24);
	d->rgbMax = d->rgb | (d->alpha2 << 24);
}

/**
 * @brief Return the color.
 * @return The color.
 * @sa setColor()
 */
QColor QwtAlphaColorMap::color() const
{
	QWT_DC(d);
	return d->color;
}

/**
 * @brief Set the interval for the alpha coordinate.
 * @details alpha1/alpha2 need to be in the range 0 to 255, where 255 means opaque and 0 means transparent.
 * @param[in] alpha1 First alpha coordinate.
 * @param[in] alpha2 Second alpha coordinate.
 * @sa alpha1(), alpha2()
 */
void QwtAlphaColorMap::setAlphaInterval(int alpha1, int alpha2)
{
	QWT_D(d);
	d->alpha1 = qBound(0, alpha1, 255);
	d->alpha2 = qBound(0, alpha2, 255);

	d->rgbMin = d->rgb | (alpha1 << 24);
	d->rgbMax = d->rgb | (alpha2 << 24);
}

/**
 * @brief Return first alpha coordinate.
 * @return First alpha coordinate.
 * @sa setAlphaInterval()
 */
int QwtAlphaColorMap::alpha1() const
{
	QWT_DC(d);
	return d->alpha1;
}

/**
 * @brief Return second alpha coordinate.
 * @return Second alpha coordinate.
 * @sa setAlphaInterval()
 */
int QwtAlphaColorMap::alpha2() const
{
	QWT_DC(d);
	return d->alpha2;
}

/**
 * @brief Map a value of a given interval into a alpha value.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a RGB value.
 * @return RGB value, with an alpha value.
 */
QRgb QwtAlphaColorMap::rgb(double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0u;

	QWT_DC(d);
	const double width = vMax - vMin;
	if (width <= 0.0)
		return 0u;

	if (value <= vMin)
		return d->rgb;

	if (value >= vMax)
		return d->rgbMax;

	const double ratio = (value - vMin) / width;
	const int alpha    = d->alpha1 + qRound(ratio * (d->alpha2 - d->alpha1));

	return d->rgb | (alpha << 24);
}

class QwtHueColorMap::PrivateData
{
	QWT_DECLARE_PUBLIC(QwtHueColorMap)
public:
	PrivateData(QwtHueColorMap* p);

	void updateTable();

	int hue1, hue2;
	int saturation;
	int value;
	int alpha;

	QRgb rgbMin;
	QRgb rgbMax;

	QRgb rgbTable[ 360 ];
};

QwtHueColorMap::PrivateData::PrivateData(QwtHueColorMap* p)
	: q_ptr(p), hue1(0), hue2(359), saturation(255), value(255), alpha(255)
{
	updateTable();
}

void QwtHueColorMap::PrivateData::updateTable()
{
	const int p     = qRound(value * (255 - saturation) / 255.0);
	const double vs = value * saturation / 255.0;

	for (int i = 0; i < 60; i++) {
		const double r = (60 - i) / 60.0;
		rgbTable[ i ]  = qRgba(value, qRound(value - r * vs), p, alpha);
	}

	for (int i = 60; i < 120; i++) {
		const double r = (i - 60) / 60.0;
		rgbTable[ i ]  = qRgba(qRound(value - r * vs), value, p, alpha);
	}

	for (int i = 120; i < 180; i++) {
		const double r = (180 - i) / 60.0;
		rgbTable[ i ]  = qRgba(p, value, qRound(value - r * vs), alpha);
	}

	for (int i = 180; i < 240; i++) {
		const double r = (i - 180) / 60.0;
		rgbTable[ i ]  = qRgba(p, qRound(value - r * vs), value, alpha);
	}

	for (int i = 240; i < 300; i++) {
		const double r = (300 - i) / 60.0;
		rgbTable[ i ]  = qRgba(qRound(value - r * vs), p, value, alpha);
	}

	for (int i = 300; i < 360; i++) {
		const double r = (i - 300) / 60.0;
		rgbTable[ i ]  = qRgba(value, p, qRound(value - r * vs), alpha);
	}

	rgbMin = rgbTable[ hue1 % 360 ];
	rgbMax = rgbTable[ hue2 % 360 ];
}

/**
 * @brief Constructor.
 * @details The hue interval is initialized by 0 to 359. All other coordinates are set to 255.
 * @param[in] format Format of the color map.
 * @sa setHueInterval(), setSaturation(), setValue(), setAlpha()
 */
QwtHueColorMap::QwtHueColorMap(QwtColorMap::Format format) : QwtColorMap(format), QWT_PIMPL_CONSTRUCT
{
}

/// Destructor.
QwtHueColorMap::~QwtHueColorMap()
{
}

/**
 * @brief Set the interval for the hue coordinate.
 * @details hue1/hue2 need to be positive number and can be > 360 to define cycles.
 *          F.e. 420 to 240 defines a map yellow/red/magenta/blue.
 * @param[in] hue1 First hue coordinate.
 * @param[in] hue2 Second hue coordinate.
 * @sa hue1(), hue2()
 */
void QwtHueColorMap::setHueInterval(int hue1, int hue2)
{
	QWT_D(d);
	d->hue1 = qMax(hue1, 0);
	d->hue2 = qMax(hue2, 0);

	d->rgbMin = d->rgbTable[ hue1 % 360 ];
	d->rgbMax = d->rgbTable[ hue2 % 360 ];
}

/**
 * @brief Set the saturation coordinate.
 * @details saturation needs to be in the range 0 to 255.
 * @param[in] saturation Saturation coordinate.
 * @sa saturation()
 */
void QwtHueColorMap::setSaturation(int saturation)
{
	QWT_D(d);
	saturation = qBound(0, saturation, 255);

	if (saturation != d->saturation) {
		d->saturation = saturation;
		d->updateTable();
	}
}

/**
 * @brief Set the value coordinate.
 * @details value needs to be in the range 0 to 255.
 * @param[in] value Value coordinate.
 * @sa value()
 */
void QwtHueColorMap::setValue(int value)
{
	QWT_D(d);
	value = qBound(0, value, 255);

	if (value != d->value) {
		d->value = value;
		d->updateTable();
	}
}

/**
 * @brief Set the alpha coordinate.
 * @details alpha needs to be in the range 0 to 255, where 255 means opaque and 0 means transparent.
 * @param[in] alpha Alpha coordinate.
 * @sa alpha()
 */
void QwtHueColorMap::setAlpha(int alpha)
{
	QWT_D(d);
	alpha = qBound(0, alpha, 255);

	if (alpha != d->alpha) {
		d->alpha = alpha;
		d->updateTable();
	}
}

/**
 * @brief Return first hue coordinate.
 * @return First hue coordinate.
 * @sa setHueInterval()
 */
int QwtHueColorMap::hue1() const
{
	QWT_DC(d);
	return d->hue1;
}

/**
 * @brief Return second hue coordinate.
 * @return Second hue coordinate.
 * @sa setHueInterval()
 */
int QwtHueColorMap::hue2() const
{
	QWT_DC(d);
	return d->hue2;
}

/**
 * @brief Return saturation coordinate.
 * @return Saturation coordinate.
 * @sa setSaturation()
 */
int QwtHueColorMap::saturation() const
{
	QWT_DC(d);
	return d->saturation;
}

/**
 * @brief Return value coordinate.
 * @return Value coordinate.
 * @sa setValue()
 */
int QwtHueColorMap::value() const
{
	QWT_DC(d);
	return d->value;
}

/**
 * @brief Return alpha coordinate.
 * @return Alpha coordinate.
 * @sa setAlpha()
 */
int QwtHueColorMap::alpha() const
{
	QWT_DC(d);
	return d->alpha;
}

/**
 * @brief Map a value of a given interval into a RGB value.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a RGB value.
 * @return RGB value for value.
 */
QRgb QwtHueColorMap::rgb(double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0u;

	QWT_DC(d);
	const double width = vMax - vMin;
	if (width <= 0)
		return 0u;

	if (value <= vMin)
		return d->rgbMin;

	if (value >= vMax)
		return d->rgbMax;

	const double ratio = (value - vMin) / width;

	int hue = d->hue1 + qRound(ratio * (d->hue2 - d->hue1));
	if (hue >= 360) {
		hue -= 360;

		if (hue >= 360)
			hue = hue % 360;
	}

	return d->rgbTable[ hue ];
}

class QwtSaturationValueColorMap::PrivateData
{
	QWT_DECLARE_PUBLIC(QwtSaturationValueColorMap)
public:
	PrivateData(QwtSaturationValueColorMap* p)
		: q_ptr(p), hue(0), sat1(255), sat2(255), value1(0), value2(255), alpha(255), tableType(Invalid)
	{
		updateTable();
	}

	void updateTable()
	{
		tableType = Invalid;

		if ((value1 == value2) && (sat1 != sat2)) {
			rgbTable.resize(256);

			for (int i = 0; i < 256; i++)
				rgbTable[ i ] = qwtHsvToRgb(hue, i, value1, alpha);

			tableType = Saturation;
		} else if ((value1 != value2) && (sat1 == sat2)) {
			rgbTable.resize(256);

			for (int i = 0; i < 256; i++)
				rgbTable[ i ] = qwtHsvToRgb(hue, sat1, i, alpha);

			tableType = Value;
		} else {
			rgbTable.resize(256 * 256);

			for (int s = 0; s < 256; s++) {
				const int v0 = s * 256;

				for (int v = 0; v < 256; v++)
					rgbTable[ v0 + v ] = qwtHsvToRgb(hue, s, v, alpha);
			}
		}
	}

	int hue;
	int sat1, sat2;
	int value1, value2;
	int alpha;

	enum
	{
		Invalid,
		Value,
		Saturation

	} tableType;

	QVector< QRgb > rgbTable;
};

/**
 * @brief Constructor.
 * @details The value interval is initialized by 0 to 255, saturation by 255 to 255. Hue to 0 and alpha to 255.
 *          So the default setting interpolates the value coordinate only.
 * @sa setHue(), setSaturationInterval(), setValueInterval(), setAlpha()
 */
QwtSaturationValueColorMap::QwtSaturationValueColorMap() : QWT_PIMPL_CONSTRUCT
{
}

/// Destructor.
QwtSaturationValueColorMap::~QwtSaturationValueColorMap()
{
}

/**
 * @brief Set the hue coordinate.
 * @details Hue coordinates outside 0 to 359 will be interpreted as hue % 360.
 * @param[in] hue Hue coordinate.
 * @sa hue()
 */
void QwtSaturationValueColorMap::setHue(int hue)
{
	QWT_D(d);
	hue = hue % 360;

	if (hue != d->hue) {
		d->hue = hue;
		d->updateTable();
	}
}

/**
 * @brief Set the interval for the saturation coordinate.
 * @details When saturation1 == saturation2 the map interpolates between the value coordinates only.
 *          saturation1/saturation2 need to be in the range 0 to 255.
 * @param[in] saturation1 First saturation.
 * @param[in] saturation2 Second saturation.
 * @sa saturation1(), saturation2(), setValueInterval()
 */
void QwtSaturationValueColorMap::setSaturationInterval(int saturation1, int saturation2)
{
	QWT_D(d);
	saturation1 = qBound(0, saturation1, 255);
	saturation2 = qBound(0, saturation2, 255);

	if ((saturation1 != d->sat1) || (saturation2 != d->sat2)) {
		d->sat1 = saturation1;
		d->sat2 = saturation2;

		d->updateTable();
	}
}

/**
 * @brief Set the interval for the value coordinate.
 * @details When value1 == value2 the map interpolates between the saturation coordinates only.
 *          value1/value2 need to be in the range 0 to 255.
 * @param[in] value1 First value.
 * @param[in] value2 Second value.
 * @sa value1(), value2(), setSaturationInterval()
 */
void QwtSaturationValueColorMap::setValueInterval(int value1, int value2)
{
	QWT_D(d);
	value1 = qBound(0, value1, 255);
	value2 = qBound(0, value2, 255);

	if ((value1 != d->value1) || (value2 != d->value2)) {
		d->value1 = value1;
		d->value2 = value2;

		d->updateTable();
	}
}

/**
 * @brief Set the alpha coordinate.
 * @details alpha needs to be in the range 0 to 255, where 255 means opaque and 0 means transparent.
 * @param[in] alpha Alpha coordinate.
 * @sa alpha()
 */
void QwtSaturationValueColorMap::setAlpha(int alpha)
{
	QWT_D(d);
	alpha = qBound(0, alpha, 255);

	if (alpha != d->alpha) {
		d->alpha = alpha;
		d->updateTable();
	}
}

/**
 * @brief Return hue coordinate.
 * @return Hue coordinate.
 * @sa setHue()
 */
int QwtSaturationValueColorMap::hue() const
{
	QWT_DC(d);
	return d->hue;
}

/**
 * @brief Return first saturation coordinate.
 * @return First saturation coordinate.
 * @sa setSaturationInterval()
 */
int QwtSaturationValueColorMap::saturation1() const
{
	QWT_DC(d);
	return d->sat1;
}

/**
 * @brief Return second saturation coordinate.
 * @return Second saturation coordinate.
 * @sa setSaturationInterval()
 */
int QwtSaturationValueColorMap::saturation2() const
{
	QWT_DC(d);
	return d->sat2;
}

/**
 * @brief Return first value coordinate.
 * @return First value coordinate.
 * @sa setValueInterval()
 */
int QwtSaturationValueColorMap::value1() const
{
	QWT_DC(d);
	return d->value1;
}

/**
 * @brief Return second value coordinate.
 * @return Second value coordinate.
 * @sa setValueInterval()
 */
int QwtSaturationValueColorMap::value2() const
{
	QWT_DC(d);
	return d->value2;
}

/**
 * @brief Return alpha coordinate.
 * @return Alpha coordinate.
 * @sa setAlpha()
 */
int QwtSaturationValueColorMap::alpha() const
{
	QWT_DC(d);
	return d->alpha;
}

/**
 * @brief Map a value of a given interval into a RGB value.
 * @param[in] vMin Minimum of the value interval.
 * @param[in] vMax Maximum of the value interval.
 * @param[in] value Value to map into a RGB value.
 * @return RGB value for value.
 */
QRgb QwtSaturationValueColorMap::rgb(double vMin, double vMax, double value) const
{
	if (qwt_is_nan_or_inf(value))
		return 0u;

	QWT_DC(d);
	const double width = vMax - vMin;
	if (width <= 0)
		return 0u;

	const QRgb* rgbTable = d->rgbTable.constData();

	switch (d->tableType) {
	case PrivateData::Saturation: {
		if (value <= vMin)
			return d->rgbTable[ d->sat1 ];

		if (value >= vMax)
			return d->rgbTable[ d->sat2 ];

		const double ratio = (value - vMin) / width;
		const int sat      = d->sat1 + qRound(ratio * (d->sat2 - d->sat1));

		return rgbTable[ sat ];
	}
	case PrivateData::Value: {
		if (value <= vMin)
			return d->rgbTable[ d->value1 ];

		if (value >= vMax)
			return d->rgbTable[ d->value2 ];

		const double ratio = (value - vMin) / width;
		const int v        = d->value1 + qRound(ratio * (d->value2 - d->value1));

		return rgbTable[ v ];
	}
	default: {
		int s, v;
		if (value <= vMin) {
			s = d->sat1;
			v = d->value1;
		} else if (value >= vMax) {
			s = d->sat2;
			v = d->value2;
		} else {
			const double ratio = (value - vMin) / width;

			v = d->value1 + qRound(ratio * (d->value2 - d->value1));
			s = d->sat1 + qRound(ratio * (d->sat2 - d->sat1));
		}

		return rgbTable[ 256 * s + v ];
	}
	}
}

/*** End of inlined file: qwt_colormap.cpp ***/


/*** Start of inlined file: qwt_color_cycle.cpp ***/
#include <qvector.h>

/**
 * @brief Construct with the Default10 palette (matplotlib classic)
 */
QwtColorCycle::QwtColorCycle() : m_colors(paletteColors(Default10))
{
}

/**
 * @brief Construct with a built-in palette
 * @param palette Built-in palette selector
 */
QwtColorCycle::QwtColorCycle(Palette palette) : m_colors(paletteColors(palette))
{
}

/**
 * @brief Construct with custom colors
 * @param colors Custom color list
 */
QwtColorCycle::QwtColorCycle(const QVector< QColor >& colors) : m_colors(colors)
{
}

/**
 * @brief Get a color by index with cyclic wrap-around
 * @param index Zero-based index (negative values are handled)
 * @return Color at position (index % count)
 */
QColor QwtColorCycle::color(int index) const
{
	if (m_colors.isEmpty())
		return Qt::black;

	if (index < 0)
		index = -index;

	return m_colors.at(index % m_colors.size());
}

/**
 * @brief Get the number of colors in the cycle
 * @return Number of colors
 */
int QwtColorCycle::count() const
{
	return m_colors.size();
}

/**
 * @brief Replace current colors with a built-in palette
 * @param palette Built-in palette selector
 */
void QwtColorCycle::setPalette(Palette palette)
{
	m_colors = paletteColors(palette);
}

/**
 * @brief Replace current colors with a custom list
 * @param colors Custom color list
 */
void QwtColorCycle::setColors(const QVector< QColor >& colors)
{
	m_colors = colors;
}

/**
 * @brief Get the current color list
 * @return Copy of the internal color list
 */
QVector< QColor > QwtColorCycle::colors() const
{
	return m_colors;
}

/**
 * @brief Get the color list for a built-in palette
 * @param palette Built-in palette selector
 * @return Color list for the specified palette
 */
QVector< QColor > QwtColorCycle::paletteColors(Palette palette)
{
	switch (palette) {
	case Default10:
		return { QColor("#1f77b4"), QColor("#ff7f0e"), QColor("#2ca02c"), QColor("#d62728"), QColor("#9467bd"),
				 QColor("#8c564b"), QColor("#e377c2"), QColor("#7f7f7f"), QColor("#bcbd22"), QColor("#17becf") };

	case Tab10:
		return { QColor("#4e79a7"), QColor("#f28e2b"), QColor("#e15759"), QColor("#76b7b2"), QColor("#59a14f"),
				 QColor("#edc948"), QColor("#b07aa1"), QColor("#ff9da7"), QColor("#9c755f"), QColor("#bab0ac") };

	case Tab20:
		return { QColor("#4e79a7"), QColor("#a0cbe8"), QColor("#f28e2b"), QColor("#ffbe7d"), QColor("#e15759"),
				 QColor("#ff9d9a"), QColor("#76b7b2"), QColor("#59a14f"), QColor("#8cd17d"), QColor("#b6992d"),
				 QColor("#edc948"), QColor("#b07aa1"), QColor("#d37295"), QColor("#ff9da7"), QColor("#9c755f"),
				 QColor("#bab0ac"), QColor("#86bcb6"), QColor("#499894"), QColor("#f1ce63"), QColor("#d4a6c8") };

	case Set1:
		return { QColor("#e41a1c"), QColor("#377eb8"), QColor("#4daf4a"), QColor("#984ea3"), QColor("#ff7f00"),
				 QColor("#ffff33"), QColor("#a65628"), QColor("#f781bf"), QColor("#999999") };

	case Set2:
		return { QColor("#66c2a5"), QColor("#fc8d62"), QColor("#8da0cb"), QColor("#e78ac3"),
				 QColor("#a6d854"), QColor("#ffd92f"), QColor("#e5c494"), QColor("#b3b3b3") };

	case Set3:
		return { QColor("#8dd3c7"), QColor("#ffffb3"), QColor("#bebada"), QColor("#fb8072"),
				 QColor("#80b1d3"), QColor("#fdb462"), QColor("#b3de69"), QColor("#fccde5"),
				 QColor("#d9d9d9"), QColor("#bc80bd"), QColor("#ccebc5"), QColor("#ffed6f") };

	case OkabeIto:
		return { QColor("#E69F00"), QColor("#56B4E9"), QColor("#009E73"), QColor("#F0E442"),
				 QColor("#0072B2"), QColor("#D55E00"), QColor("#CC79A7"), QColor("#000000") };
	}

	return paletteColors(Default10);
}

/*** End of inlined file: qwt_color_cycle.cpp ***/


/*** Start of inlined file: qwt_colormap_preset.cpp ***/
// Color stop data sourced from matplotlib colormaps.
// Each preset defines key color stops at normalized positions [0.0, 1.0].
//
// The stops of viridis/plasma/inferno/magma/cividis/turbo are sampled from the
// official matplotlib 256 entry tables at exactly these positions - regenerate
// them with docs/assets/algorithms/colormap_stops_gen.py.
// The remaining presets are approximations with a few stops (their deviation
// from the matplotlib tables is documented in
// docs/zh/tech-report/colormap-color-science.md, section 5.2), and "rainbow"
// is a QWT specific closed hue ring, not the matplotlib table of that name.

static QVector< QPair< double, QColor > > viridisStops()
{
	return { { 0.000, QColor(68, 1, 84) },   { 0.125, QColor(71, 45, 123) },  { 0.250, QColor(59, 82, 139) },
			 { 0.375, QColor(44, 114, 142) }, { 0.500, QColor(33, 145, 140) }, { 0.625, QColor(40, 174, 128) },
			 { 0.750, QColor(94, 201, 98) },  { 0.875, QColor(173, 220, 48) }, { 1.000, QColor(253, 231, 37) } };
}

static QVector< QPair< double, QColor > > plasmaStops()
{
	return { { 0.000, QColor(13, 8, 135) },   { 0.125, QColor(75, 3, 161) },   { 0.250, QColor(125, 3, 168) },
			 { 0.375, QColor(168, 34, 150) }, { 0.500, QColor(203, 70, 121) }, { 0.625, QColor(229, 107, 93) },
			 { 0.750, QColor(248, 148, 65) }, { 0.875, QColor(253, 195, 40) }, { 1.000, QColor(240, 249, 33) } };
}

static QVector< QPair< double, QColor > > infernoStops()
{
	return { { 0.000, QColor(0, 0, 4) },      { 0.125, QColor(33, 12, 74) },   { 0.250, QColor(87, 16, 110) },
			 { 0.375, QColor(138, 34, 106) }, { 0.500, QColor(188, 55, 84) },  { 0.625, QColor(228, 90, 49) },
			 { 0.750, QColor(249, 142, 9) },  { 0.875, QColor(249, 203, 53) }, { 1.000, QColor(252, 255, 164) } };
}

static QVector< QPair< double, QColor > > magmaStops()
{
	return { { 0.000, QColor(0, 0, 4) },      { 0.125, QColor(29, 17, 71) },   { 0.250, QColor(81, 18, 124) },
			 { 0.375, QColor(131, 38, 129) }, { 0.500, QColor(183, 55, 121) }, { 0.625, QColor(231, 82, 99) },
			 { 0.750, QColor(252, 137, 97) }, { 0.875, QColor(254, 196, 136) }, { 1.000, QColor(252, 253, 191) } };
}

static QVector< QPair< double, QColor > > cividisStops()
{
	return { { 0.000, QColor(0, 34, 78) },    { 0.125, QColor(26, 56, 111) },  { 0.250, QColor(67, 78, 108) },
			 { 0.375, QColor(97, 101, 111) }, { 0.500, QColor(125, 124, 120) }, { 0.625, QColor(155, 148, 118) },
			 { 0.750, QColor(188, 174, 108) }, { 0.875, QColor(222, 201, 88) }, { 1.000, QColor(254, 232, 56) } };
}

static QVector< QPair< double, QColor > > jetStops()
{
	return { { 0.000, QColor(0, 0, 128) },   { 0.125, QColor(0, 0, 255) },     { 0.250, QColor(0, 128, 255) },
			 { 0.375, QColor(0, 255, 255) }, { 0.500, QColor(128, 255, 128) }, { 0.625, QColor(255, 255, 0) },
			 { 0.750, QColor(255, 128, 0) }, { 0.875, QColor(255, 0, 0) },     { 1.000, QColor(128, 0, 0) } };
}

static QVector< QPair< double, QColor > > hotStops()
{
	return { { 0.000, QColor(0, 0, 0) },
			 { 0.333, QColor(255, 0, 0) },
			 { 0.667, QColor(255, 255, 0) },
			 { 1.000, QColor(255, 255, 255) } };
}

static QVector< QPair< double, QColor > > coolStops()
{
	return { { 0.0, QColor(0, 255, 255) }, { 1.0, QColor(255, 0, 255) } };
}

static QVector< QPair< double, QColor > > springStops()
{
	return { { 0.0, QColor(255, 0, 255) }, { 1.0, QColor(255, 255, 0) } };
}

static QVector< QPair< double, QColor > > summerStops()
{
	return { { 0.0, QColor(0, 128, 102) }, { 1.0, QColor(255, 255, 102) } };
}

static QVector< QPair< double, QColor > > autumnStops()
{
	return { { 0.0, QColor(255, 0, 0) }, { 1.0, QColor(255, 255, 0) } };
}

static QVector< QPair< double, QColor > > winterStops()
{
	return { { 0.0, QColor(0, 0, 255) }, { 1.0, QColor(0, 255, 128) } };
}

static QVector< QPair< double, QColor > > grayStops()
{
	return { { 0.0, QColor(0, 0, 0) }, { 1.0, QColor(255, 255, 255) } };
}

static QVector< QPair< double, QColor > > boneStops()
{
	return { { 0.000, QColor(0, 0, 0) },
			 { 0.333, QColor(54, 54, 82) },
			 { 0.667, QColor(128, 155, 155) },
			 { 1.000, QColor(255, 255, 255) } };
}

static QVector< QPair< double, QColor > > copperStops()
{
	return { { 0.0, QColor(0, 0, 0) }, { 1.0, QColor(255, 199, 127) } };
}

static QVector< QPair< double, QColor > > rainbowStops()
{
	return { { 0.000, QColor(255, 0, 0) },   { 0.167, QColor(255, 255, 0) }, { 0.333, QColor(0, 255, 0) },
			 { 0.500, QColor(0, 255, 255) }, { 0.667, QColor(0, 0, 255) },   { 0.833, QColor(255, 0, 255) },
			 { 1.000, QColor(255, 0, 0) } };
}

static QVector< QPair< double, QColor > > hsvStops()
{
	return { { 0.000, QColor(255, 0, 0) },   { 0.167, QColor(255, 255, 0) }, { 0.333, QColor(0, 255, 0) },
			 { 0.500, QColor(0, 255, 255) }, { 0.667, QColor(0, 0, 255) },   { 0.833, QColor(255, 0, 255) },
			 { 1.000, QColor(255, 0, 0) } };
}

static QVector< QPair< double, QColor > > turboStops()
{
	return { { 0.000, QColor(48, 18, 59) },   { 0.125, QColor(70, 107, 227) }, { 0.250, QColor(40, 188, 235) },
			 { 0.375, QColor(50, 242, 152) }, { 0.500, QColor(164, 252, 60) }, { 0.625, QColor(238, 207, 58) },
			 { 0.750, QColor(251, 126, 33) }, { 0.875, QColor(208, 47, 5) },  { 1.000, QColor(122, 4, 3) } };
}

static QVector< QPair< double, QColor > > coolWarmStops()
{
	return { { 0.000, QColor(59, 76, 192) },
			 { 0.250, QColor(124, 159, 249) },
			 { 0.500, QColor(221, 221, 221) },
			 { 0.750, QColor(237, 133, 104) },
			 { 1.000, QColor(180, 4, 38) } };
}

static QVector< QPair< double, QColor > > rdYlBuStops()
{
	return { { 0.000, QColor(165, 0, 38) },    { 0.100, QColor(215, 48, 39) },   { 0.200, QColor(244, 109, 67) },
			 { 0.300, QColor(253, 174, 97) },  { 0.400, QColor(254, 224, 144) }, { 0.500, QColor(255, 255, 191) },
			 { 0.600, QColor(224, 243, 248) }, { 0.700, QColor(171, 217, 233) }, { 0.800, QColor(116, 173, 209) },
			 { 0.900, QColor(69, 117, 180) },  { 1.000, QColor(49, 54, 149) } };
}

static QVector< QPair< double, QColor > > rdYlGnStops()
{
	return { { 0.000, QColor(165, 0, 38) },    { 0.100, QColor(215, 48, 39) },   { 0.200, QColor(244, 109, 67) },
			 { 0.300, QColor(253, 174, 97) },  { 0.400, QColor(254, 224, 139) }, { 0.500, QColor(255, 255, 191) },
			 { 0.600, QColor(217, 239, 139) }, { 0.700, QColor(166, 217, 106) }, { 0.800, QColor(102, 189, 99) },
			 { 0.900, QColor(26, 152, 80) },   { 1.000, QColor(0, 104, 55) } };
}

static QVector< QPair< double, QColor > > spectralStops()
{
	return { { 0.000, QColor(158, 1, 66) },    { 0.100, QColor(213, 62, 79) },   { 0.200, QColor(244, 109, 67) },
			 { 0.300, QColor(253, 174, 97) },  { 0.400, QColor(254, 224, 139) }, { 0.500, QColor(255, 255, 191) },
			 { 0.600, QColor(230, 245, 152) }, { 0.700, QColor(171, 221, 164) }, { 0.800, QColor(102, 194, 165) },
			 { 0.900, QColor(50, 136, 189) },  { 1.000, QColor(94, 79, 162) } };
}

/**
 * @brief Get the color stops for a preset
 * @param preset Preset selector
 * @return Vector of (position, color) pairs
 */
QVector< QPair< double, QColor > > QwtColorMapPreset::colorStops(Preset preset)
{
	switch (preset) {
	case Viridis:
		return viridisStops();
	case Plasma:
		return plasmaStops();
	case Inferno:
		return infernoStops();
	case Magma:
		return magmaStops();
	case Cividis:
		return cividisStops();
	case Jet:
		return jetStops();
	case Hot:
		return hotStops();
	case Cool:
		return coolStops();
	case Spring:
		return springStops();
	case Summer:
		return summerStops();
	case Autumn:
		return autumnStops();
	case Winter:
		return winterStops();
	case Gray:
		return grayStops();
	case Bone:
		return boneStops();
	case Copper:
		return copperStops();
	case Rainbow:
		return rainbowStops();
	case Hsv:
		return hsvStops();
	case Turbo:
		return turboStops();
	case CoolWarm:
		return coolWarmStops();
	case RdYlBu:
		return rdYlBuStops();
	case RdYlGn:
		return rdYlGnStops();
	case Spectral:
		return spectralStops();
	}
	return viridisStops();
}

/**
 * @brief Create a QwtLinearColorMap from a preset
 * @param preset Preset selector
 * @return A QwtLinearColorMap with the preset's color stops applied
 */
std::unique_ptr< QwtLinearColorMap > QwtColorMapPreset::create(Preset preset)
{
	auto map         = qwt_make_unique< QwtLinearColorMap >();
	const auto stops = colorStops(preset);
	if (stops.isEmpty())
		return map;

	map->setColorInterval(stops.first().second, stops.last().second);
	for (int i = 1; i < stops.size() - 1; ++i)
		map->addColorStop(stops[ i ].first, stops[ i ].second);

	return map;
}

/**
 * @brief Create a QwtLinearColorMap from a preset name (case-insensitive)
 * @param name Preset name string
 * @return A QwtLinearColorMap with the preset's color stops applied
 */
std::unique_ptr< QwtLinearColorMap > QwtColorMapPreset::create(const QString& name)
{
	return create(presetFromName(name));
}

/**
 * @brief Get a list of all available preset names
 * @return List of preset name strings
 */
QStringList QwtColorMapPreset::availablePresets()
{
	return { "viridis", "plasma", "inferno",  "magma",  "cividis", "jet",     "hot",    "cool",
			 "spring",  "summer", "autumn",   "winter", "gray",    "bone",    "copper", "rainbow",
			 "hsv",     "turbo",  "coolwarm", "rdylbu", "rdylgn",  "spectral" };
}

/**
 * @brief Convert a preset enum to its string name
 * @param preset Preset selector
 * @return Lowercase name string
 */
QString QwtColorMapPreset::presetName(Preset preset)
{
	switch (preset) {
	case Viridis:
		return "viridis";
	case Plasma:
		return "plasma";
	case Inferno:
		return "inferno";
	case Magma:
		return "magma";
	case Cividis:
		return "cividis";
	case Jet:
		return "jet";
	case Hot:
		return "hot";
	case Cool:
		return "cool";
	case Spring:
		return "spring";
	case Summer:
		return "summer";
	case Autumn:
		return "autumn";
	case Winter:
		return "winter";
	case Gray:
		return "gray";
	case Bone:
		return "bone";
	case Copper:
		return "copper";
	case Rainbow:
		return "rainbow";
	case Hsv:
		return "hsv";
	case Turbo:
		return "turbo";
	case CoolWarm:
		return "coolwarm";
	case RdYlBu:
		return "rdylbu";
	case RdYlGn:
		return "rdylgn";
	case Spectral:
		return "spectral";
	}
	return "viridis";
}

/**
 * @brief Convert a string name to a preset enum
 * @param name Case-insensitive preset name
 * @return Preset enum value, or Viridis if not found
 */
QwtColorMapPreset::Preset QwtColorMapPreset::presetFromName(const QString& name)
{
	const QString lower = name.toLower();
	if (lower == "viridis")
		return Viridis;
	if (lower == "plasma")
		return Plasma;
	if (lower == "inferno")
		return Inferno;
	if (lower == "magma")
		return Magma;
	if (lower == "cividis")
		return Cividis;
	if (lower == "jet")
		return Jet;
	if (lower == "hot")
		return Hot;
	if (lower == "cool")
		return Cool;
	if (lower == "spring")
		return Spring;
	if (lower == "summer")
		return Summer;
	if (lower == "autumn")
		return Autumn;
	if (lower == "winter")
		return Winter;
	if (lower == "gray")
		return Gray;
	if (lower == "bone")
		return Bone;
	if (lower == "copper")
		return Copper;
	if (lower == "rainbow")
		return Rainbow;
	if (lower == "hsv")
		return Hsv;
	if (lower == "turbo")
		return Turbo;
	if (lower == "coolwarm")
		return CoolWarm;
	if (lower == "rdylbu")
		return RdYlBu;
	if (lower == "rdylgn")
		return RdYlGn;
	if (lower == "spectral")
		return Spectral;
	return Viridis;
}

/*** End of inlined file: qwt_colormap_preset.cpp ***/


/*** Start of inlined file: qwt_transform.cpp ***/
//! Smallest allowed value for logarithmic scales: 1.0e-150
const double QwtLogTransform::LogMin = 1.0e-150;

//! Largest allowed value for logarithmic scales: 1.0e150
const double QwtLogTransform::LogMax = 1.0e150;

/**
 * @brief Default constructor
 */
QwtTransform::QwtTransform()
{
}

/**
 * @brief Destructor
 */
QwtTransform::~QwtTransform()
{
}

/**
 * @brief Bounded function - returns value unmodified
 * @param value Value to be bounded
 * @return Value unmodified
 */
double QwtTransform::bounded(double value) const
{
	return value;
}

/**
 * @brief Default constructor
 */
QwtNullTransform::QwtNullTransform() : QwtTransform()
{
}

/**
 * @brief Destructor
 */
QwtNullTransform::~QwtNullTransform()
{
}

/**
 * @brief Transform function - returns value unmodified
 * @param value Value to be transformed
 * @return Value unmodified
 */
double QwtNullTransform::transform(double value) const
{
	return value;
}

/**
 * @brief Inverse transform function - returns value unmodified
 * @param value Value to be transformed
 * @return Value unmodified
 */
double QwtNullTransform::invTransform(double value) const
{
	return value;
}

/**
 * @brief Clone of the transformation
 * @return New QwtNullTransform instance
 */
QwtTransform* QwtNullTransform::copy() const
{
	return new QwtNullTransform();
}

/**
 * @brief Default constructor
 */
QwtLogTransform::QwtLogTransform() : QwtTransform()
{
}

/**
 * @brief Destructor
 */
QwtLogTransform::~QwtLogTransform()
{
}

/**
 * @brief Transform function
 * @param value Value to be transformed
 * @return log( value )
 *
 */
double QwtLogTransform::transform(double value) const
{
	return std::log(value);
}

/**
 * @brief Inverse transform function
 * @param value Value to be transformed
 * @return exp( value )
 *
 */
double QwtLogTransform::invTransform(double value) const
{
	return std::exp(value);
}

/**
 * @brief Bounded function
 * @param value Value to be bounded
 * @return qBound( LogMin, value, LogMax )
 *
 */
double QwtLogTransform::bounded(double value) const
{
	return qBound(LogMin, value, LogMax);
}

/**
 * @brief Clone of the transformation
 * @return New QwtLogTransform instance
 *
 */
QwtTransform* QwtLogTransform::copy() const
{
	return new QwtLogTransform();
}

/**
 * @brief Constructor
 * @param exponent Exponent
 *
 */
QwtPowerTransform::QwtPowerTransform(double exponent) : QwtTransform(), m_exponent(exponent)
{
}

/**
 * @brief Destructor
 *
 */
QwtPowerTransform::~QwtPowerTransform()
{
}

/**
 * @brief Transform function
 * @param value Value to be transformed
 * @return Exponentiation preserving the sign
 *
 */
double QwtPowerTransform::transform(double value) const
{
	if (value < 0.0)
		return -std::pow(-value, 1.0 / m_exponent);
	else
		return std::pow(value, 1.0 / m_exponent);
}

/**
 * @brief Inverse transform function
 * @param value Value to be transformed
 * @return Inverse exponentiation preserving the sign
 *
 */
double QwtPowerTransform::invTransform(double value) const
{
	if (value < 0.0)
		return -std::pow(-value, m_exponent);
	else
		return std::pow(value, m_exponent);
}

/**
 * @brief Clone of the transformation
 * @return New QwtPowerTransform instance
 *
 */
QwtTransform* QwtPowerTransform::copy() const
{
	return new QwtPowerTransform(m_exponent);
}

/*** End of inlined file: qwt_transform.cpp ***/


/*** Start of inlined file: qwt_scale_map.cpp ***/
#include <qrect.h>
#include <qdebug.h>

/**
 * @brief Default constructor
 * @details The scale and paint device intervals are both set to [0,1].
 */
QwtScaleMap::QwtScaleMap() : m_s1(0.0), m_s2(1.0), m_p1(0.0), m_p2(1.0), m_cnv(1.0), m_ts1(0.0), m_transform(nullptr)
{
}

/**
 * @brief Copy constructor
 */
QwtScaleMap::QwtScaleMap(const QwtScaleMap& other)
	: m_s1(other.m_s1)
	, m_s2(other.m_s2)
	, m_p1(other.m_p1)
	, m_p2(other.m_p2)
	, m_cnv(other.m_cnv)
	, m_ts1(other.m_ts1)
	, m_transform(nullptr)
{
	if (other.m_transform)
		m_transform = other.m_transform->copy();
}

QwtScaleMap::QwtScaleMap(QwtScaleMap&& other) : QwtScaleMap()
{
	swap(other);
}

/**
 * @brief Destructor
 */
QwtScaleMap::~QwtScaleMap()
{
	delete m_transform;
}

/**
 * @brief Assignment operator
 */
QwtScaleMap& QwtScaleMap::operator=(const QwtScaleMap& other)
{
	m_s1  = other.m_s1;
	m_s2  = other.m_s2;
	m_p1  = other.m_p1;
	m_p2  = other.m_p2;
	m_cnv = other.m_cnv;
	m_ts1 = other.m_ts1;

	delete m_transform;
	m_transform = nullptr;

	if (other.m_transform)
		m_transform = other.m_transform->copy();

	return *this;
}

QwtScaleMap& QwtScaleMap::operator=(QwtScaleMap&& other)
{
	// After swap, 'other' will be destructed, and the original m_transform will be destroyed there
	swap(other);
	return *this;
}
/**
 * @brief Initialize the map with a transformation
 * @param transform Transformation object (takes ownership)
 */
void QwtScaleMap::setTransformation(QwtTransform* transform)
{
	if (transform != m_transform) {
		delete m_transform;
		m_transform = transform;
	}

	setScaleInterval(m_s1, m_s2);
}

/**
 * @brief Get the transformation
 * @return Transformation object
 */
const QwtTransform* QwtScaleMap::transformation() const
{
	return m_transform;
}

/**
 * @brief Specify the borders of the scale interval
 * @details Scales might be aligned to transformation depending boundaries
 * @param s1 First border
 * @param s2 Second border
 */
void QwtScaleMap::setScaleInterval(double s1, double s2)
{
	m_s1 = s1;
	m_s2 = s2;

	if (m_transform) {
		m_s1 = m_transform->bounded(m_s1);
		m_s2 = m_transform->bounded(m_s2);
	}

	updateFactor();
}

/**
 * @brief Specify the borders of the paint device interval
 * @param p1 First border
 * @param p2 Second border
 */
void QwtScaleMap::setPaintInterval(double p1, double p2)
{
	m_p1 = p1;
	m_p2 = p2;

	updateFactor();
}

void QwtScaleMap::updateFactor()
{
	m_ts1      = m_s1;
	double ts2 = m_s2;

	if (m_transform) {
		m_ts1 = m_transform->transform(m_ts1);
		ts2   = m_transform->transform(ts2);
	}

	m_cnv = 1.0;
	if (m_ts1 != ts2)
		m_cnv = (m_p2 - m_p1) / (ts2 - m_ts1);
}

/**
 * @brief Transform a rectangle from scale to paint coordinates
 * @param xMap X axis scale map
 * @param yMap Y axis scale map
 * @param rect Rectangle in scale coordinates
 * @return Rectangle in paint coordinates
 * @sa invTransform()
 */
QRectF QwtScaleMap::transform(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& rect)
{
	double x1 = xMap.transform(rect.left());
	double x2 = xMap.transform(rect.right());
	double y1 = yMap.transform(rect.top());
	double y2 = yMap.transform(rect.bottom());

	if (x2 < x1)
		qSwap(x1, x2);
	if (y2 < y1)
		qSwap(y1, y2);

	if (qwtFuzzyCompare(x1, 0.0, x2 - x1) == 0)
		x1 = 0.0;
	if (qwtFuzzyCompare(x2, 0.0, x2 - x1) == 0)
		x2 = 0.0;
	if (qwtFuzzyCompare(y1, 0.0, y2 - y1) == 0)
		y1 = 0.0;
	if (qwtFuzzyCompare(y2, 0.0, y2 - y1) == 0)
		y2 = 0.0;

	return QRectF(x1, y1, x2 - x1 + 1, y2 - y1 + 1);
}

/**
 * @brief Transform a point from paint to scale coordinates
 * @param xMap X axis scale map
 * @param yMap Y axis scale map
 * @param pos Position in paint coordinates
 * @return Position in scale coordinates
 * @sa transform()
 */
QPointF QwtScaleMap::invTransform(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QPointF& pos)
{
	return QPointF(xMap.invTransform(pos.x()), yMap.invTransform(pos.y()));
}

/**
 * @brief Check if the scale is linear (no transformation)
 * @param sm Scale map to check
 * @return True if the scale has no transformation (linear scale)
 */
bool QwtScaleMap::isLinerScale(const QwtScaleMap& sm)
{
	// Check if the transformation is a logarithmic transform
	return sm.transformation() == nullptr;
}

void QwtScaleMap::swap(QwtScaleMap& other) noexcept
{
	// Primitive types, swap directly
	std::swap(m_s1, other.m_s1);
	std::swap(m_s2, other.m_s2);
	std::swap(m_p1, other.m_p1);
	std::swap(m_p2, other.m_p2);
	std::swap(m_cnv, other.m_cnv);
	std::swap(m_ts1, other.m_ts1);
	std::swap(m_transform, other.m_transform);
}

/**
 * @brief Transform a point from scale to paint coordinates
 * @param xMap X axis scale map
 * @param yMap Y axis scale map
 * @param pos Position in scale coordinates
 * @return Position in paint coordinates
 * @sa invTransform()
 */
QPointF QwtScaleMap::transform(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QPointF& pos)
{
	return QPointF(xMap.transform(pos.x()), yMap.transform(pos.y()));
}

/**
 * @brief Transform a rectangle from paint to scale coordinates
 * @param xMap X axis scale map
 * @param yMap Y axis scale map
 * @param rect Rectangle in paint coordinates
 * @return Rectangle in scale coordinates
 * @sa transform()
 */
QRectF QwtScaleMap::invTransform(const QwtScaleMap& xMap, const QwtScaleMap& yMap, const QRectF& rect)
{
	const double x1 = xMap.invTransform(rect.left());
	const double x2 = xMap.invTransform(rect.right() - 1);
	const double y1 = yMap.invTransform(rect.top());
	const double y2 = yMap.invTransform(rect.bottom() - 1);

	const QRectF r(x1, y1, x2 - x1, y2 - y1);
	return r.normalized();
}

#ifndef QT_NO_DEBUG_STREAM

QDebug operator<<(QDebug debug, const QwtScaleMap& map)
{
	debug.nospace() << "QwtScaleMap(" << map.transformation() << ", s:" << map.s1() << "->" << map.s2()
					<< ", p:" << map.p1() << "->" << map.p2() << ")";

	return debug.space();
}

#endif

/*** End of inlined file: qwt_scale_map.cpp ***/


/*** Start of inlined file: qwt_point_3d.cpp ***/
#if QT_VERSION >= 0x050200

static QwtPoint3D qwtPointToPoint3D(const QPointF& point)
{
	return QwtPoint3D(point);
}

#endif

namespace
{
static const struct RegisterQwtPoint3D
{
	inline RegisterQwtPoint3D()
	{
		qRegisterMetaType< QwtPoint3D >();

#if QT_VERSION >= 0x050200
		QMetaType::registerConverter< QPointF, QwtPoint3D >(qwtPointToPoint3D);
#endif
	}
} qwtRegisterQwtPoint3D;
}

#ifndef QT_NO_DEBUG_STREAM

#include <qdebug.h>

QDebug operator<<(QDebug debug, const QwtPoint3D& point)
{
	debug.nospace() << "QwtPoint3D(" << point.x() << "," << point.y() << "," << point.z() << ")";
	return debug.space();
}

#endif

/*** End of inlined file: qwt_point_3d.cpp ***/


/*** Start of inlined file: qwt_raster_data.cpp ***/
#include <qrect.h>
#include <qpolygon.h>
#include <qnumeric.h>
#include <qlist.h>

#include <qmap.h>

class QwtRasterData::ContourPlane
{
public:
	explicit inline ContourPlane(double z) : m_z(z)
	{
	}

	inline bool intersect(const QwtPoint3D vertex[ 3 ], QPointF line[ 2 ], bool ignoreOnPlane) const;

	inline double z() const
	{
		return m_z;
	}

private:
	inline int compare(double z) const;
	inline QPointF intersection(const QwtPoint3D& p1, const QwtPoint3D& p2) const;

	double m_z;
};

inline bool QwtRasterData::ContourPlane::intersect(const QwtPoint3D vertex[ 3 ], QPointF line[ 2 ], bool ignoreOnPlane) const
{
	bool found = true;

	// Are the vertices below (-1), on (0) or above (1) the plan ?
	const int eq1 = compare(vertex[ 0 ].z());
	const int eq2 = compare(vertex[ 1 ].z());
	const int eq3 = compare(vertex[ 2 ].z());

	/*
		(a) All the vertices lie below the contour level.
		(b) Two vertices lie below and one on the contour level.
		(c) Two vertices lie below and one above the contour level.
		(d) One vertex lies below and two on the contour level.
		(e) One vertex lies below, one on and one above the contour level.
		(f) One vertex lies below and two above the contour level.
		(g) Three vertices lie on the contour level.
		(h) Two vertices lie on and one above the contour level.
		(i) One vertex lies on and two above the contour level.
		(j) All the vertices lie above the contour level.
	 */

	static const int tab[ 3 ][ 3 ][ 3 ] = { // jump table to avoid nested case statements
											{ { 0, 0, 8 }, { 0, 2, 5 }, { 7, 6, 9 } },
											{ { 0, 3, 4 }, { 1, 10, 1 }, { 4, 3, 0 } },
											{ { 9, 6, 7 }, { 5, 2, 0 }, { 8, 0, 0 } }
	};

	const int edgeType = tab[ eq1 + 1 ][ eq2 + 1 ][ eq3 + 1 ];
	switch (edgeType) {
	case 1:
		// d(0,0,-1), h(0,0,1)
		line[ 0 ] = vertex[ 0 ].toPoint();
		line[ 1 ] = vertex[ 1 ].toPoint();
		break;
	case 2:
		// d(-1,0,0), h(1,0,0)
		line[ 0 ] = vertex[ 1 ].toPoint();
		line[ 1 ] = vertex[ 2 ].toPoint();
		break;
	case 3:
		// d(0,-1,0), h(0,1,0)
		line[ 0 ] = vertex[ 2 ].toPoint();
		line[ 1 ] = vertex[ 0 ].toPoint();
		break;
	case 4:
		// e(0,-1,1), e(0,1,-1)
		line[ 0 ] = vertex[ 0 ].toPoint();
		line[ 1 ] = intersection(vertex[ 1 ], vertex[ 2 ]);
		break;
	case 5:
		// e(-1,0,1), e(1,0,-1)
		line[ 0 ] = vertex[ 1 ].toPoint();
		line[ 1 ] = intersection(vertex[ 2 ], vertex[ 0 ]);
		break;
	case 6:
		// e(-1,1,0), e(1,0,-1)
		line[ 0 ] = vertex[ 2 ].toPoint();
		line[ 1 ] = intersection(vertex[ 0 ], vertex[ 1 ]);
		break;
	case 7:
		// c(-1,1,-1), f(1,1,-1)
		line[ 0 ] = intersection(vertex[ 0 ], vertex[ 1 ]);
		line[ 1 ] = intersection(vertex[ 1 ], vertex[ 2 ]);
		break;
	case 8:
		// c(-1,-1,1), f(1,1,-1)
		line[ 0 ] = intersection(vertex[ 1 ], vertex[ 2 ]);
		line[ 1 ] = intersection(vertex[ 2 ], vertex[ 0 ]);
		break;
	case 9:
		// f(-1,1,1), c(1,-1,-1)
		line[ 0 ] = intersection(vertex[ 2 ], vertex[ 0 ]);
		line[ 1 ] = intersection(vertex[ 0 ], vertex[ 1 ]);
		break;
	case 10:
		// g(0,0,0)
		// The CONREC algorithm has no satisfying solution for
		// what to do, when all vertices are on the plane.

		if (ignoreOnPlane)
			found = false;
		else {
			line[ 0 ] = vertex[ 2 ].toPoint();
			line[ 1 ] = vertex[ 0 ].toPoint();
		}
		break;
	default:
		found = false;
	}

	return found;
}

inline int QwtRasterData::ContourPlane::compare(double z) const
{
	if (z > m_z)
		return 1;

	if (z < m_z)
		return -1;

	return 0;
}

inline QPointF QwtRasterData::ContourPlane::intersection(const QwtPoint3D& p1, const QwtPoint3D& p2) const
{
	const double h1 = p1.z() - m_z;
	const double h2 = p2.z() - m_z;

	const double x = (h2 * p1.x() - h1 * p2.x()) / (h2 - h1);
	const double y = (h2 * p1.y() - h1 * p2.y()) / (h2 - h1);

	return QPointF(x, y);
}

class QwtRasterData::PrivateData
{
public:
	QWT_DECLARE_PUBLIC(QwtRasterData)

	PrivateData(QwtRasterData* p) : q_ptr(p)
	{
	}

	QwtRasterData::Attributes attributes;
};

/**
 * @brief Constructor
 * @details Creates a QwtRasterData object with default attributes.
 */
QwtRasterData::QwtRasterData() : QWT_PIMPL_CONSTRUCT
{
}

/**
 * @brief Destructor
 */
QwtRasterData::~QwtRasterData()
{
}

/**
 * @brief Specify an attribute of the data
 * @param[in] attribute Attribute to set
 * @param[in] on On/Off state
 * @sa Attribute, testAttribute()
 */
void QwtRasterData::setAttribute(Attribute attribute, bool on)
{
	QWT_D(d);
	if (on)
		d->attributes |= attribute;
	else
		d->attributes &= ~attribute;
}

/**
 * @brief Test if an attribute is enabled
 * @param[in] attribute Attribute to test
 * @return True when attribute is enabled
 * @sa Attribute, setAttribute()
 */
bool QwtRasterData::testAttribute(Attribute attribute) const
{
	QWT_DC(d);
	return d->attributes & attribute;
}

/**
 * @brief Initialize a raster
 * @details Before the composition of an image QwtPlotSpectrogram calls initRaster(),
 *          announcing the area and its resolution that will be requested.
 *
 *          The default implementation does nothing, but for data sets that
 *          are stored in files, it might be good idea to reimplement initRaster(),
 *          where the data is resampled and loaded into memory.
 * @param[in] area Area of the raster
 * @param[in] raster Number of horizontal and vertical pixels
 * @sa discardRaster(), value()
 */
void QwtRasterData::initRaster(const QRectF& area, const QSize& raster)
{
	Q_UNUSED(area);
	Q_UNUSED(raster);
}

/**
 * @brief Discard a raster
 * @details After the composition of an image QwtPlotSpectrogram calls discardRaster().
 *
 *          The default implementation does nothing, but if data has been loaded
 *          in initRaster(), it could be deleted now.
 * @sa initRaster(), value()
 */
void QwtRasterData::discardRaster()
{
}

/**
 * @brief Pixel hint
 * @details pixelHint() returns the geometry of a pixel, that can be used
 *          to calculate the resolution and alignment of the plot item, that is
 *          representing the data.
 *
 *          Width and height of the hint need to be the horizontal
 *          and vertical distances between 2 neighbored points.
 *          The center of the hint has to be the position of any point
 *          ( it doesn't matter which one ).
 *
 *          An empty hint indicates, that there are values for any detail level.
 *
 *          Limiting the resolution of the image might significantly improve
 *          the performance and heavily reduce the amount of memory when rendering
 *          a QImage from the raster data.
 *
 *          The default implementation returns an empty rectangle recommending
 *          to render in target device ( f.e. screen ) resolution.
 * @param[in] area In most implementations the resolution of the data doesn't
 *                 depend on the requested area.
 * @return Bounding rectangle of a pixel
 */
QRectF QwtRasterData::pixelHint(const QRectF& area) const
{
	Q_UNUSED(area);
	return QRectF();
}

/**
 * @brief Calculate contour lines
 * @details An adaption of CONREC, a simple contouring algorithm.
 *          http://local.wasp.uwa.edu.au/~pbourke/papers/conrec/
 * @param[in] rect Bounding rectangle for the contour lines
 * @param[in] raster Number of data pixels of the raster data
 * @param[in] levels List of limits, where to insert contour lines
 * @param[in] flags Flags to customize the contouring algorithm
 * @return Calculated contour lines
 */
QwtRasterData::ContourLines
QwtRasterData::contourLines(const QRectF& rect, const QSize& raster, const QList< double >& levels, ConrecFlags flags) const
{
	ContourLines contourLines;

	if (levels.size() == 0 || !rect.isValid() || !raster.isValid())
		return contourLines;

	const double dx = rect.width() / raster.width();
	const double dy = rect.height() / raster.height();

	const bool ignoreOnPlane = flags & QwtRasterData::IgnoreAllVerticesOnLevel;

	const QwtInterval range = interval(Qt::ZAxis);
	bool ignoreOutOfRange   = false;
	if (range.isValid())
		ignoreOutOfRange = flags & IgnoreOutOfRange;

	QwtRasterData* that = const_cast< QwtRasterData* >(this);
	that->initRaster(rect, raster);

	for (int y = 0; y < raster.height() - 1; y++) {
		enum Position
		{
			Center,

			TopLeft,
			TopRight,
			BottomRight,
			BottomLeft,

			NumPositions
		};

		QwtPoint3D xy[ NumPositions ];

		for (int x = 0; x < raster.width() - 1; x++) {
			const QPointF pos(rect.x() + x * dx, rect.y() + y * dy);

			if (x == 0) {
				xy[ TopRight ].setX(pos.x());
				xy[ TopRight ].setY(pos.y());
				xy[ TopRight ].setZ(value(xy[ TopRight ].x(), xy[ TopRight ].y()));

				xy[ BottomRight ].setX(pos.x());
				xy[ BottomRight ].setY(pos.y() + dy);
				xy[ BottomRight ].setZ(value(xy[ BottomRight ].x(), xy[ BottomRight ].y()));
			}

			xy[ TopLeft ]    = xy[ TopRight ];
			xy[ BottomLeft ] = xy[ BottomRight ];

			xy[ TopRight ].setX(pos.x() + dx);
			xy[ TopRight ].setY(pos.y());
			xy[ BottomRight ].setX(pos.x() + dx);
			xy[ BottomRight ].setY(pos.y() + dy);

			xy[ TopRight ].setZ(value(xy[ TopRight ].x(), xy[ TopRight ].y()));
			xy[ BottomRight ].setZ(value(xy[ BottomRight ].x(), xy[ BottomRight ].y()));

			double zMin = xy[ TopLeft ].z();
			double zMax = zMin;
			double zSum = zMin;

			for (int i = TopRight; i <= BottomLeft; i++) {
				const double z = xy[ i ].z();

				zSum += z;
				if (z < zMin)
					zMin = z;
				if (z > zMax)
					zMax = z;
			}

			if (qwt_is_nan_or_inf(zSum)) {
				// one of the points is NaN or Inf
				continue;
			}

			if (ignoreOutOfRange) {
				if (!range.contains(zMin) || !range.contains(zMax))
					continue;
			}

			if (zMax < levels[ 0 ] || zMin > levels[ levels.size() - 1 ]) {
				continue;
			}

			xy[ Center ].setX(pos.x() + 0.5 * dx);
			xy[ Center ].setY(pos.y() + 0.5 * dy);
			xy[ Center ].setZ(0.25 * zSum);

			const int numLevels = levels.size();
			for (int l = 0; l < numLevels; l++) {
				const double level = levels[ l ];
				if (level < zMin || level > zMax)
					continue;
				QPolygonF& lines = contourLines[ level ];
				const ContourPlane plane(level);

				QPointF line[ 2 ];
				QwtPoint3D vertex[ 3 ];

				for (int m = TopLeft; m < NumPositions; m++) {
					vertex[ 0 ] = xy[ m ];
					vertex[ 1 ] = xy[ 0 ];
					vertex[ 2 ] = xy[ m != BottomLeft ? m + 1 : TopLeft ];

					const bool intersects = plane.intersect(vertex, line, ignoreOnPlane);
					if (intersects) {
						lines += line[ 0 ];
						lines += line[ 1 ];
					}
				}
			}
		}
	}

	that->discardRaster();

	return contourLines;
}

/*** End of inlined file: qwt_raster_data.cpp ***/


/*** Start of inlined file: qwt_grid_raster_data.cpp ***/
#include <QVector>
#include <QRectF>

class QwtGridRasterData::PrivateData
{
public:
	QWT_DECLARE_PUBLIC(QwtGridRasterData)

	using GridData =
		QwtGridData< double, QVector< double >, QVector< double >, QVector< double >, QVector< QVector< double > > >;

public:
	PrivateData(QwtGridRasterData* p) : q_ptr(p), resampleMode(QwtGridRasterData::NearestNeighbour)
	{
	}

	static QwtGridRasterData::ResampleMode resampleModeCast(GridData::ResampleMode m);
	static GridData::ResampleMode resampleModeCast(QwtGridRasterData::ResampleMode m);

public:
	QwtGridRasterData::ResampleMode resampleMode;
	QwtInterval intervals[ 3 ];
	GridData gridData;
	double dxMin, dyMin;  ///< Store minimum adjacent intervals of x-axis and y-axis for pixelHint
};

QwtGridRasterData::ResampleMode QwtGridRasterData::PrivateData::resampleModeCast(GridData::ResampleMode m)
{
	switch (m) {
	case GridData::NearestNeighbour:
		return QwtGridRasterData::NearestNeighbour;
	case GridData::BilinearInterpolation:
		return QwtGridRasterData::BilinearInterpolation;
	case GridData::BicubicInterpolation:
		return QwtGridRasterData::BicubicInterpolation;
	default:
		break;
	}
	return QwtGridRasterData::NearestNeighbour;
}

QwtGridRasterData::PrivateData::GridData::ResampleMode QwtGridRasterData::PrivateData::resampleModeCast(ResampleMode m)
{
	switch (m) {
	case QwtGridRasterData::NearestNeighbour:
		return GridData::NearestNeighbour;
	case QwtGridRasterData::BilinearInterpolation:
		return GridData::BilinearInterpolation;
	case QwtGridRasterData::BicubicInterpolation:
		return GridData::BicubicInterpolation;
	default:
		break;
	}
	return GridData::NearestNeighbour;
}

/**
 * @brief Constructor.
 */
QwtGridRasterData::QwtGridRasterData() : QWT_PIMPL_CONSTRUCT
{
}

/**
 * @brief Destructor
 */
QwtGridRasterData::~QwtGridRasterData()
{
}

/**
 * @brief Set the resample method.
 * @details Sets the resample method to be used when querying values.
 * @param[in] mode The resample method to use.
 * @sa resampleMode(), value()
 */
void QwtGridRasterData::setResampleMode(QwtGridRasterData::ResampleMode mode)
{
	QWT_D(d);
	d->gridData.setResampleMode(PrivateData::resampleModeCast(mode));
}

/**
 * @brief Get the current resample method.
 * @return The current resample method.
 * @sa setResampleMode(), value()
 */
QwtGridRasterData::ResampleMode QwtGridRasterData::resampleMode() const
{
	QWT_DC(d);
	return PrivateData::resampleModeCast(d->gridData.resampleMode());
}

/**
 * @brief Return bounding interval for an axis
 * @param[in] axis Axis to query (X, Y, or Z)
 * @return Bounding interval for the axis
 */
QwtInterval QwtGridRasterData::interval(Qt::Axis axis) const
{
	QWT_DC(d);
	switch (axis) {
	case Qt::XAxis:
		return QwtInterval(d->gridData.xMin(), d->gridData.xMax());
	case Qt::YAxis:
		return QwtInterval(d->gridData.yMin(), d->gridData.yMax());
	case Qt::ZAxis:
		return QwtInterval(d->gridData.dataMin(), d->gridData.dataMax());
	default:
		break;
	}
	return QwtInterval(qQNaN(), qQNaN());
}

/**
 * @brief Set new x-axis, y-axis, and data matrix
 * @details The value matrix uses the row-major layout used by
 *          QwtMatrixRasterData, Qwt3D, NumPy and MATLAB:
 *          v[row][column], where row indexes y and column indexes x.
 *          - v.size() = y.size() (number of rows)
 *          - v.at(row).size() = x.size() (number of columns)
 *          If x or y is not in ascending order, the axis and the values are
 *          sorted together.
 * @param[in] x The x-axis values (one per column)
 * @param[in] y The y-axis values (one per row)
 * @param[in] v The 2D data matrix, indexed as v[row][column] = v[y][x]
 */
void QwtGridRasterData::setValue(const QVector< double >& x, const QVector< double >& y, const QVector< QVector< double > >& v)
{
	QWT_D(d);
	d->gridData.setValue(x, y, v);
	const QVector< double >& sortedX = d->gridData.xAxis();
	const QVector< double >& sortedY = d->gridData.yAxis();
	// Calculate dxMin and dyMin
	QVector< double > dx, dy;
	dx.reserve(x.size());
	dy.reserve(y.size());
	for (QVector< double >::size_type i = 1; i < sortedX.size(); ++i) {
		double delta = sortedX[ i ] - sortedX[ i - 1 ];
		dx.push_back(delta);
	}
	for (QVector< double >::size_type i = 1; i < sortedY.size(); ++i) {
		double delta = sortedY[ i ] - sortedY[ i - 1 ];
		dy.push_back(delta);
	}
	if (dx.empty()) {
		d->dxMin = 0;
	} else {
		d->dxMin = *std::min_element(dx.begin(), dx.end());
	}

	if (dy.empty()) {
		d->dyMin = 0;
	} else {
		d->dyMin = *std::min_element(dy.begin(), dy.end());
	}
}

/**
 * @brief Return the value at a raster position
 * @param[in] x X value in plot coordinates
 * @param[in] y Y value in plot coordinates
 * @return Value at the position, or NaN if outside bounds
 */
double QwtGridRasterData::value(double x, double y) const
{
	QWT_DC(d);
	const QwtInterval xInterval = interval(Qt::XAxis);
	const QwtInterval yInterval = interval(Qt::YAxis);
	if (!xInterval.isValid() || !yInterval.isValid()) {
		return qQNaN();
	}
	if (!xInterval.contains(x) || !yInterval.contains(y)) {
		return qQNaN();
	}
	return d->gridData.value(x, y);
}

/**
 * @brief Calculate the pixel hint
 * @details pixelHint() returns the geometry of a pixel that can be used to calculate
 *          the resolution and alignment of the plot item representing the data.
 *          For NearestNeighbour mode, returns the surrounding pixel.
 *          For other modes, returns an empty rectangle.
 * @param[in] area Requested area (ignored)
 * @return Calculated hint rectangle
 */
QRectF QwtGridRasterData::pixelHint(const QRectF& area) const
{
	QWT_DC(d);
	Q_UNUSED(area)

	QRectF rect;
	if (resampleMode() == NearestNeighbour) {
		const QwtInterval intervalX = interval(Qt::XAxis);
		const QwtInterval intervalY = interval(Qt::YAxis);
		if (intervalX.isValid() && intervalY.isValid()) {
			rect = QRectF(intervalX.minValue(), intervalY.minValue(), d->dxMin, d->dyMin);
		}
	}

	return rect;
}

/**
 * @brief Return the size of x-axis.
 * @return Size of x-axis.
 */
int QwtGridRasterData::xSize() const
{
	QWT_DC(d);
	return d->gridData.xSize();
}

/**
 * @brief Return the size of y-axis.
 * @return Size of y-axis.
 */
int QwtGridRasterData::ySize() const
{
	QWT_DC(d);
	return d->gridData.ySize();
}

/**
 * @brief Return the number of rows in the value matrix.
 * @return Number of rows (same as ySize()).
 */
int QwtGridRasterData::numRows() const
{
	QWT_DC(d);
	return static_cast< int >(d->gridData.rows());
}

/**
 * @brief Return the number of columns in the value matrix.
 * @return Number of columns (same as xSize()).
 */
int QwtGridRasterData::numColumns() const
{
	QWT_DC(d);
	return static_cast< int >(d->gridData.columns());
}

/**
 * @brief Return the shape of the value matrix.
 * @return Pair of (rows, columns), matching the row-major matrix layout.
 */
std::pair< int, int > QwtGridRasterData::valueSize() const
{
	QWT_DC(d);
	return d->gridData.valueSize();
}

/**
 * @brief Return the value at the given matrix position.
 * @param[in] xIndex Column index (x-axis index).
 * @param[in] yIndex Row index (y-axis index).
 * @return Value at (xIndex, yIndex).
 */
double QwtGridRasterData::atValue(int xIndex, int yIndex) const
{
	QWT_DC(d);
	return d->gridData.atValue(xIndex, yIndex);
}

/**
 * @brief Return the x-axis value at specified index.
 * @param[in] xIndex X index.
 * @return X-axis value.
 */
double QwtGridRasterData::atX(int xIndex) const
{
	QWT_DC(d);
	return d->gridData.atX(xIndex);
}

/**
 * @brief Return the y-axis value at specified index.
 * @param[in] yIndex Y index.
 * @return Y-axis value.
 */
double QwtGridRasterData::atY(int yIndex) const
{
	QWT_DC(d);
	return d->gridData.atY(yIndex);
}

/*** End of inlined file: qwt_grid_raster_data.cpp ***/


/*** Start of inlined file: qwt_matrix_raster_data.cpp ***/
#include <qvector.h>
#include <qnumeric.h>
#include <qrect.h>

static inline double qwtHermiteInterpolate(double A, double B, double C, double D, double t)
{
	const double t2 = t * t;
	const double t3 = t2 * t;

	const double a = -A / 2.0 + (3.0 * B) / 2.0 - (3.0 * C) / 2.0 + D / 2.0;
	const double b = A - (5.0 * B) / 2.0 + 2.0 * C - D / 2.0;
	const double c = -A / 2.0 + C / 2.0;
	const double d = B;

	return a * t3 + b * t2 + c * t + d;
}

static inline double qwtBicubicInterpolate(double v00,
										   double v10,
										   double v20,
										   double v30,
										   double v01,
										   double v11,
										   double v21,
										   double v31,
										   double v02,
										   double v12,
										   double v22,
										   double v32,
										   double v03,
										   double v13,
										   double v23,
										   double v33,
										   double dx,
										   double dy)
{
	const double v0 = qwtHermiteInterpolate(v00, v10, v20, v30, dx);
	const double v1 = qwtHermiteInterpolate(v01, v11, v21, v31, dx);
	const double v2 = qwtHermiteInterpolate(v02, v12, v22, v32, dx);
	const double v3 = qwtHermiteInterpolate(v03, v13, v23, v33, dx);

	return qwtHermiteInterpolate(v0, v1, v2, v3, dy);
}

class QwtMatrixRasterData::PrivateData
{
public:
	QWT_DECLARE_PUBLIC(QwtMatrixRasterData)

	PrivateData(QwtMatrixRasterData* p) : q_ptr(p), resampleMode(QwtMatrixRasterData::NearestNeighbour), numColumns(0)
	{
	}

	inline double value(int row, int col) const
	{
		return values.data()[ row * numColumns + col ];
	}

	QwtInterval intervals[ 3 ];
	QwtMatrixRasterData::ResampleMode resampleMode;

	QVector< double > values;
	int numColumns;
	int numRows;

	double dx;
	double dy;
};

/**
 * @brief Constructor.
 */
QwtMatrixRasterData::QwtMatrixRasterData() : QWT_PIMPL_CONSTRUCT
{
	update();
}

/**
 * @brief Destructor
 */
QwtMatrixRasterData::~QwtMatrixRasterData()
{
}

/**
 * @brief Set the resampling algorithm.
 * @param[in] mode Resampling mode.
 * @sa resampleMode(), value()
 */
void QwtMatrixRasterData::setResampleMode(ResampleMode mode)
{
	QWT_D(d);
	d->resampleMode = mode;
}

/**
 * @brief Return the resampling algorithm.
 * @return Resampling algorithm.
 * @sa setResampleMode(), value()
 */
QwtMatrixRasterData::ResampleMode QwtMatrixRasterData::resampleMode() const
{
	QWT_DC(d);
	return d->resampleMode;
}

/**
 * @brief Assign the bounding interval for an axis.
 * @details Setting the bounding intervals for the X/Y axis is mandatory to define the positions
 *          for the values of the value matrix. The interval in Z direction defines the possible range
 *          for the values in the matrix, what is f.e used by QwtPlotSpectrogram to map values to colors.
 *          The Z-interval might be the bounding interval of the values in the matrix, but usually it isn't.
 *          (f.e a interval of 0.0-100.0 for values in percentage).
 * @param[in] axis X, Y or Z axis.
 * @param[in] interval Interval.
 * @sa QwtRasterData::interval(), setValueMatrix()
 */
void QwtMatrixRasterData::setInterval(Qt::Axis axis, const QwtInterval& interval)
{
	QWT_D(d);
	if (axis >= 0 && axis <= 2) {
		d->intervals[ axis ] = interval;
		update();
	}
}

/**
 * @brief Return bounding interval for an axis.
 * @param[in] axis Axis to query.
 * @return Bounding interval for the axis.
 * @sa setInterval()
 */
QwtInterval QwtMatrixRasterData::interval(Qt::Axis axis) const
{
	QWT_DC(d);
	if (axis >= 0 && axis <= 2)
		return d->intervals[ axis ];

	return QwtInterval();
}

/**
 * @brief Assign a value matrix.
 * @details The positions of the values are calculated by dividing the bounding rectangle
 *          of the X/Y intervals into equidistant rectangles (pixels).
 *          Each value corresponds to the center of a pixel.
 * @param[in] values Vector of values.
 * @param[in] numColumns Number of columns.
 * @sa valueMatrix(), numColumns(), numRows(), setInterval()
 */
void QwtMatrixRasterData::setValueMatrix(const QVector< double >& values, int numColumns)
{
	QWT_D(d);
	d->values     = values;
	d->numColumns = qMax(numColumns, 0);
	update();
}

/**
 * @brief Return value matrix.
 * @return Value matrix.
 * @sa setValueMatrix(), numColumns(), numRows(), setInterval()
 */
const QVector< double > QwtMatrixRasterData::valueMatrix() const
{
	QWT_DC(d);
	return d->values;
}

/**
 * @brief Change a single value in the matrix.
 * @param[in] row Row index.
 * @param[in] col Column index.
 * @param[in] value New value.
 * @sa value(), setValueMatrix()
 */
void QwtMatrixRasterData::setValue(int row, int col, double value)
{
	QWT_D(d);
	if (row >= 0 && row < d->numRows && col >= 0 && col < d->numColumns) {
		const int index           = row * d->numColumns + col;
		d->values.data()[ index ] = value;
	}
}

/**
 * @brief Return number of columns of the value matrix.
 * @return Number of columns.
 * @sa valueMatrix(), numRows(), setValueMatrix()
 */
int QwtMatrixRasterData::numColumns() const
{
	QWT_DC(d);
	return d->numColumns;
}

/**
 * @brief Return number of rows of the value matrix.
 * @return Number of rows.
 * @sa valueMatrix(), numColumns(), setValueMatrix()
 */
int QwtMatrixRasterData::numRows() const
{
	QWT_DC(d);
	return d->numRows;
}

/**
 * @brief Calculate the pixel hint.
 * @details pixelHint() returns the geometry of a pixel, that can be used to calculate
 *          the resolution and alignment of the plot item, that is representing the data.
 *          - NearestNeighbour: pixelHint() returns the surrounding pixel of the top left value in the matrix.
 *          - BilinearInterpolation: Returns an empty rectangle recommending to render in target device resolution.
 * @param[in] area Requested area, ignored.
 * @return Calculated hint.
 * @sa ResampleMode, setMatrix(), setInterval()
 */
QRectF QwtMatrixRasterData::pixelHint(const QRectF& area) const
{
	QWT_DC(d);
	Q_UNUSED(area)

	QRectF rect;
	if (d->resampleMode == NearestNeighbour) {
		const QwtInterval intervalX = interval(Qt::XAxis);
		const QwtInterval intervalY = interval(Qt::YAxis);
		if (intervalX.isValid() && intervalY.isValid()) {
			rect = QRectF(intervalX.minValue(), intervalY.minValue(), d->dx, d->dy);
		}
	}

	return rect;
}

/**
 * @brief Return the value at a raster position.
 * @param[in] x X value in plot coordinates.
 * @param[in] y Y value in plot coordinates.
 * @return Value at the position.
 * @sa ResampleMode
 */
double QwtMatrixRasterData::value(double x, double y) const
{
	QWT_DC(d);
	const QwtInterval xInterval = interval(Qt::XAxis);
	const QwtInterval yInterval = interval(Qt::YAxis);

	if (!(xInterval.contains(x) && yInterval.contains(y)))
		return qQNaN();

	double value;

	switch (d->resampleMode) {
	case BicubicInterpolation: {
		const double colF = (x - xInterval.minValue()) / d->dx;
		const double rowF = (y - yInterval.minValue()) / d->dy;

		const int col = qRound(colF);
		const int row = qRound(rowF);

		int col0 = col - 2;
		int col1 = col - 1;
		int col2 = col;
		int col3 = col + 1;

		if (col1 < 0)
			col1 = col2;

		if (col0 < 0)
			col0 = col1;

		if (col2 >= d->numColumns)
			col2 = col1;

		if (col3 >= d->numColumns)
			col3 = col2;

		int row0 = row - 2;
		int row1 = row - 1;
		int row2 = row;
		int row3 = row + 1;

		if (row1 < 0)
			row1 = row2;

		if (row0 < 0)
			row0 = row1;

		if (row2 >= d->numRows)
			row2 = row1;

		if (row3 >= d->numRows)
			row3 = row2;

		// First row
		const double v00 = d->value(row0, col0);
		const double v10 = d->value(row0, col1);
		const double v20 = d->value(row0, col2);
		const double v30 = d->value(row0, col3);

		// Second row
		const double v01 = d->value(row1, col0);
		const double v11 = d->value(row1, col1);
		const double v21 = d->value(row1, col2);
		const double v31 = d->value(row1, col3);

		// Third row
		const double v02 = d->value(row2, col0);
		const double v12 = d->value(row2, col1);
		const double v22 = d->value(row2, col2);
		const double v32 = d->value(row2, col3);

		// Fourth row
		const double v03 = d->value(row3, col0);
		const double v13 = d->value(row3, col1);
		const double v23 = d->value(row3, col2);
		const double v33 = d->value(row3, col3);

		value = qwtBicubicInterpolate(
			v00, v10, v20, v30, v01, v11, v21, v31, v02, v12, v22, v32, v03, v13, v23, v33, colF - col + 0.5, rowF - row + 0.5);

		break;
	}
	case BilinearInterpolation: {
		int col1 = qRound((x - xInterval.minValue()) / d->dx) - 1;
		int row1 = qRound((y - yInterval.minValue()) / d->dy) - 1;
		int col2 = col1 + 1;
		int row2 = row1 + 1;

		if (col1 < 0)
			col1 = col2;
		else if (col2 >= d->numColumns)
			col2 = col1;

		if (row1 < 0)
			row1 = row2;
		else if (row2 >= d->numRows)
			row2 = row1;

		const double v11 = d->value(row1, col1);
		const double v21 = d->value(row1, col2);
		const double v12 = d->value(row2, col1);
		const double v22 = d->value(row2, col2);

		const double x2 = xInterval.minValue() + (col2 + 0.5) * d->dx;
		const double y2 = yInterval.minValue() + (row2 + 0.5) * d->dy;

		const double rx = (x2 - x) / d->dx;
		const double ry = (y2 - y) / d->dy;

		const double vr1 = rx * v11 + (1.0 - rx) * v21;
		const double vr2 = rx * v12 + (1.0 - rx) * v22;

		value = ry * vr1 + (1.0 - ry) * vr2;

		break;
	}
	case NearestNeighbour:
	default: {
		int row = int((y - yInterval.minValue()) / d->dy);
		int col = int((x - xInterval.minValue()) / d->dx);

		// In case of intervals, where the maximum is included
		// we get out of bound for row/col, when the value for the
		// maximum is requested. Instead we return the value
		// from the last row/col

		if (row >= d->numRows)
			row = d->numRows - 1;

		if (col >= d->numColumns)
			col = d->numColumns - 1;

		value = d->value(row, col);
	}
	}

	return value;
}

void QwtMatrixRasterData::update()
{
	QWT_D(d);
	d->numRows = 0;
	d->dx      = 0.0;
	d->dy      = 0.0;

	if (d->numColumns > 0) {
		d->numRows = d->values.size() / d->numColumns;

		const QwtInterval xInterval = interval(Qt::XAxis);
		const QwtInterval yInterval = interval(Qt::YAxis);
		if (xInterval.isValid())
			d->dx = xInterval.width() / d->numColumns;
		if (yInterval.isValid())
			d->dy = yInterval.width() / d->numRows;
	}
}

/*** End of inlined file: qwt_matrix_raster_data.cpp ***/


/*** Start of inlined file: qwt_date.cpp ***/
#include <qdebug.h>
#include <qlocale.h>

#include <limits>

#if QT_VERSION >= 0x050000

using QwtJulianDay                              = qint64;
static const QwtJulianDay cs_date_minJulianDayD = Q_INT64_C(-784350574879);
static const QwtJulianDay cs_date_maxJulianDayD = Q_INT64_C(784354017364);

#else

// QDate stores the Julian day as unsigned int, but
// there is QDate::fromJulianDay( int ). That's why
// we have the range [ 1, INT_MAX ]

using QwtJulianDay                              = int;
static const QwtJulianDay cs_date_minJulianDayD = 1;
static const QwtJulianDay cs_date_maxJulianDayD = std::numeric_limits< int >::max();

#endif

static QString qwtExpandedFormat(const QString& format, const QDateTime& dateTime, QwtDate::Week0Type week0Type)
{
	const int week = QwtDate::weekNumber(dateTime.date(), week0Type);

	QString weekNo;
	weekNo.setNum(week);

	QString weekNoWW;
	if (weekNo.length() == 1)
		weekNoWW += QLatin1Char('0');

	weekNoWW += weekNo;

	QString fmt = format;
	fmt.replace(QLatin1String("ww"), weekNoWW);
	fmt.replace(QLatin1Char('w'), weekNo);

	if (week == 1 && dateTime.date().month() != 1) {
		// in case of week 1, we might need to increment the year

		QLatin1String s_yyyy("yyyy");
		QLatin1String s_yy("yy");

		// week 1 might start in the previous year

		bool doReplaceYear = fmt.contains(s_yy);

		if (doReplaceYear) {
			if (fmt.contains('M')) {
				// in case of also having 'M' we have a conflict about
				// which year to show

				doReplaceYear = false;
			} else {
				// in case of also having 'd' or 'dd' we have a conflict about
				// which year to show

				int numD = 0;

				for (int i = 0; i < fmt.size(); i++) {
					if (fmt[ i ] == 'd') {
						numD++;
					} else {
						if (numD > 0 && numD <= 2)
							break;

						numD = 0;
					}
				}

				if (numD > 0 && numD <= 2)
					doReplaceYear = false;
			}
		}

		if (doReplaceYear) {
			const QDate dt(dateTime.date().year() + 1, 1, 1);
			const QString dtString = QLocale().toString(dt, s_yyyy);

			if (fmt.contains(s_yyyy)) {
				fmt.replace(s_yyyy, dtString);
			} else {
				fmt.replace(s_yy, dtString);
			}
		}
	}

	return fmt;
}

static inline Qt::DayOfWeek qwtFirstDayOfWeek()
{
	return QLocale().firstDayOfWeek();
}

static inline void qwtFloorTime(QwtDate::IntervalType intervalType, QDateTime& dt)
{
	// when dt is inside the special hour where DST is ending
	// an hour is not unique. Therefore we have to
	// use UTC time.

	const QTimeZone timeZone = dt.timeZone();
	const bool isLocalTime = (timeZone == qwt::compat::systemTimeZone());

	if (isLocalTime)
		dt = dt.toTimeZone(qwt::compat::utcTimeZone());

	const QTime t = dt.time();
	switch (intervalType) {
	case QwtDate::Second: {
		dt.setTime(QTime(t.hour(), t.minute(), t.second()));
		break;
	}
	case QwtDate::Minute: {
		dt.setTime(QTime(t.hour(), t.minute(), 0));
		break;
	}
	case QwtDate::Hour: {
		dt.setTime(QTime(t.hour(), 0, 0));
		break;
	}
	default:
		break;
	}

	if (isLocalTime)
		dt = dt.toTimeZone(timeZone);
}

static inline QDateTime qwtToTimeZone(const QDateTime& dt, const QTimeZone& timeZone)
{
	if (dt.timeZone() == timeZone)
		return dt;

	const qint64 jd = dt.date().toJulianDay();
	if (jd < 0 || jd >= std::numeric_limits< int >::max()) {
		// the conversion between local time and UTC
		// is internally limited. To avoid
		// overflows we simply ignore the difference
		// for those dates

		QDateTime dt2 = dt;
		dt2.setTimeZone(timeZone);
		return dt2;
	}

	return dt.toTimeZone(timeZone);
}

#if 0

static inline double qwtToJulianDay( int year, int month, int day )
{
	// code from QDate but using doubles to avoid overflows
	// for large values

	const int m1 = ( month - 14 ) / 12;
	const int m2 = ( 367 * ( month - 2 - 12 * m1 ) ) / 12;
	const double y1 = std::floor( ( 4900.0 + year + m1 ) / 100 );

	return std::floor( ( 1461.0 * ( year + 4800 + m1 ) ) / 4 ) + m2
		   - std::floor( ( 3 * y1 ) / 4 ) + day - 32075;
}

static inline qint64 qwtFloorDiv64( qint64 a, int b )
{
	if ( a < 0 )
		a -= b - 1;

	return a / b;
}

static inline qint64 qwtFloorDiv( int a, int b )
{
	if ( a < 0 )
		a -= b - 1;

	return a / b;
}

#endif

static inline QDate qwtToDate(int year, int month = 1, int day = 1)
{
#if QT_VERSION >= 0x050000
	return QDate(year, month, day);
#else
	if (year > 100000) {
		// code from QDate but using doubles to avoid overflows
		// for large values

		const int m1    = (month - 14) / 12;
		const int m2    = (367 * (month - 2 - 12 * m1)) / 12;
		const double y1 = std::floor((4900.0 + year + m1) / 100);

		const double jd = std::floor((1461.0 * (year + 4800 + m1)) / 4) + m2 - std::floor((3 * y1) / 4) + day - 32075;

		if (jd > cs_date_maxJulianDayD) {
			qWarning() << "qwtToDate: overflow";
			return QDate();
		}

		return QDate::fromJulianDay(static_cast< QwtJulianDay >(jd));
	} else {
		return QDate(year, month, day);
	}
#endif
}

/**
 * @brief Convert a Qt::TimeSpec to a QTimeZone
 * @param timeSpec Time specification
 * @param offsetSeconds Offset in seconds (used for Qt::OffsetFromUTC)
 * @return QTimeZone corresponding to the time specification
 */
QTimeZone QwtDate::toTimeZone(Qt::TimeSpec timeSpec, int offsetSeconds)
{
	switch (timeSpec) {
	case Qt::UTC:
		return qwt::compat::utcTimeZone();
	case Qt::LocalTime:
		return qwt::compat::systemTimeZone();
	case Qt::OffsetFromUTC:
		return qwt::compat::offsetTimeZone(offsetSeconds);
	default:
		return qwt::compat::utcTimeZone();
	}
}

/**
 * @brief Translate from double to QDateTime
 *
 * @param value Number of milliseconds since the epoch,
 *              1970-01-01T00:00:00 UTC
 * @param timeZone Time zone
 * @return Datetime value
 *
 * @sa toDouble(), QwtDate::toDateTime(double, Qt::TimeSpec)
 *
 */
QDateTime QwtDate::toDateTime(double value, const QTimeZone& timeZone)
{
	const int msecsPerDay = 86400000;

	const double days = static_cast< qint64 >(std::floor(value / msecsPerDay));

	const double jd = QwtDate::JulianDayForEpoch + days;
	if ((jd > cs_date_maxJulianDayD) || (jd < cs_date_minJulianDayD)) {
		qWarning() << "QwtDate::toDateTime: overflow";
		return QDateTime();
	}

	const QDate d = QDate::fromJulianDay(static_cast< QwtJulianDay >(jd));

	const int msecs = static_cast< int >(value - days * msecsPerDay);

	static const QTime timeNull(0, 0, 0, 0);

	QDateTime dt(d, timeNull.addMSecs(msecs), qwt::compat::utcTimeZone());

	if (timeZone != qwt::compat::utcTimeZone())
		dt = qwtToTimeZone(dt, timeZone);

	return dt;
}

/**
 * @brief Translate from double to QDateTime
 *
 * @param value Number of milliseconds since the epoch,
 *              1970-01-01T00:00:00 UTC
 * @param timeSpec Time specification
 * @return Datetime value
 *
 * @sa toDouble(), QDateTime::setMSecsSinceEpoch()
 * @note The return datetime for Qt::OffsetFromUTC will be Qt::UTC
 *
 */
QDateTime QwtDate::toDateTime(double value, Qt::TimeSpec timeSpec)
{
	return QwtDate::toDateTime(value, QwtDate::toTimeZone(timeSpec));
}

/**
 * @brief Translate from QDateTime to double
 *
 * @param dateTime Datetime value
 * @return Number of milliseconds since 1970-01-01T00:00:00 UTC has passed.
 *
 * @sa toDateTime(), QDateTime::toMSecsSinceEpoch()
 * @warning For values very far below or above 1970-01-01 UTC rounding errors
 *          will happen due to the limited significance of a double.
 *
 */
double QwtDate::toDouble(const QDateTime& dateTime)
{
	const int msecsPerDay = 86400000;

	const QDateTime dt = qwtToTimeZone(dateTime, qwt::compat::utcTimeZone());

	const double days = dt.date().toJulianDay() - QwtDate::JulianDayForEpoch;

	const QTime time  = dt.time();
	const double secs = 3600.0 * time.hour() + 60.0 * time.minute() + time.second();

	return days * msecsPerDay + time.msec() + 1000.0 * secs;
}

/**
 * @brief Ceil a datetime according the interval type
 *
 * @param dateTime Datetime value
 * @param intervalType Interval type, how to ceil.
 *                     F.e. when intervalType = QwtDate::Months, the result
 *                     will be ceiled to the next beginning of a month
 * @return Ceiled datetime
 * @sa floor()
 *
 */
QDateTime QwtDate::ceil(const QDateTime& dateTime, IntervalType intervalType)
{
	if (dateTime.date() >= QwtDate::maxDate())
		return dateTime;

	QDateTime dt = dateTime;

	switch (intervalType) {
	case QwtDate::Millisecond: {
		break;
	}
	case QwtDate::Second: {
		qwtFloorTime(QwtDate::Second, dt);
		if (dt < dateTime)
			dt = dt.addSecs(1);

		break;
	}
	case QwtDate::Minute: {
		qwtFloorTime(QwtDate::Minute, dt);
		if (dt < dateTime)
			dt = dt.addSecs(60);

		break;
	}
	case QwtDate::Hour: {
		qwtFloorTime(QwtDate::Hour, dt);
		if (dt < dateTime)
			dt = dt.addSecs(3600);

		break;
	}
	case QwtDate::Day: {
		dt.setTime(QTime(0, 0));
		if (dt < dateTime)
			dt = dt.addDays(1);

		break;
	}
	case QwtDate::Week: {
		dt.setTime(QTime(0, 0));
		if (dt < dateTime)
			dt = dt.addDays(1);

		int days = qwtFirstDayOfWeek() - dt.date().dayOfWeek();
		if (days < 0)
			days += 7;

		dt = dt.addDays(days);

		break;
	}
	case QwtDate::Month: {
		dt.setTime(QTime(0, 0));
		dt.setDate(qwtToDate(dateTime.date().year(), dateTime.date().month()));

		if (dt < dateTime)
			dt = dt.addMonths(1);

		break;
	}
	case QwtDate::Year: {
		dt.setTime(QTime(0, 0));

		const QDate d = dateTime.date();

		int year = d.year();
		if (d.month() > 1 || d.day() > 1 || !dateTime.time().isNull())
			year++;

		if (year == 0)
			year++;  // there is no year 0

		dt.setDate(qwtToDate(year));
		break;
	}
	}

	return dt;
}

/**
 * @brief Floor a datetime according the interval type
 *
 * @param dateTime Datetime value
 * @param intervalType Interval type, how to floor.
 *                     F.e. when intervalType = QwtDate::Months,
 *                     the result will be floored to the beginning of a month
 * @return Floored datetime
 * @sa ceil()
 *
 */
QDateTime QwtDate::floor(const QDateTime& dateTime, IntervalType intervalType)
{
	if (dateTime.date() <= QwtDate::minDate())
		return dateTime;

	QDateTime dt = dateTime;

	switch (intervalType) {
	case QwtDate::Millisecond: {
		break;
	}
	case QwtDate::Second:
	case QwtDate::Minute:
	case QwtDate::Hour: {
		qwtFloorTime(intervalType, dt);
		break;
	}
	case QwtDate::Day: {
		dt.setTime(QTime(0, 0));
		break;
	}
	case QwtDate::Week: {
		dt.setTime(QTime(0, 0));

		int days = dt.date().dayOfWeek() - qwtFirstDayOfWeek();
		if (days < 0)
			days += 7;

		dt = dt.addDays(-days);

		break;
	}
	case QwtDate::Month: {
		dt.setTime(QTime(0, 0));

		const QDate date = qwtToDate(dt.date().year(), dt.date().month());
		dt.setDate(date);

		break;
	}
	case QwtDate::Year: {
		dt.setTime(QTime(0, 0));

		const QDate date = qwtToDate(dt.date().year());
		dt.setDate(date);

		break;
	}
	}

	return dt;
}

/**
 * @brief Minimum for the supported date range
 *
 * The range of valid dates depends on how QDate stores the
 * Julian day internally.
 *
 * - For Qt4 it is "Tue Jan 2 -4713"
 * - For Qt5 it is "Thu Jan 1 -2147483648"
 *
 * @return minimum of the date range
 * @sa maxDate()
 *
 */
QDate QwtDate::minDate()
{
	static QDate date;
	if (!date.isValid())
		date = QDate::fromJulianDay(cs_date_minJulianDayD);

	return date;
}

/**
 * @brief Maximum for the supported date range
 *
 * The range of valid dates depends on how QDate stores the
 * Julian day internally.
 *
 * - For Qt4 it is "Tue Jun 3 5874898"
 * - For Qt5 it is "Tue Dec 31 2147483647"
 *
 * @return maximum of the date range
 * @sa minDate()
 * @note The maximum differs between Qt4 and Qt5
 *
 */
QDate QwtDate::maxDate()
{
	static QDate date;
	if (!date.isValid())
		date = QDate::fromJulianDay(cs_date_maxJulianDayD);

	return date;
}

/**
 * @brief Date of the first day of the first week for a year
 *
 * The first day of a week depends on the current locale
 * ( QLocale::firstDayOfWeek() ).
 *
 * @param year Year
 * @param type Option how to identify the first week
 * @return First day of week 0
 *
 * @sa QLocale::firstDayOfWeek(), weekNumber()
 *
 */
QDate QwtDate::dateOfWeek0(int year, Week0Type type)
{
	const Qt::DayOfWeek firstDayOfWeek = qwtFirstDayOfWeek();

	QDate dt0(year, 1, 1);

	// floor to the first day of the week
	int days = dt0.dayOfWeek() - firstDayOfWeek;
	if (days < 0)
		days += 7;

	dt0 = dt0.addDays(-days);

	if (type == QwtDate::FirstThursday) {
		// according to ISO 8601 the first week is defined
		// by the first Thursday.

		int d = Qt::Thursday - firstDayOfWeek;
		if (d < 0)
			d += 7;

		if (dt0.addDays(d).year() < year)
			dt0 = dt0.addDays(7);
	}

	return dt0;
}

/**
 * @brief Find the week number of a date
 *
 * - QwtDate::FirstThursday: Corresponding to ISO 8601 ( see QDate::weekNumber() ).
 * - QwtDate::FirstDay: Number of weeks that have begun since dateOfWeek0().
 *
 * @param date Date
 * @param type Option how to identify the first week
 *
 * @return Week number, starting with 1
 *
 */
int QwtDate::weekNumber(const QDate& date, Week0Type type)
{
	int weekNo;

	if (type == QwtDate::FirstDay) {
		QDate day0;

		if (date.month() == 12 && date.day() >= 24) {
			// week 1 usually starts in the previous years.
			// and we have to check if we are already there

			day0 = dateOfWeek0(date.year() + 1, type);
			if (day0.daysTo(date) < 0)
				day0 = dateOfWeek0(date.year(), type);
		} else {
			day0 = dateOfWeek0(date.year(), type);
		}

		weekNo = day0.daysTo(date) / 7 + 1;
	} else {
		weekNo = date.weekNumber();
	}

	return weekNo;
}

/**
 * @brief Offset in seconds from Coordinated Universal Time
 *
 * The offset depends on the time specification of dateTime:
 *
 * - Qt::UTC: 0, dateTime has no offset
 * - Qt::OffsetFromUTC: returns dateTime.offsetFromUtc()
 * - Qt::LocalTime: number of seconds from the UTC
 *
 * For Qt::LocalTime the offset depends on the timezone and
 * daylight savings.
 *
 * @param dateTime Datetime value
 * @return Offset in seconds
 *
 */
int QwtDate::utcOffset(const QDateTime& dateTime)
{
	return dateTime.offsetFromUtc();
}

/**
 * @brief Translate a datetime into a string
 *
 * Beside the format expressions documented in QDateTime::toString()
 * the following expressions are supported:
 *
 * - w: week number ( 1 - 53 )
 * - ww: week number with a leading zero ( 01 - 53 )
 *
 * As week 1 usually starts in the previous year a special rule
 * is applied for formats, where the year is expected to match the
 * week number - even if the date belongs to the previous year.
 *
 * @param dateTime Datetime value
 * @param format Format string
 * @param week0Type Specification of week 0
 *
 * @return Datetime string
 * @sa QDateTime::toString(), weekNumber(), QwtDateScaleDraw
 *
 */
QString QwtDate::toString(const QDateTime& dateTime, const QString& format, Week0Type week0Type)
{
	QString fmt = format;
	if (fmt.contains('w')) {
		fmt = qwtExpandedFormat(fmt, dateTime, week0Type);
	}

	return QLocale().toString(dateTime, fmt);
}

/*** End of inlined file: qwt_date.cpp ***/


/*** Start of inlined file: qwt_bezier.cpp ***/
#include <qpolygon.h>
#include <qstack.h>

namespace
{
class BezierData
{
public:
	inline BezierData()
	{
		// default constructor with uninitialized points
	}

	inline BezierData(const QPointF& p1, const QPointF& cp1, const QPointF& cp2, const QPointF& p2)
		: m_x1(p1.x()), m_y1(p1.y()), m_cx1(cp1.x()), m_cy1(cp1.y()), m_cx2(cp2.x()), m_cy2(cp2.y()), m_x2(p2.x()), m_y2(p2.y())
	{
	}

	static inline double minFlatness(double tolerance)
	{
		// we can simplify the tolerance criterion check in
		// the subdivision loop, by precalculating some
		// flatness value.

		return 16 * (tolerance * tolerance);
	}

	inline double flatness() const
	{
		// algo by Roger Willcocks ( http://www.rops.org )

		const double ux = 3.0 * m_cx1 - 2.0 * m_x1 - m_x2;
		const double uy = 3.0 * m_cy1 - 2.0 * m_y1 - m_y2;
		const double vx = 3.0 * m_cx2 - 2.0 * m_x2 - m_x1;
		const double vy = 3.0 * m_cy2 - 2.0 * m_y2 - m_y1;

		const double ux2 = ux * ux;
		const double uy2 = uy * uy;

		const double vx2 = vx * vx;
		const double vy2 = vy * vy;

		return qwtMaxF(ux2, vx2) + qwtMaxF(uy2, vy2);
	}

	inline BezierData subdivided()
	{
		BezierData bz;

		const double c1 = midValue(m_cx1, m_cx2);

		bz.m_cx1 = midValue(m_x1, m_cx1);
		m_cx2    = midValue(m_cx2, m_x2);
		bz.m_x1  = m_x1;
		bz.m_cx2 = midValue(bz.m_cx1, c1);
		m_cx1    = midValue(c1, m_cx2);
		bz.m_x2 = m_x1 = midValue(bz.m_cx2, m_cx1);

		const double c2 = midValue(m_cy1, m_cy2);

		bz.m_cy1 = midValue(m_y1, m_cy1);
		m_cy2    = midValue(m_cy2, m_y2);
		bz.m_y1  = m_y1;
		bz.m_cy2 = midValue(bz.m_cy1, c2);
		m_cy1    = midValue(m_cy2, c2);
		bz.m_y2 = m_y1 = midValue(bz.m_cy2, m_cy1);

		return bz;
	}

	inline QPointF p2() const
	{
		return QPointF(m_x2, m_y2);
	}

private:
	inline double midValue(double v1, double v2)
	{
		return 0.5 * (v1 + v2);
	}

	double m_x1, m_y1;
	double m_cx1, m_cy1;
	double m_cx2, m_cy2;
	double m_x2, m_y2;
};
}

/**
 * @brief Constructor
 * @param tolerance Termination criterion for the subdivision
 * @sa setTolerance()
 */
QwtBezier::QwtBezier(double tolerance)
	: m_tolerance(qwtMaxF(tolerance, 0.0)), m_flatness(BezierData::minFlatness(m_tolerance))
{
}

/**
 * @brief Destructor
 */
QwtBezier::~QwtBezier()
{
}

/**
 * @brief Set the tolerance for curve subdivision
 * @details The tolerance is a measurement for the flatness of a curve.
 *          A curve with a flatness below the tolerance is considered as being flat,
 *          terminating the subdivision algorithm.
 *          When interpolating a Bezier curve to render it as a sequence of lines
 *          to some sort of raster (e.g., to screen), a value of 0.5 of the pixel size
 *          is a good value for the tolerance.
 * @param tolerance Termination criterion for the subdivision
 * @sa tolerance()
 */
void QwtBezier::setTolerance(double tolerance)
{
	m_tolerance = qwtMaxF(tolerance, 0.0);
	m_flatness  = BezierData::minFlatness(m_tolerance);
}

/**
 * @brief Interpolate a Bézier curve by a polygon
 * @param p1 Start point
 * @param cp1 First control point
 * @param cp2 Second control point
 * @param p2 End point
 * @return Interpolating polygon
 */
QPolygonF QwtBezier::toPolygon(const QPointF& p1, const QPointF& cp1, const QPointF& cp2, const QPointF& p2) const
{
	QPolygonF polygon;

	if (m_flatness > 0.0) {
		// a flatness of 0.0 is not achievable
		appendToPolygon(p1, cp1, cp2, p2, polygon);
	}

	return polygon;
}

/**
 * @brief Interpolate a Bézier curve by adding points to a polygon
 * @details appendToPolygon() is tailored for accumulating points from a sequence
 *          of Bézier curves, such as those created by spline interpolation.
 * @param p1 Start point
 * @param cp1 First control point
 * @param cp2 Second control point
 * @param p2 End point
 * @param polygon Polygon where the interpolating points are added
 * @note If the last point of the incoming polygon matches p1, it won't be inserted a second time.
 */
void QwtBezier::appendToPolygon(const QPointF& p1, const QPointF& cp1, const QPointF& cp2, const QPointF& p2, QPolygonF& polygon) const
{
	if (m_flatness <= 0.0) {
		// a flatness of 0.0 is not achievable
		return;
	}

	if (polygon.isEmpty() || polygon.last() != p1)
		polygon += p1;

	// to avoid deep stacks we convert the recursive algo
	// to something iterative, where the parameters of the
	// recursive class are pushed to a stack instead

	QStack< BezierData > stack;
	stack.push(BezierData(p1, cp1, cp2, p2));

	while (true) {
		BezierData& bz = stack.top();

		if (bz.flatness() < m_flatness) {
			if (stack.size() == 1) {
				polygon += p2;
				return;
			}

			polygon += bz.p2();
			stack.pop();
		} else {
			stack.push(bz.subdivided());
		}
	}
}

/**
 * @brief Find a point on a Bézier curve
 * @param p1 Start point
 * @param cp1 First control point
 * @param cp2 Second control point
 * @param p2 End point
 * @param t Parameter value in range [0,1]
 * @return Point on the curve
 */
QPointF QwtBezier::pointAt(const QPointF& p1, const QPointF& cp1, const QPointF& cp2, const QPointF& p2, double t)
{
	const double d1 = 3.0 * t;
	const double d2 = 3.0 * t * t;
	const double d3 = t * t * t;
	const double s  = 1.0 - t;

	const double x = ((s * p1.x() + d1 * cp1.x()) * s + d2 * cp2.x()) * s + d3 * p2.x();
	const double y = ((s * p1.y() + d1 * cp1.y()) * s + d2 * cp2.y()) * s + d3 * p2.y();

	return QPointF(x, y);
}

/*** End of inlined file: qwt_bezier.cpp ***/


/*** Start of inlined file: qwt_point_polar.cpp ***/
#if QT_VERSION >= 0x050200

static QwtPointPolar qwtPointToPolar(const QPointF& point)
{
	return QwtPointPolar(point);
}

#endif

namespace
{
static const struct RegisterQwtPointPolar
{
	inline RegisterQwtPointPolar()
	{
		qRegisterMetaType< QwtPointPolar >();

#if QT_VERSION >= 0x050200
		QMetaType::registerConverter< QPointF, QwtPointPolar >(qwtPointToPolar);
		QMetaType::registerConverter< QwtPointPolar, QPointF >(&QwtPointPolar::toPoint);
#endif
	}

} qwtRegisterQwtPointPolar;
}

/**
 * @brief Convert and assign values from a point in Cartesian coordinates
 *
 * @param[in] p Point in Cartesian coordinates
 *
 * @sa setPoint(), toPoint()
 *
 */
QwtPointPolar::QwtPointPolar(const QPointF& p)
{
	m_radius  = std::sqrt(qwtSqr(p.x()) + qwtSqr(p.y()));
	m_azimuth = std::atan2(p.y(), p.x());
}

/**
 * @brief Convert and assign values from a point in Cartesian coordinates
 *
 * @param[in] p Point in Cartesian coordinates
 *
 * @sa QwtPointPolar(QPointF), toPoint()
 *
 */
void QwtPointPolar::setPoint(const QPointF& p)
{
	m_radius  = std::sqrt(qwtSqr(p.x()) + qwtSqr(p.y()));
	m_azimuth = std::atan2(p.y(), p.x());
}

/**
 * @brief Convert and return values in Cartesian coordinates
 *
 * @return Converted point in Cartesian coordinates
 *
 * @note Invalid or null points will be returned as QPointF(0.0, 0.0)
 *
 * @sa isValid(), isNull()
 *
 */
QPointF QwtPointPolar::toPoint() const
{
	if (m_radius <= 0.0)
		return QPointF(0.0, 0.0);

	const double x = m_radius * std::cos(m_azimuth);
	const double y = m_radius * std::sin(m_azimuth);

	return QPointF(x, y);
}

/**
 * @brief Compare 2 points
 *
 * @details Two points are equal to each other if radius and
 *          azimuth-coordinates are the same. Points are not equal, when
 *          the azimuth differs, but other.azimuth() == azimuth() % (2 * PI).
 *
 * @return True if the point is equal to other; otherwise return false.
 *
 * @sa normalized()
 *
 */
bool QwtPointPolar::operator==(const QwtPointPolar& other) const
{
	return m_radius == other.m_radius && m_azimuth == other.m_azimuth;
}

/**
 * @brief Compare 2 points
 *
 * @details Two points are equal to each other if radius and
 *          azimuth-coordinates are the same. Points are not equal, when
 *          the azimuth differs, but other.azimuth() == azimuth() % (2 * PI).
 *
 * @return True if the point is not equal to other; otherwise return false.
 *
 * @sa normalized()
 *
 */
bool QwtPointPolar::operator!=(const QwtPointPolar& other) const
{
	return m_radius != other.m_radius || m_azimuth != other.m_azimuth;
}

/**
 * @brief Normalize radius and azimuth
 *
 * @details When the radius is < 0.0 it is set to 0.0.
 *          The azimuth is a value >= 0.0 and < 2 * M_PI.
 *
 * @return Normalized point
 *
 */
QwtPointPolar QwtPointPolar::normalized() const
{
	const double radius = qwtMaxF(m_radius, 0.0);

	double azimuth = m_azimuth;
	if (azimuth < -2.0 * M_PI || azimuth >= 2 * M_PI)
		azimuth = std::fmod(m_azimuth, 2 * M_PI);

	if (azimuth < 0.0)
		azimuth += 2 * M_PI;

	return QwtPointPolar(azimuth, radius);
}

#ifndef QT_NO_DEBUG_STREAM

#include <qdebug.h>

QDebug operator<<(QDebug debug, const QwtPointPolar& point)
{
	debug.nospace() << "QwtPointPolar(" << point.azimuth() << "," << point.radius() << ")";

	return debug.space();
}

#endif

/*** End of inlined file: qwt_point_polar.cpp ***/


/*** Start of inlined file: qwt_clipper.cpp ***/
#include <qpolygon.h>
#include <qrect.h>

#include <algorithm>

namespace QwtClip
{
// some templates used for inlining
template< class Point, typename T >
class LeftEdge;
template< class Point, typename T >
class RightEdge;
template< class Point, typename T >
class TopEdge;
template< class Point, typename T >
class BottomEdge;
}

template< class Point, typename Value >
class QwtClip::LeftEdge
{
public:
	inline LeftEdge(Value x1, Value, Value, Value) : m_x1(x1)
	{
	}

	inline bool isInside(const Point& p) const
	{
		return p.x() >= m_x1;
	}

	inline Point intersection(const Point& p1, const Point& p2) const
	{
		double dy = (p1.y() - p2.y()) / double(p1.x() - p2.x());
		return Point(m_x1, static_cast< Value >(p2.y() + (m_x1 - p2.x()) * dy));
	}

private:
	const Value m_x1;
};

template< class Point, typename Value >
class QwtClip::RightEdge
{
public:
	inline RightEdge(Value, Value x2, Value, Value) : m_x2(x2)
	{
	}

	inline bool isInside(const Point& p) const
	{
		return p.x() <= m_x2;
	}

	inline Point intersection(const Point& p1, const Point& p2) const
	{
		double dy = (p1.y() - p2.y()) / double(p1.x() - p2.x());
		return Point(m_x2, static_cast< Value >(p2.y() + (m_x2 - p2.x()) * dy));
	}

private:
	const Value m_x2;
};

template< class Point, typename Value >
class QwtClip::TopEdge
{
public:
	inline TopEdge(Value, Value, Value y1, Value) : m_y1(y1)
	{
	}

	inline bool isInside(const Point& p) const
	{
		return p.y() >= m_y1;
	}

	inline Point intersection(const Point& p1, const Point& p2) const
	{
		double dx = (p1.x() - p2.x()) / double(p1.y() - p2.y());
		return Point(static_cast< Value >(p2.x() + (m_y1 - p2.y()) * dx), m_y1);
	}

private:
	const Value m_y1;
};

template< class Point, typename Value >
class QwtClip::BottomEdge
{
public:
	inline BottomEdge(Value, Value, Value, Value y2) : m_y2(y2)
	{
	}

	inline bool isInside(const Point& p) const
	{
		return p.y() <= m_y2;
	}

	inline Point intersection(const Point& p1, const Point& p2) const
	{
		double dx = (p1.x() - p2.x()) / double(p1.y() - p2.y());
		return Point(static_cast< Value >(p2.x() + (m_y2 - p2.y()) * dx), m_y2);
	}

private:
	const Value m_y2;
};

using namespace QwtClip;

template< class Polygon, class Rect, typename T >
class QwtPolygonClipper
{
	using Point = typename Polygon::value_type;

public:
	explicit QwtPolygonClipper(const Rect& clipRect) : m_clipRect(clipRect)
	{
	}

	void clipPolygon(Polygon& points1, bool closePolygon) const
	{
#if 0
		if ( m_clipRect.contains( points1.boundingRect() ) )
			return polygon;
#endif

		Polygon points2;
		points2.reserve(qMin(256, points1.size()));

		clipEdge< LeftEdge< Point, T > >(closePolygon, points1, points2);
		clipEdge< RightEdge< Point, T > >(closePolygon, points2, points1);
		clipEdge< TopEdge< Point, T > >(closePolygon, points1, points2);
		clipEdge< BottomEdge< Point, T > >(closePolygon, points2, points1);
	}

private:
	template< class Edge >
	inline void clipEdge(bool closePolygon, const Polygon& points, Polygon& clippedPoints) const
	{
		clippedPoints.clear();

		if (points.size() < 2) {
			if (points.size() == 1)
				clippedPoints += points[ 0 ];

			return;
		}

		const Edge edge(
			m_clipRect.x(), m_clipRect.x() + m_clipRect.width(), m_clipRect.y(), m_clipRect.y() + m_clipRect.height());

		if (!closePolygon) {
			const Point& p1 = points.first();

			if (edge.isInside(p1))
				clippedPoints += p1;
		} else {
			const Point& p1 = points.first();
			const Point& p2 = points.last();

			if (edge.isInside(p1)) {
				if (!edge.isInside(p2))
					clippedPoints += edge.intersection(p1, p2);

				clippedPoints += p1;
			} else if (edge.isInside(p2)) {
				clippedPoints += edge.intersection(p1, p2);
			}
		}

		const uint nPoints = points.size();
		const Point* p     = points.constData();

		for (uint i = 1; i < nPoints; i++) {
			const Point& p1 = p[ i ];
			const Point& p2 = p[ i - 1 ];

			if (edge.isInside(p1)) {
				if (!edge.isInside(p2))
					clippedPoints += edge.intersection(p1, p2);

				clippedPoints += p1;
			} else if (edge.isInside(p2)) {
				clippedPoints += edge.intersection(p1, p2);
			}
		}
	}

	const Rect m_clipRect;
};

class QwtCircleClipper
{
public:
	explicit QwtCircleClipper(const QRectF& r);
	QVector< QwtInterval > clipCircle(const QPointF&, double radius) const;

private:
	enum Edge
	{
		Left,
		Top,
		Right,
		Bottom,

		NEdges
	};

	QVector< QPointF > cuttingPoints(Edge, const QPointF& pos, double radius) const;

	double toAngle(const QPointF&, const QPointF&) const;

	const QRectF m_rect;
};

QwtCircleClipper::QwtCircleClipper(const QRectF& r) : m_rect(r)
{
}

QVector< QwtInterval > QwtCircleClipper::clipCircle(const QPointF& pos, double radius) const
{
	// using QVarLengthArray TODO ...

	QVector< double > angles;
	for (int edge = 0; edge < NEdges; edge++) {
		const QVector< QPointF > points = cuttingPoints(static_cast< Edge >(edge), pos, radius);
		for (const QPointF& point : points)
			angles += toAngle(pos, point);
	}

	QVector< QwtInterval > intv;
	if (angles.isEmpty()) {
		QRectF cRect(0, 0, 2 * radius, 2 * radius);
		cRect.moveCenter(pos);
		if (m_rect.contains(cRect))
			intv += QwtInterval(0.0, 2 * M_PI);

		return intv;
	}

	std::sort(angles.begin(), angles.end());

	// A circle passing exactly through a corner is reported by both adjacent
	// edges, with a few ulp of difference. Merging such duplicates keeps the
	// sequence of crossing points alternating (in/out) - without it a corner
	// duplicate produces a zero length arc and a 1 ulp dependent pairing.
	const double angleTolerance = 1e-9;
	for (int i = angles.size() - 1; i > 0; i--) {
		if (angles[ i ] - angles[ i - 1 ] <= angleTolerance)
			angles.remove(i);
	}
	// the first and the last angle can be duplicates as well (0 vs 2*pi)
	if (angles.size() > 1 && angles.first() + 2 * M_PI - angles.last() <= angleTolerance)
		angles.removeLast();

	// Classify every angular segment - including the wrap around one - by
	// testing its midpoint: a segment belongs to the visible arcs, when its
	// midpoint is inside the clip rectangle. Consecutive segments alternate
	// for a convex clip rectangle, and unlike testing a single segment the
	// classification stays local, so duplicated or missing cutting points
	// (tangent circles) cannot flip the result for all other segments.
	for (int i = 0; i < angles.size(); i++) {
		const double from = angles[ i ];
		const double to   = (i + 1 < angles.size()) ? angles[ i + 1 ] : angles.first() + 2 * M_PI;

		const double mid = from + 0.5 * (to - from);
		if (m_rect.contains(qwtPolar2Pos(pos, radius, mid)))
			intv += QwtInterval(from, to);
	}

	return intv;
}

double QwtCircleClipper::toAngle(const QPointF& from, const QPointF& to) const
{
	if (from.x() == to.x()) {
		// qwtPolar2Pos() maps positive angles above the center (y grows down)
		return (to.y() <= from.y()) ? M_PI / 2.0 : 3 * M_PI / 2.0;
	}

	const double m = qAbs((to.y() - from.y()) / (to.x() - from.x()));

	double angle = std::atan(m);
	if (to.x() > from.x()) {
		if (to.y() > from.y())
			angle = 2 * M_PI - angle;
	} else {
		if (to.y() > from.y())
			angle = M_PI + angle;
		else
			angle = M_PI - angle;
	}

	return angle;
}

QVector< QPointF > QwtCircleClipper::cuttingPoints(Edge edge, const QPointF& pos, double radius) const
{
	QVector< QPointF > points;

	if (edge == Left || edge == Right) {
		const double x = (edge == Left) ? m_rect.left() : m_rect.right();
		if (qAbs(pos.x() - x) < radius) {
			const double off  = std::sqrt(qwtSqr(radius) - qwtSqr(pos.x() - x));
			const double m_y1 = pos.y() + off;
			if (m_y1 >= m_rect.top() && m_y1 <= m_rect.bottom())
				points += QPointF(x, m_y1);

			const double m_y2 = pos.y() - off;
			if (m_y2 >= m_rect.top() && m_y2 <= m_rect.bottom())
				points += QPointF(x, m_y2);
		}
	} else {
		const double y = (edge == Top) ? m_rect.top() : m_rect.bottom();
		if (qAbs(pos.y() - y) < radius) {
			const double off = std::sqrt(qwtSqr(radius) - qwtSqr(pos.y() - y));
			const double x1  = pos.x() + off;
			if (x1 >= m_rect.left() && x1 <= m_rect.right())
				points += QPointF(x1, y);

			const double m_x2 = pos.x() - off;
			if (m_x2 >= m_rect.left() && m_x2 <= m_rect.right())
				points += QPointF(m_x2, y);
		}
	}
	return points;
}

/**
 * @brief Sutherland-Hodgman polygon clipping algorithm
 * @param clipRect Clip rectangle
 * @param polygon Polygon to be clipped (modified in place)
 * @param closePolygon True if the polygon is closed
 */
void QwtClipper::clipPolygon(const QRectF& clipRect, QPolygon& polygon, bool closePolygon)
{
	const int minX = qCeil(clipRect.left());
	const int maxX = qFloor(clipRect.right());
	const int minY = qCeil(clipRect.top());
	const int maxY = qFloor(clipRect.bottom());

	const QRect r(minX, minY, maxX - minX, maxY - minY);

	QwtPolygonClipper< QPolygon, QRect, int > clipper(r);
	clipper.clipPolygon(polygon, closePolygon);
}

/**
 * @brief Sutherland-Hodgman polygon clipping algorithm (integer coordinates)
 * @param clipRect Clip rectangle
 * @param polygon Polygon to be clipped (modified in place)
 * @param closePolygon True if the polygon is closed
 */
void QwtClipper::clipPolygon(const QRect& clipRect, QPolygon& polygon, bool closePolygon)
{
	QwtPolygonClipper< QPolygon, QRect, int > clipper(clipRect);
	clipper.clipPolygon(polygon, closePolygon);
}

/**
 * @brief Sutherland-Hodgman polygon clipping algorithm (float coordinates)
 * @param clipRect Clip rectangle
 * @param polygon Polygon to be clipped (modified in place)
 * @param closePolygon True if the polygon is closed
 */
void QwtClipper::clipPolygonF(const QRectF& clipRect, QPolygonF& polygon, bool closePolygon)
{
	QwtPolygonClipper< QPolygonF, QRectF, double > clipper(clipRect);
	clipper.clipPolygon(polygon, closePolygon);
}

/**
 * @brief Return clipped polygon (float rectangle)
 * @param clipRect Clip rectangle
 * @param polygon Polygon to clip
 * @param closePolygon True if the polygon is closed
 * @return Clipped polygon
 */
QPolygon QwtClipper::clippedPolygon(const QRectF& clipRect, const QPolygon& polygon, bool closePolygon)
{
	QPolygon points(polygon);
	clipPolygon(clipRect, points, closePolygon);

	return points;
}
/**
 * @brief Return clipped polygon (integer rectangle)
 * @param clipRect Clip rectangle
 * @param polygon Polygon to clip
 * @param closePolygon True if the polygon is closed
 * @return Clipped polygon
 */
QPolygon QwtClipper::clippedPolygon(const QRect& clipRect, const QPolygon& polygon, bool closePolygon)
{
	QPolygon points(polygon);
	clipPolygon(clipRect, points, closePolygon);

	return points;
}

/**
 * @brief Return clipped float polygon
 * @param clipRect Clip rectangle
 * @param polygon Polygon to clip
 * @param closePolygon True if the polygon is closed
 * @return Clipped polygon
 */
QPolygonF QwtClipper::clippedPolygonF(const QRectF& clipRect, const QPolygonF& polygon, bool closePolygon)
{
	QPolygonF points(polygon);
	clipPolygonF(clipRect, points, closePolygon);

	return points;
}

/**
 * @brief Clip circle and return arcs as intervals
 * @details clipCircle() divides a circle into intervals of angles representing arcs
 *          of the circle. When the circle is completely inside the clip rectangle,
 *          an interval [0.0, 2π] is returned.
 * @param clipRect Clip rectangle
 * @param center Center of the circle
 * @param radius Radius of the circle
 * @return Arcs of the circle as angle intervals
 */
QVector< QwtInterval > QwtClipper::clipCircle(const QRectF& clipRect, const QPointF& center, double radius)
{
	QwtCircleClipper clipper(clipRect);
	return clipper.clipCircle(center, radius);
}

/*** End of inlined file: qwt_clipper.cpp ***/


/*** Start of inlined file: qwt_scale_div.cpp ***/
#include <algorithm>

/**
 * @brief Construct a division without ticks
 *
 * @param lowerBound First boundary
 * @param upperBound Second boundary
 *
 * @note lowerBound might be greater than upperBound for inverted scales
 *
 */
QwtScaleDiv::QwtScaleDiv(double lowerBound, double upperBound) : m_lowerBound(lowerBound), m_upperBound(upperBound)
{
}

/**
 * @brief Construct a scale division
 *
 * @param interval Interval
 * @param ticks List of major, medium and minor ticks
 *
 */
QwtScaleDiv::QwtScaleDiv(const QwtInterval& interval, QList< double > ticks[ NTickTypes ])
	: m_lowerBound(interval.minValue()), m_upperBound(interval.maxValue())
{
	for (int i = 0; i < NTickTypes; i++)
		m_ticks[ i ] = ticks[ i ];
}

/**
 * @brief Construct a scale division
 *
 * @param lowerBound First boundary
 * @param upperBound Second boundary
 * @param ticks List of major, medium and minor ticks
 *
 * @note lowerBound might be greater than upperBound for inverted scales
 *
 */
QwtScaleDiv::QwtScaleDiv(double lowerBound, double upperBound, QList< double > ticks[ NTickTypes ])
	: m_lowerBound(lowerBound), m_upperBound(upperBound)
{
	for (int i = 0; i < NTickTypes; i++)
		m_ticks[ i ] = ticks[ i ];
}

/**
 * @brief Construct a scale division
 *
 * @param lowerBound First boundary
 * @param upperBound Second boundary
 * @param minorTicks List of minor ticks
 * @param mediumTicks List of medium ticks
 * @param majorTicks List of major ticks
 *
 * @note lowerBound might be greater than upperBound for inverted scales
 *
 */
QwtScaleDiv::QwtScaleDiv(double lowerBound,
						 double upperBound,
						 const QList< double >& minorTicks,
						 const QList< double >& mediumTicks,
						 const QList< double >& majorTicks)
	: m_lowerBound(lowerBound), m_upperBound(upperBound)
{
	m_ticks[ MinorTick ]  = minorTicks;
	m_ticks[ MediumTick ] = mediumTicks;
	m_ticks[ MajorTick ]  = majorTicks;
}

/**
 * @brief Copy constructor
 */
QwtScaleDiv::QwtScaleDiv(const QwtScaleDiv&) = default;

/**
 * @brief Copy assignment
 */
QwtScaleDiv& QwtScaleDiv::operator=(const QwtScaleDiv&) = default;

/**
 * @brief Change the interval
 *
 * @param lowerBound First boundary
 * @param upperBound Second boundary
 *
 * @note lowerBound might be greater than upperBound for inverted scales
 *
 */
void QwtScaleDiv::setInterval(double lowerBound, double upperBound)
{
	m_lowerBound = lowerBound;
	m_upperBound = upperBound;
}

/**
 * @brief Change the interval
 *
 * @param interval Interval
 *
 */
void QwtScaleDiv::setInterval(const QwtInterval& interval)
{
	m_lowerBound = interval.minValue();
	m_upperBound = interval.maxValue();
}

/**
 * @brief Get the interval from lowerBound to upperBound
 * @return Interval from lowerBound to upperBound
 *
 */
QwtInterval QwtScaleDiv::interval() const
{
	return QwtInterval(m_lowerBound, m_upperBound);
}

/**
 * @brief Set the first boundary
 *
 * @param lowerBound First boundary
 * @sa lowerBound(), setUpperBound()
 *
 */
void QwtScaleDiv::setLowerBound(double lowerBound) noexcept
{
	m_lowerBound = lowerBound;
}

/**
 * @brief Get the first boundary
 * @return First boundary
 * @sa upperBound()
 *
 */
double QwtScaleDiv::lowerBound() const noexcept
{
	return m_lowerBound;
}

/**
 * @brief Set the second boundary
 *
 * @param upperBound Second boundary
 * @sa upperBound(), setLowerBound()
 *
 */
void QwtScaleDiv::setUpperBound(double upperBound) noexcept
{
	m_upperBound = upperBound;
}

/**
 * @brief Get the upper bound
 * @return Upper bound
 * @sa lowerBound()
 *
 */
double QwtScaleDiv::upperBound() const noexcept
{
	return m_upperBound;
}

/**
 * @brief Get the range (upperBound - lowerBound)
 * @return upperBound() - lowerBound()
 *
 */
double QwtScaleDiv::range() const noexcept
{
	return m_upperBound - m_lowerBound;
}

/**
 * @brief Equality operator
 * @return true if this instance is equal to other
 *
 */
bool QwtScaleDiv::operator==(const QwtScaleDiv& other) const
{
	if (m_lowerBound != other.m_lowerBound || m_upperBound != other.m_upperBound) {
		return false;
	}

	for (int i = 0; i < NTickTypes; i++) {
		if (m_ticks[ i ] != other.m_ticks[ i ])
			return false;
	}

	return true;
}

/**
 * @brief Inequality operator
 * @return true if this instance is not equal to other
 *
 */
bool QwtScaleDiv::operator!=(const QwtScaleDiv& other) const
{
	return (!(*this == other));
}

/**
 * @brief Fuzzy comparison
 * @param other Other scale division
 * @return true if this instance is approximately equal to other
 *
 */
bool QwtScaleDiv::fuzzyCompare(const QwtScaleDiv& other) const
{
	if (qFuzzyCompare(m_lowerBound, other.m_lowerBound) && qFuzzyCompare(m_upperBound, other.m_upperBound)) {
		for (int i = 0; i < NTickTypes; i++) {
			if (!fuzzyRangeEqual(
					m_ticks[ i ].begin(), m_ticks[ i ].end(), other.m_ticks[ i ].begin(), other.m_ticks[ i ].end())) {
				return false;
			}
		}
		return true;
	}
	return false;
}

/**
 * @brief Check if the scale division is empty
 * @return true if lowerBound() == upperBound()
 *
 */
bool QwtScaleDiv::isEmpty() const
{
	return (m_lowerBound == m_upperBound);
}

/**
 * @brief Check if the scale division is increasing
 * @return true if lowerBound() <= upperBound()
 *
 */
bool QwtScaleDiv::isIncreasing() const
{
	return m_lowerBound <= m_upperBound;
}

/**
 * @brief Check if a value is between lowerBound() and upperBound()
 *
 * @param value Value
 * @return true if value is within bounds
 *
 */
bool QwtScaleDiv::contains(double value) const
{
	const double min = qMin(m_lowerBound, m_upperBound);
	const double max = qMax(m_lowerBound, m_upperBound);

	return value >= min && value <= max;
}

/**
 * @brief Invert the scale division
 * @sa inverted()
 *
 */
void QwtScaleDiv::invert()
{
	qSwap(m_lowerBound, m_upperBound);

	for (int i = 0; i < NTickTypes; i++) {
		QList< double >& ticks = m_ticks[ i ];

		const int size  = ticks.count();
		const int size2 = size / 2;

		for (int j = 0; j < size2; j++)
			qSwap(ticks[ j ], ticks[ size - 1 - j ]);
	}
}

/**
 * @brief Get a scale division with inverted boundaries and ticks
 * @return A scale division with inverted boundaries and ticks
 * @sa invert()
 *
 */
QwtScaleDiv QwtScaleDiv::inverted() const
{
	QwtScaleDiv other = *this;
	other.invert();

	return other;
}

/**
 * @brief Return a scale division with an interval [lowerBound, upperBound]
 *        where all ticks outside this interval are removed
 *
 * @param lowerBound Lower bound
 * @param upperBound Upper bound
 *
 * @return Scale division with all ticks inside of the given interval
 *
 * @note lowerBound might be greater than upperBound for inverted scales
 *
 */
QwtScaleDiv QwtScaleDiv::bounded(double lowerBound, double upperBound) const
{
	const double min = qMin(lowerBound, upperBound);
	const double max = qMax(lowerBound, upperBound);

	QwtScaleDiv sd;
	sd.setInterval(lowerBound, upperBound);

	for (int tickType = 0; tickType < QwtScaleDiv::NTickTypes; tickType++) {
		const QList< double >& ticks = m_ticks[ tickType ];

		QList< double > boundedTicks;
		for (int i = 0; i < ticks.size(); i++) {
			const double tick = ticks[ i ];
			if (tick >= min && tick <= max)
				boundedTicks += tick;
		}

		sd.setTicks(tickType, boundedTicks);
	}

	return sd;
}

/**
 * @brief Assign ticks
 *
 * @param tickType MinorTick, MediumTick or MajorTick
 * @param ticks Values of the tick positions
 *
 */
void QwtScaleDiv::setTicks(int tickType, const QList< double >& ticks)
{
	if (tickType >= 0 && tickType < NTickTypes) {
		// Normalize: the tick lists are sorted and duplicate free. Engines can
		// produce duplicated values (the date engine collapsing rounded minor
		// ticks), which would otherwise be painted - and queried by snapping
		// code - twice.
		QList< double > normalized = ticks;
		std::sort(normalized.begin(), normalized.end());
		normalized.erase(std::unique(normalized.begin(), normalized.end()), normalized.end());

		m_ticks[ tickType ] = normalized;
	}
}

/**
 * @brief Return a list of ticks
 *
 * @param tickType MinorTick, MediumTick or MajorTick
 * @return Tick list
 *
 */
QList< double > QwtScaleDiv::ticks(int tickType) const
{
	if (tickType >= 0 && tickType < NTickTypes)
		return m_ticks[ tickType ];

	return QList< double >();
}

#ifndef QT_NO_DEBUG_STREAM

#include <qdebug.h>

QDebug operator<<(QDebug debug, const QwtScaleDiv& scaleDiv)
{
	debug << scaleDiv.lowerBound() << "<->" << scaleDiv.upperBound();
	debug << "Major: " << scaleDiv.ticks(QwtScaleDiv::MajorTick);
	debug << "Medium: " << scaleDiv.ticks(QwtScaleDiv::MediumTick);
	debug << "Minor: " << scaleDiv.ticks(QwtScaleDiv::MinorTick);

	return debug;
}

#endif

/*** End of inlined file: qwt_scale_div.cpp ***/


/*** Start of inlined file: qwt_scale_engine.cpp ***/
#include <qdebug.h>

#include <limits>

static inline double qwtLog(double base, double value)
{
	return std::log(value) / std::log(base);
}

static inline QwtInterval qwtLogInterval(double base, const QwtInterval& interval)
{
	return QwtInterval(qwtLog(base, interval.minValue()), qwtLog(base, interval.maxValue()));
}

static inline QwtInterval qwtPowInterval(double base, const QwtInterval& interval)
{
	return QwtInterval(std::pow(base, interval.minValue()), std::pow(base, interval.maxValue()));
}

#if 1

// this version often doesn't find the best ticks: f.e for 15: 5, 10
static double qwtStepSize(double intervalSize, int maxSteps, uint base)
{
	const double minStep = QwtScaleArithmetic::divideInterval(intervalSize, maxSteps, base);

	if (minStep != 0.0) {
		// # ticks per interval
		const int numTicks = qwtCeil(qAbs(intervalSize / minStep)) - 1;

		// Do the minor steps fit into the interval?
		if (qwtFuzzyCompare((numTicks + 1) * qAbs(minStep), qAbs(intervalSize), intervalSize) > 0) {
			// The minor steps doesn't fit into the interval
			return 0.5 * intervalSize;
		}
	}

	return minStep;
}

#else

static double qwtStepSize(double intervalSize, int maxSteps, uint base)
{
	if (maxSteps <= 0)
		return 0.0;

	if (maxSteps > 2) {
		for (int numSteps = maxSteps; numSteps > 1; numSteps--) {
			const double stepSize = intervalSize / numSteps;

			const double p        = std::floor(std::log(stepSize) / std::log(base));
			const double fraction = std::pow(base, p);

			for (uint n = base; n > 1; n /= 2) {
				if (qFuzzyCompare(stepSize, n * fraction))
					return stepSize;

				if (n == 3 && (base % 2) == 0) {
					if (qFuzzyCompare(stepSize, 2 * fraction))
						return stepSize;
				}
			}
		}
	}

	return intervalSize * 0.5;
}

#endif

static const double cs_eps_ = 1.0e-6;

/**
 * @brief Ceil a value, relative to an interval
 * @param value Value to be ceiled
 * @param intervalSize Interval size
 * @return Rounded value
 * @sa floorEps()
 */
double QwtScaleArithmetic::ceilEps(double value, double intervalSize)
{
	const double eps = cs_eps_ * intervalSize;

	value = (value - eps) / intervalSize;
	return std::ceil(value) * intervalSize;
}

/**
 * @brief Floor a value, relative to an interval
 * @param value Value to be floored
 * @param intervalSize Interval size
 * @return Rounded value
 * @sa ceilEps()
 */
double QwtScaleArithmetic::floorEps(double value, double intervalSize)
{
	const double eps = cs_eps_ * intervalSize;

	value = (value + eps) / intervalSize;
	return std::floor(value) * intervalSize;
}

/**
 * @brief Divide an interval into steps
 * @details Formula: \f$stepSize = (intervalSize - intervalSize * 10e^{-6}) / numSteps\f$
 * @param intervalSize Interval size
 * @param numSteps Number of steps
 * @return Step size
 */
double QwtScaleArithmetic::divideEps(double intervalSize, double numSteps)
{
	if (numSteps == 0.0 || intervalSize == 0.0)
		return 0.0;

	return (intervalSize - (cs_eps_ * intervalSize)) / numSteps;
}

/**
 * @brief Calculate a step size for a given interval
 * @param intervalSize Interval size
 * @param numSteps Number of steps
 * @param base Base for the division (usually 10)
 * @return Calculated step size
 */
double QwtScaleArithmetic::divideInterval(double intervalSize, int numSteps, uint base)
{
	if (numSteps <= 0)
		return 0.0;

	const double v = QwtScaleArithmetic::divideEps(intervalSize, numSteps);
	if (v == 0.0)
		return 0.0;

	const double lx = qwtLog(base, std::fabs(v));
	const double p  = std::floor(lx);

	const double fraction = std::pow(base, lx - p);

	uint n = base;
	while ((n > 1) && (fraction <= n / 2))
		n /= 2;

	double stepSize = n * std::pow(base, p);
	if (v < 0)
		stepSize = -stepSize;

	return stepSize;
}

class QwtScaleEngine::PrivateData
{
	QWT_DECLARE_PUBLIC(QwtScaleEngine)
public:
	PrivateData(QwtScaleEngine* p)
		: q_ptr(p)
		, attributes(QwtScaleEngine::NoAttribute)
		, lowerMargin(0.0)
		, upperMargin(0.0)
		, referenceValue(0.0)
		, base(10)
		, transform(nullptr)
	{
	}

	~PrivateData()
	{
		delete transform;
	}

	QwtScaleEngine::Attributes attributes;

	double lowerMargin;
	double upperMargin;

	double referenceValue;

	uint base;

	QwtTransform* transform;
};

/**
 * @brief Constructor
 * @param base Base of the scale engine
 * @sa setBase()
 */
QwtScaleEngine::QwtScaleEngine(uint base) : QWT_PIMPL_CONSTRUCT
{
	setBase(base);
}

//! Destructor
QwtScaleEngine::~QwtScaleEngine()
{
}

/**
 * @brief Assign a transformation
 * @param transform Transformation
 * @details The transformation object is used as factory for clones that are returned by transformation().
 *          The scale engine takes ownership of the transformation.
 * @sa QwtTransform::copy(), transformation()
 */
void QwtScaleEngine::setTransformation(QwtTransform* transform)
{
	QWT_D(d);
	if (transform != d->transform) {
		delete d->transform;
		d->transform = transform;
	}
}

/**
 * @brief Create and return a clone of the transformation of the engine
 * @details When the engine has no special transformation nullptr is returned, indicating no transformation.
 * @return A clone of the transformation
 * @sa setTransformation()
 */
QwtTransform* QwtScaleEngine::transformation() const
{
	QWT_DC(d);
	QwtTransform* transform = nullptr;
	if (d->transform)
		transform = d->transform->copy();

	return transform;
}

/**
 * @brief Return the margin at the lower end of the scale
 * @return The margin at the lower end
 * @details The default margin is 0.
 * @sa setMargins()
 */
double QwtScaleEngine::lowerMargin() const
{
	QWT_DC(d);
	return d->lowerMargin;
}

/**
 * @brief Return the margin at the upper end of the scale
 * @return The margin at the upper end
 * @details The default margin is 0.
 * @sa setMargins()
 */
double QwtScaleEngine::upperMargin() const
{
	QWT_DC(d);
	return d->upperMargin;
}

/**
 * @brief Specify margins at the scale's endpoints
 * @param lower Minimum distance between the scale's lower boundary and the smallest enclosed value
 * @param upper Minimum distance between the scale's upper boundary and the greatest enclosed value
 * @details Margins can be used to leave a minimum amount of space between the enclosed intervals and the boundaries of the scale.
 * @warning QwtLogScaleEngine measures the margins in decades.
 * @sa upperMargin(), lowerMargin()
 */
void QwtScaleEngine::setMargins(double lower, double upper)
{
	QWT_D(d);
	d->lowerMargin = qwtMaxF(lower, 0.0);
	d->upperMargin = qwtMaxF(upper, 0.0);
}

/**
 * @brief Calculate a step size for an interval size
 * @param intervalSize Interval size
 * @param numSteps Number of steps
 * @return Step size
 */
double QwtScaleEngine::divideInterval(double intervalSize, int numSteps) const
{
	QWT_DC(d);
	return QwtScaleArithmetic::divideInterval(intervalSize, numSteps, d->base);
}

/**
 * @brief Check if an interval "contains" a value
 * @param interval Interval
 * @param value Value
 * @return True, when the value is inside the interval
 */
bool QwtScaleEngine::contains(const QwtInterval& interval, double value) const
{
	if (!interval.isValid())
		return false;

	if (qwtFuzzyCompare(value, interval.minValue(), interval.width()) < 0)
		return false;

	if (qwtFuzzyCompare(value, interval.maxValue(), interval.width()) > 0)
		return false;

	return true;
}

/**
 * @brief Remove ticks from a list, that are not inside an interval
 * @param ticks Tick list
 * @param interval Interval
 * @return Stripped tick list
 */
QList< double > QwtScaleEngine::strip(const QList< double >& ticks, const QwtInterval& interval) const
{
	if (!interval.isValid() || ticks.count() == 0)
		return QList< double >();

	if (contains(interval, ticks.first()) && contains(interval, ticks.last())) {
		return ticks;
	}

	QList< double > strippedTicks;
	for (const double tick : ticks) {
		if (contains(interval, tick))
			strippedTicks += tick;
	}
	return strippedTicks;
}

/**
 * @brief Build an interval around a value
 * @details In case of v == 0.0 the interval is [-0.5, 0.5], otherwise it is [0.5 * v, 1.5 * v]
 * @param value Initial value
 * @return Calculated interval
 */
QwtInterval QwtScaleEngine::buildInterval(double value) const
{
	const double delta = (value == 0.0) ? 0.5 : qAbs(0.5 * value);
	const double max   = std::numeric_limits< double >::max();

	if (max - delta < value)
		return QwtInterval(max - delta, max);

	if (-max + delta > value)
		return QwtInterval(-max, -max + delta);

	return QwtInterval(value - delta, value + delta);
}

/**
 * @brief Change a scale attribute
 * @param attribute Attribute to change
 * @param on On/Off
 * @sa Attribute, testAttribute()
 */
void QwtScaleEngine::setAttribute(Attribute attribute, bool on)
{
	QWT_D(d);
	if (on)
		d->attributes |= attribute;
	else
		d->attributes &= ~attribute;
}

/**
 * @brief Test if an attribute is enabled
 * @param attribute Attribute to be tested
 * @return True, if attribute is enabled
 * @sa Attribute, setAttribute()
 */
bool QwtScaleEngine::testAttribute(Attribute attribute) const
{
	QWT_DC(d);
	return (d->attributes & attribute);
}

/**
 * @brief Change the scale attribute
 * @param attributes Set scale attributes
 * @sa Attribute, attributes()
 */
void QwtScaleEngine::setAttributes(Attributes attributes)
{
	QWT_D(d);
	d->attributes = attributes;
}

/**
 * @brief Return scale attributes
 * @return Scale attributes
 * @sa Attribute, setAttributes(), testAttribute()
 */
QwtScaleEngine::Attributes QwtScaleEngine::attributes() const
{
	QWT_DC(d);
	return d->attributes;
}

/**
 * @brief Specify a reference point
 * @param reference New reference value
 * @details The reference point is needed if options IncludeReference or Symmetric are active. Its default value is 0.0.
 * @sa Attribute
 */
void QwtScaleEngine::setReference(double reference)
{
	QWT_D(d);
	d->referenceValue = reference;
}

/**
 * @brief Return the reference value
 * @return The reference value
 * @sa setReference(), setAttribute()
 */
double QwtScaleEngine::reference() const
{
	QWT_DC(d);
	return d->referenceValue;
}

/**
 * @brief Set the base of the scale engine
 * @param base Base of the engine
 * @details While a base of 10 is what 99.9% of all applications need, certain scales might need a different base:
 * f.e 2. The default setting is 10.
 * @sa base()
 */
void QwtScaleEngine::setBase(uint base)
{
	QWT_D(d);
	d->base = qMax(base, 2U);
}

/**
 * @brief Return base of the scale engine
 * @return Base of the scale engine
 * @sa setBase()
 */
uint QwtScaleEngine::base() const
{
	QWT_DC(d);
	return d->base;
}

/**
 * @brief Constructor
 * @param base Base of the scale engine
 * @sa setBase()
 */
QwtLinearScaleEngine::QwtLinearScaleEngine(uint base) : QwtScaleEngine(base)
{
}

//! Destructor
QwtLinearScaleEngine::~QwtLinearScaleEngine()
{
}

/**
 * @brief Align and divide an interval
 * @param maxNumSteps Max. number of steps
 * @param x1 First limit of the interval (In/Out)
 * @param x2 Second limit of the interval (In/Out)
 * @param stepSize Step size (Out)
 * @sa setAttribute()
 */
void QwtLinearScaleEngine::autoScale(int maxNumSteps, double& x1, double& x2, double& stepSize) const
{
	QwtInterval interval(x1, x2);
	interval = interval.normalized();

	interval.setMinValue(interval.minValue() - lowerMargin());
	interval.setMaxValue(interval.maxValue() + upperMargin());

	if (testAttribute(QwtScaleEngine::Symmetric))
		interval = interval.symmetrize(reference());

	if (testAttribute(QwtScaleEngine::IncludeReference))
		interval = interval.extend(reference());

	if (interval.width() == 0.0)
		interval = buildInterval(interval.minValue());

	stepSize = QwtScaleArithmetic::divideInterval(interval.width(), qMax(maxNumSteps, 1), base());

	if (!testAttribute(QwtScaleEngine::Floating))
		interval = align(interval, stepSize);

	x1 = interval.minValue();
	x2 = interval.maxValue();

	if (testAttribute(QwtScaleEngine::Inverted)) {
		qSwap(x1, x2);
		stepSize = -stepSize;
	}
}

/**
 * @brief Calculate a scale division for an interval
 * @param x1 First interval limit
 * @param x2 Second interval limit
 * @param maxMajorSteps Maximum for the number of major steps
 * @param maxMinorSteps Maximum number of minor steps
 * @param stepSize Step size. If stepSize == 0, the engine calculates one.
 * @return Calculated scale division
 */
QwtScaleDiv QwtLinearScaleEngine::divideScale(double x1, double x2, int maxMajorSteps, int maxMinorSteps, double stepSize) const
{
	QwtInterval interval = QwtInterval(x1, x2).normalized();

	if (interval.widthL() > std::numeric_limits< double >::max()) {
		qWarning() << "QwtLinearScaleEngine::divideScale: overflow";
		return QwtScaleDiv();
	}

	if (interval.width() <= 0)
		return QwtScaleDiv();

	stepSize = qAbs(stepSize);
	if (stepSize == 0.0) {
		if (maxMajorSteps < 1)
			maxMajorSteps = 1;

		stepSize = QwtScaleArithmetic::divideInterval(interval.width(), maxMajorSteps, base());
	}

	QwtScaleDiv scaleDiv;

	if (stepSize != 0.0) {
		QList< double > ticks[ QwtScaleDiv::NTickTypes ];
		buildTicks(interval, stepSize, maxMinorSteps, ticks);

		scaleDiv = QwtScaleDiv(interval, ticks);
	}

	if (x1 > x2)
		scaleDiv.invert();

	return scaleDiv;
}

/**
 * @brief Calculate ticks for an interval
 * @param interval Interval
 * @param stepSize Step size
 * @param maxMinorSteps Maximum number of minor steps
 * @param ticks Arrays to be filled with the calculated ticks
 * @sa buildMajorTicks(), buildMinorTicks()
 */
void QwtLinearScaleEngine::buildTicks(const QwtInterval& interval,
									  double stepSize,
									  int maxMinorSteps,
									  QList< double > ticks[ QwtScaleDiv::NTickTypes ]) const
{
	const QwtInterval boundingInterval = align(interval, stepSize);

	ticks[ QwtScaleDiv::MajorTick ] = buildMajorTicks(boundingInterval, stepSize);

	if (maxMinorSteps > 0) {
		buildMinorTicks(ticks[ QwtScaleDiv::MajorTick ],
						maxMinorSteps,
						stepSize,
						ticks[ QwtScaleDiv::MinorTick ],
						ticks[ QwtScaleDiv::MediumTick ]);
	}

	for (int i = 0; i < QwtScaleDiv::NTickTypes; i++) {
		ticks[ i ] = strip(ticks[ i ], interval);

		// ticks very close to 0.0 are explicitly set to 0.0

		for (int j = 0; j < ticks[ i ].count(); j++) {
			if (qwtFuzzyCompare(ticks[ i ][ j ], 0.0, stepSize) == 0)
				ticks[ i ][ j ] = 0.0;
		}
	}
}

/**
 * @brief Calculate major ticks for an interval
 * @param interval Interval
 * @param stepSize Step size
 * @return Calculated ticks
 */
QList< double > QwtLinearScaleEngine::buildMajorTicks(const QwtInterval& interval, double stepSize) const
{
	int numTicks = qRound(interval.width() / stepSize) + 1;
	if (numTicks > 10000)
		numTicks = 10000;

	QList< double > ticks;
	ticks.reserve(numTicks);

	ticks += interval.minValue();
	for (int i = 1; i < numTicks - 1; i++)
		ticks += interval.minValue() + i * stepSize;
	ticks += interval.maxValue();

	return ticks;
}

/**
 * @brief Calculate minor/medium ticks for major ticks
 * @param majorTicks Major ticks
 * @param maxMinorSteps Maximum number of minor steps
 * @param stepSize Step size
 * @param minorTicks Array to be filled with the calculated minor ticks
 * @param mediumTicks Array to be filled with the calculated medium ticks
 */
void QwtLinearScaleEngine::buildMinorTicks(const QList< double >& majorTicks,
										   int maxMinorSteps,
										   double stepSize,
										   QList< double >& minorTicks,
										   QList< double >& mediumTicks) const
{
	double minStep = qwtStepSize(stepSize, maxMinorSteps, base());
	if (minStep == 0.0)
		return;

	// # ticks per interval
	const int numTicks = qwtCeil(qAbs(stepSize / minStep)) - 1;

	int medIndex = -1;
	if (numTicks % 2)
		medIndex = numTicks / 2;

	// calculate minor ticks

	for (int i = 0; i < majorTicks.count(); i++) {
		double val = majorTicks[ i ];
		for (int k = 0; k < numTicks; k++) {
			val += minStep;

			double alignedValue = val;
			if (qwtFuzzyCompare(val, 0.0, stepSize) == 0)
				alignedValue = 0.0;

			if (k == medIndex)
				mediumTicks += alignedValue;
			else
				minorTicks += alignedValue;
		}
	}
}

/**
 * @brief Align an interval to a step size
 * @details The limits of an interval are aligned that both are integer multiples of the step size.
 * @param interval Interval
 * @param stepSize Step size
 * @return Aligned interval
 */
QwtInterval QwtLinearScaleEngine::align(const QwtInterval& interval, double stepSize) const
{
	double x1 = interval.minValue();
	double x2 = interval.maxValue();

	// when there is no rounding beside some effect, when
	// calculating with doubles, we keep the original value

	const double eps = 0.000000000001;  // since Qt 4.8: qFuzzyIsNull
	const double max = std::numeric_limits< double >::max();

	if (-max + stepSize <= x1) {
		const double x = QwtScaleArithmetic::floorEps(x1, stepSize);
		if (qAbs(x) <= eps || !qFuzzyCompare(x1, x))
			x1 = x;
	}

	if (max - stepSize >= x2) {
		const double x = QwtScaleArithmetic::ceilEps(x2, stepSize);
		if (qAbs(x) <= eps || !qFuzzyCompare(x2, x))
			x2 = x;
	}

	return QwtInterval(x1, x2);
}

/**
 * @brief Constructor
 * @param base Base of the scale engine
 * @sa setBase()
 */
QwtLogScaleEngine::QwtLogScaleEngine(uint base) : QwtScaleEngine(base)
{
	setTransformation(new QwtLogTransform());
}

//! Destructor
QwtLogScaleEngine::~QwtLogScaleEngine()
{
}

/**
 * @brief Align and divide an interval
 * @param maxNumSteps Max. number of steps
 * @param x1 First limit of the interval (In/Out)
 * @param x2 Second limit of the interval (In/Out)
 * @param stepSize Step size (Out)
 * @sa QwtScaleEngine::setAttribute()
 */
void QwtLogScaleEngine::autoScale(int maxNumSteps, double& x1, double& x2, double& stepSize) const
{
	if (x1 > x2)
		qSwap(x1, x2);

	const double logBase = base();

	QwtInterval interval(x1 / std::pow(logBase, lowerMargin()), x2 * std::pow(logBase, upperMargin()));

	if (interval.maxValue() / interval.minValue() < logBase) {
		// scale width is less than one step -> try to build a linear scale

		QwtLinearScaleEngine linearScaler;
		linearScaler.setAttributes(attributes());
		linearScaler.setReference(reference());
		linearScaler.setMargins(lowerMargin(), upperMargin());

		linearScaler.autoScale(maxNumSteps, x1, x2, stepSize);

		QwtInterval linearInterval = QwtInterval(x1, x2).normalized();
		linearInterval             = linearInterval.limited(QwtLogTransform::LogMin, QwtLogTransform::LogMax);

		if (linearInterval.maxValue() / linearInterval.minValue() < logBase) {
			stepSize = 0.0;
			return;
		}
	}

	double logRef = 1.0;
	if (reference() > QwtLogTransform::LogMin / 2)
		logRef = qwtMinF(reference(), QwtLogTransform::LogMax / 2);

	if (testAttribute(QwtScaleEngine::Symmetric)) {
		const double delta = qwtMaxF(interval.maxValue() / logRef, logRef / interval.minValue());
		interval.setInterval(logRef / delta, logRef * delta);
	}

	if (testAttribute(QwtScaleEngine::IncludeReference))
		interval = interval.extend(logRef);

	interval = interval.limited(QwtLogTransform::LogMin, QwtLogTransform::LogMax);

	if (interval.width() == 0.0)
		interval = buildInterval(interval.minValue());

	stepSize = divideInterval(qwtLogInterval(logBase, interval).width(), qMax(maxNumSteps, 1));
	if (stepSize < 1.0)
		stepSize = 1.0;

	if (!testAttribute(QwtScaleEngine::Floating))
		interval = align(interval, stepSize);

	x1 = interval.minValue();
	x2 = interval.maxValue();

	if (testAttribute(QwtScaleEngine::Inverted)) {
		qSwap(x1, x2);
		stepSize = -stepSize;
	}
}

/**
 * @brief Calculate a scale division for an interval
 * @param x1 First interval limit
 * @param x2 Second interval limit
 * @param maxMajorSteps Maximum for the number of major steps
 * @param maxMinorSteps Maximum number of minor steps
 * @param stepSize Step size. If stepSize == 0, the engine calculates one.
 * @return Calculated scale division
 */
QwtScaleDiv QwtLogScaleEngine::divideScale(double x1, double x2, int maxMajorSteps, int maxMinorSteps, double stepSize) const
{
	QwtInterval interval = QwtInterval(x1, x2).normalized();
	interval             = interval.limited(QwtLogTransform::LogMin, QwtLogTransform::LogMax);

	if (interval.width() <= 0)
		return QwtScaleDiv();

	const double logBase = base();

	if (interval.maxValue() / interval.minValue() < logBase) {
		// scale width is less than one decade -> build linear scale

		QwtLinearScaleEngine linearScaler;
		linearScaler.setAttributes(attributes());
		linearScaler.setReference(reference());
		linearScaler.setMargins(lowerMargin(), upperMargin());

		return linearScaler.divideScale(x1, x2, maxMajorSteps, maxMinorSteps, 0.0);
	}

	stepSize = qAbs(stepSize);
	if (stepSize == 0.0) {
		if (maxMajorSteps < 1)
			maxMajorSteps = 1;

		stepSize = divideInterval(qwtLogInterval(logBase, interval).width(), maxMajorSteps);
		if (stepSize < 1.0)
			stepSize = 1.0;  // major step must be >= 1 decade
	}

	QwtScaleDiv scaleDiv;
	if (stepSize != 0.0) {
		QList< double > ticks[ QwtScaleDiv::NTickTypes ];
		buildTicks(interval, stepSize, maxMinorSteps, ticks);

		scaleDiv = QwtScaleDiv(interval, ticks);
	}

	if (x1 > x2)
		scaleDiv.invert();

	return scaleDiv;
}

/**
 * @brief Calculate ticks for an interval
 * @param interval Interval
 * @param stepSize Step size
 * @param maxMinorSteps Maximum number of minor steps
 * @param ticks Arrays to be filled with the calculated ticks
 * @sa buildMajorTicks(), buildMinorTicks()
 */
void QwtLogScaleEngine::buildTicks(const QwtInterval& interval,
								   double stepSize,
								   int maxMinorSteps,
								   QList< double > ticks[ QwtScaleDiv::NTickTypes ]) const
{
	const QwtInterval boundingInterval = align(interval, stepSize);

	ticks[ QwtScaleDiv::MajorTick ] = buildMajorTicks(boundingInterval, stepSize);

	if (maxMinorSteps > 0) {
		buildMinorTicks(ticks[ QwtScaleDiv::MajorTick ],
						maxMinorSteps,
						stepSize,
						ticks[ QwtScaleDiv::MinorTick ],
						ticks[ QwtScaleDiv::MediumTick ]);
	}

	for (int i = 0; i < QwtScaleDiv::NTickTypes; i++)
		ticks[ i ] = strip(ticks[ i ], interval);
}

/**
 * @brief Calculate major ticks for an interval
 * @param interval Interval
 * @param stepSize Step size
 * @return Calculated ticks
 */
QList< double > QwtLogScaleEngine::buildMajorTicks(const QwtInterval& interval, double stepSize) const
{
	double width = qwtLogInterval(base(), interval).width();

	int numTicks = qRound(width / stepSize) + 1;
	if (numTicks > 10000)
		numTicks = 10000;

	const double lxmin = std::log(interval.minValue());
	const double lxmax = std::log(interval.maxValue());
	const double lstep = (lxmax - lxmin) / double(numTicks - 1);

	QList< double > ticks;
	ticks.reserve(numTicks);

	ticks += interval.minValue();

	for (int i = 1; i < numTicks - 1; i++)
		ticks += std::exp(lxmin + double(i) * lstep);

	ticks += interval.maxValue();

	return ticks;
}

/**
 * @brief Calculate minor/medium ticks for major ticks
 * @param majorTicks Major ticks
 * @param maxMinorSteps Maximum number of minor steps
 * @param stepSize Step size
 * @param minorTicks Array to be filled with the calculated minor ticks
 * @param mediumTicks Array to be filled with the calculated medium ticks
 */
void QwtLogScaleEngine::buildMinorTicks(const QList< double >& majorTicks,
										int maxMinorSteps,
										double stepSize,
										QList< double >& minorTicks,
										QList< double >& mediumTicks) const
{
	const double logBase = base();

	if (stepSize < 1.1)  // major step width is one base
	{
		double minStep = divideInterval(stepSize, maxMinorSteps + 1);
		if (minStep == 0.0)
			return;

		const int numSteps = qRound(stepSize / minStep);

		int mediumTickIndex = -1;
		if ((numSteps > 2) && (numSteps % 2 == 0))
			mediumTickIndex = numSteps / 2;

		for (int i = 0; i < majorTicks.count() - 1; i++) {
			const double v = majorTicks[ i ];
			const double s = logBase / numSteps;

			if (s >= 1.0) {
				if (!qFuzzyCompare(s, 1.0))
					minorTicks += v * s;

				for (int j = 2; j < numSteps; j++) {
					minorTicks += v * j * s;
				}
			} else {
				for (int j = 1; j < numSteps; j++) {
					const double tick = v + j * v * (logBase - 1) / numSteps;
					if (j == mediumTickIndex)
						mediumTicks += tick;
					else
						minorTicks += tick;
				}
			}
		}
	} else {
		double minStep = divideInterval(stepSize, maxMinorSteps);
		if (minStep == 0.0)
			return;

		if (minStep < 1.0)
			minStep = 1.0;

		// # subticks per interval
		int numTicks = qRound(stepSize / minStep) - 1;

		// Do the minor steps fit into the interval?
		if (qwtFuzzyCompare((numTicks + 1) * minStep, stepSize, stepSize) > 0) {
			numTicks = 0;
		}

		if (numTicks < 1)
			return;

		int mediumTickIndex = -1;
		if ((numTicks > 2) && (numTicks % 2))
			mediumTickIndex = numTicks / 2;

		// substep factor = base^substeps
		const qreal minFactor = qwtMaxF(std::pow(logBase, minStep), logBase);

		for (int i = 0; i < majorTicks.count(); i++) {
			double tick = majorTicks[ i ];
			for (int j = 0; j < numTicks; j++) {
				tick *= minFactor;

				if (j == mediumTickIndex)
					mediumTicks += tick;
				else
					minorTicks += tick;
			}
		}
	}
}

/**
 * @brief Align an interval to a step size
 * @param interval Interval
 * @param stepSize Step size
 * @return Aligned interval
 */
QwtInterval QwtLogScaleEngine::align(const QwtInterval& interval, double stepSize) const
{
	const QwtInterval intv = qwtLogInterval(base(), interval);

	double x1 = QwtScaleArithmetic::floorEps(intv.minValue(), stepSize);
	if (qwtFuzzyCompare(interval.minValue(), x1, stepSize) == 0)
		x1 = interval.minValue();

	double x2 = QwtScaleArithmetic::ceilEps(intv.maxValue(), stepSize);
	if (qwtFuzzyCompare(interval.maxValue(), x2, stepSize) == 0)
		x2 = interval.maxValue();

	return qwtPowInterval(base(), QwtInterval(x1, x2));
}

/*** End of inlined file: qwt_scale_engine.cpp ***/


/*** Start of inlined file: qwt_system_clock.cpp ***/
#include <qelapsedtimer.h>

/**
 * @brief Check if the elapsed timer is valid
 * @return true if the timer is valid, false otherwise
 *
 */
bool QwtSystemClock::isNull() const
{
	return m_timer.isValid();
}

/**
 * @brief Start the elapsed timer
 *
 */
void QwtSystemClock::start()
{
	m_timer.start();
}

/**
 * @brief Restart the elapsed timer
 * @return Elapsed time in multiples of milliseconds
 *
 */
double QwtSystemClock::restart()
{
	const qint64 nsecs = m_timer.restart();
	return nsecs / 1e6;
}

/**
 * @brief Get elapsed time in multiples of milliseconds
 * @return Elapsed time since the timer was started
 *
 */
double QwtSystemClock::elapsed() const
{
	const qint64 nsecs = m_timer.nsecsElapsed();
	return nsecs / 1e6;
}

/*** End of inlined file: qwt_system_clock.cpp ***/


/*** Start of inlined file: qwt_point_data.cpp ***/
/**
 * @brief Constructor
 *
 * @param[in] size Number of points
 * @param[in] interval Bounding interval for the points
 *
 * @sa setInterval(), setSize()
 */
QwtSyntheticPointData::QwtSyntheticPointData(size_t size, const QwtInterval& interval)
	: m_size(size), m_interval(interval)
{
}

/**
 * @brief Change the number of points
 *
 * @param[in] size Number of points
 *
 * @sa size(), setInterval()
 */
void QwtSyntheticPointData::setSize(size_t size)
{
	m_size = size;
}

/**
 * @brief Get the number of points
 *
 * @return Number of points
 *
 * @sa setSize(), interval()
 */
size_t QwtSyntheticPointData::size() const
{
	return m_size;
}

/**
 * @brief Set the bounding interval
 *
 * @param[in] interval Interval
 *
 * @sa interval(), setSize()
 */
void QwtSyntheticPointData::setInterval(const QwtInterval& interval)
{
	m_interval = interval.normalized();
}

/**
 * @brief Get the bounding interval
 *
 * @return Bounding interval
 *
 * @sa setInterval(), size()
 */
QwtInterval QwtSyntheticPointData::interval() const
{
	return m_interval;
}

/**
 * @brief Set the "rectangle of interest"
 *
 * @details QwtPlotSeriesItem defines the current area of the plot canvas
 *          as "rect of interest" ( QwtPlotSeriesItem::updateScaleDiv() ).
 *          If interval().isValid() == false the x values are calculated
 *          in the interval rect.left() -> rect.right().
 *
 * @param[in] rect Rectangle of interest
 *
 * @sa rectOfInterest()
 */
void QwtSyntheticPointData::setRectOfInterest(const QRectF& rect)
{
	m_rectOfInterest     = rect;
	m_intervalOfInterest = QwtInterval(rect.left(), rect.right()).normalized();
}

/**
 * @brief Get the "rectangle of interest"
 *
 * @return Rectangle of interest
 *
 * @sa setRectOfInterest()
 */
QRectF QwtSyntheticPointData::rectOfInterest() const
{
	return m_rectOfInterest;
}

/**
 * @brief Calculate the bounding rectangle
 *
 * @details This implementation iterates over all points, which could often
 *          be implemented much faster using the characteristics of the series.
 *          When there are many points it is recommended to overload and
 *          reimplement this method using the characteristics of the series
 *          (if possible).
 *
 * @return Bounding rectangle
 */
QRectF QwtSyntheticPointData::boundingRect() const
{
	if (m_size == 0 || !(m_interval.isValid() || m_intervalOfInterest.isValid())) {
		return QRectF(1.0, 1.0, -2.0, -2.0);  // something invalid
	}

	return qwtBoundingRect(*this);
}

/**
 * @brief Calculate the point from an index
 *
 * @param[in] index Index
 *
 * @return QPointF(x(index), y(x(index)))
 *
 * @warning For invalid indices (index < 0 || index >= size()) (0, 0) is returned.
 */
QPointF QwtSyntheticPointData::sample(size_t index) const
{
	if (index >= m_size)
		return QPointF(0, 0);

	const double xValue = x(index);
	const double yValue = y(xValue);

	return QPointF(xValue, yValue);
}

/**
 * @brief Calculate a x-value from an index
 *
 * @details x values are calculated by dividing an interval into
 *          equidistant steps. If !interval().isValid() the
 *          interval is calculated from the "rectangle of interest".
 *
 * @param[in] index Index of the requested point
 *
 * @return Calculated x coordinate
 *
 * @sa interval(), rectOfInterest(), y()
 */
double QwtSyntheticPointData::x(size_t index) const
{
	const QwtInterval& interval = m_interval.isValid() ? m_interval : m_intervalOfInterest;

	if (!interval.isValid())
		return 0.0;

	if (m_size <= 1)
		return interval.minValue();

	const double dx = interval.width() / (m_size - 1);
	return interval.minValue() + index * dx;
}

/*** End of inlined file: qwt_point_data.cpp ***/


/*** Start of inlined file: qwt_series_data.cpp ***/
/**
 * @brief Check if a QPointF sample contains NaN or Inf
 * @param sample The point to check
 * @return true if either coordinate is NaN or infinite
 */
bool isSampleNanOrInf(const QPointF& sample)
{
	return qwt_is_nan_or_inf(sample);
}

/**
 * @brief Check if a QwtPoint3D sample contains NaN or Inf
 * @param sample The 3D point to check
 * @return true if any of x, y, or z is NaN or infinite
 */
bool isSampleNanOrInf(const QwtPoint3D& sample)
{
	return qwt_is_nan_or_inf(sample.x()) || qwt_is_nan_or_inf(sample.y()) || qwt_is_nan_or_inf(sample.z());
}

/// @return true if azimuth or radius is NaN or infinite
bool isSampleNanOrInf(const QwtPointPolar& sample)
{
	return qwt_is_nan_or_inf(sample.azimuth()) || qwt_is_nan_or_inf(sample.radius());
}

/// @return true if the position (value) is NaN or infinite; set elements are checked in qwtBoundingRect
bool isSampleNanOrInf(const QwtSetSample& sample)
{
	return qwt_is_nan_or_inf(sample.value);
}

/// @return true if value or interval bounds are NaN or infinite
bool isSampleNanOrInf(const QwtIntervalSample& sample)
{
	return qwt_is_nan_or_inf(sample.value) || qwt_is_nan_or_inf(sample.interval.minValue())
		   || qwt_is_nan_or_inf(sample.interval.maxValue());
}

/// @return true if any of open, high, low, close, or time is NaN or infinite
bool isSampleNanOrInf(const QwtOHLCSample& sample)
{
	return qwt_is_nan_or_inf(sample.open) || qwt_is_nan_or_inf(sample.high) || qwt_is_nan_or_inf(sample.low)
		   || qwt_is_nan_or_inf(sample.close) || qwt_is_nan_or_inf(sample.time);
}

/// @return true if any of x, y, vx, or vy is NaN or infinite
bool isSampleNanOrInf(const QwtVectorFieldSample& sample)
{
	return qwt_is_nan_or_inf(sample.x) || qwt_is_nan_or_inf(sample.y) || qwt_is_nan_or_inf(sample.vx)
		   || qwt_is_nan_or_inf(sample.vy);
}

/// @return true if position or any whisker/quartile value is NaN or infinite
bool isSampleNanOrInf(const QwtBoxSample& sample)
{
	return qwt_is_nan_or_inf(sample.position) || qwt_is_nan_or_inf(sample.whiskerLower) || qwt_is_nan_or_inf(sample.q1)
		   || qwt_is_nan_or_inf(sample.median) || qwt_is_nan_or_inf(sample.q3)
		   || qwt_is_nan_or_inf(sample.whiskerUpper);
}

/// @return true if boxPosition or any outlier value is NaN or infinite
bool isSampleNanOrInf(const QwtBoxOutlierSample& sample)
{
	if (qwt_is_nan_or_inf(sample.boxPosition))
		return true;
	for (int i = 0; i < sample.values.size(); ++i) {
		if (qwt_is_nan_or_inf(sample.values[ i ]))
			return true;
	}
	return false;
}

static inline QRectF qwtBoundingRect(const QPointF& sample)
{
	return QRectF(sample.x(), sample.y(), 0.0, 0.0);
}

static inline QRectF qwtBoundingRect(const QwtPoint3D& sample)
{
	return QRectF(sample.x(), sample.y(), 0.0, 0.0);
}

static inline QRectF qwtBoundingRect(const QwtPointPolar& sample)
{
	return QRectF(sample.azimuth(), sample.radius(), 0.0, 0.0);
}

static inline QRectF qwtBoundingRect(const QwtIntervalSample& sample)
{
	return QRectF(sample.interval.minValue(), sample.value, sample.interval.maxValue() - sample.interval.minValue(), 0.0);
}

static inline QRectF qwtBoundingRect(const QwtSetSample& sample)
{
	if (sample.set.empty()) {
		return QRectF(sample.value, 0.0, 0.0, -1.0);
	}
	// Avoid first point being nan or inf
	int begin   = 0;
	double minY = sample.set[ begin ];
	double maxY = sample.set[ begin ];
	while (begin < sample.set.size() && qwt_is_nan_or_inf(minY)) {
		++begin;
		if (begin < sample.set.size()) {
			minY = sample.set[ begin ];
			maxY = sample.set[ begin ];
		}
	}
	for (int i = begin + 1; i < sample.set.size(); ++i) {
		if (qwt_is_nan_or_inf(sample.set[ i ])) {
			continue;
		}
		if (sample.set[ i ] < minY)
			minY = sample.set[ i ];

		if (sample.set[ i ] > maxY)
			maxY = sample.set[ i ];
	}

	return QRectF(sample.value, minY, 0.0, maxY - minY);
}

static inline QRectF qwtBoundingRect(const QwtOHLCSample& sample)
{
	const QwtInterval interval = sample.boundingInterval();
	return QRectF(interval.minValue(), sample.time, interval.width(), 0.0);
}

static inline QRectF qwtBoundingRect(const QwtVectorFieldSample& sample)
{
	/*
		When displaying a sample as an arrow its length will be
		proportional to the magnitude - but not the same.
		As the factor between length and magnitude is not known
		we can't include vx/vy into the bounding rectangle.
	 */

	return QRectF(sample.x, sample.y, 0, 0);
}

static inline QRectF qwtBoundingRect(const QwtBoxSample& sample)
{
	return QRectF(sample.position, sample.whiskerLower, 0.0, sample.whiskerUpper - sample.whiskerLower);
}

static inline QRectF qwtBoundingRect(const QwtBoxOutlierSample& sample)
{
	if (sample.values.isEmpty())
		return QRectF(sample.boxPosition, 0.0, 0.0, -1.0);  // invalid

	double minVal = 0.0;
	double maxVal = 0.0;
	bool found = false;
	for (int i = 0; i < sample.values.size(); ++i) {
		if (qwt_is_nan_or_inf(sample.values[ i ]))
			continue;
		if (!found) {
			minVal = sample.values[ i ];
			maxVal = sample.values[ i ];
			found = true;
		} else {
			if (sample.values[ i ] < minVal)
				minVal = sample.values[ i ];
			if (sample.values[ i ] > maxVal)
				maxVal = sample.values[ i ];
		}
	}
	if (!found)
		return QRectF(sample.boxPosition, 0.0, 0.0, -1.0);  // invalid

	return QRectF(sample.boxPosition, minVal, 0.0, maxVal - minVal);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */

template< class T >
QRectF qwtBoundingRectT(const QwtSeriesData< T >& series, size_t from, size_t to)
{
	QRectF boundingRect(1.0, 1.0, -2.0, -2.0);  // invalid;

	// Check for empty series first
	if (series.size() == 0) {
		return boundingRect;
	}

	if (to == 0) {
		to = series.size() - 1;
	}

	if (to < from) {
		return boundingRect;
	}

	size_t i;
	for (i = from; i <= to; i++) {
		if (isSampleNanOrInf(series.sample(i))) {
			continue;
		}
		const QRectF rect = qwtBoundingRect(series.sample(i));
		if (rect.width() >= 0.0 && rect.height() >= 0.0) {
			boundingRect = rect;
			i++;
			break;
		}
	}

	for (; i <= to; i++) {
		if (isSampleNanOrInf(series.sample(i))) {
			continue;
		}
		const QRectF rect = qwtBoundingRect(series.sample(i));
		if (rect.width() >= 0.0 && rect.height() >= 0.0) {
			boundingRect.setLeft(qMin(boundingRect.left(), rect.left()));
			boundingRect.setRight(qMax(boundingRect.right(), rect.right()));
			boundingRect.setTop(qMin(boundingRect.top(), rect.top()));
			boundingRect.setBottom(qMax(boundingRect.bottom(), rect.bottom()));
		}
	}

	return boundingRect;
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QPointF >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QPointF >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtPoint3D >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtPoint3D >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details The horizontal coordinates represent the azimuth, the vertical coordinates the radius.
 *
 *          Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtPointPolar >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtPointPolar >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtIntervalSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtIntervalSample >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtOHLCSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtOHLCSample >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtSetSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtSetSample >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtVectorFieldSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtVectorFieldSample >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtBoxSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtBoxSample >(series, from, to);
}

/**
 * @brief Calculate the bounding rectangle of a series subset
 * @details Slow implementation, that iterates over the series.
 *
 * @param series Series
 * @param from Index of the first sample, <= 0 means from the beginning
 * @param to Index of the last sample, < 0 means to the end
 *
 * @return Bounding rectangle
 */
QRectF qwtBoundingRect(const QwtSeriesData< QwtBoxOutlierSample >& series, size_t from, size_t to)
{
	return qwtBoundingRectT< QwtBoxOutlierSample >(series, from, to);
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtPointSeriesData::QwtPointSeriesData(const QVector< QPointF >& samples) : QwtArraySeriesData< QPointF >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtPointSeriesData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0) {
		const QwtRawPointView raw = qwtRawPointView(this);
		if (raw.isValid()) {
			/*
			  The direct scan returns the mathematical extrema and builds the
			  rectangle once. The generic qwtBoundingRect() path updates a
			  QRectF per sample, whose setters round at every step; tiny ULP
			  differences in the last bits are therefore intentional.
			 */
			const QwtSimdBounds bounds = qwtSimdPointBounds(raw);
			if (bounds.valid) {
				QRectF rect;
				rect.setLeft(bounds.minX);
				rect.setRight(bounds.maxX);
				rect.setTop(bounds.minY);
				rect.setBottom(bounds.maxY);
				cachedBoundingRect = rect;
			} else {
				cachedBoundingRect = QRectF(1.0, 1.0, -2.0, -2.0);
			}
		} else {
			cachedBoundingRect = qwtBoundingRect(*this);
		}
	}

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtPoint3DSeriesData::QwtPoint3DSeriesData(const QVector< QwtPoint3D >& samples)
	: QwtArraySeriesData< QwtPoint3D >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtPoint3DSeriesData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtIntervalSeriesData::QwtIntervalSeriesData(const QVector< QwtIntervalSample >& samples)
	: QwtArraySeriesData< QwtIntervalSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtIntervalSeriesData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtVectorFieldData::QwtVectorFieldData(const QVector< QwtVectorFieldSample >& samples)
	: QwtArraySeriesData< QwtVectorFieldSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtVectorFieldData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtSetSeriesData::QwtSetSeriesData(const QVector< QwtSetSample >& samples) : QwtArraySeriesData< QwtSetSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtSetSeriesData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtTradingChartData::QwtTradingChartData(const QVector< QwtOHLCSample >& samples)
	: QwtArraySeriesData< QwtOHLCSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtTradingChartData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtBoxChartData::QwtBoxChartData(const QVector< QwtBoxSample >& samples) : QwtArraySeriesData< QwtBoxSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtBoxChartData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Constructor
 * @param samples Samples
 */
QwtBoxOutlierChartData::QwtBoxOutlierChartData(const QVector< QwtBoxOutlierSample >& samples)
	: QwtArraySeriesData< QwtBoxOutlierSample >(samples)
{
}

/**
 * @brief Calculate the bounding rectangle
 * @details The bounding rectangle is calculated once by iterating over all
 *          points and is stored for all following requests.
 *
 * @return Bounding rectangle
 */
QRectF QwtBoxOutlierChartData::boundingRect() const
{
	if (cachedBoundingRect.width() < 0.0)
		cachedBoundingRect = qwtBoundingRect(*this);

	return cachedBoundingRect;
}

/**
 * @brief Get total outlier count across all boxes
 * @return Total count of all outlier values
 */
int QwtBoxOutlierChartData::totalOutlierCount() const
{
	int count = 0;
	for (size_t i = 0; i < size(); ++i)
		count += sample(i).count();
	return count;
}

/*** End of inlined file: qwt_series_data.cpp ***/

#ifdef _MSC_VER
#pragma warning (pop)
#pragma pop_macro ("_CRT_SECURE_NO_WARNINGS")
#endif
