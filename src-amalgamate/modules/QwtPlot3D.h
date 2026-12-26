#ifndef QWTPLOT3D_AMALGAM_H
#define QWTPLOT3D_AMALGAM_H


/*** Start of inlined file: QWTAmalgamCoreRemap.h ***/
/*** End of inlined file: QWTAmalgamCoreRemap.h ***/

#include "QwtCore.h"


/*** Start of inlined file: QWTAmalgamPlot3DHeaders.h ***/

/*** Start of inlined file: qwt3d_global.h ***/
#ifndef QWT3D_GLOBAL_H
#define QWT3D_GLOBAL_H

#include <qglobal.h>

//
// Create Qwt3d DLL if QWT3D_DLL is defined (Windows only)
//

#if defined(Q_OS_WIN)
#if defined(_MSC_VER)            /* MSVC Compiler */
#pragma warning(disable : 4251)  // dll interface required for stl templates
// pragma warning(disable: 4244) // 'conversion' conversion from 'type1' to 'type2', possible loss
// of data
#pragma warning(disable : 4786)  // truncating debug info after 255 characters
#pragma warning(disable : 4660)  // template-class specialization 'identifier' is already instantiated
#if (_MSC_VER >= 1400)           /* VS8 - not sure about VC7 */
#pragma warning(disable : 4996)  /* MS security enhancements */
#endif
#endif

#if defined(QWT3D_NODLL)
#undef QWT3D_MAKEDLL
#undef QWT3D_DLL
#undef QWT3D_TEMPLATEDLL
#endif

#ifdef QWT3D_DLL
#if defined(QWT3D_MAKEDLL) /* create a Qwt3d DLL library */
#undef QWT3D_DLL
#define QWT3D_EXPORT __declspec(dllexport)
#define QWT3D_TEMPLATEDLL
#endif
#endif

#if defined(QWT3D_DLL) /* use a Qwt3d DLL library */
#define QWT3D_EXPORT __declspec(dllimport)
#define QWT3D_TEMPLATEDLL
#endif

#else                // ! Q_OS_WIN
#undef QWT3D_MAKEDLL /* ignore these for other platforms */
#undef QWT3D_DLL
#undef QWT3D_TEMPLATEDLL
#endif

#ifndef QWT3D_EXPORT
#define QWT3D_EXPORT
#endif

#endif

/*** End of inlined file: qwt3d_global.h ***/


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif


/*** Start of inlined file: qwt3d_portability.h ***/
#ifndef QWT3D_PORTABILITY_H
#define QWT3D_PORTABILITY_H

#include <qnamespace.h>

#include <QMouseEvent>

#define QWT3DLOCAL8BIT(qstring) (qstring.toLocal8Bit().constData())

const Qt::TextFlag SingleLine = Qt::TextSingleLine;

/**
 * @brief Creates a (mouse-button, modifier) pair
 * @details This class encapsulates a combination of mouse buttons and keyboard modifiers,
 *          used for defining mouse interaction states in 3D plots.
 */
class Qwt3DMouseState
{
public:
	Qwt3DMouseState(Qt::MouseButtons mb = Qt::NoButton, Qt::KeyboardModifiers km = Qt::NoModifier) : mb_(mb), km_(km)
	{
	}

	Qwt3DMouseState(Qt::MouseButton mb, Qt::KeyboardModifiers km = Qt::NoModifier) : mb_(mb), km_(km)
	{
	}

	bool operator==(const Qwt3DMouseState& ms) const
	{
		return mb_ == ms.mb_ && km_ == ms.km_;
	}

	bool operator!=(const Qwt3DMouseState& ms) const
	{
		return !operator==(ms);
	}

private:
	Qt::MouseButtons mb_;
	Qt::KeyboardModifiers km_;
};

/**
 * @brief Creates a (key-button, modifier) pair
 * @details This class encapsulates a combination of keyboard keys and modifiers,
 *          used for defining keyboard interaction states in 3D plots.
 */
class Qwt3DKeyboardState
{
public:
	Qwt3DKeyboardState(int key = Qt::Key_unknown, Qt::KeyboardModifiers km = Qt::NoModifier) : key_(key), km_(km)
	{
	}

	bool operator==(const Qwt3DKeyboardState& ms) const
	{
		return key_ == ms.key_ && km_ == ms.km_;
	}

	bool operator!=(const Qwt3DKeyboardState& ms) const
	{
		return !operator==(ms);
	}

private:
	int key_;
	Qt::KeyboardModifiers km_;
};

#endif  // QWT3D_PORTABILITY_H
/*** End of inlined file: qwt3d_portability.h ***/


/*** Start of inlined file: qwt3d_helper.h ***/
#ifndef QWT3D_HELPER_H
#define QWT3D_HELPER_H

#include <cmath>
#include <cfloat>
#include <vector>
#include <algorithm>

namespace
{
// Returns the minimum of two double values
inline double Min_(double a, double b)
{
	return (a < b) ? a : b;
}
}

// Checks if a value is practically zero (within floating-point epsilon)
inline bool isPracticallyZero(double a, double b = 0)
{
	if (!b)
		return (fabs(a) <= DBL_MIN);

	return (fabs(a - b) <= Min_(fabs(a), fabs(b)) * DBL_EPSILON);
}

#endif
/*** End of inlined file: qwt3d_helper.h ***/

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/


/*** Start of inlined file: qwt3d_color.h ***/
#ifndef QWT3D_COLOR_H
#define QWT3D_COLOR_H

#include <qstring.h>


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for color functors
 * @details Use your own color model by providing an implementation of
 *          operator()(double x, double y, double z). Colors destructor has been
 *          declared protected, in order to use only heap based objects. Plot3D
 *          will handle the objects destruction. See Qwt3DStandardColor for an example.
 *
 * Qwt3DColor is a pure value object: it holds no back-pointer to its owner and
 * never notifies anyone when its state mutates. The owning Qwt3DPlotItem is
 * responsible for triggering a rebuild after an in-place mutation (see
 * Qwt3DSurface::invalidateColors). The active z-range used for color
 * normalization is pushed in by the owner via setActiveRange() before the
 * functor is queried. This mirrors the 2D module, where QwtColorMap is a silent
 * value object and QwtPlotSpectrogram::setColorMap() drives the notification.
 */
class QWT3D_EXPORT Qwt3DColor
{
public:
	// Implement your color model here
	virtual RGBA operator()(double x, double y, double z) const = 0;
	virtual RGBA operator()(Triple const& t) const
	{
		return this->operator()(t.x, t.y, t.z);
	}
	// Should create a color vector usable by Qwt3DColorLegend. The default implementation returns its argument
	virtual ColorVector& createVector(ColorVector& vec)
	{
		return vec;
	}

	void destroy() const
	{
		delete this;
	}

	/// Sets the active z-range used for color normalization (pushed by the owning Qwt3DPlotItem before VBO/legend build)
	void setActiveRange(double zMin, double zMax)
	{
		m_zMin = zMin;
		m_zMax = zMax;
	}

protected:
	virtual ~Qwt3DColor()
	{
	}

	/// Lower bound of the active z-range (default 0.0)
	double activeZMin() const { return m_zMin; }
	/// Upper bound of the active z-range (default 1.0)
	double activeZMax() const { return m_zMax; }

private:
	double m_zMin = 0.0;
	double m_zMax = 1.0;
};

/**
 * @brief Standard color model for Qwt3DPlot - implements the data driven operator()(double x, double y, double z)
 * @details The class has a ColorVector representing z values, which will be used by
 *          operator()(double x, double y, double z)
 */
class QWT3D_EXPORT Qwt3DStandardColor : public Qwt3DColor
{
	QWT_DECLARE_PRIVATE(Qwt3DStandardColor)

public:
	// Initializes with a ColorVector of the given size sampled from the viridis colormap (default)
	explicit Qwt3DStandardColor(unsigned size = 100);
	~Qwt3DStandardColor() override;
	// Receives z-dependent color from ColorVector
	RGBA operator()(double x, double y, double z) const override;
	void setColorVector(ColorVector const& cv);
	// Resets the standard colors
	void reset(unsigned size = 100);
	// Sets unitary alpha value for all colors
	void setAlpha(double a);
	// Creates color vector for Qwt3DColorLegend - essentially a copy from the internal vector
	ColorVector& createVector(ColorVector& vec) override;

	// Set colormap from a preset name (e.g. "viridis", "plasma", "jet")
	void setPreset(const QString& presetName, unsigned size = 100);

	// Returns the current preset name (empty if set via setColorVector)
	QString presetName() const;
	// Returns the number of colors in the color vector
	unsigned colorCount() const;
	// Returns the alpha value applied by the last setAlpha() call (default 1.0)
	double alpha() const;
};

#endif

/*** End of inlined file: qwt3d_color.h ***/


/*** Start of inlined file: qwt3d_colormap_color.h ***/
#ifndef QWT3D_COLORMAP_COLOR_H
#define QWT3D_COLORMAP_COLOR_H

class QwtColorMap;
class QString;

/**
 * @brief Selects which coordinate of the (x, y, z) functor argument is mapped
 * @details The default (ColorFromZ) preserves the historical behavior of
 *          coloring by the z coordinate. ColorFromY allows amplitude coloring
 *          for items whose value axis is y (e.g. Qwt3DWaterfall traces).
 */
enum Qwt3DColorSource
{
	ColorFromX,
	ColorFromY,
	ColorFromZ   // default, preserves the existing behavior
};

/**
 * @brief Adapts a QwtColorMap (from qwt::core) for use as a Qwt3DColor.
 * @details Bridges the 2D colormap infrastructure into the 3D color functor system.
 */
class QWT3D_EXPORT Qwt3DColorMapColor : public Qwt3DColor
{
public:
	explicit Qwt3DColorMapColor(const QString& presetName = QString("viridis"), unsigned size = 256);

	Qwt3DColorMapColor(::QwtColorMap* colorMap, unsigned size = 256);

	~Qwt3DColorMapColor() override;

	RGBA operator()(double x, double y, double z) const override;
	ColorVector& createVector(ColorVector& vec) override;

	void setColorMap(::QwtColorMap* map);
	const ::QwtColorMap* colorMap() const;

	void setInterval(double min, double max);
	void reset(unsigned size = 256);
	void setAlpha(double a);

	/// Selects which coordinate of the (x, y, z) argument feeds the colormap;
	/// the active range (setActiveRange()) applies to the selected axis
	void setSourceAxis(Qwt3DColorSource source);
	/// Returns the source coordinate selection (default ColorFromZ)
	Qwt3DColorSource sourceAxis() const;

	// Returns the preset name passed to the constructor (empty if constructed from QwtColorMap*)
	QString presetName() const;
	// Returns the number of colors in the color vector
	unsigned colorCount() const;
	// Returns the alpha value (default 1.0)
	double alpha() const;
	// Returns true if a manual interval was set via setInterval()
	bool useManualInterval() const;
	// Returns the manual min value (only meaningful when useManualInterval() is true)
	double manualMin() const;
	// Returns the manual max value (only meaningful when useManualInterval() is true)
	double manualMax() const;

private:
	void rebuildColorVector(unsigned size);

	::QwtColorMap* m_colorMap;
	ColorVector m_colors;
	double m_manualMin;
	double m_manualMax;
	bool m_useManualInterval;
	double m_alpha;
	QString m_presetName;
	Qwt3DColorSource m_source;
};

#endif

/*** End of inlined file: qwt3d_colormap_color.h ***/


/*** Start of inlined file: qwt3d_theme.h ***/
#ifndef QWT3D_THEME_H
#define QWT3D_THEME_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <qstring.h>
#include <qstringlist.h>

class QwtColorMap;

class Qwt3DPlot;
class Qwt3DPlotItem;

/**
 * @brief Complete visual theme descriptor for Qwt3DPlot widgets.
 * @details Qwt3DTheme encapsulates all visual properties of a 3D plot:
 *          background color, mesh styling, data colormap, coordinate system colors,
 *          title styling, lighting preset, shading mode, plot style, and material
 *          properties.
 */
class QWT3D_EXPORT Qwt3DTheme
{
public:
	enum Preset
	{
		Default,
		Dark,
		Scientific,
		Warm,
		Cool,
		Matplotlib,
		EarthTones,
		Ocean,
		HighContrast,
		Presentation
	};

	enum LightingPreset
	{
		NoLighting,
		FlatLight,
		Studio,
		Outdoor,
		Soft
	};

	Qwt3DTheme();
	explicit Qwt3DTheme(Preset preset);
	~Qwt3DTheme();

	Qwt3DTheme(const Qwt3DTheme&);
	Qwt3DTheme& operator=(const Qwt3DTheme&);

	static Qwt3DTheme create(Preset preset);
	static Qwt3DTheme create(const QString& name);
	static QStringList availablePresets();

	// Background
	RGBA backgroundColor() const;
	void setBackgroundColor(RGBA);

	// Mesh
	RGBA meshColor() const;
	void setMeshColor(RGBA);
	double meshLineWidth() const;
	void setMeshLineWidth(double);
	bool smoothMesh() const;
	void setSmoothMesh(bool);

	// Qwt3DData Color
	QString dataColorPreset() const;
	void setDataColorPreset(const QString&);
	QwtColorMap* createColorMap() const;

	// Coordinate System
	RGBA axesColor() const;
	void setAxesColor(RGBA);
	RGBA numberColor() const;
	void setNumberColor(RGBA);
	RGBA labelColor() const;
	void setLabelColor(RGBA);
	RGBA gridLinesColor() const;
	void setGridLinesColor(RGBA);
	RGBA interiorGridLinesColor() const;
	void setInteriorGridLinesColor(RGBA);
	double interiorGridMajorWidth() const;
	void setInteriorGridMajorWidth(double);
	double interiorGridMinorWidth() const;
	void setInteriorGridMinorWidth(double);

	// Title
	RGBA titleColor() const;
	void setTitleColor(RGBA);
	QString titleFontFamily() const;
	void setTitleFontFamily(const QString&);
	int titleFontSize() const;
	void setTitleFontSize(int);
	bool titleFontBold() const;
	void setTitleFontBold(bool);

	// Lighting
	LightingPreset lightingPreset() const;
	void setLightingPreset(LightingPreset);

	// Shading
	SHADINGSTYLE shading() const;
	void setShading(SHADINGSTYLE);

	// Plot Style
	PLOTSTYLE plotStyle() const;
	void setPlotStyle(PLOTSTYLE);

	// Material
	double shininess() const;
	void setShininess(double);
	double specularIntensity() const;
	void setSpecularIntensity(double);

	// Apply to a plot
	void apply(Qwt3DPlot* plot) const;

private:
	// Apply item-level properties to a single item
	void applyToItem(Qwt3DPlotItem* item) const;
	RGBA m_backgroundColor;
	RGBA m_meshColor;
	double m_meshLineWidth;
	bool m_smoothMesh;
	QString m_dataColorPreset;
	RGBA m_axesColor;
	RGBA m_numberColor;
	RGBA m_labelColor;
	RGBA m_gridLinesColor;
	RGBA m_interiorGridLinesColor;
	double m_interiorGridMajorWidth;
	double m_interiorGridMinorWidth;
	RGBA m_titleColor;
	QString m_titleFontFamily;
	int m_titleFontSize;
	bool m_titleFontBold;
	LightingPreset m_lightingPreset;
	SHADINGSTYLE m_shading;
	PLOTSTYLE m_plotStyle;
	double m_shininess;
	double m_specularIntensity;
};

#endif

/*** End of inlined file: qwt3d_theme.h ***/


/*** Start of inlined file: qwt3d_axis.h ***/
#ifndef QWT3D_AXIS_H
#define QWT3D_AXIS_H



/*** Start of inlined file: qwt3d_autoptr.h ***/
#ifndef QWT3D_AUTOPTR_H
#define QWT3D_AUTOPTR_H

/**
 * @brief Simple auto pointer providing deep copies for raw pointer
 * @details Requirements:\n
 *          virtual T* T::clone() const;\n
 *          T::destroy() const;\n
 *          virtual ~T() private/protected\n\n
 *          clone() is necessary for the pointer to preserve polymorphic behaviour.
 *          The pointer requires also heap based objects with regard to the template
 *          argument in order to be able to get ownership and control over destruction.
 */
template< typename T >
class Qwt3DClonePtr
{
public:
	// Standard ctor
	explicit Qwt3DClonePtr(T* ptr = nullptr) : rawptr_(ptr)
	{
	}
	// Dtor (calls T::destroy)
	~Qwt3DClonePtr()
	{
		destroyRawPtr();
	}

	// Copy ctor (calls (virtual) clone())
	Qwt3DClonePtr(Qwt3DClonePtr const& val)
	{
		rawptr_ = val.rawptr_->clone();
	}

	// Assignment in the same spirit as copy ctor
	Qwt3DClonePtr< T >& operator=(Qwt3DClonePtr const& val)
	{
		if (this == &val)
			return *this;

		destroyRawPtr();
		rawptr_ = val.rawptr_->clone();

		return *this;
	}

	// Pointer-like access operator
	T* operator->() const
	{
		return rawptr_;
	}

	// Dereferencing operator
	T& operator*() const
	{
		return *rawptr_;
	}

private:
	T* rawptr_;
	void destroyRawPtr()
	{
		if (rawptr_)
			rawptr_->destroy();
		rawptr_ = nullptr;
	}
};

#endif  // QWT3D_AUTOPTR_H

/*** End of inlined file: qwt3d_autoptr.h ***/


/*** Start of inlined file: qwt3d_label.h ***/
#ifndef QWT3D_LABEL_H
#define QWT3D_LABEL_H

#include <qpixmap.h>
#include <qimage.h>
#include <qfont.h>
#include <qpainter.h>
#include <qfontmetrics.h>


/*** Start of inlined file: qwt3d_drawable.h ***/
#ifndef QWT3D_DRAWABLE_H
#define QWT3D_DRAWABLE_H


/*** Start of inlined file: qwt3d_render_context.h ***/
#ifndef QWT3D_RENDER_CONTEXT_H
#define QWT3D_RENDER_CONTEXT_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <QMatrix4x4>
#include <QOpenGLShaderProgram>
#include <QPointF>
#include <QSize>

class Qwt3DTextBatch;

/**
 * @brief Bundles all widget resources that drawables need during rendering
 * @details A value struct constructed per-call-site in Qwt3DPlot::paintGL()
 *          with the matrices, viewport, and shared shader programs current
 *          at that moment. Passed by const reference down the drawable draw
 *          chain, replacing the former Qwt3DPlot* back-pointer baked into
 *          Qwt3DDrawable (deferred smell #1, resolved).
 *
 * The coordinate-conversion methods (worldToScreen, screenToWorld,
 * relativePosition) are pure CPU math over the stored matrices and viewport
 * — no OpenGL calls — so the context is self-contained and copyable.
 *
 * @code
 * // Constructed in paintGL() per draw phase:
 * Qwt3DRenderContext ctx;
 * ctx.modelView = d->m_modelView;
 * ctx.projection = d->m_projection;
 * ctx.viewport = viewportSize();
 * ctx.lineShader = d->m_lineShader;
 * ctx.polygonShader = d->m_polygonShader;
 * ctx.textShader = d->m_textShader;
 *
 * d->m_coordinates.draw(ctx);
 * @endcode
 */
struct QWT3D_EXPORT Qwt3DRenderContext
{
	// Matrices — current at time of construction (per-call-site in paintGL)
	QMatrix4x4 modelView;
	QMatrix4x4 projection;

	// Viewport in pixels (already resolved from widget size fallback)
	QSize viewport;

	// True while the scene is replayed for the gl2ps vector capture: line and
	// polygon draws then use qwt3dEmitVerticesForVectorExport() instead of the
	// shader paths (the feedback buffer needs explicit colors)
	bool vectorExport = false;

	// Shared shader programs (non-owning pointers, valid during paintGL)
	QOpenGLShaderProgram* lineShader = nullptr;
	QOpenGLShaderProgram* polygonShader = nullptr;
	QOpenGLShaderProgram* textShader = nullptr;

	// Frame wide collection of the label quads, flushed once per draw phase by
	// Qwt3DPlot::paintGL(). Null while no text batching is active (e.g. during
	// the gl2ps vector export, where labels emit device text immediately).
	Qwt3DTextBatch* textBatch = nullptr;

	// Projects a world-space point to screen (viewport) pixel coordinates
	QPointF worldToScreen(const Triple& world) const;

	// Unprojects a screen (viewport) pixel point to world-space coordinates
	Triple screenToWorld(const QPointF& screen) const;

	// Converts a relative viewport position [0..1] to world coordinates
	Triple relativePosition(Triple rel) const;
};

#endif

/*** End of inlined file: qwt3d_render_context.h ***/


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for Drawables
 * @details Drawables are scene-graph nodes rendered during paintGL.
 *          They no longer manage legacy GL state. Each drawable receives
 *          its rendering resources (shaders, matrices, viewport, coordinate
 *          conversion) through a Qwt3DRenderContext passed to draw(),
 *          eliminating the former Qwt3DPlot* back-pointer (deferred smell #1,
 *          resolved).
 */
class QWT3D_EXPORT Qwt3DDrawable
{
	QWT_DECLARE_PRIVATE(Qwt3DDrawable)

public:
	virtual ~Qwt3DDrawable() = 0;

	// Draws the drawable and all attached children
	virtual void draw(const Qwt3DRenderContext& ctx);

	void attach(Qwt3DDrawable*);
	void detach(Qwt3DDrawable*);
	void detachAll();

	virtual void setColor(double r, double g, double b, double a = 1);
	virtual void setColor(RGBA rgba);
	/// Returns the drawable's color
	RGBA color() const;

protected:
	RGBA m_color;

	Qwt3DDrawable();
	Qwt3DDrawable(Qwt3DDrawable&& other) noexcept;
	Qwt3DDrawable& operator=(Qwt3DDrawable&& other) noexcept;
};

#endif

/*** End of inlined file: qwt3d_drawable.h ***/


/*** Start of inlined file: qwt3d_io_gl2ps.h ***/
#ifndef QWT3D_IO_GL2PS_H
#define QWT3D_IO_GL2PS_H

#include <ctime>


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/


/*** Start of inlined file: qwt3d_io.h ***/
#ifndef QWT3D_IO_H
#define QWT3D_IO_H

#include <vector>
#include <algorithm>

#include <qstring.h>
#include <qstringlist.h>

class Qwt3DPlot;

/**
 * @brief Generic interface for standard and user written I/O handlers
 * @details Qwt3DIO provides a generic interface for standard and user written I/O handlers.
 *          It also provides functionality for the registering of such handlers in the
 *          framework. The interface mimics roughly Qt's QImageIO functions for defining
 *          image input/output functions.
 */
class QWT3D_EXPORT Qwt3DIO
{

public:
	// The function type that can be processed by the define... members
	using Function = bool (*)(Qwt3DPlot*, QString const& fname);

	/**
	 * @brief Functor class for more flexible IO handler implementation
	 * @details This class gives more flexibility in implementing userdefined IO handlers
	 *          than the simple Qwt3DIO::Function type.
	 */
	class Functor
	{
	public:
		virtual ~Functor()
		{
		}
		// Must clone the content of *this for an object of a derived class
		virtual Functor* clone() const = 0;
		// The workhorse of the user-defined implementation
		virtual bool operator()(Qwt3DPlot* plot, QString const& fname) = 0;
	};

	// Define an input handler for a format with a function
	static bool defineInputHandler(QString const& format, Function func);
	// Define an output handler for a format with a function
	static bool defineOutputHandler(QString const& format, Function func);
	// Define an input handler for a format with a functor
	static bool defineInputHandler(QString const& format, Functor const& func);
	// Define an output handler for a format with a functor
	static bool defineOutputHandler(QString const& format, Functor const& func);
	// Save plot to file in specified format
	static bool save(Qwt3DPlot*, QString const& fname, QString const& format);
	// Load plot from file in specified format
	static bool load(Qwt3DPlot*, QString const& fname, QString const& format);
	// Returns list of available input formats
	static QStringList inputFormatList();
	// Returns list of available output formats
	static QStringList outputFormatList();
	// Returns output handler for a format
	static Functor* outputHandler(QString const& format);
	// Returns input handler for a format
	static Functor* inputHandler(QString const& format);

private:
	Qwt3DIO()
	{
	}

	// Lightweight Functor encapsulating a Qwt3DIO::Function
	class Wrapper : public Functor
	{
	public:
		// Performs actual input
		Functor* clone() const override
		{
			return new Wrapper(*this);
		}
		// Creates a Wrapper object from a function pointer
		explicit Wrapper(Function h) : hdl(h)
		{
		}
		// Returns a pointer to the wrapped function
		bool operator()(Qwt3DPlot* plot, QString const& fname) override
		{
			return (hdl) ? (*hdl)(plot, fname) : false;
		}

	private:
		Function hdl;
	};

	struct Entry
	{
		Entry();
		~Entry();

		Entry(Entry const& e);
		void operator=(Entry const& e);

		Entry(QString const& s, Functor const& f);
		Entry(QString const& s, Function f);

		QString fmt;
		Functor* iofunc;
	};

	struct FormatCompare
	{
		explicit FormatCompare(Entry const& e);
		bool operator()(Entry const& e);

		Entry e_;
	};

	struct FormatCompare2
	{
		explicit FormatCompare2(QString s);
		bool operator()(Entry const& e);

		QString s_;
	};

	using Container = std::vector< Entry >;
	using IT        = Container::iterator;

	static bool add_unique(Container& l, Entry const& e);
	static IT find(Container& l, QString const& fmt);
	static Container& rlist();
	static Container& wlist();
	static void setupHandler();
};

/**
 * @brief Provides Qt's Pixmap output facilities
 */
class QWT3D_EXPORT Qwt3DPixmapWriter : public Qwt3DIO::Functor
{
	friend class Qwt3DIO;
	QWT_DECLARE_PRIVATE(Qwt3DPixmapWriter)

public:
	Qwt3DPixmapWriter();
	~Qwt3DPixmapWriter() override;

	// Set output quality
	void setQuality(int val);

private:
	Qwt3DIO::Functor* clone() const override;
	bool operator()(Qwt3DPlot* plot, QString const& fname) override;
};

#endif

/*** End of inlined file: qwt3d_io.h ***/

/**
 * @brief Provides EPS, PS, PDF, SVG, PGF and TeX output
 * @details Qwt3DVectorWriter provides vector graphics output through the gl2ps library,
 *          supporting EPS, PS, PDF, SVG, PGF and TeX formats.
 *
 * @note gl2ps relies on the Compatibility Profile GL state. In the modernized
 *       Core Profile renderer, vector export may not reflect the correct
 *       transformation. This is a known limitation; full modernization requires
 *       generating vector output from VBO vertex data directly.
 */
class QWT3D_EXPORT Qwt3DVectorWriter : public Qwt3DIO::Functor
{
	friend class Qwt3DIO;
	QWT_DECLARE_PRIVATE(Qwt3DVectorWriter)

public:
	// The possible output formats for the text parts of the scene
	enum TEXTMODE
	{
		PIXEL,
		NATIVE,
		TEX
	};

	// The possible behaviour for landscape settings
	enum LANDSCAPEMODE
	{
		ON,
		OFF,
		AUTO
	};

	// The possible sorting types which are translated in gl2ps types
	enum SORTMODE
	{
		NOSORT,
		SIMPLESORT,
		BSPSORT
	};

	Qwt3DVectorWriter();
	~Qwt3DVectorWriter() override;

	// Sets landscape mode
	void setLandscape(LANDSCAPEMODE val);
	// Returns the current landscape mode
	LANDSCAPEMODE landscape() const;

	void setTextMode(TEXTMODE val, QString fname = "");
	// Return current text output mode
	TEXTMODE textMode() const;

	// Sets one of the SORTMODE sorting modes
	void setSortMode(SORTMODE val);
	// Returns gl2ps sorting type
	SORTMODE sortMode() const;
	// Turns compressed output on or off (no effect if zlib support is not available)
	void setCompressed(bool val);
	// Returns compression mode (always false if zlib support has not been set)
	bool compressed() const;

	bool setFormat(QString const& format);

private:
	Qwt3DIO::Functor* clone() const override;
	bool operator()(Qwt3DPlot* plot, QString const& fname) override;
};

/**
 * @brief Emits interleaved vertices as an immediate mode primitive for the vector export
 * @param[in] mode Primitive type (GL_TRIANGLES, GL_LINES, GL_POINTS, ...)
 * @param[in] vertices Interleaved vertex data: x y z r g b a (7 floats per vertex)
 * @param[in] vertexCount Number of vertices in @p vertices
 * @param[in] indices Optional index list; when null the vertices are used in order
 * @param[in] indexCount Number of indices to emit
 * @param[in] overrideColor Optional RGBA overriding the per-vertex colors
 * @param[in] modelView Column major modelview matrix (as uploaded to the shaders)
 * @param[in] projection Column major projection matrix
 *
 * @details gl2ps captures primitives from the GL_FEEDBACK buffer, where the
 *          color of every vertex is the fixed-function current color - the
 *          GLSL render path of this module never writes it, so a feedback
 *          replay of the shader based scene produces fully transparent
 *          primitives (the surfaces were invisible in PDF/SVG exports). This
 *          function feeds the captured geometry explicitly: the vertices are
 *          transformed on the CPU by the same matrices the shaders use and
 *          submitted with glColor4f()/glVertex4f() (the fixed-function
 *          matrices stay at their defaults, so the vertex positions are the
 *          clip coordinates).
 *
 *          Only meaningful while the GL render mode is GL_FEEDBACK.
 */
void qwt3dEmitVerticesForVectorExport(unsigned int mode,
									  const float* vertices,
									  int vertexCount,
									  const unsigned int* indices,
									  int indexCount,
									  const float* overrideColor,
									  const float* modelView,
									  const float* projection);

int setDeviceLineWidth(float val);
int setDevicePointSize(float val);
int drawDevicePixels(int width, int height, unsigned int format, unsigned int type, const void* pixels);
int drawDeviceText(const char* str,
				   const char* fontname,
				   int fontsize,
				   Triple pos,
				   RGBA rgba,
				   ANCHOR align,
				   double gap);
void setDevicePolygonOffset(float factor, float units);

#endif  // QWT3D_IO_GL2PS_H

/*** End of inlined file: qwt3d_io_gl2ps.h ***/

/**
 * @brief A Qt string or an output device dependent string
 * @details Qwt3DLabel provides text rendering on 3D plots, supporting both Qt string
 *          representation and device-dependent string output.
 */
class QWT3D_EXPORT Qwt3DLabel : public Qwt3DDrawable
{
	QWT_DECLARE_PRIVATE(Qwt3DLabel)

public:
	Qwt3DLabel();
	~Qwt3DLabel() override;
	Qwt3DLabel(const Qwt3DLabel& other);
	Qwt3DLabel(Qwt3DLabel&& other) noexcept;
	Qwt3DLabel& operator=(const Qwt3DLabel& other);
	Qwt3DLabel& operator=(Qwt3DLabel&& other) noexcept;
	// Construct label and initialize with font
	Qwt3DLabel(const QString& family, int pointSize, int weight = QFont::Normal, bool italic = false);

	// Sets the labels font
	void setFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);

	// Fine tunes label
	void adjust(int gap);
	// Returns the gap caused by adjust()
	double gap() const;
	// Sets the labels position
	void setPosition(Triple pos, ANCHOR a = BottomLeft);
	// Sets the labels position relative to screen
	void setRelPosition(Tuple rpos, ANCHOR a, const Qwt3DRenderContext& ctx);
	// Receives bottom left label position
	Triple first() const;
	// Receives top right label position
	Triple second() const;
	// Defines an anchor point for the labels surrounding rectangle
	ANCHOR anchor() const;
	virtual void setColor(double r, double g, double b, double a = 1) override;
	virtual void setColor(RGBA rgba) override;

	// Sets the labels string
	void setString(QString const& s);
	// Returns the labels string
	QString string() const;
	// Actual drawing
	void draw(const Qwt3DRenderContext& ctx) override;

	// Decides about use of PDF standard fonts for PDF output
	static void useDeviceFonts(bool val);

private:
	void init();
	void init(const QString& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	void update();
	void convert2screen(const Qwt3DRenderContext& ctx);
	double width() const;
	double height() const;
};

#endif  // QWT3D_LABEL_H

/*** End of inlined file: qwt3d_label.h ***/


/*** Start of inlined file: qwt3d_scale.h ***/
#ifndef QWT3D_SCALE_H
#define QWT3D_SCALE_H

#include <vector>
#include <qstring.h>
#include <QVector>

/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/


/**
 * @brief Non-visual scale class encapsulating tic generation
 * @details The class encapsulates non-visual scales. It is utilized by Qwt3DAxis and also
 *          collaborates closely with Qwt3DAutoScaler. A Qwt3DScale allows control over all aspects
 *          of tic generation including arbitrary transformations of tic values into corresponding
 *          strings. The strings contain what eventually will be shown as tic labels.
 *          Standard linear and logarithmic scales have been integrated into the Qwt3DAxis interface.
 *          User-defined axes can be derived from Qwt3DScale, Qwt3DLinearScale et al.
 */
class QWT3D_EXPORT Qwt3DScale
{
	friend class Qwt3DAxis;
	friend class Qwt3DClonePtr< Qwt3DScale >;

protected:
	QWT_DECLARE_PRIVATE(Qwt3DScale)

	Qwt3DScale();
	virtual ~Qwt3DScale();
	virtual QString ticLabel(unsigned int idx) const;

	virtual void setLimits(double start, double stop);
	// Sets number of major intervals
	virtual void setMajors(int val);
	// Sets number of minor intervals per major interval
	virtual void setMinors(int val);
	virtual void setMajorLimits(double start, double stop);

	// Returns major intervals
	int majors() const;
	// Returns minor intervals
	int minors() const;

	// Derived classes should return a new heap based object here
	virtual Qwt3DScale* clone() const = 0;
	// This function should setup the 2 vectors for major and minor positions
	virtual void calculate() = 0;
	virtual int autoscale(double& a, double& b, double start, double stop, int ivals);

	// Returns const reference to major tic positions
	const std::vector< double >& majorTicks() const;
	// Returns const reference to minor tic positions
	const std::vector< double >& minorTicks() const;

	// Copies Qwt3DScale base state from another Qwt3DScale (used by derived clone())
	void copyFrom(const Qwt3DScale& other);

private:
	void destroy() const;
};

/**
 * @brief The standard (1:1) mapping class for axis numbering
 */
class QWT3D_EXPORT Qwt3DLinearScale : public Qwt3DScale
{
	friend class Qwt3DAxis;
	friend class Qwt3DClonePtr< Qwt3DScale >;

protected:
	QWT_DECLARE_PRIVATE(Qwt3DLinearScale)

	Qwt3DLinearScale();
	~Qwt3DLinearScale() override;
	int autoscale(double& a, double& b, double start, double stop, int ivals) override;
	// Returns a new heap based object utilized from Qwt3DClonePtr
	Qwt3DScale* clone() const override;
	void calculate() override;

	// Copies the linear autoscaler state (for derived clone() implementations)
	void copyLinearScaleState(const Qwt3DLinearScale& other);
};

/**
 * @brief Log10 scale
 */
class QWT3D_EXPORT Qwt3DLogScale : public Qwt3DScale
{
	friend class Qwt3DAxis;
	friend class Qwt3DClonePtr< Qwt3DScale >;

protected:
	QString ticLabel(unsigned int idx) const override;
	void setMinors(int val) override;
	// Standard ctor
	Qwt3DLogScale();
	~Qwt3DLogScale() override;
	// Returns a new heap based object utilized from Qwt3DClonePtr
	Qwt3DScale* clone() const override;
	void calculate() override;

private:
	void setupCounter(double& k, int& step);
};

/**
 * @brief Linear scale whose major tic labels come from a user supplied string list
 * @details Qwt3DAxis::drawTicLabel() asks the scale for the label of every major
 *          tic via ticLabel(idx). With this scale the depth axis of a waterfall
 *          can read "t=-2.4s", "frame 17", ... instead of plain numbers.
 *
 * Qwt3DAxis::setScale() hands the scale object to a Qwt3DClonePtr, whose
 * assignment calls clone(). Any derived scale that does not override clone()
 * is sliced to its base class right inside setScale(), and the custom
 * ticLabel() silently stops working. Qwt3DTextScale overrides clone(), so it
 * survives the clone; user-defined scale classes must do the same.
 *
 * @code
 * auto* scale = new Qwt3DTextScale();
 * scale->setLabels({ "oldest", "-32", "-16", "newest" });
 * plot->coordinates()->axes[Qwt3D::Z1].setScale(scale);
 * plot->coordinates()->axes[Qwt3D::Z1].setMajors(3);
 * @endcode
 */
class QWT3D_EXPORT Qwt3DTextScale : public Qwt3DLinearScale
{
	friend class Qwt3DAxis;
	friend class Qwt3DClonePtr< Qwt3DScale >;

public:
	Qwt3DTextScale();

	/// Sets the label list (indexed by major tic index)
	void setLabels(const QVector<QString>& labels);
	/// Returns the label list
	QVector<QString> labels() const;

protected:
	QString ticLabel(unsigned int idx) const override;
	// Must override: Qwt3DAxis::setScale() clones the object via Qwt3DClonePtr
	Qwt3DScale* clone() const override;

private:
	QVector<QString> m_labels;
};

#endif  // QWT3D_SCALE_H

/*** End of inlined file: qwt3d_scale.h ***/


/*** Start of inlined file: qwt3d_autoscaler.h ***/
#ifndef QWT3D_AUTOSCALER_H
#define QWT3D_AUTOSCALER_H

#include <vector>

/**
 * @brief Abstract base class for autoscaler
 */
class QWT3D_EXPORT Qwt3DAutoScaler
{
	friend class Qwt3DClonePtr< Qwt3DAutoScaler >;

protected:
	virtual Qwt3DAutoScaler* clone() const                                        = 0;
	virtual int execute(double& a, double& b, double start, double stop, int ivals) = 0;
	virtual ~Qwt3DAutoScaler()
	{
	}

private:
	void destroy() const
	{
		delete this;
	}
};

/**
 * @brief Automatic beautifying of linear scales
 */
class QWT3D_EXPORT Qwt3DLinearAutoScaler : public Qwt3DAutoScaler
{
	friend class Qwt3DLinearScale;

protected:
	QWT_DECLARE_PRIVATE(Qwt3DLinearAutoScaler)

	Qwt3DLinearAutoScaler();
	explicit Qwt3DLinearAutoScaler(std::vector< double >& mantisses);
	~Qwt3DLinearAutoScaler() override;
	Qwt3DAutoScaler* clone() const override;
	int execute(double& a, double& b, double start, double stop, int ivals) override;

	// Copies state from another Qwt3DLinearAutoScaler (used by Qwt3DLinearScale::clone)
	void copyStateFrom(const Qwt3DLinearAutoScaler& other);

private:
	void init(double start, double stop, int ivals);
	double anchorvalue(double start, double mantisse, int exponent);
	int segments(int& l_intervals, int& r_intervals, double start, double stop, double anchor, double mantissa, int exponent);
};

#endif

/*** End of inlined file: qwt3d_autoscaler.h ***/

/**
 * @brief Autoscalable axis with caption
 * @details Axes are highly customizable especially in terms
 *          of labeling and scaling.
 */
class QWT3D_EXPORT Qwt3DAxis : public Qwt3DDrawable
{
	QWT_DECLARE_PRIVATE(Qwt3DAxis)

public:
	// Constructs standard axis
	Qwt3DAxis();
	// Constructs a new axis with specified limits
	Qwt3DAxis(Triple beg, Triple end);
	// Destructor
	~Qwt3DAxis() override;

	// Draws axis
	void draw(const Qwt3DRenderContext& ctx) override;

	// Positionate axis
	void setPosition(const Triple& beg, const Triple& end);
	// Returns axis' position
	void position(Triple& beg, Triple& end) const;
	// Returns axis' beginning position
	Triple begin() const;
	// Returns axis' ending position
	Triple end() const;
	// Returns axis' length
	double length() const;

	// Sets tics lengths in world coordinates
	void setTicLength(double majorl, double minorl);
	// Returns tics lengths
	void ticLength(double& majorl, double& minorl) const;
	// Sets tic orientation
	void setTicOrientation(double tx, double ty, double tz);
	// Same function as above
	void setTicOrientation(const Triple& val);
	// Returns tic orientation
	Triple ticOrientation() const;
	// Sets two-sided tics (default is false)
	void setSymmetricTics(bool b);

	// Sets font for axis label
	void setLabelFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	// Sets font for axis label
	void setLabelFont(QFont const& font);
	// Returns current label font
	QFont const& labelFont() const;

	// Sets label content
	void setLabelString(QString const& name);
	// Returns whether the axis title is drawn
	bool label() const;
	// Returns label content
	QString labelString() const;
	void setLabelPosition(const Triple& pos, ANCHOR);
	void setLabelColor(RGBA col);
	// Returns the label color
	RGBA labelColor() const;
	// Turns label drawing on or off
	void setLabel(bool val);
	// Shifts label in device coordinates dependent on anchor
	void adjustLabel(int val);

	// Turns scale drawing on or off
	void setScaling(bool val);
	// Returns, if scale drawing is on or off
	bool scaling() const;
	void setScale(SCALETYPE);
	void setScale(Qwt3DScale* item);
	// Returns the active scale object (the clone stored by setScale())
	const Qwt3DScale* scale() const;
	// Turns number drawing on or off
	void setNumbers(bool val);
	// Returns, if number drawing is on or off
	bool numbers() const;
	// Sets the color for axes numbers
	void setNumberColor(RGBA col);
	// Returns the color for axes numbers
	RGBA numberColor() const;
	// Sets font for numbering
	void setNumberFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	// Overloaded member, works like the above function
	void setNumberFont(QFont const&);
	// Returns current numbering font
	QFont const& numberFont() const;
	// Sets anchor position for numbers
	void setNumberAnchor(ANCHOR a);
	// Shifts axis numbers in device coordinates dependent on anchor
	void adjustNumbers(int val);

	// Turns Autoscaling on or off
	void setAutoScale(bool val = true);
	// actual Autoscaling mode
	bool autoScale() const;

	// Requests major intervals (maybe changed, if autoscaling is present)
	void setMajors(int val);
	// Requests minor intervals
	void setMinors(int val);
	// Returns number of major intervals
	int majors() const;
	// Returns number of minor intervals
	int minors() const;
	// Returns positions for actual major tics (also if invisible)
	TripleField const& majorPositions() const;
	// Returns positions for actual minor tics (also if invisible)
	TripleField const& minorPositions() const;

	// Sets line width for axis components
	void setLineWidth(double val, double majfac = 0.9, double minfac = 0.5);
	// Returns line width for axis body
	double lineWidth() const;
	// Returns Line width for major tics
	double majLineWidth() const;
	// Returns Line width for minor tics
	double minLineWidth() const;

	// Sets interval
	void setLimits(double start, double stop);
	// Returns axis interval
	void limits(double& start, double& stop) const;
	// Enforces recalculation of ticmark positions
	void recalculateTics();

private:
	void init();
	void drawBase(const Qwt3DRenderContext& ctx);
	void drawTics(const Qwt3DRenderContext& ctx);
	void drawTicLabel(const Qwt3DRenderContext& ctx, Triple Pos, int mtic);
	Triple drawTic(Triple nadir, double length);
	void drawLabel(const Qwt3DRenderContext& ctx);
	bool prepTicCalculation(Triple& startpoint);

	Triple biggestNumberString(const Qwt3DRenderContext& ctx);

	void drawLines(const Qwt3DRenderContext& ctx, const QVector<float>& vertices, double lineWidth);
};

#endif

/*** End of inlined file: qwt3d_axis.h ***/


/*** Start of inlined file: qwt3d_coordsys.h ***/
#ifndef QWT3D_COORDSYS_H
#define QWT3D_COORDSYS_H


/*** Start of inlined file: qwt3d_colorlegend.h ***/
#ifndef QWT3D_COLORLEGEND_H
#define QWT3D_COLORLEGEND_H

#include <QRectF>

/**
 * @brief A flat color legend
 * @details The class visualizes a ColorVector together with a scale (axis)
 *          and a caption. ColorLegends are vertical or horizontal.
 */
class QWT3D_EXPORT Qwt3DColorLegend : public Qwt3DDrawable
{
	QWT_DECLARE_PRIVATE(Qwt3DColorLegend)

public:
	// Possible anchor points for caption and axis
	enum SCALEPOSITION
	{
		Top,
		Bottom,
		Left,
		Right
	};

	// Orientation of the legend
	enum ORIENTATION
	{
		BottomTop,
		LeftRight
	};

	// Predefined screen positions for the legend
	enum Position
	{
		PosTopLeft,
		PosTopCenter,
		PosTopRight,
		PosLeftCenter,
		PosCenter,
		PosRightCenter,
		PosBottomLeft,
		PosBottomCenter,
		PosBottomRight,
		PosCustom
	};

	// Standard constructor
	Qwt3DColorLegend();
	~Qwt3DColorLegend() override;

	// Draws the object - called by paintGL()
	void draw(const Qwt3DRenderContext& ctx) override;

	// Sets the relative position of the legend inside widget
	void setRelPosition(Tuple relMin, Tuple relMax);
	// Sets legend to a predefined screen position
	void setPosition(Position pos);
	// Sets legend position using absolute pixel coordinates (Qt coordinate system, origin top-left)
	void setAbsolutePosition(const QRectF& pixelRect);
	// Returns the current position mode
	Position position() const;
	// Returns the absolute pixel rect (only meaningful when useAbsolutePosition() is true)
	QRectF absolutePosition() const;
	// Returns true if absolute positioning is active
	bool useAbsolutePosition() const;
	// Returns the legend orientation
	ORIENTATION orientation() const;
	// Returns the scale position
	SCALEPOSITION scalePosition() const;
	// Returns whether the scale is drawn
	bool drawScale() const;
	// Returns the scale limits
	void limits(double& start, double& stop) const;
	// Returns the number of major tics
	int majors() const;
	// Returns the number of minor tics
	int minors() const;
	// Returns the legend caption string
	QString titleString() const;
	// Sets legend orientation and scale position
	void setOrientation(ORIENTATION, SCALEPOSITION);
	// Sets the limit of the scale
	void setLimits(double start, double stop);
	// Sets scale major tics
	void setMajors(int);
	// Sets scale minor tics
	void setMinors(int);
	// Sets whether a scale will be drawn
	void drawScale(bool val);
	// Sets whether the scale will have scale numbers
	void drawNumbers(bool val);
	// Sets whether the axis is autoscaled or not
	void setAutoScale(bool val);
	// Sets another scale
	void setScale(Qwt3DScale* scale);
	// Sets one of the predefined scale types
	void setScale(SCALETYPE);

	// Sets the legends caption string
	void setTitleString(QString const& s);

	// Sets the legends caption font
	void setTitleFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);

	// The color vector
	ColorVector colors;

private:
	ParallelEpiped geometry() const;
	void setGeometryInternal(const Qwt3DRenderContext& ctx);
};

#endif

/*** End of inlined file: qwt3d_colorlegend.h ***/

/**
 * @brief A coordinate system with different styles (BOX, FRAME)
 */
class QWT3D_EXPORT Qwt3DCoordinateSystem : public Qwt3DDrawable
{
	QWT_DECLARE_PRIVATE(Qwt3DCoordinateSystem)

public:
	explicit Qwt3DCoordinateSystem(Triple blb = Triple(0, 0, 0),
							  Triple ftr = Triple(0, 0, 0),
							  COORDSTYLE = BOX);
	~Qwt3DCoordinateSystem() override;

	void init(Triple beg = Triple(0, 0, 0), Triple end = Triple(0, 0, 0));
	// Set style for the coordinate system (NOCOORD, FRAME or BOX)
	void setStyle(COORDSTYLE s,
				  AXIS frame_1 = X1,
				  AXIS frame_2 = Y1,
				  AXIS frame_3 = Z1);
	// Return style of the coordinate system
	COORDSTYLE style() const;
	// first == front_left_bottom, second == back_right_top
	void setPosition(Triple first, Triple second);

	// Set common color for all axes
	void setAxesColor(RGBA val);
	// Returns the common axes color
	RGBA axesColor() const;
	// Set common font for all axis numberings
	void setNumberFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	// Set common font for all axis numberings
	void setNumberFont(QFont const& font);
	// Returns the common number font (delegates to first axis)
	QFont numberFont() const;
	// Set common color for all axis numberings
	void setNumberColor(RGBA val);
	// Returns the common number color
	RGBA numberColor() const;
	// Sets an linear axis with real number items
	void setStandardScale();

	// Fine tunes distance between axis numbering and axis body
	void adjustNumbers(int val);
	// Fine tunes distance between axis label and axis body
	void adjustLabels(int val);

	// Sets color for the grid lines
	void setGridLinesColor(RGBA val);
	// Returns the grid lines color
	RGBA gridLinesColor() const;

	// Set common font for all axis labels
	void setLabelFont(QString const& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	// Set common font for all axis labels
	void setLabelFont(QFont const& font);
	// Returns the common label font (delegates to first axis)
	QFont labelFont() const;
	// Set common color for all axis labels
	void setLabelColor(RGBA val);
	// Returns the common label color
	RGBA labelColor() const;

	// Set line width for tic marks and axes
	void setLineWidth(double val, double majfac = 0.9, double minfac = 0.5);
	// Set length for tic marks (explicit override; persists across data changes)
	void setTicLength(double major, double minor);
	// Returns the explicit tic lengths (only meaningful after setTicLength(); use ticLengthScale() to check if auto)
	void ticLength(double& major, double& minor) const;
	// Set the automatic tic-length scale: fraction of the per-axis data range in
	// the tick's own pointing direction (default 0.015). Switches back to automatic
	// per-axis derivation, clearing any explicit length set via setTicLength().
	void setTicLengthScale(double scale);
	// Returns the automatic tic-length scale
	double ticLengthScale() const;
	// Switch to automatic per-axis tic-length derivation (clears explicit override)
	void setAutoTicLength();

	// Switch autoscaling of axes
	void setAutoScale(bool val = true);
	// Returns true if autoscaling is enabled (delegates to first axis)
	bool autoScale() const;

	Triple first() const;
	Triple second() const;

	void setAutoDecoration(bool val = true);
	bool autoDecoration() const;

	// Set tick position preference for auto-decorated axes
	// TICK_BOTTOM (default): ticks on visually lower axis; TICK_TOP: ticks on visually upper axis
	void setTickPosition(TICKPOSITION val);
	// Returns tick position preference
	TICKPOSITION tickPosition() const;

	// Draw smooth axes
	void setLineSmooth(bool val = true);
	// Smooth axes enabled?
	bool lineSmooth() const;

	void draw(const Qwt3DRenderContext& ctx) override;

	// Defines whether a grid between the major and/or minor tics should be drawn
	void setGridLines(bool majors, bool minors, int sides = NOSIDEGRID);
	// Returns grids switched on
	int grids() const;

	// Set interior grid lines through the box volume
	void setInteriorGridLines(bool majors, bool minors, int directions = NO_INTERIOR);
	// Returns interior grid directions switched on
	int interiorGrids() const;
	// Sets color for the interior grid lines
	void setInteriorGridLinesColor(RGBA val);
	// Returns the interior grid lines color
	RGBA interiorGridLinesColor() const;
	// Sets line width for interior grid lines
	void setInteriorGridLinesWidth(double major, double minor);

	// The vector of all 12 axes - use them to set axis properties individually
	std::vector< Qwt3DAxis > axes;

private:
	void destroy();
	void chooseAxes(const Qwt3DRenderContext& ctx);
	void autoDecorateExposedAxis(const Qwt3DRenderContext& ctx, Qwt3DAxis& ax, bool left);
	void drawMajorGridLines(const Qwt3DRenderContext& ctx);
	void drawMinorGridLines(const Qwt3DRenderContext& ctx);
	void drawMajorGridLines(Qwt3DAxis&, Qwt3DAxis&, QVector<float>& verts);
	void drawMinorGridLines(Qwt3DAxis&, Qwt3DAxis&, QVector<float>& verts);
	void drawInteriorMajorGridLines(const Qwt3DRenderContext& ctx);
	void drawInteriorMinorGridLines(const Qwt3DRenderContext& ctx);
	void drawInteriorGridLines(Qwt3DAxis& axisA, Qwt3DAxis& axisB,
							   int dirAxis, bool major, QVector<float>& verts);
	void recalculateAxesTics();
	// Applies the current tic-length model (auto per-axis, or explicit manual) to all axes
	void applyTicLengths();
	void drawGridLines(const Qwt3DRenderContext& ctx, const QVector<float>& vertices, double lineWidth);
};

#endif

/*** End of inlined file: qwt3d_coordsys.h ***/


/*** Start of inlined file: qwt3d_function.h ***/
#ifndef QWT3D_FUNCTION_H
#define QWT3D_FUNCTION_H


/*** Start of inlined file: qwt3d_gridmapping.h ***/
#ifndef QWT3D_GRIDMAPPING_H
#define QWT3D_GRIDMAPPING_H


/*** Start of inlined file: qwt3d_mapping.h ***/
#ifndef QWT3D_MAPPING_H
#define QWT3D_MAPPING_H

#include <qstring.h>


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for general mappings
 */
class QWT3D_EXPORT Qwt3DMapping
{

public:
	// Destructor
	virtual ~Qwt3DMapping()
	{
	}
	// Descriptive String
	virtual QString name() const
	{
		return QString("");
	}
};

#endif  // QWT3D_MAPPING_H

/*** End of inlined file: qwt3d_mapping.h ***/

/**
 * @brief Abstract base class for mappings acting on rectangular grids
 */
class QWT3D_EXPORT Qwt3DGridMapping : public Qwt3DMapping
{
public:
	// Constructs Qwt3DGridMapping object
	Qwt3DGridMapping();
	~Qwt3DGridMapping() override;

	// Sets number of rows and columns
	void setMesh(unsigned int columns, unsigned int rows);
	// Sets u-v domain boundaries
	void setDomain(double minu, double maxu, double minv, double maxv);
	// Restrict the mappings range to the parallelepiped
	void restrictRange(ParallelEpiped const&);

protected:
	QWT_DECLARE_PRIVATE(Qwt3DGridMapping)

	ParallelEpiped& range();
	const ParallelEpiped& range() const;

	unsigned int meshU() const;
	unsigned int meshV() const;

	double minU() const;
	double maxU() const;
	double minV() const;
	double maxV() const;
};

#endif

/*** End of inlined file: qwt3d_gridmapping.h ***/


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for mathematical functions
 * @details A Qwt3DFunction encapsulates a mathematical function with rectangular domain. The user has to
 *          adapt the pure virtual operator() to get a working object. Also, the client code should call
 *          setDomain, setMesh and create for reasonable operating conditions.
 *
 *          create() returns a Qwt3DFunctionData struct that the caller feeds to
 *          Qwt3DSurface::loadFromData(). The function no longer holds a back-pointer
 *          to the surface item (deferred smell #2, resolved).
 *
 * @code
 * class MyFunction : public Qwt3DFunction
 * {
 * public:
 *     double operator()(double x, double y) override { return std::sin(x + y); }
 * };
 *
 * MyFunction func;
 * func.setMesh(50, 50);
 * func.setDomain(-3, 3, -3, 3);
 * auto data = func.create();
 * surface->loadFromData(data);
 * @endcode
 */
class QWT3D_EXPORT Qwt3DFunction : public Qwt3DGridMapping
{

public:
	// Constructs Qwt3DFunction object
	Qwt3DFunction();
	// Overwrite this
	virtual double operator()(double x, double y) = 0;

	// Sets minimal z value
	void setMinZ(double val);
	// Sets maximal z value
	void setMaxZ(double val);

	// Evaluates the function over the mesh grid and returns the result
	virtual Qwt3DFunctionData create();
};

#endif  // QWT3D_FUNCTION_H

/*** End of inlined file: qwt3d_function.h ***/


/*** Start of inlined file: qwt3d_enrichment.h ***/
#ifndef QWT3D_ENRICHMENT_H
#define QWT3D_ENRICHMENT_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for data dependent visible user objects
 * @details Enrichments provide a framework for user defined OpenGL objects. The base class has a pure virtual
 *          function clone(). 2 additional functions are per default empty and could also get a new
 *          implementation in derived classes. They can be used for initialization issues or actions not
 *          depending on the related primitive.
 */
class QWT3D_EXPORT Qwt3DEnrichment
{
public:
	// Type of the Enrichment - only VERTEXENRICHMENT's are defined at this moment
	enum TYPE
	{
		VERTEXENRICHMENT,
		EDGEENRICHMENT,
		FACEENRICHMENT,
		VOXELENRICHMENT
	};

	Qwt3DEnrichment()
	{
	}
	virtual ~Qwt3DEnrichment()
	{
	}
	// The derived class should give back a new Derived(something) here
	virtual Qwt3DEnrichment* clone() const = 0;
	// Empty per default. Can be overwritten
	virtual void drawBegin() {};
	// Empty per default. Can be overwritten
	virtual void drawEnd() {};
	// Overwrite
	virtual TYPE type() const = 0;
};

/**
 * @brief Abstract base class for vertex dependent visible user objects
 * @details VertexEnrichments introduce a specialized draw routine for vertex dependent data.
 *          draw() is called, when the Plot realizes its internal OpenGL data representation
 *          for every Vertex associated to his argument.
 */
class QWT3D_EXPORT Qwt3DVertexEnrichment : public Qwt3DEnrichment
{
public:
	Qwt3DVertexEnrichment() : Qwt3DEnrichment()
	{
	}
	// The derived class should give back a new Derived(something) here
	virtual Qwt3DEnrichment* clone() const = 0;
	// Overwrite this
	virtual void draw(Triple const&) = 0;
	// This gives VERTEXENRICHMENT
	TYPE type() const override
	{
		return Qwt3DEnrichment::VERTEXENRICHMENT;
	}
};

#endif  // QWT3D_ENRICHMENT_H

/*** End of inlined file: qwt3d_enrichment.h ***/


/*** Start of inlined file: qwt3d_enrichment_std.h ***/
#ifndef QWT3D_ENRICHMENT_STD_H
#define QWT3D_ENRICHMENT_STD_H

/**
 * @brief The Cross Hair Style
 */
class QWT3D_EXPORT Qwt3DCrossHair : public Qwt3DVertexEnrichment
{
public:
	Qwt3DCrossHair();
	Qwt3DCrossHair(double rad, double linewidth, bool smooth, bool boxed);
	Qwt3DCrossHair(const Qwt3DCrossHair& other);
	~Qwt3DCrossHair() override;

	Qwt3DEnrichment* clone() const override;

	void configure(double rad, double linewidth, bool smooth, bool boxed);
	void drawBegin() override;
	void drawEnd() override;
	void draw(Triple const&) override;

private:
	QWT_DECLARE_PRIVATE(Qwt3DCrossHair)
};

/**
 * @brief The Point Style
 */
class QWT3D_EXPORT Qwt3DDot : public Qwt3DVertexEnrichment
{
public:
	Qwt3DDot();
	Qwt3DDot(double pointsize, bool smooth);
	Qwt3DDot(const Qwt3DDot& other);
	~Qwt3DDot() override;

	Qwt3DEnrichment* clone() const override;

	void configure(double pointsize, bool smooth);
	void drawBegin() override;
	void drawEnd() override;
	void draw(Triple const&) override;

private:
	QWT_DECLARE_PRIVATE(Qwt3DDot)
};

/**
 * @brief The Cone Style
 */
class QWT3D_EXPORT Qwt3DCone : public Qwt3DVertexEnrichment
{
public:
	Qwt3DCone();
	Qwt3DCone(double rad, unsigned quality);
	Qwt3DCone(const Qwt3DCone& other);
	~Qwt3DCone() override;

	Qwt3DEnrichment* clone() const override;

	void configure(double rad, unsigned quality);
	void draw(Triple const&) override;

private:
	QWT_DECLARE_PRIVATE(Qwt3DCone)
};

/**
 * @brief 3D vector field
 * @details The class encapsulates a vector field including its OpenGL representation as arrow field.
 *          The arrows can be configured in different aspects (color, shape, painting quality).
 */
class QWT3D_EXPORT Qwt3DArrow : public Qwt3DVertexEnrichment
{
public:
	Qwt3DArrow();
	Qwt3DArrow(const Qwt3DArrow& other);
	~Qwt3DArrow() override;

	Qwt3DEnrichment* clone() const override;

	void configure(int segs, double relconelength, double relconerad, double relstemrad);
	void setQuality(int val);
	void draw(Triple const&) override;

	void setTop(Triple t);
	void setColor(RGBA rgba);

private:
	QWT_DECLARE_PRIVATE(Qwt3DArrow)

	double calcRotation(Triple& axis, FreeVector const& vec);
};

#endif  // QWT3D_ENRICHMENT_STD_H

/*** End of inlined file: qwt3d_enrichment_std.h ***/


/*** Start of inlined file: qwt3d_io_reader.h ***/
#ifndef QWT3D_IO_READER_H
#define QWT3D_IO_READER_H

/**
 * @brief Functor for reading of native files containing grid data
 * @details As a standard input functor associated with "mes" and "MES" file extensions.
 */
class QWT3D_EXPORT Qwt3DNativeReader : public Qwt3DIO::Functor
{
	friend class Qwt3DIO;
	QWT_DECLARE_PRIVATE(Qwt3DNativeReader)

public:
	Qwt3DNativeReader();
	~Qwt3DNativeReader() override;

private:
	Qwt3DIO::Functor* clone() const override;
	bool operator()(Qwt3DPlot* plot, QString const& fname) override;
	static const char* magicstring;
	bool collectInfo(FILE*& file,
					 QString const& fname,
					 unsigned& xmesh,
					 unsigned& ymesh,
					 double& minx,
					 double& maxx,
					 double& miny,
					 double& maxy);
};

#endif  // QWT3D_IO_READER_H

/*** End of inlined file: qwt3d_io_reader.h ***/


/*** Start of inlined file: qwt3d_parametricsurface.h ***/
#ifndef QWT3D_PARAMETRICSURFACE_H
#define QWT3D_PARAMETRICSURFACE_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

/**
 * @brief Abstract base class for parametric surfaces
 * @details A Qwt3DParametricSurface encapsulates a parametric surface
 *          defined by operator()(u, v). The user overrides operator() to
 *          produce a working object. setDomain, setMesh and create should
 *          be called for reasonable operating conditions.
 *
 *          create() returns a Qwt3DParametricData struct that the caller
 *          feeds to Qwt3DSurface::loadFromData(). The class no longer holds
 *          a back-pointer to the surface item (deferred smell #2, resolved).
 *
 * @code
 * class Torus : public Qwt3DParametricSurface
 * {
 * public:
 *     Triple operator()(double u, double v) override { ... }
 * };
 *
 * Torus torus;
 * torus.setMesh(40, 40);
 * torus.setDomain(0, 2*PI, 0, 2*PI);
 * torus.setPeriodic(true, true);
 * auto data = torus.create();
 * surface->loadFromData(data);
 * @endcode
 */
class QWT3D_EXPORT Qwt3DParametricSurface : public Qwt3DGridMapping
{
	QWT_DECLARE_PRIVATE(Qwt3DParametricSurface)

public:
	// Constructs Qwt3DParametricSurface object
	Qwt3DParametricSurface();
	~Qwt3DParametricSurface() override;
	// Overwrite this
	virtual Triple operator()(double u, double v) = 0;
	// Evaluates the parametric surface over the mesh grid and returns the result
	virtual Qwt3DParametricData create();
	// Provide information about periodicity of the 'u' resp. 'v' domains
	void setPeriodic(bool u, bool v);
};

#endif

/*** End of inlined file: qwt3d_parametricsurface.h ***/


/*** Start of inlined file: qwt3d_plotitem.h ***/
#ifndef QWT3D_PLOTITEM_H
#define QWT3D_PLOTITEM_H

#include <QString>


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

class Qwt3DPlot;

/**
 * @brief Base class for all 3D plot items
 *
 * @details A Qwt3DPlotItem is "something", that can be drawn within the
 *          GL context of a Qwt3DPlot widget. Items are not widgets themselves;
 *          they are pure data + drawing logic objects that are attached to
 *          a Qwt3DPlot via attach() and rendered during Qwt3DPlot::paintGL().
 *
 * The rendering pipeline calls draw() for each attached item in order of
 * ascending z-value. Items manage their own data, geometry caching
 * (VBO/VAO), and color/style. The view transformation, projection, and
 * lighting are set up by Qwt3DPlot before draw() is called.
 *
 * To implement a custom 3D plot item, derive from Qwt3DPlotItem and
 * implement the pure virtual draw() and hull() methods:
 *
 * @code
 * class MyItem : public Qwt3DPlotItem
 * {
 * public:
 *     void draw() override
 *     {
 *         // Issue GL drawing calls using the current GL context
 *     }
 *
 *     ParallelEpiped hull() const override
 *     {
 *         return m_hull;
 *     }
 *
 * private:
 *     ParallelEpiped m_hull;
 * };
 *
 * // Usage:
 * auto plot = new Qwt3DPlot(parent);
 * auto item = new MyItem();
 * item->attach(plot);
 * @endcode
 *
 * @sa Qwt3DPlot, QwtPlotItem (2D counterpart)
 */
class QWT3D_EXPORT Qwt3DPlotItem
{
	QWT_DECLARE_PRIVATE(Qwt3DPlotItem)

public:
	/// Default constructor
	Qwt3DPlotItem();
	/// Destructor — detaches from any plot
	virtual ~Qwt3DPlotItem();

	/// Attach the item to a plot
	void attach(Qwt3DPlot* plot);
	/// Detach the item from its plot
	void detach();

	/// Get the plot this item is attached to
	Qwt3DPlot* plot() const;

	/// Draw the item using the current GL context
	virtual void draw() = 0;
	/// Get the bounding hull of the item in 3D space
	virtual ParallelEpiped hull() const = 0;

	/// Set the item title
	void setTitle(const QString& title);
	/// Get the item title
	QString title() const;

	/// Set the z-order value (controls draw sequence)
	void setZ(double z);
	/// Get the z-order value
	double z() const;

	/// Set item visibility
	void setVisible(bool on);
	/// Check if the item is visible
	bool isVisible() const;

	/// Runtime type information
	virtual int rtti() const;

	/// Notify the plot that the item has changed
	virtual void itemChanged();

	/// Populate the legend color vector from the item's color functor
	virtual void populateLegendColors(ColorVector& colors) const;

private:
	Qwt3DPlotItem(const Qwt3DPlotItem&) = delete;
	Qwt3DPlotItem& operator=(const Qwt3DPlotItem&) = delete;
};

#endif // QWT3D_PLOTITEM_H

/*** End of inlined file: qwt3d_plotitem.h ***/


/*** Start of inlined file: qwt3d_plot.h ***/
#ifndef QWT3D_PLOT_H
#define QWT3D_PLOT_H

#include <QOpenGLWidget>
#include <QMatrix4x4>
#include <QOpenGLShaderProgram>

class Qwt3DPlotItem;

/**
 * @brief Pure rendering window for 3D plots
 * @details Qwt3DPlot is the central rendering window (a QOpenGLWidget subclass).
 *          It manages GL context, view transformation, lighting, coordinate system,
 *          legend, title, and mouse/keyboard interaction. It does NOT hold any
 *          plotting data — data is managed by Qwt3DPlotItem subclasses that are
 *          attached via attach().
 *
 * The rendering pipeline in paintGL():
 *   1. Clear color + depth buffer
 *   2. Calculate view/projection matrices on CPU (QMatrix4x4)
 *   3. For each attached item (sorted by z): item->draw()
 *   4. Draw coordinate system (legacy GL temporarily)
 *   5. Draw legend and title
 *
 * @code
 * auto plot = new Qwt3DPlot(parent);
 * auto item = new MySurfaceItem();
 * item->attach(plot);
 * @endcode
 */
class QWT3D_EXPORT Qwt3DPlot : public QOpenGLWidget
{
	Q_OBJECT

public:
	// Constructor
	Qwt3DPlot(QWidget* parent = nullptr);
	// Destructor
	~Qwt3DPlot() override;

	// Render to pixmap
	QPixmap renderPixmap(int w = 0, int h = 0, bool useContext = false);
	// Create coordinate system between two points
	void createCoordinateSystem(Triple beg, Triple end);
	// Returns pointer to CoordinateSystem object
	Qwt3DCoordinateSystem* coordinates();
	// Returns pointer to ColorLegend object
	Qwt3DColorLegend* legend();

	// Returns the rotation around the X axis in degrees, mouse/keyboard input wraps it into [0..360)
	double xRotation() const;
	// Returns the rotation around the Y axis in degrees, mouse/keyboard input wraps it into [0..360)
	double yRotation() const;
	// Returns the rotation around the Z axis in degrees, mouse/keyboard input wraps it into [0..360)
	double zRotation() const;

	// Returns shift along X axis (object coordinates)
	double xShift() const;
	// Returns shift along Y axis (object coordinates)
	double yShift() const;
	// Returns shift along Z axis (object coordinates)
	double zShift() const;

	// Returns relative shift [-1..1] along X axis (view coordinates)
	double xViewportShift() const;
	// Returns relative shift [-1..1] along Y axis (view coordinates)
	double yViewportShift() const;

	// Returns scaling for X values [0..inf]
	double xScale() const;
	// Returns scaling for Y values [0..inf]
	double yScale() const;
	// Returns scaling for Z values [0..inf]
	double zScale() const;

	// Returns zoom (0..inf)
	double zoom() const;

	// Returns orthogonal (true) or perspective (false) projection
	bool ortho() const;

	// Returns the current aspect ratio mode
	ASPECTRATIOMODE aspectRatioMode() const;

	// Sets widgets background color
	void setBackgroundColor(RGBA rgba);
	// Returns the widgets background color
	RGBA backgroundRGBAColor() const;

	// Returns rectangular hull (union of all attached items' hulls)
	ParallelEpiped hull() const;

	// Show/hide color legend
	void showColorLegend(bool);
	// Returns true if the color legend is shown
	bool isColorLegendShown() const;
	// Set legend to a predefined screen position
	void setLegendPosition(Qwt3DColorLegend::Position pos);
	// Set legend position using absolute pixel coordinates
	void setLegendAbsolutePosition(const QRectF& pixelRect);

	// Set title position
	void setTitlePosition(double rely, double relx = 0.5, ANCHOR = TopCenter);
	// Set title font
	void setTitleFont(const QString& family, int pointSize, int weight = QFont::Normal, bool italic = false);
	// Set caption color
	void setTitleColor(RGBA col);
	// Set caption text (one row only)
	void setTitle(const QString& title);
	// Returns the caption text
	QString title() const;

	// Set and apply a theme
	void setTheme(const Qwt3DTheme& theme);
	// Get the current theme
	Qwt3DTheme theme() const;

	// Apply a theme preset by enum
	void applyTheme(Qwt3DTheme::Preset preset);
	// Apply a theme preset by name
	void applyTheme(const QString& presetName);

	// Assign mouse states for rotations, scales, zoom and shifts
	void assignMouse(Qwt3DMouseState xrot,
					 Qwt3DMouseState yrot,
					 Qwt3DMouseState zrot,
					 Qwt3DMouseState xscale,
					 Qwt3DMouseState yscale,
					 Qwt3DMouseState zscale,
					 Qwt3DMouseState zoom,
					 Qwt3DMouseState xshift,
					 Qwt3DMouseState yshift);

	// Returns true, if the widget accept mouse input from the user
	bool mouseEnabled() const;
	// Assign keyboard states for rotations, scales, zoom and shifts
	void assignKeyboard(Qwt3DKeyboardState xrot_n,
						Qwt3DKeyboardState xrot_p,
						Qwt3DKeyboardState yrot_n,
						Qwt3DKeyboardState yrot_p,
						Qwt3DKeyboardState zrot_n,
						Qwt3DKeyboardState zrot_p,
						Qwt3DKeyboardState xscale_n,
						Qwt3DKeyboardState xscale_p,
						Qwt3DKeyboardState yscale_n,
						Qwt3DKeyboardState yscale_p,
						Qwt3DKeyboardState zscale_n,
						Qwt3DKeyboardState zscale_p,
						Qwt3DKeyboardState zoom_n,
						Qwt3DKeyboardState zoom_p,
						Qwt3DKeyboardState xshift_n,
						Qwt3DKeyboardState xshift_p,
						Qwt3DKeyboardState yshift_n,
						Qwt3DKeyboardState yshift_p);

	// Returns true, if the widget accept keyboard input from the user
	bool keyboardEnabled() const;
	// Sets speed for keyboard driven transformations
	void setKeySpeed(double rot, double scale, double shift);
	// Gets speed for keyboard driven transformations
	void keySpeed(double& rot, double& scale, double& shift) const;

	// Sets the mouse drag speeds: rotation turns per widget dimension,
	// exponential gain of the drag scaling, world units of dragging shift
	void setMouseSpeed(double rot, double scale, double shift);
	// Gets the mouse drag speeds
	void mouseSpeed(double& rot, double& scale, double& shift) const;

	// Sets an additional mouse gesture for the y axis rotation (the roll),
	// Qwt3DMouseState() turns the extra gesture off
	void setRollMouse(Qwt3DMouseState state);
	// Returns the additional roll gesture
	Qwt3DMouseState rollMouse() const;

	// Returns true, if Lighting is enabled, false else
	bool lightingEnabled() const;
	// Returns true, if light idx is illuminated
	bool isLightIlluminated(unsigned idx = 0) const;
	// Returns a light component (GL_AMBIENT/GL_DIFFUSE/GL_SPECULAR)
	RGBA lightComponent(unsigned int property, unsigned light = 0) const;
	// Returns a material component (GL_AMBIENT/GL_DIFFUSE/GL_SPECULAR)
	RGBA materialComponent(unsigned int property) const;
	// Returns the shininess exponent
	double shininess() const;

	// Returns true while the scene is replayed for the gl2ps vector capture
	bool isVectorExportActive() const;
	// Turn light on
	void illuminate(unsigned light = 0);
	// Turn light off
	void blowout(unsigned light = 0);

	// Set material component (RGBA)
	void setMaterialComponent(unsigned int property, double r, double g, double b, double a = 1.0);
	// Set material component (intensity)
	void setMaterialComponent(unsigned int property, double intensity);
	// Set shininess exponent
	void setShininess(double exponent);
	// Set light component (RGBA)
	void setLightComponent(unsigned int property, double r, double g, double b, double a = 1.0, unsigned light = 0);
	// Set light component (intensity)
	void setLightComponent(unsigned int property, double intensity, unsigned light = 0);

	// Returns Light 'idx' rotation around X axis [-360..360] (some angles are equivalent)
	double xLightRotation(unsigned idx = 0) const;
	// Returns Light 'idx' rotation around Y axis [-360..360] (some angles are equivalent)
	double yLightRotation(unsigned idx = 0) const;
	// Returns Light 'idx' rotation around Z axis [-360..360] (some angles are equivalent)
	double zLightRotation(unsigned idx = 0) const;

	// Returns shift of Light 'idx' along X axis (object coordinates)
	double xLightShift(unsigned idx = 0) const;
	// Returns shift of Light 'idx' along Y axis (object coordinates)
	double yLightShift(unsigned idx = 0) const;
	// Returns shift of Light 'idx' along Z axis (object coordinates)
	double zLightShift(unsigned idx = 0) const;

	// Returns true if the plot has attached items
	bool hasItems() const;

	// Item list management
	virtual void attach(Qwt3DPlotItem* item);
	virtual void detach(Qwt3DPlotItem* item);
	const QList< Qwt3DPlotItem* >& itemList() const;

	// Internal: called by Qwt3DPlotItem to request a redraw
	void itemChanged(Qwt3DPlotItem* item);

	// Returns true if GL has been initialized
	bool initializedGL() const;

	// Returns the current model-view matrix (computed in paintGL)
	QMatrix4x4 modelViewMatrix() const;
	// Returns the current projection matrix (computed in paintGL)
	QMatrix4x4 projectionMatrix() const;

	// Converts a world coordinate to screen (viewport) coordinates
	QPointF worldToScreen(const Triple& world) const;
	// Converts screen (viewport) coordinates to a world coordinate
	Triple screenToWorld(const QPointF& screen) const;

	// Returns the viewport size (width, height) in pixels
	QSize viewportSize() const;

	// Shared shader accessors for drawables and items
	QOpenGLShaderProgram* lineShader() const;
	QOpenGLShaderProgram* pointShader() const;
	QOpenGLShaderProgram* polygonShader() const;
	QOpenGLShaderProgram* textShader() const;

Q_SIGNALS:

	/**
	 * @brief Signal emitted when the rotation is changed
	 * @param xAngle X axis rotation angle
	 * @param yAngle Y axis rotation angle
	 * @param zAngle Z axis rotation angle
	 */
	void rotationChanged(double xAngle, double yAngle, double zAngle);

	/**
	 * @brief Signal emitted when the shift is changed
	 * @param xShift X axis shift value
	 * @param yShift Y axis shift value
	 * @param zShift Z axis shift value
	 */
	void shiftChanged(double xShift, double yShift, double zShift);

	/**
	 * @brief Signal emitted when the viewport shift is changed
	 * @param xShift X viewport shift value
	 * @param yShift Y viewport shift value
	 */
	void vieportShiftChanged(double xShift, double yShift);

	/**
	 * @brief Signal emitted when the scaling is changed
	 * @param xScale X axis scale factor
	 * @param yScale Y axis scale factor
	 * @param zScale Z axis scale factor
	 */
	void scaleChanged(double xScale, double yScale, double zScale);

	/**
	 * @brief Signal emitted when the zoom is changed
	 * @param zoom Zoom factor
	 */
	void zoomChanged(double);

	/**
	 * @brief Signal emitted when the projection mode is changed
	 * @param ortho True for orthogonal, false for perspective
	 */
	void projectionChanged(bool);

	/**
	 * @brief Signal emitted when the aspect ratio mode is changed
	 * @param mode The new aspect ratio mode (AUTOFILL or DATARATIO)
	 */
	void aspectRatioModeChanged(ASPECTRATIOMODE mode);

public Q_SLOTS:

	// Set rotation values
	void setRotation(double xVal, double yVal, double zVal);
	// Set shift values
	void setShift(double xVal, double yVal, double zVal);
	// Set viewport shift values
	void setViewportShift(double xVal, double yVal);
	// Set scale values
	void setScale(double xVal, double yVal, double zVal);
	// Set zoom value
	void setZoom(double);

	// Set orthogonal/perspective projection
	void setOrtho(bool);

	// Set the aspect ratio mode (AUTOFILL or DATARATIO)
	void setAspectRatioMode(ASPECTRATIOMODE mode);

	// Enable mouse input
	void enableMouse(bool val = true);
	// Disable mouse input
	void disableMouse(bool val = true);
	// Enable keyboard input
	void enableKeyboard(bool val = true);
	// Disable keyboard input
	void disableKeyboard(bool val = true);

	// Turn Lighting on or off
	void enableLighting(bool val = true);
	// Turn Lighting on or off
	void disableLighting(bool val = true);

	// Set light rotation
	void setLightRotation(double xVal, double yVal, double zVal, unsigned int idx = 0);
	// Set light shift
	void setLightShift(double xVal, double yVal, double zVal, unsigned int idx = 0);

	// Saves content to pixmap format
	virtual bool savePixmap(QString const& fileName, QString const& format);
	// Saves content to vector format
	virtual bool saveVector(QString const& fileName,
							QString const& format,
							Qwt3DVectorWriter::TEXTMODE text,
							Qwt3DVectorWriter::SORTMODE sortmode);
	// Saves content
	virtual bool save(QString const& fileName, QString const& format);

protected:
	QWT_DECLARE_PRIVATE(Qwt3DPlot)

	void initializeGL() override;
	void paintGL() override;
	void resizeGL(int w, int h) override;

	void mousePressEvent(QMouseEvent* e) override;
	void mouseReleaseEvent(QMouseEvent* e) override;
	void mouseMoveEvent(QMouseEvent* e) override;
	void wheelEvent(QWheelEvent* e) override;

	void keyPressEvent(QKeyEvent* e) override;

private:
	void setRotationMouse(Qwt3DMouseState bstate, double accel, QPoint diff);
	void setScaleMouse(Qwt3DMouseState bstate, double accel, QPoint diff);
	void setShiftMouse(Qwt3DMouseState bstate, double accel, QPoint diff);

	void setRotationKeyboard(Qwt3DKeyboardState kseq, double speed);
	void setScaleKeyboard(Qwt3DKeyboardState kseq, double speed);
	void setShiftKeyboard(Qwt3DKeyboardState kseq, double speed);

	void applyLight(unsigned idx);
	void applyLights();

	// Sorts items by z-order, recomputes the union hull and the coordinate system
	void recalculateScene();
};

#endif  // QWT3D_PLOT_H

/*** End of inlined file: qwt3d_plot.h ***/


/*** Start of inlined file: qwt3d_surface.h ***/
#ifndef QWT3D_SURFACE_H
#define QWT3D_SURFACE_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <list>

struct SurfaceVertex;

class Qwt3DGridData;
class Qwt3DCellData;

/**
 * @brief 3D surface plot item with VBO/VAO rendering
 * @details Qwt3DSurface is a Qwt3DPlotItem that renders 3D surface data using
 *          modern OpenGL (VBO/VAO + GLSL shaders). It supports both grid-based
 *          (regular mesh) and cell-based (polygon mesh) data, with multiple
 *          rendering styles (filled, wireframe, hiddenline, points).
 *
 * The item manages its own data storage, color mapping, and GL resources
 * (VBO, VAO, EBO, shader program). Data is uploaded to GPU memory when dirty
 * and reused across frames until the data changes.
 *
 * @code
 * auto plot = new Qwt3DPlot(parent);
 *
 * // Grid data is indexed as data[row][column]: row = y direction, column = x direction
 * auto surface = new Qwt3DSurface();
 * surface->loadFromData(data, columns, rows, minX, maxX, minY, maxY);
 * surface->setPlotStyle(FILLEDMESH);
 * surface->attach(plot);
 * @endcode
 *
 * @sa Qwt3DPlotItem, Qwt3DPlot, Qwt3DColor
 */
class QWT3D_EXPORT Qwt3DSurface : public Qwt3DPlotItem
{
	QWT_DECLARE_PRIVATE(Qwt3DSurface)

public:
	/// Constructs an empty surface item
	Qwt3DSurface();
	/// Destructor — releases GL resources and data
	~Qwt3DSurface() override;

	// Data loading — grid data

	/// Load grid data from Triple array (data[row][column], row = y, column = x)
	void loadFromData(Triple** data, unsigned int columns, unsigned int rows,
					  bool uperiodic = false, bool vperiodic = false);
	/// Load grid data from z-value matrix (data[row][column], row = y, column = x)
	void loadFromData(double** data, unsigned int columns, unsigned int rows,
					  double minx, double maxx, double miny, double maxy);
	/// Load grid data from a Qwt3DFunctionData result (modern vector API, z[row][column])
	void loadFromData(const Qwt3DFunctionData& data);
	/// Load grid data from a Qwt3DParametricData result (modern vector API, vertices[row][column])
	void loadFromData(const Qwt3DParametricData& data);

	// Data loading — cell data

	/// Load cell (polygon) data from node coordinates and cell indices
	void loadFromData(TripleField const& nodes, CellField const& poly);

	// Resolution

	/// Returns data resolution (1 = all data, higher = coarser)
	int resolution() const;

	// Floor style

	/// Returns the current floor projection style
	FLOORSTYLE floorStyle() const;
	/// Sets the floor projection style
	void setFloorStyle(FLOORSTYLE style);

	// Normals

	/// Returns true if normal vectors are drawn
	bool normals() const;
	/// Show or hide normal vectors at each vertex
	void showNormals(bool b);
	/// Returns the relative length of drawn normals (0..1)
	double normalLength() const;
	/// Sets the relative length of drawn normals
	void setNormalLength(double val);
	/// Returns the quality of normal arrow rendering
	int normalQuality() const;
	/// Sets the quality of normal arrow rendering (minimum 3)
	void setNormalQuality(int val);

	/// Returns the number of mesh cells in the original data
	std::pair<int, int> facets() const;

	/// Recalculates surface normals from current data
	void updateNormals();

	// Style (moved from Plot3D)

	/// Returns the current plotting style
	PLOTSTYLE plotStyle() const;
	/// Sets the plotting style
	void setPlotStyle(PLOTSTYLE style);
	/// Sets the data color functor (takes ownership)
	void setDataColor(Qwt3DColor* color);
	/// Returns the data color functor
	const Qwt3DColor* dataColor() const;
	/// Marks per-vertex colors as stale, triggering a VBO rebuild on the next draw
	void invalidateColors();
	/// Returns the mesh line color
	RGBA meshColor() const;
	/// Sets the mesh line color
	void setMeshColor(RGBA color);
	/// Returns the mesh line width
	double meshLineWidth() const;
	/// Sets the mesh line width
	void setMeshLineWidth(double width);
	/// Returns the number of isolines
	int isolines() const;
	/// Sets the number of isolines
	void setIsolines(int n);
	/// Returns true if smooth mesh lines are enabled
	bool smoothMesh() const;
	/// Enables or disables smooth mesh lines
	void setSmoothMesh(bool smooth);
	/// Returns the polygon offset for filled rendering
	double polygonOffset() const;
	/// Sets the polygon offset for filled rendering
	void setPolygonOffset(double offset);

	// Shading
	/// Returns the shading style
	SHADINGSTYLE shading() const;
	/// Sets the shading style
	void setShading(SHADINGSTYLE style);

	// Enrichments (moved from Plot3D)

	/// Adds an enrichment to the surface (clones the argument)
	Qwt3DEnrichment* addEnrichment(Qwt3DEnrichment const& enrichment);
	/// Removes an enrichment from the surface
	bool degrade(Qwt3DEnrichment* enrichment);

	// Qwt3DPlotItem interface

	int rtti() const override;
	void draw() override;
	ParallelEpiped hull() const override;
	void populateLegendColors(ColorVector& colors) const override;

	// Data accessors (public for serialization support)
	/// Returns the grid data pointer (nullptr if cell data)
	Qwt3DGridData* gridData() const;
	/// Returns the cell data pointer (nullptr if grid data)
	Qwt3DCellData* cellData() const;
	/// Returns true if the current data is grid-based
	bool isGridData() const;
	/// Sets the data resolution (1 = full, higher = coarser)
	void setResolution(int res);

private:
	/// Fills the CPU side geometry (positions, normals, colors, indices)
	bool buildGeometry(QVector< SurfaceVertex >& vertices,
					   QVector< unsigned int >& triIndices,
					   QVector< unsigned int >& lineIndices);

	/// Emits the surface geometry for the gl2ps vector capture
	void drawForVectorExport();

	void buildVBO();
	/// Pushes the plot's union z-range into the color functor (silent data input, no rebuild trigger)
	void pushColorRange() const;
};

#endif // QWT3D_SURFACE_H

/*** End of inlined file: qwt3d_surface.h ***/


/*** Start of inlined file: qwt3d_waterfall.h ***/
#ifndef QWT3D_WATERFALL_H
#define QWT3D_WATERFALL_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <QVector>

/**
 * @brief 3D waterfall plot item with a built-in sliding window
 * @details A waterfall renders a sequence of one-dimensional traces (spectra,
 *          chromatograms, ...) as stacked curves along the depth axis. The item
 *          owns the storage: push one trace per sample interval with pushTrace()
 *          and the item maintains the sliding window, the depth numbering, the
 *          ribbon geometry and the color mapping.
 *
 * The axes follow the 3D module convention (the value axis is z, as in
 * Qwt3DSurface): x = bin value, y = trace position in the window (depth),
 * z = amplitude. The depth coordinate of a trace is its slot index inside
 * the window, so the hull y-range grows monotonically from [0,0] to
 * [0, traceCapacity()-1] and then stays stable - no per-frame depth
 * autoscale jitter, no user-side depth bookkeeping. The amplitude (z) range
 * still follows the data; fix it with setColorRange() for stable amplitude
 * colors in a live waterfall.
 *
 * @code
 * auto* waterfall = new Qwt3DWaterfall();
 * waterfall->attach(plot);
 * waterfall->setTraceCapacity(64);
 * waterfall->setPlotStyle(Qwt3DWaterfall::RibbonMesh);
 * waterfall->setColorMode(Qwt3DWaterfall::ByAmplitude);
 * waterfall->setColorRange(0.0, 1.0);      // fix the range, no autoscale jitter
 *
 * // per timer tick (30 Hz):
 * waterfall->pushTrace(frame);             // QVector<double>, 256 bins
 * @endcode
 *
 * @sa Qwt3DPlotItem, Qwt3DLine, Qwt3DColor
 */
class QWT3D_EXPORT Qwt3DWaterfall : public Qwt3DPlotItem
{
	QWT_DECLARE_PRIVATE(Qwt3DWaterfall)

public:
	/// Geometry style of a trace
	enum PlotStyle
	{
		Ribbon,      ///< Filled curtain from the baseline up to the trace (default)
		RibbonMesh,  ///< Ribbon plus a line outline drawn on top
		Wireframe,   ///< Line outline only (no fill)
		Tube         ///< Lit tube swept along the trace (thick strokes)
	};

	/// Where the per-vertex color comes from
	enum ColorMode
	{
		ByDepth,      ///< Colormap over the trace position in the window (default)
		ByAmplitude,  ///< Colormap over the sample value
		Solid         ///< Single color (setColor)
	};

	/// Depth direction of the sliding window
	enum DepthOrder
	{
		NewestInFront,  ///< The newest trace sits at the largest y (default)
		NewestBehind    ///< The newest trace sits at y == 0
	};

	Qwt3DWaterfall();
	~Qwt3DWaterfall() override;

	// ---- Data / sliding window ----

	/// Returns the number of visible traces (window size)
	int traceCapacity() const;
	/// Sets the window size (>= 1); excess traces are dropped
	void setTraceCapacity(int count);
	/// Returns how many traces are currently stored (<= traceCapacity)
	int traceCount() const;
	/// Returns the bin count of the stored traces (0 before the first push)
	int samplesPerTrace() const;

	/// Appends one trace (newest); drops the oldest when the window is full
	void pushTrace(const double* values, int count);
	/// Appends one trace from a QVector
	void pushTrace(const QVector<double>& values);
	/// Clears all traces (capacity, style and colors are kept)
	void clear();

	/// Sets the x value of every bin (empty means 0..samplesPerTrace-1)
	void setBinValues(const QVector<double>& x);
	/// Returns the current bin values
	QVector<double> binValues() const;

	/// Returns the depth order
	DepthOrder depthOrder() const;
	/// Sets the depth order
	void setDepthOrder(DepthOrder order);

	// ---- Style ----

	/// Returns the geometry style
	PlotStyle plotStyle() const;
	/// Sets the geometry style
	void setPlotStyle(PlotStyle style);
	/// Returns the color mode
	ColorMode colorMode() const;
	/// Sets the color mode
	void setColorMode(ColorMode mode);

	/// Sets the solid color (Solid mode, and the default outline color)
	void setColor(RGBA color);
	/// Returns the solid color
	RGBA color() const;

	/// Sets the data color functor (takes ownership)
	void setDataColor(Qwt3DColor* color);
	/// Returns the data color functor
	const Qwt3DColor* dataColor() const;
	/// Marks colors stale, rebuilding the VBO on the next draw
	void invalidateColors();

	/// Fixes the color range (disables the automatic range); essential for
	/// stable amplitude colors in a live waterfall
	void setColorRange(double min, double max);
	/// Returns to the automatic color range
	void resetColorRange();
	/// Returns true when a fixed color range is active
	bool hasFixedColorRange() const;

	/// Returns the ribbon baseline on the amplitude (z) axis (defaults to
	/// the current amplitude minimum)
	double baseline() const;
	/// Sets the ribbon baseline
	void setBaseline(double value);
	/// Lets the baseline follow the amplitude minimum again
	void resetBaseline();

	/// Returns the ribbon alpha (0..1, default 1)
	double opacity() const;
	/// Sets the ribbon alpha
	void setOpacity(double alpha);

	/// Returns the outline color (RibbonMesh / Wireframe / Tube outline)
	RGBA outlineColor() const;
	/// Sets the outline color
	void setOutlineColor(RGBA color);
	/// Returns the outline line width
	double outlineWidth() const;
	/// Sets the outline line width (Lines-based styles only)
	void setOutlineWidth(double width);

	// ---- Qwt3DPlotItem interface ----

	int rtti() const override;
	void draw() override;
	ParallelEpiped hull() const override;
	void populateLegendColors(ColorVector& colors) const override;

private:
	void buildVBO();
	void buildOutlineVBO();
	void buildTubeVBO();
	void pushColorRange() const;
	void ensureDataColor();
};

#endif // QWT3D_WATERFALL_H

/*** End of inlined file: qwt3d_waterfall.h ***/


/*** Start of inlined file: qwt3d_bar.h ***/
#ifndef QWT3D_BAR_H
#define QWT3D_BAR_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <QVector>
#include <vector>


/**
 * @brief 3D bar chart item with VBO/VAO rendering
 * @details Qwt3DBar is a Qwt3DPlotItem that renders 3D bar chart data using
 *          modern OpenGL (VBO/VAO + GLSL shaders). Each sample becomes an
 *          axis-aligned cuboid ("bar") whose height encodes the scalar value.
 *
 * Two data shapes are supported:
 *  - A 1D series of bars placed freely on the xy-plane
 *    (setSamples with QwtPoint3D, where (x,y) is the footprint center and
 *    z is the bar height).
 *  - A 2D grid of bars (bar3 / 3D histogram) sampled over a rectangular
 *    x/y domain, where z[row][column] is the height at row (y) and column (x).
 *
 * The item manages its own bar specifications, color mapping, and GL
 * resources (VBO, VAO, EBO, shader program). Geometry is uploaded to GPU
 * memory when dirty and reused across frames until the data changes.
 *
 * Bars reuse the lit surface shader (Blinn-Phong) with flat per-face
 * normals, so they respond to Qwt3DPlot::enableLighting(). An optional
 * edge mesh is drawn in a second pass for the FilledMesh / Wireframe
 * styles.
 *
 * @code
 * auto plot = new Qwt3DPlot(parent);
 *
 * // zMatrix is indexed as z[row][column]: row = y direction, column = x direction
 * auto bars = new Qwt3DBar();
 * bars->setSamples(zMatrix, columns, rows, minX, maxX, minY, maxY);
 * bars->setBarStyle(Qwt3DBar::FilledMesh);
 * bars->setDataColor(new Qwt3DColorMapColor("viridis"));
 * bars->attach(plot);
 * @endcode
 *
 * @sa Qwt3DPlotItem, Qwt3DPlot, Qwt3DColor
 */
class QWT3D_EXPORT Qwt3DBar : public Qwt3DPlotItem
{
	QWT_DECLARE_PRIVATE(Qwt3DBar)

public:
	/// Bar rendering style
	enum BarStyle
	{
		Filled,      ///< Filled bars, no edges
		FilledMesh,  ///< Filled bars with separately colored edge lines
		Wireframe    ///< Edge lines only
	};

	/// Constructs an empty bar chart item
	Qwt3DBar();
	/// Destructor — releases GL resources and data
	~Qwt3DBar() override;

	// 1D series — bars placed freely on the xy-plane

	/// Set bar positions and heights from 3D points (x,y = footprint center, z = height)
	void setSamples(const QVector<QwtPoint3D>& samples);
	/// Set bar positions (x) and heights along the y = 0 row
	void setSamples(const QVector<double>& x, const QVector<double>& heights);

	// 2D grid — 3D histogram (bar3 style)

	/// Set a grid of bars from a z-value matrix with an explicit x/y domain
	/// (z is indexed as z[row][column]: row = y direction, column = x direction)
	void setSamples(double** z, int columns, int rows,
					double minX, double maxX, double minY, double maxY);
	/// Set a grid of bars from a Qwt3DFunctionData result (modern vector API)
	void setSamples(const Qwt3DFunctionData& data);

	// Bar footprint and baseline

	/// Returns the bar footprint width (<= 0 means auto)
	double barWidth() const;
	/// Sets the bar footprint width (<= 0 selects auto = 80% of spacing)
	void setBarWidth(double w);
	/// Returns the bar footprint depth (<= 0 means auto)
	double barDepth() const;
	/// Sets the bar footprint depth (<= 0 selects auto = 80% of spacing)
	void setBarDepth(double d);
	/// Returns the baseline z value (bottom of positive bars)
	double baseline() const;
	/// Sets the baseline z value
	void setBaseline(double z);

	// Style and color

	/// Returns the bar rendering style
	BarStyle barStyle() const;
	/// Sets the bar rendering style
	void setBarStyle(BarStyle style);
	/// Sets the data color functor (takes ownership)
	void setDataColor(Qwt3DColor* color);
	/// Returns the data color functor
	const Qwt3DColor* dataColor() const;
	/// Marks per-vertex colors as stale, triggering a VBO rebuild on the next draw
	void invalidateColors();
	/// Returns the mesh line color
	RGBA meshColor() const;
	/// Sets the mesh line color
	void setMeshColor(RGBA color);
	/// Returns the mesh line width
	double meshLineWidth() const;
	/// Sets the mesh line width
	void setMeshLineWidth(double width);

	// Qwt3DPlotItem interface

	int rtti() const override;
	void draw() override;
	ParallelEpiped hull() const override;
	void populateLegendColors(ColorVector& colors) const override;

	// Data accessors for serialization support
	/// Returns 1D bar samples (empty if 2D grid data was loaded)
	QVector<QwtPoint3D> samples() const;
	/// Returns true if 2D grid data was loaded
	bool isGridData() const;
	/// Returns grid columns (valid only if isGridData())
	int gridColumns() const;
	/// Returns grid rows (valid only if isGridData())
	int gridRows() const;
	/// Returns grid x minimum (valid only if isGridData())
	double gridMinX() const;
	/// Returns grid x maximum (valid only if isGridData())
	double gridMaxX() const;
	/// Returns grid y minimum (valid only if isGridData())
	double gridMinY() const;
	/// Returns grid y maximum (valid only if isGridData())
	double gridMaxY() const;
	/// Returns the raw z matrix (indexed as z[row][column], valid only if isGridData())
	std::vector<std::vector<double>> gridZValues() const;

private:
	void buildVBO();
	/// Recomputes bar specs and hull from current m_barWidth / m_barDepth / m_baseline
	void recomputeBarSpecs();
	/// Pushes the plot's union z-range into the color functor (silent data input, no rebuild trigger)
	void pushColorRange() const;
};

#endif // QWT3D_BAR_H

/*** End of inlined file: qwt3d_bar.h ***/


/*** Start of inlined file: qwt3d_line3d.h ***/
#ifndef QWT3D_LINE3D_H
#define QWT3D_LINE3D_H


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

#include <QVector>


/**
 * @brief 3D line/curve plot item with VBO/VAO rendering
 * @details Qwt3DLine is a Qwt3DPlotItem that renders a polyline through 3D
 *          space using modern OpenGL (VBO/VAO + GLSL shaders). It accepts a
 *          series of QwtPoint3D samples and draws them as a connected curve.
 *
 * Three rendering styles are provided:
 *  - Lines (default): thin GL line strip (1px). Reliable but width is not
 *    adjustable in OpenGL Core profile (glLineWidth > 1 is not guaranteed).
 *  - Tube: the polyline is swept with a circular cross-section to form a lit,
 *    solid tube. This gives true 3D thickness with Blinn-Phong shading and is
 *    the recommended style for trajectories and streamlines where the line
 *    needs to be visible from all angles. Tube geometry is built with
 *    parallel-transport framing to avoid degeneracies of Frenet frames on
 *    straight segments.
 *  - Dots: per-sample point markers with configurable point size and shape
 *    (Dot/Cube/Tetrahedron/Octahedron/Sphere via setPointShape).
 *
 * Colors may be solid (setColor) or driven per-vertex by a Qwt3DColor functor
 * (setDataColor), e.g. to color the curve by position or arc length.
 *
 * @code
 * auto plot = new Qwt3DPlot(parent);
 *
 * auto line = new Qwt3DLine();
 * line->setSamples(samples);           // QVector<QwtPoint3D>
 * line->setLineStyle(Qwt3DLine::Tube);
 * line->setDataColor(new Qwt3DColorMapColor("plasma"));
 * line->attach(plot);
 * @endcode
 *
 * @sa Qwt3DPlotItem, Qwt3DPlot, Qwt3DColor
 */
class QWT3D_EXPORT Qwt3DLine : public Qwt3DPlotItem
{
	QWT_DECLARE_PRIVATE(Qwt3DLine)

public:
	/// Line rendering style
	enum LineStyle
	{
		Lines,  ///< Thin GL line strip (1px)
		Tube,   ///< Solid lit tube swept along the polyline
		Dots    ///< Per-sample point markers
	};

	/// Point marker shape for the Dots style and the point-marker overlay
	enum PointShape
	{
		Dot,         ///< GL_POINTS (simple screen-space dots)
		Cube,        ///< Axis-aligned cube
		Tetrahedron, ///< Regular 4-faced solid
		Octahedron,  ///< 8-faced diamond solid
		Sphere       ///< UV sphere (smooth, lit)
	};

	/// Constructs an empty line item
	Qwt3DLine();
	/// Destructor — releases GL resources and data
	~Qwt3DLine() override;

	// Data — setSamples mirrors the 2D QwtPlotCurve API; data is stored as
	// a QwtSeriesData<QwtPoint3D> owned by the item.

	/// Set samples from a vector of 3D points
	void setSamples(const QVector<QwtPoint3D>& samples);
	/// Set samples from parallel x, y, z arrays
	void setSamples(const QVector<double>& x, const QVector<double>& y, const QVector<double>& z);
	/// Set samples from a raw array of 3D points (not held; copied internally)
	void setSamples(const QwtPoint3D* samples, size_t count);
	/// Set the series data object (item takes ownership)
	void setSamples(QwtSeriesData<QwtPoint3D>* data);
	/// Returns the series data
	const QwtSeriesData<QwtPoint3D>* data() const;
	/// Returns the number of samples
	size_t dataSize() const;

	// Style

	/// Returns the line style
	LineStyle lineStyle() const;
	/// Sets the line style
	void setLineStyle(LineStyle style);
	/// Returns the GL line width (Lines style only; > 1 not guaranteed in Core)
	double lineWidth() const;
	/// Sets the GL line width (Lines style only)
	void setLineWidth(double width);
	/// Returns the tube radius (<= 0 means auto = 0.5% of hull diagonal)
	double tubeRadius() const;
	/// Sets the tube radius (<= 0 selects auto)
	void setTubeRadius(double radius);
	/// Returns the tube ring segment count
	int tubeSegments() const;
	/// Sets the tube ring segment count (minimum 3)
	void setTubeSegments(int segments);
	/// Returns the point size (Dots style / point markers)
	double pointSize() const;
	/// Sets the point size (Dots style / point markers)
	void setPointSize(double size);
	/// Returns true if point markers are drawn on top of Lines/Tube styles
	bool pointVisible() const;
	/// Draw point markers on top of Lines/Tube styles
	void setPointVisible(bool on);

	/// Returns the point marker shape
	PointShape pointShape() const;
	/// Sets the point marker shape (Dot/Cube/Tetrahedron/Octahedron/Sphere)
	void setPointShape(PointShape shape);

	// Color

	/// Sets the solid line color
	void setColor(RGBA color);
	/// Returns the solid line color
	RGBA color() const;
	/// Sets the data color functor for per-vertex coloring (takes ownership)
	void setDataColor(Qwt3DColor* color);
	/// Returns the data color functor
	const Qwt3DColor* dataColor() const;
	/// Marks per-vertex colors as stale, triggering a VBO rebuild on the next draw
	void invalidateColors();

	// Qwt3DPlotItem interface

	int rtti() const override;
	void draw() override;
	ParallelEpiped hull() const override;
	void populateLegendColors(ColorVector& colors) const override;

private:
	void buildVBO();
	void buildPointsVBO();
	void buildMarkersVBO();
	void pushColorRange() const;
};

#endif // QWT3D_LINE3D_H

/*** End of inlined file: qwt3d_line3d.h ***/


/*** Start of inlined file: qwt3d_serialize.h ***/
#ifndef QWT3D_SERIALIZE_H
#define QWT3D_SERIALIZE_H

#include <QDataStream>


/*** Start of inlined file: qwt3d_types.h ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#ifndef QWT3D_TYPES_H
#define QWT3D_TYPES_H

#ifdef _DEBUG
#include <fstream>
#endif

#include <string>

#ifndef WHEEL_DELTA
#define WHEEL_DELTA 120
#endif

#include <QColor>

const double Qwt3D_PI = 3.14159265358979323846264338328;

/**
 * @brief Plotting style enumeration
 */
enum PLOTSTYLE
{
	NOPLOT,      // No visible data
	WIREFRAME,   // Wireframe style
	HIDDENLINE,  // Hidden Line style
	FILLED,      // Color filled polygons w/o edges
	FILLEDMESH,  // Color filled polygons w/ separately colored edges
	QWT3D_POINTS,      // User defined style (used by Enrichments)
	USER         // User defined style (used by Enrichments)
};

/**
 * @brief Shading style enumeration
 */
enum SHADINGSTYLE
{
	FLAT,    // Flat shading (OpenGL)
	GOURAUD  // Gouraud Shading (OpenGL)
};

/**
 * @brief Style of coordinate system enumeration
 */
enum COORDSTYLE
{
	NOCOORD,  // Coordinate system is not visible
	BOX,      // Boxed
	FRAME     // Frame - 3 visible axes
};

/**
 * @brief Different types of axis scales
 */
enum SCALETYPE
{
	LINEARSCALE,  // Linear scaling
	LOG10SCALE,   // Logarithmic scaling (base 10)
	USERSCALE     // User-defined (for extensions)
};

/**
 * @brief Plotting style for floor data (projections)
 */
enum FLOORSTYLE
{
	NOFLOOR,   // Empty floor
	FLOORISO,  // Isoline projections visible
	FLOORDATA  // Projected polygons visible
};

/**
 * @brief Mesh type enumeration
 */
enum DATATYPE
{
	GRID,    // Rectangular grid
	POLYGON  // Convex polygon
};

/**
 * @brief The 12 axes
 * @image html axes.png
 */
enum AXIS
{
	X1 = 0,   // 1st x-axis
	X2 = 3,   // 2nd x-axis
	X3 = 4,   // 3rd x-axis
	X4 = 5,   // 4th x-axis
	Y1 = 1,   // 1st y-axis
	Y2 = 8,   // 2nd y-axis
	Y3 = 7,   // 3rd y-axis
	Y4 = 6,   // 4th y-axis
	Z1 = 2,   // 1st z-axis
	Z2 = 9,   // 2nd z-axis
	Z3 = 11,  // 3rd z-axis
	Z4 = 10   // 4th z-axis
};

/**
 * @brief The 6 sides of a plot box
 */
enum SIDE
{
	NOSIDEGRID = 0,
	LEFT       = 1 << 0,
	RIGHT      = 1 << 1,
	CEIL       = 1 << 2,
	FLOOR      = 1 << 3,
	FRONT      = 1 << 4,
	BACK       = 1 << 5
};

/**
 * @brief Interior grid line directions
 * @details Controls which interior grid lines are drawn through the box volume.
 *          Interior lines connect grid intersection points on opposite faces.
 */
enum INTERIOR_DIRECTION
{
	NO_INTERIOR = 0,
	X_INNER     = 1 << 0,  ///< Lines in X direction through the interior (left to right)
	Y_INNER     = 1 << 1,  ///< Lines in Y direction through the interior (front to back)
	Z_INNER     = 1 << 2   ///< Lines in Z direction through the interior (floor to ceil)
};

/**
 * @brief Tick position preference for auto-decorated axes
 * @details Controls whether ticks appear on the visually lower or upper axis
 *          when auto-decoration is enabled. In screen coordinates, y increases
 *          downward, so TICK_BOTTOM selects the axis with the largest screen y.
 */
enum TICKPOSITION
{
	TICK_BOTTOM,  // Ticks on the visually lower axis (default)
	TICK_TOP      // Ticks on the visually upper axis
};

/**
 * @brief Aspect ratio mode for the 3D coordinate box
 * @details Controls whether each axis is independently scaled to fill the
 *          viewport (AUTOFILL) or whether the original data proportions are
 *          preserved (DATARATIO).
 */
enum ASPECTRATIOMODE
{
	AUTOFILL,   // Each axis independently scaled to fill the view (default)
	DATARATIO   // Preserve data proportions (equal aspect ratio)
};

/**
 * @brief Possible anchor points for drawing operations
 */
enum ANCHOR
{
	BottomLeft,
	BottomRight,
	BottomCenter,
	TopLeft,
	TopRight,
	TopCenter,
	CenterLeft,
	CenterRight,
	Center
};

/**
 * @brief Tuple [x,y]
 * @details A 2D point/vector represented by x and y coordinates.
 */
struct QWT3D_EXPORT Tuple
{
	// Calls Tuple(0,0)
	Tuple() : x(0), y(0)
	{
	}
	// Initialize Tuple with x and y
	Tuple(double X, double Y) : x(X), y(Y)
	{
	}
	// Tuple coordinates
	double x, y;
};

/**
 * @brief Triple [x,y,z]
 * @details Consider Triples also as vectors in R^3. Provides basic vector operations
 *          including addition, subtraction, scaling, normalization, and length calculation.
 */
struct QWT3D_EXPORT Triple
{
	// Initialize Triple with x,y and z
	explicit Triple(double xv = 0, double yv = 0, double zv = 0) : x(xv), y(yv), z(zv)
	{
	}

#ifndef QWT3D_NOT_FOR_DOXYGEN
#ifdef Q_OS_IRIX
	Triple(const Triple& val)
	{
		if (&val == this)
			return;
		x = val.x;
		y = val.y;
		z = val.z;
	}
	const Triple& operator=(const Triple& val)
	{
		if (&val == this)
			return *this;
		x = val.x;
		y = val.y;
		z = val.z;
		return *this;
	}
#endif
#endif  // QWT3D_NOT_FOR_DOXYGEN

	// Triple coordinates
	double x, y, z;

	Triple& operator+=(Triple t)
	{
		x += t.x;
		y += t.y;
		z += t.z;

		return *this;
	}

	Triple& operator-=(Triple t)
	{
		x -= t.x;
		y -= t.y;
		z -= t.z;

		return *this;
	}
	Triple& operator*=(double d)
	{
		x *= d;
		y *= d;
		z *= d;

		return *this;
	}
	Triple& operator/=(double d)
	{
		x /= d;
		y /= d;
		z /= d;

		return *this;
	}
	Triple& operator*=(Triple t)  // scale
	{
		x *= t.x;
		y *= t.y;
		z *= t.z;

		return *this;
	}

	bool operator!=(Triple t) const
	{
		return !isPracticallyZero(x, t.x) || !isPracticallyZero(y, t.y) || !isPracticallyZero(z, t.z);
	}

	bool operator==(Triple t) const
	{
		return !operator!=(t);
	}

	double length() const
	{
		double l2 = x * x + y * y + z * z;
		return (isPracticallyZero(l2)) ? 0 : sqrt(l2);
	}

	void normalize()
	{
		double l = length();
		if (l)
			*this /= l;
	}
};

inline const Triple operator+(const Triple& t, const Triple& t2)
{
	return Triple(t) += t2;
}
inline const Triple operator-(const Triple& t, const Triple& t2)
{
	return Triple(t) -= t2;
}
inline const Triple operator*(double d, const Triple& t)
{
	return Triple(t) *= d;
}
inline const Triple operator*(const Triple& t, double d)
{
	return Triple(t) *= d;
}
inline const Triple operator/(double d, const Triple& t)
{
	return Triple(t) /= d;
}
inline const Triple operator/(const Triple& t, double d)
{
	return Triple(t) /= d;
}
inline const Triple operator*(const Triple& t, const Triple& t2)
{
	return Triple(t) *= t2;
}

/**
 * @brief Parallelepiped spanned by 2 Triples
 * @details Please use normalized Parallelepipeds:
 *          minVertex.x <= maxVertex.x, minVertex.y <= maxVertex.y,
 *          minVertex.z <= maxVertex.z
 */
struct QWT3D_EXPORT ParallelEpiped
{
	// Construct non-initialized Parallelepiped
	ParallelEpiped()
	{
	}

	// Construct initialized Parallelepiped: minv -> minVertex, maxv -> maxVertex
	ParallelEpiped(Triple minv, Triple maxv) : minVertex(minv), maxVertex(maxv)
	{
	}

	Triple minVertex;
	Triple maxVertex;
};

/**
 * @brief Free vector
 * @details FreeVectors represent objects like normal vectors and other vector fields inside R^3.
 */
struct QWT3D_EXPORT FreeVector
{
	FreeVector()
	{
	}

	// Construct initialized vector: b -> base, e -> top
	FreeVector(Triple b, Triple t) : base(b), top(t)
	{
	}

	Triple base;
	Triple top;
};

/**
 * @brief A free vector field in R^3
 */
using FreeVectorField = std::vector< FreeVector >;

/**
 * @brief A point field in R^3
 */
using TripleField = std::vector< Triple >;

/**
 * @brief Holds indices in a TripleField interpreted as counterclockwise node numbering for a convex polygon
 */
using Cell = std::vector< unsigned >;

/**
 * @brief Vector of convex polygons. You need a TripleField as base for the node data
 */
using CellField = std::vector< Cell >;

// Returns the sum over the sizes of the single cells
unsigned tesselationSize(CellField const& t);

/**
 * @brief Red-Green-Blue-Alpha value
 */
struct QWT3D_EXPORT RGBA
{
	RGBA() : r(0), g(0), b(0), a(1)
	{
	}
	RGBA(double rr, double gg, double bb, double aa = 1) : r(rr), g(gg), b(bb), a(aa)
	{
	}
	double r, g, b, a;
};

/**
 * @brief A Color field
 */
using ColorVector = std::vector< RGBA >;

#ifndef QWT3D_NOT_FOR_DOXYGEN

// RGB -> QColor
QWT3D_EXPORT QColor GL2Qt(double r, double g, double b);
// QColor -> RGBA
QWT3D_EXPORT RGBA Qt2GL(QColor col);

using Vertex     = double*;
/// One row of a grid: the vertices of the x direction (columns), index by column
using DataRow    = std::vector< Vertex >;
/// Grid matrix indexed as matrix[row][column]: the first index is the y direction
/// (row), the second the x direction (column). Same convention as a DataFrame.
using DataMatrix = std::vector< DataRow >;

/**
 * @brief Abstract base class for plot data
 * @details Qwt3DData provides the interface for different data representations
 *          used by 3D plot widgets.
 */
class Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DData)

public:
	DATATYPE datatype;
	Qwt3DData();
	virtual ~Qwt3DData();
	// Destroy content
	virtual void clear() = 0;
	// No data
	virtual bool empty() const = 0;
	void setHull(ParallelEpiped const& h);
	ParallelEpiped const& hull() const;
};

/**
 * @brief Implements a matrix of z-Values with limit access functions
 * @details Qwt3DGridData represents data on a rectangular grid topology,
 *          providing z-values organized in a matrix with associated normals.
 *          The matrix is indexed as vertices[row][column], row being the y
 *          direction and column the x direction (the usual matrix / DataFrame
 *          layout), so rows() is the outer dimension and columns() the inner one.
 */
class Qwt3DGridData : public Qwt3DData
{
	QWT_DECLARE_PRIVATE(Qwt3DGridData)

public:
	Qwt3DGridData();
	// See setSize()
	Qwt3DGridData(unsigned int columns, unsigned int rows);
	~Qwt3DGridData() override;

	int columns() const;
	int rows() const;

	// Destroy content
	void clear();
	bool empty() const;
	// Destroys content and set new size, elements are uninitialized
	void setSize(unsigned int columns, unsigned int rows);

	// Mesh vertices, vertices[row][column] = xyz of the vertex at row (y), column (x)
	DataMatrix vertices;
	// Mesh normals, normals[row][column]
	DataMatrix normals;
	void setPeriodic(bool u, bool v);
	bool uperiodic() const;
	bool vperiodic() const;

private:
	// Releases the raw vertex/normal arrays without going through the virtual
	// clear(): calling a virtual function from a destructor bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	void releaseData();
};

/**
 * @brief Implements a graph-like cell structure with limit access functions
 * @details Qwt3DCellData represents data as a collection of convex polygon cells
 *          with associated node coordinates and normals.
 */
class Qwt3DCellData : public Qwt3DData
{
public:
	Qwt3DCellData()
	{
		datatype = POLYGON;
	}
	// The cell vectors release their own storage, so the destructor must not
	// call the virtual clear(): a virtual call during destruction bypasses the
	// virtual dispatch and is flagged by the clang analyzer (VirtualCall).
	~Qwt3DCellData() override = default;

	// Destroy content
	void clear();
	bool empty() const
	{
		return cells.empty();
	}

	Triple const& operator()(unsigned cellnumber, unsigned vertexnumber);

	// Polygon/cell mesh
	CellField cells;
	TripleField nodes;
	// Mesh normals
	TripleField normals;
};

inline Triple normalizedcross(Triple const& u, Triple const& v)
{
	Triple n;

	/* compute the cross product (u x v for right-handed [ccw]) */
	n.x = u.y * v.z - u.z * v.y;
	n.y = u.z * v.x - u.x * v.z;
	n.z = u.x * v.y - u.y * v.x;

	/* normalize */
	double l = n.length();
	if (l) {
		n /= l;
	} else {
		n = Triple(0, 0, 0);
	}

	return n;
}

inline double dotProduct(Triple const& u, Triple const& v)
{
	return u.x * v.x + u.y * v.y + u.z * v.z;
}

void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src);

#endif  // QWT3D_NOT_FOR_DOXYGEN

/**
 * @brief Result of evaluating a Qwt3DFunction over its grid
 * @details Contains the z-value matrix and x/y domain bounds produced by
 *          Qwt3DFunction::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DFunctionData
{
	/// z[row][column] = z-value at row j (y direction), column i (x direction)
	std::vector<std::vector<double>> z;
	unsigned int columns = 0;
	unsigned int rows = 0;
	double minx = 0.0;
	double maxx = 0.0;
	double miny = 0.0;
	double maxy = 0.0;
};

/**
 * @brief Result of evaluating a Qwt3DParametricSurface over its grid
 * @details Contains the xyz triple matrix and periodicity flags produced by
 *          Qwt3DParametricSurface::create(). Feed this to Qwt3DSurface::loadFromData().
 */
struct QWT3D_EXPORT Qwt3DParametricData
{
	/// vertices[row][column] = xyz position at row j (y direction), column i (x direction)
	std::vector<std::vector<Triple>> vertices;
	unsigned int columns = 0;
	unsigned int rows = 0;
	bool uperiodic = false;
	bool vperiodic = false;
};

/**
 * @brief Runtime type identification values for 3D plot items
 * @details Mirrors the 2D QwtPlotItem::RttiValues pattern. Concrete subclass
 *          values start at 1001 to avoid collision with 2D concrete subclass
 *          values (which range from 0 to ~19, with Rtti_PlotUserItem = 1000 as
 *          the user-defined boundary). The base class value 0 mirrors 2D's
 *          Rtti_PlotItem = 0, which is safe because 2D and 3D items are never
 *          type-checked through the same pointer. Use rtti() to query an item's
 *          type at runtime for safe downcasting, setting panel factory routing,
 *          and serialization dispatch.
 */
enum Rtti3DValues
{
	/// Unspecific value for base Qwt3DPlotItem, can be used when type doesn't matter
	Rtti_Plot3DItem = 0,

	/// For Qwt3DSurface
	Rtti_Plot3DSurface = 1001,

	/// For Qwt3DBar
	Rtti_Plot3DBar = 1002,

	/// For Qwt3DLine
	Rtti_Plot3DLine = 1003,

	/// For Qwt3DWaterfall
	Rtti_Plot3DWaterfall = 1004
};

#endif
/*** End of inlined file: qwt3d_types.h ***/

class Qwt3DTheme;

// 序列化版本号
constexpr int qwt3d_serialize_version = 1;

// 序列化魔数（用于块级校验）
constexpr quint32 qwt3d_magic_mark  = 0x3D5A4BF1;  // '3D' + magic
constexpr quint32 qwt3d_magic_mark2 = 0xAA3D1234;
constexpr quint32 qwt3d_magic_mark3 = 0x3D5678AB;

// QDataStream 版本（与 2D DAChartSerialize 保持一致）
constexpr QDataStream::Version qwt3d_datastream_version = QDataStream::Qt_5_12;

// ============================================================
// 值类型序列化（本计划唯一声明和实现）
// 08 计划的 DAChart3DSerialize.h 通过 #include "qwt3d_serialize.h"
// 直接使用这些 operator，不再重复声明或实现。
// ============================================================

// Triple 序列化
QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const Triple& t);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, Triple& t);

// RGBA 序列化
QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const RGBA& c);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, RGBA& c);

// ParallelEpiped 序列化
QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const ParallelEpiped& p);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, ParallelEpiped& p);

// Qwt3DFunctionData 序列化
QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const Qwt3DFunctionData& d);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, Qwt3DFunctionData& d);

// Qwt3DParametricData 序列化
QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const Qwt3DParametricData& d);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, Qwt3DParametricData& d);

// ============================================================
// Qwt3DTheme 序列化（本计划唯一声明和实现）
// ============================================================

QWT3D_EXPORT QDataStream& operator<<(QDataStream& out, const Qwt3DTheme& theme);
QWT3D_EXPORT QDataStream& operator>>(QDataStream& in, Qwt3DTheme& theme);

// ============================================================
// Item/Plot 级 operator（Qwt3DPlotItem*, Qwt3DSurface*, Qwt3DBar*,
// Qwt3DLine*, Qwt3DPlot*）和 Qwt3DPlot::saveState/restoreState
// 不在本计划声明。由 08 计划在 DAFigure 模块（DAFIGURE_API）
// 负责声明和实现。
// ============================================================

#endif  // QWT3D_SERIALIZE_H

/*** End of inlined file: qwt3d_serialize.h ***/

/*** End of inlined file: QWTAmalgamPlot3DHeaders.h ***/

#endif // QWTPLOT3D_AMALGAM_H
