#ifndef TEST_SIMD_H
#define TEST_SIMD_H

#include <QObject>

class TestSimd : public QObject
{
    Q_OBJECT

private Q_SLOTS:
    void initTestCase();

    void testArgMinMaxLengths();
    void testArgMinMaxPatterns();
    void testArgMinMaxNonFinite();
    void testArgMinMaxExtremes();
    void testArgMinMaxTieBreaks();
    void testArgMinMaxInvalidInput();
    void testSimdLevelSelection();

    void testRawPointViewContainers();
    void testRawPointViewRejectsDerived();

    void testBoundsAllContainers();
    void testBoundsNonFiniteAndEmpty();
    void testBoundsExtremes();
    void testBoundsDerivedFallback();
    void testBoundsCache();

    void testMinMaxReferenceLayouts();
    void testMinMaxNonFinite();
    void testMinMaxMappingCollision();
    void testMinMaxReversedAndOverflow();
    void testMinMaxNonDyadicMapping();
    void testMinMaxRoundingAndDpr();
    void testMinMaxThresholdAndFallback();
    void testMinMaxTieBreaks();

    void testLttbLayoutsFinite();
    void testLttbNonFiniteAndThresholds();
    void testLttbNextValidNegative();
    void testLttbRoundingAndDpr();
    void testLttbFallbackPaths();

    void testSimdBucketThresholdBoundaries();
    void testGoldenBaselineHashes();
};

#endif
