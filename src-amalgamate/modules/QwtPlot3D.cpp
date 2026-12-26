
/*** Start of inlined file: QWTAmalgamPlot3DHeaderGlue.h ***/
// Provides an extra indirection for the @remap in QWTAmalgamPlot3D.cpp
#include "QwtCore.h"
#include "QwtPlot3D.h"

/*** End of inlined file: QWTAmalgamPlot3DHeaderGlue.h ***/

#ifdef _MSC_VER
#pragma push_macro ("_CRT_SECURE_NO_WARNINGS")
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#pragma warning (push)
#pragma warning (disable: 4996) // deprecated POSIX names
#endif


/*** Start of inlined file: gl2ps.h ***/
#ifndef GL2PS_H
#define GL2PS_H

#include <stdio.h>
#include <stdlib.h>

/* Define GL2PSDLL at compile time to build a Windows DLL */

#if defined(WIN32) || defined(_WIN32) || defined(__WIN32__) || defined(__NT__)
#  if defined(_MSC_VER)
#    pragma warning(disable:4115)
#    pragma warning(disable:4127)
#    pragma warning(disable:4996)
#  endif
#  if !defined(NOMINMAX)
#    define NOMINMAX
#  endif
#  include <windows.h>
#  undef NOMINMAX
#  if defined(GL2PSDLL)
#    if defined(GL2PSDLL_EXPORTS)
#      define GL2PSDLL_API __declspec(dllexport)
#    else
#      define GL2PSDLL_API __declspec(dllimport)
#    endif
#  else
#    define GL2PSDLL_API
#  endif
#else
#  define GL2PSDLL_API
#endif

#if defined(__APPLE__) || defined(HAVE_OPENGL_GL_H)
#  include <OpenGL/gl.h>
#else
#  include <GL/gl.h>
#endif

/* Support for compressed PostScript/PDF/SVG and for embedded PNG
   images in SVG */

#if defined(HAVE_ZLIB) || defined(HAVE_LIBZ)
#  define GL2PS_HAVE_ZLIB
#  if defined(HAVE_LIBPNG) || defined(HAVE_PNG)
#    define GL2PS_HAVE_LIBPNG
#  endif
#endif

#if defined(HAVE_NO_VSNPRINTF)
#  define GL2PS_HAVE_NO_VSNPRINTF
#endif

/* Version number */

#define GL2PS_MAJOR_VERSION 1
#define GL2PS_MINOR_VERSION 4
#define GL2PS_PATCH_VERSION 3
#define GL2PS_EXTRA_VERSION ""

#define GL2PS_VERSION (GL2PS_MAJOR_VERSION + \
					   0.01 * GL2PS_MINOR_VERSION + \
					   0.0001 * GL2PS_PATCH_VERSION)

#define GL2PS_COPYRIGHT "(C) 1999-2020 C. Geuzaine"

/* Output file formats (the values and the ordering are important!) */

#define GL2PS_PS  0
#define GL2PS_EPS 1
#define GL2PS_TEX 2
#define GL2PS_PDF 3
#define GL2PS_SVG 4
#define GL2PS_PGF 5

/* Sorting algorithms */

#define GL2PS_NO_SORT     1
#define GL2PS_SIMPLE_SORT 2
#define GL2PS_BSP_SORT    3

/* Message levels and error codes */

#define GL2PS_SUCCESS       0
#define GL2PS_INFO          1
#define GL2PS_WARNING       2
#define GL2PS_ERROR         3
#define GL2PS_NO_FEEDBACK   4
#define GL2PS_OVERFLOW      5
#define GL2PS_UNINITIALIZED 6

/* Options for gl2psBeginPage */

#define GL2PS_NONE                 0
#define GL2PS_DRAW_BACKGROUND      (1<<0)
#define GL2PS_SIMPLE_LINE_OFFSET   (1<<1)
#define GL2PS_SILENT               (1<<2)
#define GL2PS_BEST_ROOT            (1<<3)
#define GL2PS_OCCLUSION_CULL       (1<<4)
#define GL2PS_NO_TEXT              (1<<5)
#define GL2PS_LANDSCAPE            (1<<6)
#define GL2PS_NO_PS3_SHADING       (1<<7)
#define GL2PS_NO_PIXMAP            (1<<8)
#define GL2PS_USE_CURRENT_VIEWPORT (1<<9)
#define GL2PS_COMPRESS             (1<<10)
#define GL2PS_NO_BLENDING          (1<<11)
#define GL2PS_TIGHT_BOUNDING_BOX   (1<<12)
#define GL2PS_NO_OPENGL_CONTEXT    (1<<13)
#define GL2PS_NO_TEX_FONTSIZE      (1<<14)
#define GL2PS_SQUARE_POINTS        (1<<15)

/* Arguments for gl2psEnable/gl2psDisable */

#define GL2PS_POLYGON_OFFSET_FILL 1
#define GL2PS_POLYGON_BOUNDARY    2
#define GL2PS_LINE_STIPPLE        3
#define GL2PS_BLEND               4

/* Arguments for gl2psLineCap/Join */

#define GL2PS_LINE_CAP_BUTT       0
#define GL2PS_LINE_CAP_ROUND      1
#define GL2PS_LINE_CAP_SQUARE     2

#define GL2PS_LINE_JOIN_MITER     0
#define GL2PS_LINE_JOIN_ROUND     1
#define GL2PS_LINE_JOIN_BEVEL     2

/* Text alignment (o=raster position; default mode is BL):
   +---+ +---+ +---+ +---+ +---+ +---+ +-o-+ o---+ +---o
   | o | o   | |   o |   | |   | |   | |   | |   | |   |
   +---+ +---+ +---+ +-o-+ o---+ +---o +---+ +---+ +---+
	C     CL    CR    B     BL    BR    T     TL    TR */

#define GL2PS_TEXT_C  1
#define GL2PS_TEXT_CL 2
#define GL2PS_TEXT_CR 3
#define GL2PS_TEXT_B  4
#define GL2PS_TEXT_BL 5
#define GL2PS_TEXT_BR 6
#define GL2PS_TEXT_T  7
#define GL2PS_TEXT_TL 8
#define GL2PS_TEXT_TR 9

typedef GLfloat GL2PSrgba[4];
typedef GLfloat GL2PSxyz[3];

typedef struct {
  GL2PSxyz xyz;
  GL2PSrgba rgba;
} GL2PSvertex;

/* Primitive types */
#define GL2PS_NO_TYPE          -1
#define GL2PS_TEXT             1
#define GL2PS_POINT            2
#define GL2PS_LINE             3
#define GL2PS_QUADRANGLE       4
#define GL2PS_TRIANGLE         5
#define GL2PS_PIXMAP           6
#define GL2PS_IMAGEMAP         7
#define GL2PS_IMAGEMAP_WRITTEN 8
#define GL2PS_IMAGEMAP_VISIBLE 9
#define GL2PS_SPECIAL          10

#if defined(__cplusplus)
extern "C" {
#endif

GL2PSDLL_API GLint gl2psBeginPage(const char *title, const char *producer,
								  GLint viewport[4], GLint format, GLint sort,
								  GLint options, GLint colormode,
								  GLint colorsize, GL2PSrgba *colormap,
								  GLint nr, GLint ng, GLint nb, GLint buffersize,
								  FILE *stream, const char *filename);
GL2PSDLL_API GLint gl2psEndPage(void);
GL2PSDLL_API GLint gl2psSetOptions(GLint options);
GL2PSDLL_API GLint gl2psGetOptions(GLint *options);
GL2PSDLL_API GLint gl2psBeginViewport(GLint viewport[4]);
GL2PSDLL_API GLint gl2psEndViewport(void);
GL2PSDLL_API GLint gl2psText(const char *str, const char *fontname,
							 GLshort fontsize);
GL2PSDLL_API GLint gl2psTextOpt(const char *str, const char *fontname,
								GLshort fontsize, GLint align, GLfloat angle);
GL2PSDLL_API GLint gl2psTextOptColor(const char *str, const char *fontname,
									 GLshort fontsize, GLint align, GLfloat angle,
									 GL2PSrgba color);
GL2PSDLL_API GLint gl2psTextOptColorBL(const char *str, const char *fontname,
									   GLshort fontsize, GLint align, GLfloat angle,
									   GL2PSrgba color, GLfloat blx, GLfloat bly);
GL2PSDLL_API GLint gl2psSpecial(GLint format, const char *str);
GL2PSDLL_API GLint gl2psSpecialColor(GLint format, const char *str, GL2PSrgba rgba);
GL2PSDLL_API GLint gl2psDrawPixels(GLsizei width, GLsizei height,
								   GLint xorig, GLint yorig,
								   GLenum format, GLenum type, const void *pixels);
GL2PSDLL_API GLint gl2psEnable(GLint mode);
GL2PSDLL_API GLint gl2psDisable(GLint mode);
GL2PSDLL_API GLint gl2psPointSize(GLfloat value);
GL2PSDLL_API GLint gl2psLineCap(GLint value);
GL2PSDLL_API GLint gl2psLineJoin(GLint value);
GL2PSDLL_API GLint gl2psLineWidth(GLfloat value);
GL2PSDLL_API GLint gl2psBlendFunc(GLenum sfactor, GLenum dfactor);
GL2PSDLL_API GLint gl2psSorting(GLint mode);

/* referenced in the documentation, but not fully documented */
GL2PSDLL_API GLint gl2psForceRasterPos(GL2PSvertex *vert);
GL2PSDLL_API void gl2psAddPolyPrimitive(GLshort type, GLshort numverts,
										GL2PSvertex *verts, GLint offset,
										GLfloat ofactor, GLfloat ounits,
										GLushort pattern, GLint factor,
										GLfloat width, GLint linecap,
										GLint linejoin, char boundary);

/* undocumented */
GL2PSDLL_API GLint gl2psDrawImageMap(GLsizei width, GLsizei height,
									 const GLfloat position[3],
									 const unsigned char *imagemap);
GL2PSDLL_API const char *gl2psGetFileExtension(GLint format);
GL2PSDLL_API const char *gl2psGetFormatDescription(GLint format);
GL2PSDLL_API GLint gl2psGetFileFormat();
GL2PSDLL_API GLint gl2psSetTexScaling(GLfloat scaling);

#if defined(__cplusplus)
}
#endif

#endif

/*** End of inlined file: gl2ps.h ***/


/*** Start of inlined file: gl2ps.c ***/
#include <math.h>
#include <string.h>
#include <sys/types.h>
#include <stdarg.h>
#include <time.h>
#include <float.h>

#if defined(GL2PS_HAVE_ZLIB)
#include <zlib.h>
#endif

#if defined(GL2PS_HAVE_LIBPNG)
#include <png.h>
#endif

/*********************************************************************
 *
 * Private definitions, data structures and prototypes
 *
 *********************************************************************/

/* Magic numbers (assuming that the order of magnitude of window
   coordinates is 10^3) */

#define GL2PS_EPSILON       5.0e-3F
#define GL2PS_ZSCALE        1000.0F
#define GL2PS_ZOFFSET       5.0e-2F
#define GL2PS_ZOFFSET_LARGE 20.0F
#define GL2PS_ZERO(arg)     (fabs(arg) < 1.e-20)

/* BSP tree primitive comparison */

#define GL2PS_COINCIDENT  1
#define GL2PS_IN_FRONT_OF 2
#define GL2PS_IN_BACK_OF  3
#define GL2PS_SPANNING    4

/* 2D BSP tree primitive comparison */

#define GL2PS_POINT_COINCIDENT 0
#define GL2PS_POINT_INFRONT    1
#define GL2PS_POINT_BACK       2

/* Internal feedback buffer pass-through tokens */

#define GL2PS_BEGIN_OFFSET_TOKEN   1
#define GL2PS_END_OFFSET_TOKEN     2
#define GL2PS_BEGIN_BOUNDARY_TOKEN 3
#define GL2PS_END_BOUNDARY_TOKEN   4
#define GL2PS_BEGIN_STIPPLE_TOKEN  5
#define GL2PS_END_STIPPLE_TOKEN    6
#define GL2PS_POINT_SIZE_TOKEN     7
#define GL2PS_LINE_CAP_TOKEN       8
#define GL2PS_LINE_JOIN_TOKEN      9
#define GL2PS_LINE_WIDTH_TOKEN     10
#define GL2PS_BEGIN_BLEND_TOKEN    11
#define GL2PS_END_BLEND_TOKEN      12
#define GL2PS_SRC_BLEND_TOKEN      13
#define GL2PS_DST_BLEND_TOKEN      14
#define GL2PS_IMAGEMAP_TOKEN       15
#define GL2PS_DRAW_PIXELS_TOKEN    16
#define GL2PS_TEXT_TOKEN           17

typedef enum {
  T_UNDEFINED    = -1,
  T_CONST_COLOR  = 1,
  T_VAR_COLOR    = 1<<1,
  T_ALPHA_1      = 1<<2,
  T_ALPHA_LESS_1 = 1<<3,
  T_VAR_ALPHA    = 1<<4
} GL2PS_TRIANGLE_PROPERTY;

typedef GLfloat GL2PSplane[4];

typedef struct GL2PSbsptree2d_ GL2PSbsptree2d;

struct GL2PSbsptree2d_ {
  GL2PSplane plane;
  GL2PSbsptree2d *front, *back;
};

typedef struct {
  GLint nmax, size, incr, n;
  char *array;
} GL2PSlist;

typedef struct GL2PSbsptree_ GL2PSbsptree;

struct GL2PSbsptree_ {
  GL2PSplane plane;
  GL2PSlist *primitives;
  GL2PSbsptree *front, *back;
};

typedef struct {
  GL2PSvertex vertex[3];
  int prop;
} GL2PStriangle;

typedef struct {
  GLshort fontsize;
  char *str, *fontname;
  /* Note: for a 'special' string, 'alignment' holds the format
	 (PostScript, PDF, etc.) of the special string */
  GLint alignment;
  GLfloat angle;
} GL2PSstring;

typedef struct {
  GLsizei width, height;
  /* Note: for an imagemap, 'type' indicates if it has already been
	 written to the file or not, and 'format' indicates if it is
	 visible or not */
  GLenum format, type;
  GLfloat zoom_x, zoom_y;
  GLfloat *pixels;
} GL2PSimage;

typedef struct GL2PSimagemap_ GL2PSimagemap;

struct GL2PSimagemap_ {
  GL2PSimage *image;
  GL2PSimagemap *next;
};

typedef struct {
  GLshort type, numverts;
  GLushort pattern;
  char boundary, offset, culled;
  GLint factor, linecap, linejoin, sortid;
  GLfloat width, ofactor, ounits;
  GL2PSvertex *verts;
  union {
	GL2PSstring *text;
	GL2PSimage *image;
  } data;
} GL2PSprimitive;

typedef struct {
#if defined(GL2PS_HAVE_ZLIB)
  Bytef *dest, *src, *start;
  uLongf destLen, srcLen;
#else
  int dummy;
#endif
} GL2PScompress;

typedef struct{
  GL2PSlist* ptrlist;
  int gsno, fontno, imno, shno, maskshno, trgroupno;
  int gsobjno, fontobjno, imobjno, shobjno, maskshobjno, trgroupobjno;
} GL2PSpdfgroup;

typedef struct {
  /* General */
  GLint format, sort, options, colorsize, colormode, buffersize;
  GLint lastlinecap, lastlinejoin;
  char *title, *producer, *filename;
  GLboolean boundary, blending;
  GLfloat *feedback, lastlinewidth;
  GLint viewport[4], blendfunc[2], lastfactor;
  GL2PSrgba *colormap, lastrgba, threshold, bgcolor;
  GLushort lastpattern;
  GL2PSvertex lastvertex;
  GL2PSlist *primitives, *auxprimitives;
  FILE *stream;
  GL2PScompress *compress;
  GLboolean header;
  GL2PSvertex rasterpos;
  GLboolean forcerasterpos;

  /* BSP-specific */
  GLint maxbestroot;

  /* Occlusion culling-specific */
  GLboolean zerosurfacearea;
  GL2PSbsptree2d *imagetree;
  GL2PSprimitive *primitivetoadd;

  /* PDF-specific */
  int streamlength;
  GL2PSlist *pdfprimlist, *pdfgrouplist;
  int *xreflist;
  int objects_stack; /* available objects */
  int extgs_stack; /* graphics state object number */
  int font_stack; /* font object number */
  int im_stack; /* image object number */
  int trgroupobjects_stack; /* xobject numbers */
  int shader_stack; /* shader object numbers */
  int mshader_stack; /* mask shader object numbers */

  /* for image map list */
  GL2PSimagemap *imagemap_head;
  GL2PSimagemap *imagemap_tail;

  /* for TEX scaling */
  GLfloat tex_scaling;
} GL2PScontext;

typedef struct {
  void  (*printHeader)(void);
  void  (*printFooter)(void);
  void  (*beginViewport)(GLint viewport[4]);
  GLint (*endViewport)(void);
  void  (*printPrimitive)(void *data);
  void  (*printFinalPrimitive)(void);
  const char *file_extension;
  const char *description;
} GL2PSbackend;

/* The gl2ps context. gl2ps is not thread safe (we should create a
   local GL2PScontext during gl2psBeginPage) */

static GL2PScontext *gl2ps = NULL;

/* Need to forward-declare this one */

static GLint gl2psPrintPrimitives(void);

/*********************************************************************
 *
 * Utility routines
 *
 *********************************************************************/

static void gl2psMsg(GLint level, const char *fmt, ...)
{
  va_list args;

  if(!(gl2ps->options & GL2PS_SILENT)){
	switch(level){
	case GL2PS_INFO : fprintf(stderr, "GL2PS info: "); break;
	case GL2PS_WARNING : fprintf(stderr, "GL2PS warning: "); break;
	case GL2PS_ERROR : fprintf(stderr, "GL2PS error: "); break;
	}
	va_start(args, fmt);
	vfprintf(stderr, fmt, args);
	va_end(args);
	fprintf(stderr, "\n");
  }
  /* if(level == GL2PS_ERROR) exit(1); */
}

static void *gl2psMalloc(size_t size)
{
  void *ptr;

  if(!size) return NULL;
  ptr = malloc(size);
  if(!ptr){
	gl2psMsg(GL2PS_ERROR, "Couldn't allocate requested memory");
	return NULL;
  }
  return ptr;
}

static void *gl2psRealloc(void *ptr, size_t size)
{
  void *orig = ptr;
  if(!size) return NULL;
  ptr = realloc(orig, size);
  if(!ptr){
	gl2psMsg(GL2PS_ERROR, "Couldn't reallocate requested memory");
	free(orig);
	return NULL;
  }
  return ptr;
}

static void gl2psFree(void *ptr)
{
  if(!ptr) return;
  free(ptr);
}

static int gl2psWriteBigEndian(unsigned long data, int bytes)
{
  int i;
  int size = sizeof(unsigned long);
  for(i = 1; i <= bytes; ++i){
	fputc(0xff & (data >> (size - i) * 8), gl2ps->stream);
  }
  return bytes;
}

/* zlib compression helper routines */

#if defined(GL2PS_HAVE_ZLIB)

static void gl2psSetupCompress(void)
{
  gl2ps->compress = (GL2PScompress*)gl2psMalloc(sizeof(GL2PScompress));
  gl2ps->compress->src = NULL;
  gl2ps->compress->start = NULL;
  gl2ps->compress->dest = NULL;
  gl2ps->compress->srcLen = 0;
  gl2ps->compress->destLen = 0;
}

static void gl2psFreeCompress(void)
{
  if(!gl2ps->compress)
	return;
  gl2psFree(gl2ps->compress->start);
  gl2psFree(gl2ps->compress->dest);
  gl2ps->compress->src = NULL;
  gl2ps->compress->start = NULL;
  gl2ps->compress->dest = NULL;
  gl2ps->compress->srcLen = 0;
  gl2ps->compress->destLen = 0;
}

static int gl2psAllocCompress(unsigned int srcsize)
{
  gl2psFreeCompress();

  if(!gl2ps->compress || !srcsize)
	return GL2PS_ERROR;

  gl2ps->compress->srcLen = srcsize;
  gl2ps->compress->destLen = (int)ceil(1.001 * gl2ps->compress->srcLen + 12);
  gl2ps->compress->src = (Bytef*)gl2psMalloc(gl2ps->compress->srcLen);
  gl2ps->compress->start = gl2ps->compress->src;
  gl2ps->compress->dest = (Bytef*)gl2psMalloc(gl2ps->compress->destLen);

  return GL2PS_SUCCESS;
}

static void *gl2psReallocCompress(unsigned int srcsize)
{
  if(!gl2ps->compress || !srcsize)
	return NULL;

  if(srcsize < gl2ps->compress->srcLen)
	return gl2ps->compress->start;

  gl2ps->compress->srcLen = srcsize;
  gl2ps->compress->destLen = (int)ceil(1.001 * gl2ps->compress->srcLen + 12);
  gl2ps->compress->src = (Bytef*)gl2psRealloc(gl2ps->compress->src,
											  gl2ps->compress->srcLen);
  gl2ps->compress->start = gl2ps->compress->src;
  gl2ps->compress->dest = (Bytef*)gl2psRealloc(gl2ps->compress->dest,
											   gl2ps->compress->destLen);

  return gl2ps->compress->start;
}

static int gl2psWriteBigEndianCompress(unsigned long data, int bytes)
{
  int i;
  int size = sizeof(unsigned long);
  for(i = 1; i <= bytes; ++i){
	*gl2ps->compress->src = (Bytef)(0xff & (data >> (size-i) * 8));
	++gl2ps->compress->src;
  }
  return bytes;
}

static int gl2psDeflate(void)
{
  /* For compatibility with older zlib versions, we use compress(...)
	 instead of compress2(..., Z_BEST_COMPRESSION) */
  return compress(gl2ps->compress->dest, &gl2ps->compress->destLen,
				  gl2ps->compress->start, gl2ps->compress->srcLen);
}

#endif

static int gl2psPrintf(const char* fmt, ...)
{
  int ret;
  va_list args;

#if defined(GL2PS_HAVE_ZLIB)
  static char buf[1024];
  char *bufptr = buf;
  GLboolean freebuf = GL_FALSE;
  unsigned int oldsize = 0;
#if !defined(GL2PS_HAVE_NO_VSNPRINTF)
  /* Try writing the string to a 1024 byte buffer. If it is too small to fit,
	 keep trying larger sizes until it does. */
  int bufsize = sizeof(buf);
#endif
  if(gl2ps->options & GL2PS_COMPRESS){
	va_start(args, fmt);
#if defined(GL2PS_HAVE_NO_VSNPRINTF)
	ret = vsprintf(buf, fmt, args);
#else
	ret = vsnprintf(bufptr, bufsize, fmt, args);
#endif
	va_end(args);
#if !defined(GL2PS_HAVE_NO_VSNPRINTF)
	while(ret >= (bufsize - 1) || ret < 0){
	  /* Too big. Allocate a new buffer. */
	  bufsize *= 2;
	  if(freebuf == GL_TRUE) gl2psFree(bufptr);
	  bufptr = (char *)gl2psMalloc(bufsize);
	  freebuf = GL_TRUE;
	  va_start(args, fmt);
	  ret = vsnprintf(bufptr, bufsize, fmt, args);
	  va_end(args);
	}
#endif
	oldsize = gl2ps->compress->srcLen;
	gl2ps->compress->start = (Bytef*)gl2psReallocCompress(oldsize + ret);
	memcpy(gl2ps->compress->start + oldsize, bufptr, ret);
	if(freebuf == GL_TRUE) gl2psFree(bufptr);
	ret = 0;
  }
  else{
#endif
	va_start(args, fmt);
	ret = vfprintf(gl2ps->stream, fmt, args);
	va_end(args);
#if defined(GL2PS_HAVE_ZLIB)
  }
#endif
  return ret;
}

static void gl2psPrintGzipHeader(void)
{
#if defined(GL2PS_HAVE_ZLIB)
  char tmp[10] = {'\x1f', '\x8b', /* magic numbers: 0x1f, 0x8b */
				  8, /* compression method: Z_DEFLATED */
				  0, /* flags */
				  0, 0, 0, 0, /* time */
				  2, /* extra flags: max compression */
				  '\x03'}; /* OS code: 0x03 (Unix) */

  if(gl2ps->options & GL2PS_COMPRESS){
	gl2psSetupCompress();
	/* add the gzip file header */
	fwrite(tmp, 10, 1, gl2ps->stream);
  }
#endif
}

static void gl2psPrintGzipFooter(void)
{
#if defined(GL2PS_HAVE_ZLIB)
  int n;
  uLong crc, len;
  char tmp[8];

  if(gl2ps->options & GL2PS_COMPRESS){
	if(Z_OK != gl2psDeflate()){
	  gl2psMsg(GL2PS_ERROR, "Zlib deflate error");
	}
	else{
	  /* determine the length of the header in the zlib stream */
	  n = 2; /* CMF+FLG */
	  if(gl2ps->compress->dest[1] & (1<<5)){
		n += 4; /* DICTID */
	  }
	  /* write the data, without the zlib header and footer */
	  fwrite(gl2ps->compress->dest+n, gl2ps->compress->destLen-(n+4),
			 1, gl2ps->stream);
	  /* add the gzip file footer */
	  crc = crc32(0L, gl2ps->compress->start, gl2ps->compress->srcLen);
	  for(n = 0; n < 4; ++n){
		tmp[n] = (char)(crc & 0xff);
		crc >>= 8;
	  }
	  len = gl2ps->compress->srcLen;
	  for(n = 4; n < 8; ++n){
		tmp[n] = (char)(len & 0xff);
		len >>= 8;
	  }
	  fwrite(tmp, 8, 1, gl2ps->stream);
	}
	gl2psFreeCompress();
	gl2psFree(gl2ps->compress);
	gl2ps->compress = NULL;
  }
#endif
}

/* The list handling routines */

static void gl2psListRealloc(GL2PSlist *list, GLint n)
{
  if(!list){
	gl2psMsg(GL2PS_ERROR, "Cannot reallocate NULL list");
	return;
  }
  if(n <= 0) return;
  if(!list->array){
	list->nmax = n;
	list->array = (char*)gl2psMalloc(list->nmax * list->size);
  }
  else{
	if(n > list->nmax){
	  list->nmax = ((n - 1) / list->incr + 1) * list->incr;
	  list->array = (char*)gl2psRealloc(list->array,
										list->nmax * list->size);
	}
  }
}

static GL2PSlist *gl2psListCreate(GLint n, GLint incr, GLint size)
{
  GL2PSlist *list;

  if(n < 0) n = 0;
  if(incr <= 0) incr = 1;
  list = (GL2PSlist*)gl2psMalloc(sizeof(GL2PSlist));
  list->nmax = 0;
  list->incr = incr;
  list->size = size;
  list->n = 0;
  list->array = NULL;
  gl2psListRealloc(list, n);
  return list;
}

static void gl2psListReset(GL2PSlist *list)
{
  if(!list) return;
  list->n = 0;
}

static void gl2psListDelete(GL2PSlist *list)
{
  if(!list) return;
  gl2psFree(list->array);
  gl2psFree(list);
}

static void gl2psListAdd(GL2PSlist *list, void *data)
{
  if(!list){
	gl2psMsg(GL2PS_ERROR, "Cannot add into unallocated list");
	return;
  }
  list->n++;
  gl2psListRealloc(list, list->n);
  memcpy(&list->array[(list->n - 1) * list->size], data, list->size);
}

static int gl2psListNbr(GL2PSlist *list)
{
  if(!list)
	return 0;
  return list->n;
}

static void *gl2psListPointer(GL2PSlist *list, GLint idx)
{
  if(!list){
	gl2psMsg(GL2PS_ERROR, "Cannot point into unallocated list");
	return NULL;
  }
  if((idx < 0) || (idx >= list->n)){
	gl2psMsg(GL2PS_ERROR, "Wrong list index in gl2psListPointer");
	return NULL;
  }
  return &list->array[idx * list->size];
}

static void gl2psListSort(GL2PSlist *list,
						  int (*fcmp)(const void *a, const void *b))
{
  if(!list)
	return;
  qsort(list->array, list->n, list->size, fcmp);
}

/* Must be a list of GL2PSprimitives. */
static void gl2psListAssignSortIds(GL2PSlist *list)
{
  GLint i;
  for(i = 0; i < gl2psListNbr(list); i++){
	(*(GL2PSprimitive**)gl2psListPointer(list, i))->sortid = i;
  }
}

static void gl2psListAction(GL2PSlist *list, void (*action)(void *data))
{
  GLint i;

  for(i = 0; i < gl2psListNbr(list); i++){
	(*action)(gl2psListPointer(list, i));
  }
}

static void gl2psListActionInverse(GL2PSlist *list, void (*action)(void *data))
{
  GLint i;

  for(i = gl2psListNbr(list); i > 0; i--){
	(*action)(gl2psListPointer(list, i-1));
  }
}

#if defined(GL2PS_HAVE_LIBPNG)

static void gl2psListRead(GL2PSlist *list, int index, void *data)
{
  if((index < 0) || (index >= list->n))
	gl2psMsg(GL2PS_ERROR, "Wrong list index in gl2psListRead");
  memcpy(data, &list->array[index * list->size], list->size);
}

static void gl2psEncodeBase64Block(unsigned char in[3], unsigned char out[4], int len)
{
  static const char cb64[] =
	"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

  out[0] = cb64[ in[0] >> 2 ];
  out[1] = cb64[ ((in[0] & 0x03) << 4) | ((in[1] & 0xf0) >> 4) ];
  out[2] = (len > 1) ? cb64[ ((in[1] & 0x0f) << 2) | ((in[2] & 0xc0) >> 6) ] : '=';
  out[3] = (len > 2) ? cb64[ in[2] & 0x3f ] : '=';
}

static void gl2psListEncodeBase64(GL2PSlist *list)
{
  unsigned char *buffer, in[3], out[4];
  int i, n, index, len;

  n = list->n * list->size;
  buffer = (unsigned char*)gl2psMalloc(n * sizeof(unsigned char));
  memcpy(buffer, list->array, n * sizeof(unsigned char));
  gl2psListReset(list);

  index = 0;
  while(index < n) {
	len = 0;
	for(i = 0; i < 3; i++) {
	  if(index < n){
		in[i] = buffer[index];
		len++;
	  }
	  else{
		in[i] = 0;
	  }
	  index++;
	}
	if(len) {
	  gl2psEncodeBase64Block(in, out, len);
	  for(i = 0; i < 4; i++)
		gl2psListAdd(list, &out[i]);
	}
  }
  gl2psFree(buffer);
}

#endif

/* Helpers for rgba colors */

static GLboolean gl2psSameColor(GL2PSrgba rgba1, GL2PSrgba rgba2)
{
  if(!GL2PS_ZERO(rgba1[0] - rgba2[0]) ||
	 !GL2PS_ZERO(rgba1[1] - rgba2[1]) ||
	 !GL2PS_ZERO(rgba1[2] - rgba2[2]))
	return GL_FALSE;
  return GL_TRUE;
}

static GLboolean gl2psVertsSameColor(const GL2PSprimitive *prim)
{
  int i;

  for(i = 1; i < prim->numverts; i++){
	if(!gl2psSameColor(prim->verts[0].rgba, prim->verts[i].rgba)){
	  return GL_FALSE;
	}
  }
  return GL_TRUE;
}

static GLboolean gl2psSameColorThreshold(int n, GL2PSrgba rgba[],
										 GL2PSrgba threshold)
{
  int i;

  if(n < 2) return GL_TRUE;

  for(i = 1; i < n; i++){
	if(fabs(rgba[0][0] - rgba[i][0]) > threshold[0] ||
	   fabs(rgba[0][1] - rgba[i][1]) > threshold[1] ||
	   fabs(rgba[0][2] - rgba[i][2]) > threshold[2])
	  return GL_FALSE;
  }

  return GL_TRUE;
}

static void gl2psSetLastColor(GL2PSrgba rgba)
{
  int i;
  for(i = 0; i < 3; ++i){
	gl2ps->lastrgba[i] = rgba[i];
  }
}

static GLfloat gl2psGetRGB(GL2PSimage *im, GLuint x, GLuint y,
						   GLfloat *red, GLfloat *green, GLfloat *blue)
{

  GLsizei width = im->width;
  GLsizei height = im->height;
  GLfloat *pixels = im->pixels;
  GLfloat *pimag;

  /* OpenGL image is from down to up, PS image is up to down */
  switch(im->format){
  case GL_RGBA:
	pimag = pixels + 4 * (width * (height - 1 - y) + x);
	break;
  case GL_RGB:
  default:
	pimag = pixels + 3 * (width * (height - 1 - y) + x);
	break;
  }
  *red = *pimag; pimag++;
  *green = *pimag; pimag++;
  *blue = *pimag; pimag++;

  return (im->format == GL_RGBA) ? *pimag : 1.0F;
}

/* Helper routines for pixmaps */

static GL2PSimage *gl2psCopyPixmap(GL2PSimage *im)
{
  int size;
  GL2PSimage *image = (GL2PSimage*)gl2psMalloc(sizeof(GL2PSimage));

  image->width = im->width;
  image->height = im->height;
  image->format = im->format;
  image->type = im->type;
  image->zoom_x = im->zoom_x;
  image->zoom_y = im->zoom_y;

  switch(image->format){
  case GL_RGBA:
	size = image->height * image->width * 4 * sizeof(GLfloat);
	break;
  case GL_RGB:
  default:
	size = image->height * image->width * 3 * sizeof(GLfloat);
	break;
  }

  image->pixels = (GLfloat*)gl2psMalloc(size);
  memcpy(image->pixels, im->pixels, size);

  return image;
}

static void gl2psFreePixmap(GL2PSimage *im)
{
  if(!im)
	return;
  gl2psFree(im->pixels);
  gl2psFree(im);
}

#if defined(GL2PS_HAVE_LIBPNG)

#if !defined(png_jmpbuf)
#  define png_jmpbuf(png_ptr) ((png_ptr)->jmpbuf)
#endif

static void gl2psUserWritePNG(png_structp png_ptr, png_bytep data, png_size_t length)
{
  unsigned int i;
  GL2PSlist *png = (GL2PSlist*)png_get_io_ptr(png_ptr);
  for(i = 0; i < length; i++)
	gl2psListAdd(png, &data[i]);
}

static void gl2psUserFlushPNG(png_structp png_ptr)
{
  (void) png_ptr;  /* not used */
}

static void gl2psConvertPixmapToPNG(GL2PSimage *pixmap, GL2PSlist *png)
{
  png_structp png_ptr;
  png_infop info_ptr;
  unsigned char *row_data;
  GLfloat dr, dg, db;
  int row, col;

  if(!(png_ptr = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, NULL, NULL)))
	return;

  if(!(info_ptr = png_create_info_struct(png_ptr))){
	png_destroy_write_struct(&png_ptr, NULL);
	return;
  }

  if(setjmp(png_jmpbuf(png_ptr))) {
	png_destroy_write_struct(&png_ptr, &info_ptr);
	return;
  }

  png_set_write_fn(png_ptr, (void *)png, gl2psUserWritePNG, gl2psUserFlushPNG);
  png_set_compression_level(png_ptr, Z_DEFAULT_COMPRESSION);
  png_set_IHDR(png_ptr, info_ptr, pixmap->width, pixmap->height, 8,
			   PNG_COLOR_TYPE_RGB, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_BASE,
			   PNG_FILTER_TYPE_BASE);
  png_write_info(png_ptr, info_ptr);

  row_data = (unsigned char*)gl2psMalloc(3 * pixmap->width * sizeof(unsigned char));
  for(row = 0; row < pixmap->height; row++){
	for(col = 0; col < pixmap->width; col++){
	  gl2psGetRGB(pixmap, col, row, &dr, &dg, &db);
	  row_data[3*col] = (unsigned char)(255. * dr);
	  row_data[3*col+1] = (unsigned char)(255. * dg);
	  row_data[3*col+2] = (unsigned char)(255. * db);
	}
	png_write_row(png_ptr, (png_bytep)row_data);
  }
  gl2psFree(row_data);

  png_write_end(png_ptr, info_ptr);
  png_destroy_write_struct(&png_ptr, &info_ptr);
}

#endif

/* Helper routines for text strings */

static GLint gl2psAddText(GLint type, const char *str, const char *fontname,
						  GLshort fontsize, GLint alignment, GLfloat angle,
						  GL2PSrgba color, GLboolean setblpos,
						  GLfloat blx, GLfloat bly)
{
  GLfloat pos[4];
  GL2PSprimitive *prim;
  GLboolean valid;

  if(!gl2ps || !str || !fontname) return GL2PS_UNINITIALIZED;

  if(gl2ps->options & GL2PS_NO_TEXT) return GL2PS_SUCCESS;

  if (gl2ps->forcerasterpos) {
	pos[0] = gl2ps->rasterpos.xyz[0];
	pos[1] = gl2ps->rasterpos.xyz[1];
	pos[2] = gl2ps->rasterpos.xyz[2];
	pos[3] = 1.f;
  }
  else {
	glGetBooleanv(GL_CURRENT_RASTER_POSITION_VALID, &valid);
	if(GL_FALSE == valid) return GL2PS_SUCCESS; /* the primitive is culled */
	glGetFloatv(GL_CURRENT_RASTER_POSITION, pos);
  }

  prim = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
  prim->type = (GLshort)type;
  prim->boundary = 0;
  prim->numverts = setblpos ? 2 : 1;
  prim->verts = (GL2PSvertex*)gl2psMalloc(sizeof(GL2PSvertex) * prim->numverts);
  prim->verts[0].xyz[0] = pos[0];
  prim->verts[0].xyz[1] = pos[1];
  prim->verts[0].xyz[2] = pos[2];
  if (setblpos) {
	prim->verts[1].xyz[0] = blx;
	prim->verts[1].xyz[1] = bly;
	prim->verts[1].xyz[2] = 0;
  }
  prim->culled = 0;
  prim->offset = 0;
  prim->ofactor = 0.0;
  prim->ounits = 0.0;
  prim->pattern = 0;
  prim->factor = 0;
  prim->width = 1;
  prim->linecap = 0;
  prim->linejoin = 0;

  if (color) {
	memcpy(prim->verts[0].rgba, color, 4 * sizeof(float));
  }
  else {
	if (gl2ps->forcerasterpos) {
	  prim->verts[0].rgba[0] = gl2ps->rasterpos.rgba[0];
	  prim->verts[0].rgba[1] = gl2ps->rasterpos.rgba[1];
	  prim->verts[0].rgba[2] = gl2ps->rasterpos.rgba[2];
	  prim->verts[0].rgba[3] = gl2ps->rasterpos.rgba[3];
	}
	else {
	  glGetFloatv(GL_CURRENT_RASTER_COLOR, prim->verts[0].rgba);
	}
  }
  prim->data.text = (GL2PSstring*)gl2psMalloc(sizeof(GL2PSstring));
  prim->data.text->str = (char*)gl2psMalloc((strlen(str)+1)*sizeof(char));
  strcpy(prim->data.text->str, str);
  prim->data.text->fontname = (char*)gl2psMalloc((strlen(fontname)+1)*sizeof(char));
  strcpy(prim->data.text->fontname, fontname);
  prim->data.text->fontsize = fontsize;
  prim->data.text->alignment = alignment;
  prim->data.text->angle = angle;

  gl2ps->forcerasterpos = GL_FALSE;

  /* If no OpenGL context, just add directly to primitives */
  if (gl2ps->options & GL2PS_NO_OPENGL_CONTEXT) {
	gl2psListAdd(gl2ps->primitives, &prim);
  }
  else {
	gl2psListAdd(gl2ps->auxprimitives, &prim);
	glPassThrough(GL2PS_TEXT_TOKEN);
  }

  return GL2PS_SUCCESS;
}

static GL2PSstring *gl2psCopyText(GL2PSstring *t)
{
  GL2PSstring *text = (GL2PSstring*)gl2psMalloc(sizeof(GL2PSstring));
  text->str = (char*)gl2psMalloc((strlen(t->str)+1)*sizeof(char));
  strcpy(text->str, t->str);
  text->fontname = (char*)gl2psMalloc((strlen(t->fontname)+1)*sizeof(char));
  strcpy(text->fontname, t->fontname);
  text->fontsize = t->fontsize;
  text->alignment = t->alignment;
  text->angle = t->angle;

  return text;
}

static void gl2psFreeText(GL2PSstring *text)
{
  if(!text)
	return;
  gl2psFree(text->str);
  gl2psFree(text->fontname);
  gl2psFree(text);
}

/* Helpers for blending modes */

static GLboolean gl2psSupportedBlendMode(GLenum sfactor, GLenum dfactor)
{
  /* returns TRUE if gl2ps supports the argument combination: only two
	 blending modes have been implemented so far */

  if( (sfactor == GL_SRC_ALPHA && dfactor == GL_ONE_MINUS_SRC_ALPHA) ||
	  (sfactor == GL_ONE && dfactor == GL_ZERO) )
	return GL_TRUE;
  return GL_FALSE;
}

static void gl2psAdaptVertexForBlending(GL2PSvertex *v)
{
  /* Transforms vertex depending on the actual blending function -
	 currently the vertex v is considered as source vertex and his
	 alpha value is changed to 1.0 if source blending GL_ONE is
	 active. This might be extended in the future */

  if(!v || !gl2ps)
	return;

  if(gl2ps->options & GL2PS_NO_BLENDING || !gl2ps->blending){
	v->rgba[3] = 1.0F;
	return;
  }

  switch(gl2ps->blendfunc[0]){
  case GL_ONE:
	v->rgba[3] = 1.0F;
	break;
  default:
	break;
  }
}

static void gl2psAssignTriangleProperties(GL2PStriangle *t)
{
  /* int i; */

  t->prop = T_VAR_COLOR;

  /* Uncommenting the following lines activates an even more fine
	 grained distinction between triangle types - please don't delete,
	 a remarkable amount of PDF handling code inside this file depends
	 on it if activated */
  /*
  t->prop = T_CONST_COLOR;
  for(i = 0; i < 3; ++i){
	if(!GL2PS_ZERO(t->vertex[0].rgba[i] - t->vertex[1].rgba[i]) ||
	   !GL2PS_ZERO(t->vertex[1].rgba[i] - t->vertex[2].rgba[i])){
	  t->prop = T_VAR_COLOR;
	  break;
	}
  }
  */

  if(!GL2PS_ZERO(t->vertex[0].rgba[3] - t->vertex[1].rgba[3]) ||
	 !GL2PS_ZERO(t->vertex[1].rgba[3] - t->vertex[2].rgba[3])){
	t->prop |= T_VAR_ALPHA;
  }
  else{
	if(t->vertex[0].rgba[3] < 1)
	  t->prop |= T_ALPHA_LESS_1;
	else
	  t->prop |= T_ALPHA_1;
  }
}

static void gl2psFillTriangleFromPrimitive(GL2PStriangle *t, GL2PSprimitive *p,
										   GLboolean assignprops)
{
  t->vertex[0] = p->verts[0];
  t->vertex[1] = p->verts[1];
  t->vertex[2] = p->verts[2];
  if(GL_TRUE == assignprops)
	gl2psAssignTriangleProperties(t);
}

static void gl2psInitTriangle(GL2PStriangle *t)
{
  int i;
  GL2PSvertex vertex = { {-1.0F, -1.0F, -1.0F}, {-1.0F, -1.0F, -1.0F, -1.0F} };
  for(i = 0; i < 3; i++)
	t->vertex[i] = vertex;
  t->prop = T_UNDEFINED;
}

/* Miscellaneous helper routines */

static void gl2psResetLineProperties(void)
{
  gl2ps->lastlinewidth = 0.;
  gl2ps->lastlinecap = gl2ps->lastlinejoin = 0;
}

static GL2PSprimitive *gl2psCopyPrimitive(GL2PSprimitive *p)
{
  GL2PSprimitive *prim;

  if(!p){
	gl2psMsg(GL2PS_ERROR, "Trying to copy an empty primitive");
	return NULL;
  }

  prim = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));

  prim->type = p->type;
  prim->numverts = p->numverts;
  prim->boundary = p->boundary;
  prim->offset = p->offset;
  prim->ofactor = p->ofactor;
  prim->ounits = p->ounits;
  prim->pattern = p->pattern;
  prim->factor = p->factor;
  prim->culled = p->culled;
  prim->width = p->width;
  prim->linecap = p->linecap;
  prim->linejoin = p->linejoin;
  prim->verts = (GL2PSvertex*)gl2psMalloc(p->numverts*sizeof(GL2PSvertex));
  memcpy(prim->verts, p->verts, p->numverts * sizeof(GL2PSvertex));

  switch(prim->type){
  case GL2PS_PIXMAP :
	prim->data.image = gl2psCopyPixmap(p->data.image);
	break;
  case GL2PS_TEXT :
  case GL2PS_SPECIAL :
	prim->data.text = gl2psCopyText(p->data.text);
	break;
  default:
	break;
  }

  return prim;
}

static GLboolean gl2psSamePosition(GL2PSxyz p1, GL2PSxyz p2)
{
  if(!GL2PS_ZERO(p1[0] - p2[0]) ||
	 !GL2PS_ZERO(p1[1] - p2[1]) ||
	 !GL2PS_ZERO(p1[2] - p2[2]))
	return GL_FALSE;
  return GL_TRUE;
}

/*********************************************************************
 *
 * 3D sorting routines
 *
 *********************************************************************/

static GLfloat gl2psComparePointPlane(GL2PSxyz point, GL2PSplane plane)
{
  return (plane[0] * point[0] +
		  plane[1] * point[1] +
		  plane[2] * point[2] +
		  plane[3]);
}

static GLfloat gl2psPsca(GLfloat *a, GLfloat *b)
{
  return (a[0]*b[0] + a[1]*b[1] + a[2]*b[2]);
}

static void gl2psPvec(GLfloat *a, GLfloat *b, GLfloat *c)
{
  c[0] = a[1]*b[2] - a[2]*b[1];
  c[1] = a[2]*b[0] - a[0]*b[2];
  c[2] = a[0]*b[1] - a[1]*b[0];
}

static GLfloat gl2psNorm(GLfloat *a)
{
  return (GLfloat)sqrt(a[0]*a[0] + a[1]*a[1] + a[2]*a[2]);
}

static void gl2psGetNormal(GLfloat *a, GLfloat *b, GLfloat *c)
{
  GLfloat norm;

  gl2psPvec(a, b, c);
  if(!GL2PS_ZERO(norm = gl2psNorm(c))){
	c[0] = c[0] / norm;
	c[1] = c[1] / norm;
	c[2] = c[2] / norm;
  }
  else{
	/* The plane is still wrong despite our tests in gl2psGetPlane.
	   Let's return a dummy value for now (this is a hack: we should
	   do more intelligent tests in GetPlane) */
	c[0] = c[1] = 0.0F;
	c[2] = 1.0F;
  }
}

static void gl2psGetPlane(GL2PSprimitive *prim, GL2PSplane plane)
{
  GL2PSxyz v = {0.0F, 0.0F, 0.0F}, w = {0.0F, 0.0F, 0.0F};

  switch(prim->type){
  case GL2PS_TRIANGLE :
  case GL2PS_QUADRANGLE :
	v[0] = prim->verts[1].xyz[0] - prim->verts[0].xyz[0];
	v[1] = prim->verts[1].xyz[1] - prim->verts[0].xyz[1];
	v[2] = prim->verts[1].xyz[2] - prim->verts[0].xyz[2];
	w[0] = prim->verts[2].xyz[0] - prim->verts[0].xyz[0];
	w[1] = prim->verts[2].xyz[1] - prim->verts[0].xyz[1];
	w[2] = prim->verts[2].xyz[2] - prim->verts[0].xyz[2];
	if((GL2PS_ZERO(v[0]) && GL2PS_ZERO(v[1]) && GL2PS_ZERO(v[2])) ||
	   (GL2PS_ZERO(w[0]) && GL2PS_ZERO(w[1]) && GL2PS_ZERO(w[2]))){
	  plane[0] = plane[1] = 0.0F;
	  plane[2] = 1.0F;
	  plane[3] = -prim->verts[0].xyz[2];
	}
	else{
	  gl2psGetNormal(v, w, plane);
	  plane[3] =
		- plane[0] * prim->verts[0].xyz[0]
		- plane[1] * prim->verts[0].xyz[1]
		- plane[2] * prim->verts[0].xyz[2];
	}
	break;
  case GL2PS_LINE :
	v[0] = prim->verts[1].xyz[0] - prim->verts[0].xyz[0];
	v[1] = prim->verts[1].xyz[1] - prim->verts[0].xyz[1];
	v[2] = prim->verts[1].xyz[2] - prim->verts[0].xyz[2];
	if(GL2PS_ZERO(v[0]) && GL2PS_ZERO(v[1]) && GL2PS_ZERO(v[2])){
	  plane[0] = plane[1] = 0.0F;
	  plane[2] = 1.0F;
	  plane[3] = -prim->verts[0].xyz[2];
	}
	else{
	  if(GL2PS_ZERO(v[0]))      w[0] = 1.0F;
	  else if(GL2PS_ZERO(v[1])) w[1] = 1.0F;
	  else                      w[2] = 1.0F;
	  gl2psGetNormal(v, w, plane);
	  plane[3] =
		- plane[0] * prim->verts[0].xyz[0]
		- plane[1] * prim->verts[0].xyz[1]
		- plane[2] * prim->verts[0].xyz[2];
	}
	break;
  case GL2PS_POINT :
  case GL2PS_PIXMAP :
  case GL2PS_TEXT :
  case GL2PS_SPECIAL :
  case GL2PS_IMAGEMAP:
	plane[0] = plane[1] = 0.0F;
	plane[2] = 1.0F;
	plane[3] = -prim->verts[0].xyz[2];
	break;
  default :
	gl2psMsg(GL2PS_ERROR, "Unknown primitive type in BSP tree");
	plane[0] = plane[1] = plane[3] = 0.0F;
	plane[2] = 1.0F;
	break;
  }
}

static void gl2psCutEdge(GL2PSvertex *a, GL2PSvertex *b, GL2PSplane plane,
						 GL2PSvertex *c)
{
  GL2PSxyz v;
  GLfloat sect, psca;

  v[0] = b->xyz[0] - a->xyz[0];
  v[1] = b->xyz[1] - a->xyz[1];
  v[2] = b->xyz[2] - a->xyz[2];

  if(!GL2PS_ZERO(psca = gl2psPsca(plane, v)))
	sect = -gl2psComparePointPlane(a->xyz, plane) / psca;
  else
	sect = 0.0F;

  c->xyz[0] = a->xyz[0] + v[0] * sect;
  c->xyz[1] = a->xyz[1] + v[1] * sect;
  c->xyz[2] = a->xyz[2] + v[2] * sect;

  c->rgba[0] = (1 - sect) * a->rgba[0] + sect * b->rgba[0];
  c->rgba[1] = (1 - sect) * a->rgba[1] + sect * b->rgba[1];
  c->rgba[2] = (1 - sect) * a->rgba[2] + sect * b->rgba[2];
  c->rgba[3] = (1 - sect) * a->rgba[3] + sect * b->rgba[3];
}

static void gl2psCreateSplitPrimitive(GL2PSprimitive *parent, GL2PSplane plane,
									  GL2PSprimitive *child, GLshort numverts,
									  GLshort *index0, GLshort *index1)
{
  GLshort i;

  if(parent->type == GL2PS_IMAGEMAP){
	child->type = GL2PS_IMAGEMAP;
	child->data.image = parent->data.image;
  }
  else{
	if(numverts > 4){
	  gl2psMsg(GL2PS_WARNING, "%d vertices in polygon", numverts);
	  numverts = 4;
	}
	switch(numverts){
	case 1 : child->type = GL2PS_POINT; break;
	case 2 : child->type = GL2PS_LINE; break;
	case 3 : child->type = GL2PS_TRIANGLE; break;
	case 4 : child->type = GL2PS_QUADRANGLE; break;
	default: child->type = GL2PS_NO_TYPE; break;
	}
  }

  child->boundary = 0; /* FIXME: not done! */
  child->culled = parent->culled;
  child->offset = parent->offset;
  child->ofactor = parent->ofactor;
  child->ounits = parent->ounits;
  child->pattern = parent->pattern;
  child->factor = parent->factor;
  child->width = parent->width;
  child->linecap = parent->linecap;
  child->linejoin = parent->linejoin;
  child->numverts = numverts;
  child->verts = (GL2PSvertex*)gl2psMalloc(numverts * sizeof(GL2PSvertex));

  for(i = 0; i < numverts; i++){
	if(index1[i] < 0){
	  child->verts[i] = parent->verts[index0[i]];
	}
	else{
	  gl2psCutEdge(&parent->verts[index0[i]], &parent->verts[index1[i]],
				   plane, &child->verts[i]);
	}
  }
}

static void gl2psAddIndex(GLshort *index0, GLshort *index1, GLshort *nb,
						  GLshort i, GLshort j)
{
  GLint k;

  for(k = 0; k < *nb; k++){
	if((index0[k] == i && index1[k] == j) ||
	   (index1[k] == i && index0[k] == j)) return;
  }
  index0[*nb] = i;
  index1[*nb] = j;
  (*nb)++;
}

static GLshort gl2psGetIndex(GLshort i, GLshort num)
{
  return (i < num - 1) ? i + 1 : 0;
}

static GLint gl2psTestSplitPrimitive(GL2PSprimitive *prim, GL2PSplane plane)
{
  GLint type = GL2PS_COINCIDENT;
  GLshort i, j;
  GLfloat d[5];

  for(i = 0; i < prim->numverts; i++){
	d[i] = gl2psComparePointPlane(prim->verts[i].xyz, plane);
  }

  if(prim->numverts < 2){
	return 0;
  }
  else{
	for(i = 0; i < prim->numverts; i++){
	  j = gl2psGetIndex(i, prim->numverts);
	  if(d[j] > GL2PS_EPSILON){
		if(type == GL2PS_COINCIDENT)      type = GL2PS_IN_BACK_OF;
		else if(type != GL2PS_IN_BACK_OF) return 1;
		if(d[i] < -GL2PS_EPSILON)         return 1;
	  }
	  else if(d[j] < -GL2PS_EPSILON){
		if(type == GL2PS_COINCIDENT)       type = GL2PS_IN_FRONT_OF;
		else if(type != GL2PS_IN_FRONT_OF) return 1;
		if(d[i] > GL2PS_EPSILON)           return 1;
	  }
	}
  }
  return 0;
}

static GLint gl2psSplitPrimitive(GL2PSprimitive *prim, GL2PSplane plane,
								 GL2PSprimitive **front, GL2PSprimitive **back)
{
  GLshort i, j, in = 0, out = 0, in0[5], in1[5], out0[5], out1[5];
  GLint type;
  GLfloat d[5];

  type = GL2PS_COINCIDENT;

  for(i = 0; i < prim->numverts; i++){
	d[i] = gl2psComparePointPlane(prim->verts[i].xyz, plane);
  }

  switch(prim->type){
  case GL2PS_POINT :
	if(d[0] > GL2PS_EPSILON)       type = GL2PS_IN_BACK_OF;
	else if(d[0] < -GL2PS_EPSILON) type = GL2PS_IN_FRONT_OF;
	else                           type = GL2PS_COINCIDENT;
	break;
  default :
	for(i = 0; i < prim->numverts; i++){
	  j = gl2psGetIndex(i, prim->numverts);
	  if(d[j] > GL2PS_EPSILON){
		if(type == GL2PS_COINCIDENT)      type = GL2PS_IN_BACK_OF;
		else if(type != GL2PS_IN_BACK_OF) type = GL2PS_SPANNING;
		if(d[i] < -GL2PS_EPSILON){
		  gl2psAddIndex(in0, in1, &in, i, j);
		  gl2psAddIndex(out0, out1, &out, i, j);
		  type = GL2PS_SPANNING;
		}
		gl2psAddIndex(out0, out1, &out, j, -1);
	  }
	  else if(d[j] < -GL2PS_EPSILON){
		if(type == GL2PS_COINCIDENT)       type = GL2PS_IN_FRONT_OF;
		else if(type != GL2PS_IN_FRONT_OF) type = GL2PS_SPANNING;
		if(d[i] > GL2PS_EPSILON){
		  gl2psAddIndex(in0, in1, &in, i, j);
		  gl2psAddIndex(out0, out1, &out, i, j);
		  type = GL2PS_SPANNING;
		}
		gl2psAddIndex(in0, in1, &in, j, -1);
	  }
	  else{
		gl2psAddIndex(in0, in1, &in, j, -1);
		gl2psAddIndex(out0, out1, &out, j, -1);
	  }
	}
	break;
  }

  if(type == GL2PS_SPANNING){
	*back = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
	*front = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
	gl2psCreateSplitPrimitive(prim, plane, *back, out, out0, out1);
	gl2psCreateSplitPrimitive(prim, plane, *front, in, in0, in1);
  }

  return type;
}

static void gl2psDivideQuad(GL2PSprimitive *quad,
							GL2PSprimitive **t1, GL2PSprimitive **t2)
{
  *t1 = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
  *t2 = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
  (*t1)->type = (*t2)->type = GL2PS_TRIANGLE;
  (*t1)->numverts = (*t2)->numverts = 3;
  (*t1)->culled = (*t2)->culled = quad->culled;
  (*t1)->offset = (*t2)->offset = quad->offset;
  (*t1)->ofactor = (*t2)->ofactor = quad->ofactor;
  (*t1)->ounits = (*t2)->ounits = quad->ounits;
  (*t1)->pattern = (*t2)->pattern = quad->pattern;
  (*t1)->factor = (*t2)->factor = quad->factor;
  (*t1)->width = (*t2)->width = quad->width;
  (*t1)->linecap = (*t2)->linecap = quad->linecap;
  (*t1)->linejoin = (*t2)->linejoin = quad->linejoin;
  (*t1)->verts = (GL2PSvertex*)gl2psMalloc(3 * sizeof(GL2PSvertex));
  (*t2)->verts = (GL2PSvertex*)gl2psMalloc(3 * sizeof(GL2PSvertex));
  (*t1)->verts[0] = quad->verts[0];
  (*t1)->verts[1] = quad->verts[1];
  (*t1)->verts[2] = quad->verts[2];
  (*t1)->boundary = ((quad->boundary & 1) ? 1 : 0) | ((quad->boundary & 2) ? 2 : 0);
  (*t2)->verts[0] = quad->verts[0];
  (*t2)->verts[1] = quad->verts[2];
  (*t2)->verts[2] = quad->verts[3];
  (*t2)->boundary = ((quad->boundary & 4) ? 2 : 0) | ((quad->boundary & 8) ? 4 : 0);
}

static int gl2psCompareDepth(const void *a, const void *b)
{
  const GL2PSprimitive *q, *w;
  GLfloat dq = 0.0F, dw = 0.0F, diff;
  int i;

  q = *(const GL2PSprimitive* const*)a;
  w = *(const GL2PSprimitive* const*)b;

  for(i = 0; i < q->numverts; i++){
	dq += q->verts[i].xyz[2];
  }
  dq /= (GLfloat)q->numverts;

  for(i = 0; i < w->numverts; i++){
	dw += w->verts[i].xyz[2];
  }
  dw /= (GLfloat)w->numverts;

  diff = dq - dw;
  if(diff > 0.){
	return -1;
  }
  else if(diff < 0.){
	return 1;
  }
  else{
	/* Ensure that initial ordering is preserved when depths match. */
	return q->sortid < w->sortid ? -1 : 1;
  }
}

static int gl2psTrianglesFirst(const void *a, const void *b)
{
  const GL2PSprimitive *q, *w;

  q = *(const GL2PSprimitive* const*)a;
  w = *(const GL2PSprimitive* const*)b;
  return (q->type < w->type ? 1 : -1);
}

static GLint gl2psFindRoot(GL2PSlist *primitives, GL2PSprimitive **root)
{
  GLint i, j, count, best = 1000000, idx = 0;
  GL2PSprimitive *prim1, *prim2;
  GL2PSplane plane;
  GLint maxp;

  if(!gl2psListNbr(primitives)){
	gl2psMsg(GL2PS_ERROR, "Cannot fint root in empty primitive list");
	return 0;
  }

  *root = *(GL2PSprimitive**)gl2psListPointer(primitives, 0);

  if(gl2ps->options & GL2PS_BEST_ROOT){
	maxp = gl2psListNbr(primitives);
	if(maxp > gl2ps->maxbestroot){
	  maxp = gl2ps->maxbestroot;
	}
	for(i = 0; i < maxp; i++){
	  prim1 = *(GL2PSprimitive**)gl2psListPointer(primitives, i);
	  gl2psGetPlane(prim1, plane);
	  count = 0;
	  for(j = 0; j < gl2psListNbr(primitives); j++){
		if(j != i){
		  prim2 = *(GL2PSprimitive**)gl2psListPointer(primitives, j);
		  count += gl2psTestSplitPrimitive(prim2, plane);
		}
		if(count > best) break;
	  }
	  if(count < best){
		best = count;
		idx = i;
		*root = prim1;
		if(!count) return idx;
	  }
	}
	/* if(index) gl2psMsg(GL2PS_INFO, "GL2PS_BEST_ROOT was worth it: %d", index); */
	return idx;
  }
  else{
	return 0;
  }
}

static void gl2psFreeImagemap(GL2PSimagemap *list)
{
  GL2PSimagemap *next;
  while(list != NULL){
	next = list->next;
	gl2psFree(list->image->pixels);
	gl2psFree(list->image);
	gl2psFree(list);
	list = next;
  }
}

static void gl2psFreePrimitive(void *data)
{
  GL2PSprimitive *q;

  q = *(GL2PSprimitive**)data;
  gl2psFree(q->verts);
  if(q->type == GL2PS_TEXT || q->type == GL2PS_SPECIAL){
	gl2psFreeText(q->data.text);
  }
  else if(q->type == GL2PS_PIXMAP){
	gl2psFreePixmap(q->data.image);
  }
  gl2psFree(q);
}

static void gl2psAddPrimitiveInList(GL2PSprimitive *prim, GL2PSlist *list)
{
  GL2PSprimitive *t1, *t2;

  if(prim->type != GL2PS_QUADRANGLE){
	gl2psListAdd(list, &prim);
  }
  else{
	gl2psDivideQuad(prim, &t1, &t2);
	gl2psListAdd(list, &t1);
	gl2psListAdd(list, &t2);
	gl2psFreePrimitive(&prim);
  }

}

static void gl2psFreeBspTree(GL2PSbsptree **tree)
{
  if(*tree){
	if((*tree)->back) gl2psFreeBspTree(&(*tree)->back);
	if((*tree)->primitives){
	  gl2psListAction((*tree)->primitives, gl2psFreePrimitive);
	  gl2psListDelete((*tree)->primitives);
	}
	if((*tree)->front) gl2psFreeBspTree(&(*tree)->front);
	gl2psFree(*tree);
	*tree = NULL;
  }
}

static GLboolean gl2psGreater(GLfloat f1, GLfloat f2)
{
  if(f1 > f2) return GL_TRUE;
  else return GL_FALSE;
}

static GLboolean gl2psLess(GLfloat f1, GLfloat f2)
{
  if(f1 < f2) return GL_TRUE;
  else return GL_FALSE;
}

static void gl2psBuildBspTree(GL2PSbsptree *tree, GL2PSlist *primitives)
{
  GL2PSprimitive *prim, *frontprim = NULL, *backprim = NULL;
  GL2PSlist *frontlist, *backlist;
  GLint i, idx;

  tree->front = NULL;
  tree->back = NULL;
  tree->primitives = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
  idx = gl2psFindRoot(primitives, &prim);
  gl2psGetPlane(prim, tree->plane);
  gl2psAddPrimitiveInList(prim, tree->primitives);

  frontlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
  backlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));

  for(i = 0; i < gl2psListNbr(primitives); i++){
	if(i != idx){
	  prim = *(GL2PSprimitive**)gl2psListPointer(primitives,i);
	  switch(gl2psSplitPrimitive(prim, tree->plane, &frontprim, &backprim)){
	  case GL2PS_COINCIDENT:
		gl2psAddPrimitiveInList(prim, tree->primitives);
		break;
	  case GL2PS_IN_BACK_OF:
		gl2psAddPrimitiveInList(prim, backlist);
		break;
	  case GL2PS_IN_FRONT_OF:
		gl2psAddPrimitiveInList(prim, frontlist);
		break;
	  case GL2PS_SPANNING:
		gl2psAddPrimitiveInList(backprim, backlist);
		gl2psAddPrimitiveInList(frontprim, frontlist);
		gl2psFreePrimitive(&prim);
		break;
	  }
	}
  }

  if(gl2psListNbr(tree->primitives)){
	gl2psListSort(tree->primitives, gl2psTrianglesFirst);
  }

  if(gl2psListNbr(frontlist)){
	gl2psListSort(frontlist, gl2psTrianglesFirst);
	tree->front = (GL2PSbsptree*)gl2psMalloc(sizeof(GL2PSbsptree));
	gl2psBuildBspTree(tree->front, frontlist);
  }
  else{
	gl2psListDelete(frontlist);
  }

  if(gl2psListNbr(backlist)){
	gl2psListSort(backlist, gl2psTrianglesFirst);
	tree->back = (GL2PSbsptree*)gl2psMalloc(sizeof(GL2PSbsptree));
	gl2psBuildBspTree(tree->back, backlist);
  }
  else{
	gl2psListDelete(backlist);
  }

  gl2psListDelete(primitives);
}

static void gl2psTraverseBspTree(GL2PSbsptree *tree, GL2PSxyz eye, GLfloat epsilon,
								 GLboolean (*compare)(GLfloat f1, GLfloat f2),
								 void (*action)(void *data), int inverse)
{
  GLfloat result;

  if(!tree) return;

  result = gl2psComparePointPlane(eye, tree->plane);

  if(GL_TRUE == compare(result, epsilon)){
	gl2psTraverseBspTree(tree->back, eye, epsilon, compare, action, inverse);
	if(inverse){
	  gl2psListActionInverse(tree->primitives, action);
	}
	else{
	  gl2psListAction(tree->primitives, action);
	}
	gl2psTraverseBspTree(tree->front, eye, epsilon, compare, action, inverse);
  }
  else if(GL_TRUE == compare(-epsilon, result)){
	gl2psTraverseBspTree(tree->front, eye, epsilon, compare, action, inverse);
	if(inverse){
	  gl2psListActionInverse(tree->primitives, action);
	}
	else{
	  gl2psListAction(tree->primitives, action);
	}
	gl2psTraverseBspTree(tree->back, eye, epsilon, compare, action, inverse);
  }
  else{
	gl2psTraverseBspTree(tree->front, eye, epsilon, compare, action, inverse);
	gl2psTraverseBspTree(tree->back, eye, epsilon, compare, action, inverse);
  }
}

static void gl2psRescaleAndOffset(void)
{
  GL2PSprimitive *prim;
  GLfloat minZ, maxZ, rangeZ, scaleZ;
  GLfloat factor, units, area, dZ, dZdX, dZdY, maxdZ;
  int i, j;

  if(!gl2psListNbr(gl2ps->primitives))
	return;

  /* get z-buffer range */
  prim = *(GL2PSprimitive**)gl2psListPointer(gl2ps->primitives, 0);
  minZ = maxZ = prim->verts[0].xyz[2];
  for(i = 1; i < prim->numverts; i++){
	if(prim->verts[i].xyz[2] < minZ) minZ = prim->verts[i].xyz[2];
	if(prim->verts[i].xyz[2] > maxZ) maxZ = prim->verts[i].xyz[2];
  }
  for(i = 1; i < gl2psListNbr(gl2ps->primitives); i++){
	prim = *(GL2PSprimitive**)gl2psListPointer(gl2ps->primitives, i);
	for(j = 0; j < prim->numverts; j++){
	  if(prim->verts[j].xyz[2] < minZ) minZ = prim->verts[j].xyz[2];
	  if(prim->verts[j].xyz[2] > maxZ) maxZ = prim->verts[j].xyz[2];
	}
  }
  rangeZ = (maxZ - minZ);

  /* rescale z-buffer coordinate in [0,GL2PS_ZSCALE], to make it of
	 the same order of magnitude as the x and y coordinates */
  scaleZ = GL2PS_ZERO(rangeZ) ? GL2PS_ZSCALE : (GL2PS_ZSCALE / rangeZ);
  /* avoid precision loss (we use floats!) */
  if(scaleZ > 100000.F) scaleZ = 100000.F;

  /* apply offsets */
  for(i = 0; i < gl2psListNbr(gl2ps->primitives); i++){
	prim = *(GL2PSprimitive**)gl2psListPointer(gl2ps->primitives, i);
	for(j = 0; j < prim->numverts; j++){
	  prim->verts[j].xyz[2] = (prim->verts[j].xyz[2] - minZ) * scaleZ;
	}
	if((gl2ps->options & GL2PS_SIMPLE_LINE_OFFSET) &&
	   (prim->type == GL2PS_LINE)){
	  if(gl2ps->sort == GL2PS_SIMPLE_SORT){
		prim->verts[0].xyz[2] -= GL2PS_ZOFFSET_LARGE;
		prim->verts[1].xyz[2] -= GL2PS_ZOFFSET_LARGE;
	  }
	  else{
		prim->verts[0].xyz[2] -= GL2PS_ZOFFSET;
		prim->verts[1].xyz[2] -= GL2PS_ZOFFSET;
	  }
	}
	else if(prim->offset && (prim->type == GL2PS_TRIANGLE)){
	  factor = prim->ofactor;
	  units = prim->ounits;
	  area =
		(prim->verts[1].xyz[0] - prim->verts[0].xyz[0]) *
		(prim->verts[2].xyz[1] - prim->verts[1].xyz[1]) -
		(prim->verts[2].xyz[0] - prim->verts[1].xyz[0]) *
		(prim->verts[1].xyz[1] - prim->verts[0].xyz[1]);
	  if(!GL2PS_ZERO(area)){
		dZdX =
		  ((prim->verts[2].xyz[1] - prim->verts[1].xyz[1]) *
		   (prim->verts[1].xyz[2] - prim->verts[0].xyz[2]) -
		   (prim->verts[1].xyz[1] - prim->verts[0].xyz[1]) *
		   (prim->verts[2].xyz[2] - prim->verts[1].xyz[2])) / area;
		dZdY =
		  ((prim->verts[1].xyz[0] - prim->verts[0].xyz[0]) *
		   (prim->verts[2].xyz[2] - prim->verts[1].xyz[2]) -
		   (prim->verts[2].xyz[0] - prim->verts[1].xyz[0]) *
		   (prim->verts[1].xyz[2] - prim->verts[0].xyz[2])) / area;
		maxdZ = (GLfloat)sqrt(dZdX * dZdX + dZdY * dZdY);
	  }
	  else{
		maxdZ = 0.0F;
	  }
	  dZ = factor * maxdZ + units;
	  prim->verts[0].xyz[2] += dZ;
	  prim->verts[1].xyz[2] += dZ;
	  prim->verts[2].xyz[2] += dZ;
	}
  }
}

/*********************************************************************
 *
 * 2D sorting routines (for occlusion culling)
 *
 *********************************************************************/

static GLint gl2psGetPlaneFromPoints(GL2PSxyz a, GL2PSxyz b, GL2PSplane plane)
{
  GLfloat n;

  plane[0] = b[1] - a[1];
  plane[1] = a[0] - b[0];
  n = (GLfloat)sqrt(plane[0]*plane[0] + plane[1]*plane[1]);
  plane[2] = 0.0F;
  if(!GL2PS_ZERO(n)){
	plane[0] /= n;
	plane[1] /= n;
	plane[3] = -plane[0]*a[0]-plane[1]*a[1];
	return 1;
  }
  else{
	plane[0] = -1.0F;
	plane[1] = 0.0F;
	plane[3] = a[0];
	return 0;
  }
}

static void gl2psFreeBspImageTree(GL2PSbsptree2d **tree)
{
  if(*tree){
	if((*tree)->back)  gl2psFreeBspImageTree(&(*tree)->back);
	if((*tree)->front) gl2psFreeBspImageTree(&(*tree)->front);
	gl2psFree(*tree);
	*tree = NULL;
  }
}

static GLint gl2psCheckPoint(GL2PSxyz point, GL2PSplane plane)
{
  GLfloat pt_dis;

  pt_dis = gl2psComparePointPlane(point, plane);
  if(pt_dis > GL2PS_EPSILON)        return GL2PS_POINT_INFRONT;
  else if(pt_dis < -GL2PS_EPSILON)  return GL2PS_POINT_BACK;
  else                              return GL2PS_POINT_COINCIDENT;
}

static void gl2psAddPlanesInBspTreeImage(GL2PSprimitive *prim,
										 GL2PSbsptree2d **tree)
{
  GLint ret = 0;
  GLint i;
  GLint offset = 0;
  GL2PSbsptree2d *head = NULL, *cur = NULL;

  if((*tree == NULL) && (prim->numverts > 2)){
	/* don't cull if transparent
	for(i = 0; i < prim->numverts - 1; i++)
	  if(prim->verts[i].rgba[3] < 1.0F) return;
	*/
	head = (GL2PSbsptree2d*)gl2psMalloc(sizeof(GL2PSbsptree2d));
	for(i = 0; i < prim->numverts-1; i++){
	  if(!gl2psGetPlaneFromPoints(prim->verts[i].xyz,
								  prim->verts[i+1].xyz,
								  head->plane)){
		if(prim->numverts-i > 3){
		  offset++;
		}
		else{
		  gl2psFree(head);
		  return;
		}
	  }
	  else{
		break;
	  }
	}
	head->back = NULL;
	head->front = NULL;
	for(i = 2+offset; i < prim->numverts; i++){
	  ret = gl2psCheckPoint(prim->verts[i].xyz, head->plane);
	  if(ret != GL2PS_POINT_COINCIDENT) break;
	}
	switch(ret){
	case GL2PS_POINT_INFRONT :
	  cur = head;
	  for(i = 1+offset; i < prim->numverts-1; i++){
		if(cur->front == NULL){
		  cur->front = (GL2PSbsptree2d*)gl2psMalloc(sizeof(GL2PSbsptree2d));
		}
		if(gl2psGetPlaneFromPoints(prim->verts[i].xyz,
								   prim->verts[i+1].xyz,
								   cur->front->plane)){
		  cur = cur->front;
		  cur->front = NULL;
		  cur->back = NULL;
		}
	  }
	  if(cur->front == NULL){
		cur->front = (GL2PSbsptree2d*)gl2psMalloc(sizeof(GL2PSbsptree2d));
	  }
	  if(gl2psGetPlaneFromPoints(prim->verts[i].xyz,
								 prim->verts[offset].xyz,
								 cur->front->plane)){
		cur->front->front = NULL;
		cur->front->back = NULL;
	  }
	  else{
		gl2psFree(cur->front);
		cur->front = NULL;
	  }
	  break;
	case GL2PS_POINT_BACK :
	  for(i = 0; i < 4; i++){
		head->plane[i] = -head->plane[i];
	  }
	  cur = head;
	  for(i = 1+offset; i < prim->numverts-1; i++){
		if(cur->front == NULL){
		  cur->front = (GL2PSbsptree2d*)gl2psMalloc(sizeof(GL2PSbsptree2d));
		}
		if(gl2psGetPlaneFromPoints(prim->verts[i+1].xyz,
								   prim->verts[i].xyz,
								   cur->front->plane)){
		  cur = cur->front;
		  cur->front = NULL;
		  cur->back = NULL;
		}
	  }
	  if(cur->front == NULL){
		cur->front = (GL2PSbsptree2d*)gl2psMalloc(sizeof(GL2PSbsptree2d));
	  }
	  if(gl2psGetPlaneFromPoints(prim->verts[offset].xyz,
								 prim->verts[i].xyz,
								 cur->front->plane)){
		cur->front->front = NULL;
		cur->front->back = NULL;
	  }
	  else{
		gl2psFree(cur->front);
		cur->front = NULL;
	  }
	  break;
	default:
	  gl2psFree(head);
	  return;
	}
	(*tree) = head;
  }
}

static GLint gl2psCheckPrimitive(GL2PSprimitive *prim, GL2PSplane plane)
{
  GLint i;
  GLint pos;

  pos = gl2psCheckPoint(prim->verts[0].xyz, plane);
  for(i = 1; i < prim->numverts; i++){
	pos |= gl2psCheckPoint(prim->verts[i].xyz, plane);
	if(pos == (GL2PS_POINT_INFRONT | GL2PS_POINT_BACK)) return GL2PS_SPANNING;
  }
  if(pos & GL2PS_POINT_INFRONT)   return GL2PS_IN_FRONT_OF;
  else if(pos & GL2PS_POINT_BACK) return GL2PS_IN_BACK_OF;
  else                            return GL2PS_COINCIDENT;
}

static GL2PSprimitive *gl2psCreateSplitPrimitive2D(GL2PSprimitive *parent,
												   GLshort numverts,
												   GL2PSvertex *vertx)
{
  GLint i;
  GL2PSprimitive *child = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));

  if(parent->type == GL2PS_IMAGEMAP){
	child->type = GL2PS_IMAGEMAP;
	child->data.image = parent->data.image;
  }
  else {
	switch(numverts){
	case 1 : child->type = GL2PS_POINT; break;
	case 2 : child->type = GL2PS_LINE; break;
	case 3 : child->type = GL2PS_TRIANGLE; break;
	case 4 : child->type = GL2PS_QUADRANGLE; break;
	default: child->type = GL2PS_NO_TYPE; break; /* FIXME */
	}
  }
  child->boundary = 0; /* FIXME: not done! */
  child->culled = parent->culled;
  child->offset = parent->offset;
  child->ofactor = parent->ofactor;
  child->ounits = parent->ounits;
  child->pattern = parent->pattern;
  child->factor = parent->factor;
  child->width = parent->width;
  child->linecap = parent->linecap;
  child->linejoin = parent->linejoin;
  child->numverts = numverts;
  child->verts = (GL2PSvertex*)gl2psMalloc(numverts * sizeof(GL2PSvertex));
  for(i = 0; i < numverts; i++){
	child->verts[i] = vertx[i];
  }
  return child;
}

static void gl2psSplitPrimitive2D(GL2PSprimitive *prim,
								  GL2PSplane plane,
								  GL2PSprimitive **front,
								  GL2PSprimitive **back)
{
  /* cur will hold the position of the current vertex
	 prev will hold the position of the previous vertex
	 prev0 will hold the position of the vertex number 0
	 v1 and v2 represent the current and previous vertices, respectively
	 flag is set if the current vertex should be checked against the plane */
  GLint cur = -1, prev = -1, i, v1 = 0, v2 = 0, flag = 1, prev0 = -1;

  /* list of vertices that will go in front and back primitive */
  GL2PSvertex *front_list = NULL, *back_list = NULL;

  /* number of vertices in front and back list */
  GLshort front_count = 0, back_count = 0;

  for(i = 0; i <= prim->numverts; i++){
	v1 = i;
	if(v1 == prim->numverts){
	  if(prim->numverts < 3) break;
	  v1 = 0;
	  v2 = prim->numverts - 1;
	  cur = prev0;
	}
	else if(flag){
	  cur = gl2psCheckPoint(prim->verts[v1].xyz, plane);
	  if(i == 0){
		prev0 = cur;
	  }
	}
	if(((prev == -1) || (prev == cur) || (prev == 0) || (cur == 0)) &&
	   (i < prim->numverts)){
	  if(cur == GL2PS_POINT_INFRONT){
		front_count++;
		front_list = (GL2PSvertex*)gl2psRealloc(front_list,
												sizeof(GL2PSvertex)*front_count);
		front_list[front_count-1] = prim->verts[v1];
	  }
	  else if(cur == GL2PS_POINT_BACK){
		back_count++;
		back_list = (GL2PSvertex*)gl2psRealloc(back_list,
											   sizeof(GL2PSvertex)*back_count);
		back_list[back_count-1] = prim->verts[v1];
	  }
	  else{
		front_count++;
		front_list = (GL2PSvertex*)gl2psRealloc(front_list,
												sizeof(GL2PSvertex)*front_count);
		front_list[front_count-1] = prim->verts[v1];
		back_count++;
		back_list = (GL2PSvertex*)gl2psRealloc(back_list,
											   sizeof(GL2PSvertex)*back_count);
		back_list[back_count-1] = prim->verts[v1];
	  }
	  flag = 1;
	}
	else if((prev != cur) && (cur != 0) && (prev != 0)){
	  if(v1 != 0){
		v2 = v1-1;
		i--;
	  }
	  front_count++;
	  front_list = (GL2PSvertex*)gl2psRealloc(front_list,
											  sizeof(GL2PSvertex)*front_count);
	  gl2psCutEdge(&prim->verts[v2], &prim->verts[v1],
				   plane, &front_list[front_count-1]);
	  back_count++;
	  back_list = (GL2PSvertex*)gl2psRealloc(back_list,
											 sizeof(GL2PSvertex)*back_count);
	  back_list[back_count-1] = front_list[front_count-1];
	  flag = 0;
	}
	prev = cur;
  }
  *front = gl2psCreateSplitPrimitive2D(prim, front_count, front_list);
  *back = gl2psCreateSplitPrimitive2D(prim, back_count, back_list);
  gl2psFree(front_list);
  gl2psFree(back_list);
}

static GLint gl2psAddInBspImageTree(GL2PSprimitive *prim, GL2PSbsptree2d **tree)
{
  GLint ret = 0;
  GL2PSprimitive *frontprim = NULL, *backprim = NULL;

  /* FIXME: until we consider the actual extent of text strings and
	 pixmaps, never cull them. Otherwise the whole string/pixmap gets
	 culled as soon as the reference point is hidden */
  if(prim->type == GL2PS_PIXMAP ||
	 prim->type == GL2PS_TEXT ||
	 prim->type == GL2PS_SPECIAL){
	return 1;
  }

  if(*tree == NULL){
	if((prim->type != GL2PS_IMAGEMAP) && (GL_FALSE == gl2ps->zerosurfacearea)){
	  gl2psAddPlanesInBspTreeImage(gl2ps->primitivetoadd, tree);
	}
	return 1;
  }
  else{
	switch(gl2psCheckPrimitive(prim, (*tree)->plane)){
	case GL2PS_IN_BACK_OF: return gl2psAddInBspImageTree(prim, &(*tree)->back);
	case GL2PS_IN_FRONT_OF:
	  if((*tree)->front != NULL) return gl2psAddInBspImageTree(prim, &(*tree)->front);
	  else                       return 0;
	case GL2PS_SPANNING:
	  gl2psSplitPrimitive2D(prim, (*tree)->plane, &frontprim, &backprim);
	  ret = gl2psAddInBspImageTree(backprim, &(*tree)->back);
	  if((*tree)->front != NULL){
		if(gl2psAddInBspImageTree(frontprim, &(*tree)->front)){
		  ret = 1;
		}
	  }
	  gl2psFree(frontprim->verts);
	  gl2psFree(frontprim);
	  gl2psFree(backprim->verts);
	  gl2psFree(backprim);
	  return ret;
	case GL2PS_COINCIDENT:
	  if((*tree)->back != NULL){
		gl2ps->zerosurfacearea = GL_TRUE;
		ret = gl2psAddInBspImageTree(prim, &(*tree)->back);
		gl2ps->zerosurfacearea = GL_FALSE;
		if(ret) return ret;
	  }
	  if((*tree)->front != NULL){
		gl2ps->zerosurfacearea = GL_TRUE;
		ret = gl2psAddInBspImageTree(prim, &(*tree)->front);
		gl2ps->zerosurfacearea = GL_FALSE;
		if(ret) return ret;
	  }
	  if(prim->type == GL2PS_LINE) return 1;
	  else                         return 0;
	}
  }
  return 0;
}

static void gl2psAddInImageTree(void *data)
{
  GL2PSprimitive *prim = *(GL2PSprimitive **)data;
  gl2ps->primitivetoadd = prim;
  if(prim->type == GL2PS_IMAGEMAP && prim->data.image->format == GL2PS_IMAGEMAP_VISIBLE){
	prim->culled = 1;
  }
  else if(!gl2psAddInBspImageTree(prim, &gl2ps->imagetree)){
	prim->culled = 1;
  }
  else if(prim->type == GL2PS_IMAGEMAP){
	prim->data.image->format = GL2PS_IMAGEMAP_VISIBLE;
  }
}

/* Boundary construction */

static void gl2psAddBoundaryInList(GL2PSprimitive *prim, GL2PSlist *list)
{
  GL2PSprimitive *b;
  GLshort i;
  GL2PSxyz c;

  c[0] = c[1] = c[2] = 0.0F;
  for(i = 0; i < prim->numverts; i++){
	c[0] += prim->verts[i].xyz[0];
	c[1] += prim->verts[i].xyz[1];
  }
  c[0] /= prim->numverts;
  c[1] /= prim->numverts;

  for(i = 0; i < prim->numverts; i++){
	if(prim->boundary & (GLint)pow(2., i)){
	  b = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
	  b->type = GL2PS_LINE;
	  b->offset = prim->offset;
	  b->ofactor = prim->ofactor;
	  b->ounits = prim->ounits;
	  b->pattern = prim->pattern;
	  b->factor = prim->factor;
	  b->culled = prim->culled;
	  b->width = prim->width;
	  b->linecap = prim->linecap;
	  b->linejoin = prim->linejoin;
	  b->boundary = 0;
	  b->numverts = 2;
	  b->verts = (GL2PSvertex*)gl2psMalloc(2 * sizeof(GL2PSvertex));

#if 0 /* FIXME: need to work on boundary offset... */
	  v[0] = c[0] - prim->verts[i].xyz[0];
	  v[1] = c[1] - prim->verts[i].xyz[1];
	  v[2] = 0.0F;
	  norm = gl2psNorm(v);
	  v[0] /= norm;
	  v[1] /= norm;
	  b->verts[0].xyz[0] = prim->verts[i].xyz[0] +0.1*v[0];
	  b->verts[0].xyz[1] = prim->verts[i].xyz[1] +0.1*v[1];
	  b->verts[0].xyz[2] = prim->verts[i].xyz[2];
	  v[0] = c[0] - prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[0];
	  v[1] = c[1] - prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[1];
	  norm = gl2psNorm(v);
	  v[0] /= norm;
	  v[1] /= norm;
	  b->verts[1].xyz[0] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[0] +0.1*v[0];
	  b->verts[1].xyz[1] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[1] +0.1*v[1];
	  b->verts[1].xyz[2] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[2];
#else
	  b->verts[0].xyz[0] = prim->verts[i].xyz[0];
	  b->verts[0].xyz[1] = prim->verts[i].xyz[1];
	  b->verts[0].xyz[2] = prim->verts[i].xyz[2];
	  b->verts[1].xyz[0] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[0];
	  b->verts[1].xyz[1] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[1];
	  b->verts[1].xyz[2] = prim->verts[gl2psGetIndex(i, prim->numverts)].xyz[2];
#endif

	  b->verts[0].rgba[0] = 0.0F;
	  b->verts[0].rgba[1] = 0.0F;
	  b->verts[0].rgba[2] = 0.0F;
	  b->verts[0].rgba[3] = 0.0F;
	  b->verts[1].rgba[0] = 0.0F;
	  b->verts[1].rgba[1] = 0.0F;
	  b->verts[1].rgba[2] = 0.0F;
	  b->verts[1].rgba[3] = 0.0F;
	  gl2psListAdd(list, &b);
	}
  }

}

static void gl2psBuildPolygonBoundary(GL2PSbsptree *tree)
{
  GLint i;
  GL2PSprimitive *prim;

  if(!tree) return;
  gl2psBuildPolygonBoundary(tree->back);
  for(i = 0; i < gl2psListNbr(tree->primitives); i++){
	prim = *(GL2PSprimitive**)gl2psListPointer(tree->primitives, i);
	if(prim->boundary) gl2psAddBoundaryInList(prim, tree->primitives);
  }
  gl2psBuildPolygonBoundary(tree->front);
}

/*********************************************************************
 *
 * Feedback buffer parser
 *
 *********************************************************************/

GL2PSDLL_API void gl2psAddPolyPrimitive(GLshort type, GLshort numverts,
										GL2PSvertex *verts, GLint offset,
										GLfloat ofactor, GLfloat ounits,
										GLushort pattern, GLint factor,
										GLfloat width, GLint linecap,
										GLint linejoin,char boundary)
{
  GL2PSprimitive *prim;

  prim = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
  prim->type = type;
  prim->numverts = numverts;
  prim->verts = (GL2PSvertex*)gl2psMalloc(numverts * sizeof(GL2PSvertex));
  memcpy(prim->verts, verts, numverts * sizeof(GL2PSvertex));
  prim->boundary = boundary;
  prim->offset = (char)offset;
  prim->ofactor = ofactor;
  prim->ounits = ounits;
  prim->pattern = pattern;
  prim->factor = factor;
  prim->width = width;
  prim->linecap = linecap;
  prim->linejoin = linejoin;
  prim->culled = 0;

  /* FIXME: here we should have an option to split stretched
	 tris/quads to enhance SIMPLE_SORT */

  gl2psListAdd(gl2ps->primitives, &prim);
}

static GLint gl2psGetVertex(GL2PSvertex *v, GLfloat *p)
{
  GLint i;

  v->xyz[0] = p[0];
  v->xyz[1] = p[1];
  v->xyz[2] = p[2];

  if(gl2ps->colormode == GL_COLOR_INDEX && gl2ps->colorsize > 0){
	i = (GLint)(p[3] + 0.5);
	v->rgba[0] = gl2ps->colormap[i][0];
	v->rgba[1] = gl2ps->colormap[i][1];
	v->rgba[2] = gl2ps->colormap[i][2];
	v->rgba[3] = gl2ps->colormap[i][3];
	return 4;
  }
  else{
	v->rgba[0] = p[3];
	v->rgba[1] = p[4];
	v->rgba[2] = p[5];
	v->rgba[3] = p[6];
	return 7;
  }
}

static void gl2psParseFeedbackBuffer(GLint used)
{
  char flag;
  GLushort pattern = 0;
  GLboolean boundary;
  GLint i, sizeoffloat, count, v, vtot, offset = 0, factor = 0, auxindex = 0;
  GLint lcap = 0, ljoin = 0;
  GLfloat lwidth = 1.0F, psize = 1.0F, ofactor = 0.0F, ounits = 0.0F;
  GLfloat *current;
  GL2PSvertex vertices[3];
  GL2PSprimitive *prim;
  GL2PSimagemap *node;

  current = gl2ps->feedback;
  boundary = gl2ps->boundary = GL_FALSE;

  while(used > 0){

	if(GL_TRUE == boundary) gl2ps->boundary = GL_TRUE;

	switch((GLint)*current){
	case GL_POINT_TOKEN :
	  current ++;
	  used --;
	  i = gl2psGetVertex(&vertices[0], current);
	  current += i;
	  used    -= i;
	  gl2psAddPolyPrimitive(GL2PS_POINT, 1, vertices, 0, 0.0, 0.0,
							pattern, factor, psize, lcap, ljoin, 0);
	  break;
	case GL_LINE_TOKEN :
	case GL_LINE_RESET_TOKEN :
	  current ++;
	  used --;
	  i = gl2psGetVertex(&vertices[0], current);
	  current += i;
	  used    -= i;
	  i = gl2psGetVertex(&vertices[1], current);
	  current += i;
	  used    -= i;
	  gl2psAddPolyPrimitive(GL2PS_LINE, 2, vertices, 0, 0.0, 0.0,
							pattern, factor, lwidth, lcap, ljoin, 0);
	  break;
	case GL_POLYGON_TOKEN :
	  count = (GLint)current[1];
	  current += 2;
	  used -= 2;
	  v = vtot = 0;
	  while(count > 0 && used > 0){
		i = gl2psGetVertex(&vertices[v], current);
		gl2psAdaptVertexForBlending(&vertices[v]);
		current += i;
		used    -= i;
		count --;
		vtot++;
		if(v == 2){
		  if(GL_TRUE == boundary){
			if(!count && vtot == 2) flag = 1|2|4;
			else if(!count) flag = 2|4;
			else if(vtot == 2) flag = 1|2;
			else flag = 2;
		  }
		  else
			flag = 0;
		  gl2psAddPolyPrimitive(GL2PS_TRIANGLE, 3, vertices, offset, ofactor,
								ounits, pattern, factor, 1, lcap, ljoin,
								flag);
		  vertices[1] = vertices[2];
		}
		else
		  v ++;
	  }
	  break;
	case GL_BITMAP_TOKEN :
	case GL_DRAW_PIXEL_TOKEN :
	case GL_COPY_PIXEL_TOKEN :
	  current ++;
	  used --;
	  i = gl2psGetVertex(&vertices[0], current);
	  current += i;
	  used    -= i;
	  break;
	case GL_PASS_THROUGH_TOKEN :
	  switch((GLint)current[1]){
	  case GL2PS_BEGIN_OFFSET_TOKEN :
		offset = 1;
		current += 2;
		used -= 2;
		ofactor = current[1];
		current += 2;
		used -= 2;
		ounits = current[1];
		break;
	  case GL2PS_END_OFFSET_TOKEN :
		offset = 0;
		ofactor = 0.0;
		ounits = 0.0;
		break;
	  case GL2PS_BEGIN_BOUNDARY_TOKEN : boundary = GL_TRUE; break;
	  case GL2PS_END_BOUNDARY_TOKEN : boundary = GL_FALSE; break;
	  case GL2PS_END_STIPPLE_TOKEN : pattern = 0; factor = 0; break;
	  case GL2PS_BEGIN_BLEND_TOKEN : gl2ps->blending = GL_TRUE; break;
	  case GL2PS_END_BLEND_TOKEN : gl2ps->blending = GL_FALSE; break;
	  case GL2PS_BEGIN_STIPPLE_TOKEN :
		current += 2;
		used -= 2;
		pattern = (GLushort)current[1];
		current += 2;
		used -= 2;
		factor = (GLint)current[1];
		break;
	  case GL2PS_SRC_BLEND_TOKEN :
		current += 2;
		used -= 2;
		gl2ps->blendfunc[0] = (GLint)current[1];
		break;
	  case GL2PS_DST_BLEND_TOKEN :
		current += 2;
		used -= 2;
		gl2ps->blendfunc[1] = (GLint)current[1];
		break;
	  case GL2PS_POINT_SIZE_TOKEN :
		current += 2;
		used -= 2;
		psize = current[1];
		break;
	  case GL2PS_LINE_CAP_TOKEN :
		current += 2;
		used -= 2;
		lcap = (GLint)current[1];
		break;
	  case GL2PS_LINE_JOIN_TOKEN :
		current += 2;
		used -= 2;
		ljoin = (GLint)current[1];
		break;
	  case GL2PS_LINE_WIDTH_TOKEN :
		current += 2;
		used -= 2;
		lwidth = current[1];
		break;
	  case GL2PS_IMAGEMAP_TOKEN :
		prim = (GL2PSprimitive *)gl2psMalloc(sizeof(GL2PSprimitive));
		prim->type = GL2PS_IMAGEMAP;
		prim->boundary = 0;
		prim->numverts = 4;
		prim->verts = (GL2PSvertex *)gl2psMalloc(4 * sizeof(GL2PSvertex));
		prim->culled = 0;
		prim->offset = 0;
		prim->ofactor = 0.0;
		prim->ounits = 0.0;
		prim->pattern = 0;
		prim->factor = 0;
		prim->width = 1;

		node = (GL2PSimagemap*)gl2psMalloc(sizeof(GL2PSimagemap));
		node->image = (GL2PSimage*)gl2psMalloc(sizeof(GL2PSimage));
		node->image->type = 0;
		node->image->format = 0;
		node->image->zoom_x = 1.0F;
		node->image->zoom_y = 1.0F;
		node->next = NULL;

		if(gl2ps->imagemap_head == NULL)
		  gl2ps->imagemap_head = node;
		else
		  gl2ps->imagemap_tail->next = node;
		gl2ps->imagemap_tail = node;
		prim->data.image = node->image;

		current += 2; used -= 2;
		i = gl2psGetVertex(&prim->verts[0], &current[1]);
		current += i; used -= i;

		node->image->width = (GLint)current[2];
		current += 2; used -= 2;
		node->image->height = (GLint)current[2];
		prim->verts[0].xyz[0] = prim->verts[0].xyz[0] - (int)(node->image->width / 2) + 0.5F;
		prim->verts[0].xyz[1] = prim->verts[0].xyz[1] - (int)(node->image->height / 2) + 0.5F;
		for(i = 1; i < 4; i++){
		  for(v = 0; v < 3; v++){
			prim->verts[i].xyz[v] = prim->verts[0].xyz[v];
			prim->verts[i].rgba[v] = prim->verts[0].rgba[v];
		  }
		  prim->verts[i].rgba[v] = prim->verts[0].rgba[v];
		}
		prim->verts[1].xyz[0] = prim->verts[1].xyz[0] + node->image->width;
		prim->verts[2].xyz[0] = prim->verts[1].xyz[0];
		prim->verts[2].xyz[1] = prim->verts[2].xyz[1] + node->image->height;
		prim->verts[3].xyz[1] = prim->verts[2].xyz[1];

		sizeoffloat = sizeof(GLfloat);
		v = 2 * sizeoffloat;
		vtot = node->image->height + node->image->height *
		  ((node->image->width - 1) / 8);
		node->image->pixels = (GLfloat*)gl2psMalloc(v + vtot);
		node->image->pixels[0] = prim->verts[0].xyz[0];
		node->image->pixels[1] = prim->verts[0].xyz[1];

		for(i = 0; i < vtot; i += sizeoffloat){
		  current += 2; used -= 2;
		  if((vtot - i) >= 4)
			memcpy(&(((char*)(node->image->pixels))[i + v]), &(current[2]), sizeoffloat);
		  else
			memcpy(&(((char*)(node->image->pixels))[i + v]), &(current[2]), vtot - i);
		}
		current++; used--;
		gl2psListAdd(gl2ps->primitives, &prim);
		break;
	  case GL2PS_DRAW_PIXELS_TOKEN :
	  case GL2PS_TEXT_TOKEN :
		if(auxindex < gl2psListNbr(gl2ps->auxprimitives))
		  gl2psListAdd(gl2ps->primitives,
					   gl2psListPointer(gl2ps->auxprimitives, auxindex++));
		else
		  gl2psMsg(GL2PS_ERROR, "Wrong number of auxiliary tokens in buffer");
		break;
	  }
	  current += 2;
	  used -= 2;
	  break;
	default :
	  gl2psMsg(GL2PS_WARNING, "Unknown token in buffer");
	  current ++;
	  used --;
	  break;
	}
  }

  gl2psListReset(gl2ps->auxprimitives);
}

/*********************************************************************
 *
 * PostScript routines
 *
 *********************************************************************/

static void gl2psWriteByte(unsigned char byte)
{
  unsigned char h = byte / 16;
  unsigned char l = byte % 16;
  gl2psPrintf("%x%x", h, l);
}

static void gl2psPrintPostScriptPixmap(GLfloat x, GLfloat y, GL2PSimage *im)
{
  GLuint nbhex, nbyte, nrgb, nbits;
  GLuint row, col, ibyte, icase;
  GLfloat dr = 0., dg = 0., db = 0., fgrey;
  unsigned char red = 0, green = 0, blue = 0, b, grey;
  GLuint width = (GLuint)im->width;
  GLuint height = (GLuint)im->height;

  /* FIXME: should we define an option for these? Or just keep the
	 8-bit per component case? */
  int greyscale = 0; /* set to 1 to output greyscale image */
  int nbit = 8; /* number of bits per color compoment (2, 4 or 8) */

  if((width <= 0) || (height <= 0)) return;

  gl2psPrintf("gsave\n");
  gl2psPrintf("%.2f %.2f translate\n", x, y);
  gl2psPrintf("%.2f %.2f scale\n", width * im->zoom_x, height * im->zoom_y);

  if(greyscale){ /* greyscale */
	gl2psPrintf("/picstr %d string def\n", width);
	gl2psPrintf("%d %d %d\n", width, height, 8);
	gl2psPrintf("[ %d 0 0 -%d 0 %d ]\n", width, height, height);
	gl2psPrintf("{ currentfile picstr readhexstring pop }\n");
	gl2psPrintf("image\n");
	for(row = 0; row < height; row++){
	  for(col = 0; col < width; col++){
		gl2psGetRGB(im, col, row, &dr, &dg, &db);
		fgrey = (0.30F * dr + 0.59F * dg + 0.11F * db);
		grey = (unsigned char)(255. * fgrey);
		gl2psWriteByte(grey);
	  }
	  gl2psPrintf("\n");
	}
	nbhex = width * height * 2;
	gl2psPrintf("%%%% nbhex digit          :%d\n", nbhex);
  }
  else if(nbit == 2){ /* color, 2 bits for r and g and b; rgbs following each other */
	nrgb = width  * 3;
	nbits = nrgb * nbit;
	nbyte = nbits / 8;
	if((nbyte * 8) != nbits) nbyte++;
	gl2psPrintf("/rgbstr %d string def\n", nbyte);
	gl2psPrintf("%d %d %d\n", width, height, nbit);
	gl2psPrintf("[ %d 0 0 -%d 0 %d ]\n", width, height, height);
	gl2psPrintf("{ currentfile rgbstr readhexstring pop }\n");
	gl2psPrintf("false 3\n");
	gl2psPrintf("colorimage\n");
	for(row = 0; row < height; row++){
	  icase = 1;
	  col = 0;
	  b = 0;
	  for(ibyte = 0; ibyte < nbyte; ibyte++){
		if(icase == 1) {
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(3. * dr);
		  green = (unsigned char)(3. * dg);
		  blue = (unsigned char)(3. * db);
		  b = red;
		  b = (b<<2) + green;
		  b = (b<<2) + blue;
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(3. * dr);
		  green = (unsigned char)(3. * dg);
		  blue = (unsigned char)(3. * db);
		  b = (b<<2) + red;
		  gl2psWriteByte(b);
		  b = 0;
		  icase++;
		}
		else if(icase == 2) {
		  b = green;
		  b = (b<<2) + blue;
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(3. * dr);
		  green = (unsigned char)(3. * dg);
		  blue = (unsigned char)(3. * db);
		  b = (b<<2) + red;
		  b = (b<<2) + green;
		  gl2psWriteByte(b);
		  b = 0;
		  icase++;
		}
		else if(icase == 3) {
		  b = blue;
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(3. * dr);
		  green = (unsigned char)(3. * dg);
		  blue = (unsigned char)(3. * db);
		  b = (b<<2) + red;
		  b = (b<<2) + green;
		  b = (b<<2) + blue;
		  gl2psWriteByte(b);
		  b = 0;
		  icase = 1;
		}
	  }
	  gl2psPrintf("\n");
	}
  }
  else if(nbit == 4){ /* color, 4 bits for r and g and b; rgbs following each other */
	nrgb = width  * 3;
	nbits = nrgb * nbit;
	nbyte = nbits / 8;
	if((nbyte * 8) != nbits) nbyte++;
	gl2psPrintf("/rgbstr %d string def\n", nbyte);
	gl2psPrintf("%d %d %d\n", width, height, nbit);
	gl2psPrintf("[ %d 0 0 -%d 0 %d ]\n", width, height, height);
	gl2psPrintf("{ currentfile rgbstr readhexstring pop }\n");
	gl2psPrintf("false 3\n");
	gl2psPrintf("colorimage\n");
	for(row = 0; row < height; row++){
	  col = 0;
	  icase = 1;
	  for(ibyte = 0; ibyte < nbyte; ibyte++){
		if(icase == 1) {
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(15. * dr);
		  green = (unsigned char)(15. * dg);
		  gl2psPrintf("%x%x", red, green);
		  icase++;
		}
		else if(icase == 2) {
		  blue = (unsigned char)(15. * db);
		  if(col < width) {
			gl2psGetRGB(im, col, row, &dr, &dg, &db);
		  }
		  else {
			dr = dg = db = 0;
		  }
		  col++;
		  red = (unsigned char)(15. * dr);
		  gl2psPrintf("%x%x", blue, red);
		  icase++;
		}
		else if(icase == 3) {
		  green = (unsigned char)(15. * dg);
		  blue = (unsigned char)(15. * db);
		  gl2psPrintf("%x%x", green, blue);
		  icase = 1;
		}
	  }
	  gl2psPrintf("\n");
	}
  }
  else{ /* 8 bit for r and g and b */
	nbyte = width * 3;
	gl2psPrintf("/rgbstr %d string def\n", nbyte);
	gl2psPrintf("%d %d %d\n", width, height, 8);
	gl2psPrintf("[ %d 0 0 -%d 0 %d ]\n", width, height, height);
	gl2psPrintf("{ currentfile rgbstr readhexstring pop }\n");
	gl2psPrintf("false 3\n");
	gl2psPrintf("colorimage\n");
	for(row = 0; row < height; row++){
	  for(col = 0; col < width; col++){
		gl2psGetRGB(im, col, row, &dr, &dg, &db);
		red = (unsigned char)(255. * dr);
		gl2psWriteByte(red);
		green = (unsigned char)(255. * dg);
		gl2psWriteByte(green);
		blue = (unsigned char)(255. * db);
		gl2psWriteByte(blue);
	  }
	  gl2psPrintf("\n");
	}
  }

  gl2psPrintf("grestore\n");
}

static void gl2psPrintPostScriptImagemap(GLfloat x, GLfloat y,
										 GLsizei width, GLsizei height,
										 const unsigned char *imagemap){
  int i, size;

  if((width <= 0) || (height <= 0)) return;

  size = height + height * (width - 1) / 8;

  gl2psPrintf("gsave\n");
  gl2psPrintf("%.2f %.2f translate\n", x, y);
  gl2psPrintf("%d %d scale\n%d %d\ntrue\n", width, height,width, height);
  gl2psPrintf("[ %d 0 0 -%d 0 %d ] {<", width, height);
  for(i = 0; i < size; i++){
	gl2psWriteByte(*imagemap);
	imagemap++;
  }
  gl2psPrintf(">} imagemask\ngrestore\n");
}

static void gl2psPrintPostScriptHeader(void)
{
  time_t now;

  /* Since compression is not part of the PostScript standard,
	 compressed PostScript files are just gzipped PostScript files
	 ("ps.gz" or "eps.gz") */
  gl2psPrintGzipHeader();

  time(&now);

  if(gl2ps->format == GL2PS_PS){
	gl2psPrintf("%%!PS-Adobe-3.0\n");
  }
  else{
	gl2psPrintf("%%!PS-Adobe-3.0 EPSF-3.0\n");
  }

  gl2psPrintf("%%%%Title: %s\n"
			  "%%%%Creator: GL2PS %d.%d.%d%s, %s\n"
			  "%%%%For: %s\n"
			  "%%%%CreationDate: %s"
			  "%%%%LanguageLevel: 3\n"
			  "%%%%DocumentData: Clean7Bit\n"
			  "%%%%Pages: 1\n",
			  gl2ps->title, GL2PS_MAJOR_VERSION, GL2PS_MINOR_VERSION,
			  GL2PS_PATCH_VERSION, GL2PS_EXTRA_VERSION, GL2PS_COPYRIGHT,
			  gl2ps->producer, ctime(&now));

  if(gl2ps->format == GL2PS_PS){
	gl2psPrintf("%%%%Orientation: %s\n"
				"%%%%DocumentMedia: Default %d %d 0 () ()\n",
				(gl2ps->options & GL2PS_LANDSCAPE) ? "Landscape" : "Portrait",
				(gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[3] :
				(int)gl2ps->viewport[2],
				(gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[2] :
				(int)gl2ps->viewport[3]);
  }

  gl2psPrintf("%%%%BoundingBox: %d %d %d %d\n"
			  "%%%%EndComments\n",
			  (gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[1] :
			  (int)gl2ps->viewport[0],
			  (gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[0] :
			  (int)gl2ps->viewport[1],
			  (gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[3] :
			  (int)gl2ps->viewport[2],
			  (gl2ps->options & GL2PS_LANDSCAPE) ? (int)gl2ps->viewport[2] :
			  (int)gl2ps->viewport[3]);

  /* RGB color: r g b C (replace C by G in output to change from rgb to gray)
	 Grayscale: r g b G
	 Font choose: size fontname FC
	 Text string: (string) x y size fontname S??
	 Rotated text string: (string) angle x y size fontname S??R
	 Point primitive: x y size P
	 Line width: width W
	 Line start: x y LS
	 Line joining last point: x y L
	 Line end: x y LE
	 Flat-shaded triangle: x3 y3 x2 y2 x1 y1 T
	 Smooth-shaded triangle: x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 ST */

  gl2psPrintf("%%%%BeginProlog\n"
			  "/gl2psdict 64 dict def gl2psdict begin\n"
			  "/tryPS3shading %s def %% set to false to force subdivision\n"
			  "/rThreshold %g def %% red component subdivision threshold\n"
			  "/gThreshold %g def %% green component subdivision threshold\n"
			  "/bThreshold %g def %% blue component subdivision threshold\n",
			  (gl2ps->options & GL2PS_NO_PS3_SHADING) ? "false" : "true",
			  gl2ps->threshold[0], gl2ps->threshold[1], gl2ps->threshold[2]);

  gl2psPrintf("/BD { bind def } bind def\n"
			  "/C  { setrgbcolor } BD\n"
			  "/G  { 0.082 mul exch 0.6094 mul add exch 0.3086 mul add neg 1.0 add setgray } BD\n"
			  "/W  { setlinewidth } BD\n"
			  "/LC  { setlinecap } BD\n"
			  "/LJ  { setlinejoin } BD\n");

  gl2psPrintf("/FC { findfont exch /SH exch def SH scalefont setfont } BD\n"
			  "/SW { dup stringwidth pop } BD\n"
			  "/S  { FC moveto show } BD\n"
			  "/SBC{ FC moveto SW -2 div 0 rmoveto show } BD\n"
			  "/SBR{ FC moveto SW neg 0 rmoveto show } BD\n"
			  "/SCL{ FC moveto 0 SH -2 div rmoveto show } BD\n"
			  "/SCC{ FC moveto SW -2 div SH -2 div rmoveto show } BD\n"
			  "/SCR{ FC moveto SW neg SH -2 div rmoveto show } BD\n"
			  "/STL{ FC moveto 0 SH neg rmoveto show } BD\n"
			  "/STC{ FC moveto SW -2 div SH neg rmoveto show } BD\n"
			  "/STR{ FC moveto SW neg SH neg rmoveto show } BD\n");

  /* rotated text routines: same nameanem with R appended */

  gl2psPrintf("/FCT { FC translate 0 0 } BD\n"
			  "/SR  { gsave FCT moveto rotate show grestore } BD\n"
			  "/SBCR{ gsave FCT moveto rotate SW -2 div 0 rmoveto show grestore } BD\n"
			  "/SBRR{ gsave FCT moveto rotate SW neg 0 rmoveto show grestore } BD\n"
			  "/SCLR{ gsave FCT moveto rotate 0 SH -2 div rmoveto show grestore} BD\n");
  gl2psPrintf("/SCCR{ gsave FCT moveto rotate SW -2 div SH -2 div rmoveto show grestore} BD\n"
			  "/SCRR{ gsave FCT moveto rotate SW neg SH -2 div rmoveto show grestore} BD\n"
			  "/STLR{ gsave FCT moveto rotate 0 SH neg rmoveto show grestore } BD\n"
			  "/STCR{ gsave FCT moveto rotate SW -2 div SH neg rmoveto show grestore } BD\n"
			  "/STRR{ gsave FCT moveto rotate SW neg SH neg rmoveto show grestore } BD\n");

  gl2psPrintf("/P  { newpath 0.0 360.0 arc closepath fill } BD\n"
			  "/R  { newpath moveto lineto lineto lineto closepath fill } BD\n"
			  "/LS { newpath moveto } BD\n"
			  "/L  { lineto } BD\n"
			  "/LE { lineto stroke } BD\n"
			  "/T  { newpath moveto lineto lineto closepath fill } BD\n");

  /* Smooth-shaded triangle with PostScript level 3 shfill operator:
		x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 STshfill */

  gl2psPrintf("/STshfill {\n"
			  "      /b1 exch def /g1 exch def /r1 exch def /y1 exch def /x1 exch def\n"
			  "      /b2 exch def /g2 exch def /r2 exch def /y2 exch def /x2 exch def\n"
			  "      /b3 exch def /g3 exch def /r3 exch def /y3 exch def /x3 exch def\n"
			  "      gsave << /ShadingType 4 /ColorSpace [/DeviceRGB]\n"
			  "      /DataSource [ 0 x1 y1 r1 g1 b1 0 x2 y2 r2 g2 b2 0 x3 y3 r3 g3 b3 ] >>\n"
			  "      shfill grestore } BD\n");

  /* Flat-shaded triangle with middle color:
		x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 Tm */

  gl2psPrintf(/* stack : x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 */
			  "/Tm { 3 -1 roll 8 -1 roll 13 -1 roll add add 3 div\n" /* r = (r1+r2+r3)/3 */
			  /* stack : x3 y3 g3 b3 x2 y2 g2 b2 x1 y1 g1 b1 r */
			  "      3 -1 roll 7 -1 roll 11 -1 roll add add 3 div\n" /* g = (g1+g2+g3)/3 */
			  /* stack : x3 y3 b3 x2 y2 b2 x1 y1 b1 r g b */
			  "      3 -1 roll 6 -1 roll 9 -1 roll add add 3 div" /* b = (b1+b2+b3)/3 */
			  /* stack : x3 y3 x2 y2 x1 y1 r g b */
			  " C T } BD\n");

  /* Split triangle in four sub-triangles (at sides middle points) and call the
	 STnoshfill procedure on each, interpolating the colors in RGB space:
		x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 STsplit
	 (in procedure comments key: (Vi) = xi yi ri gi bi) */

  gl2psPrintf("/STsplit {\n"
			  "      4 index 15 index add 0.5 mul\n" /* x13 = (x1+x3)/2 */
			  "      4 index 15 index add 0.5 mul\n" /* y13 = (y1+y3)/2 */
			  "      4 index 15 index add 0.5 mul\n" /* r13 = (r1+r3)/2 */
			  "      4 index 15 index add 0.5 mul\n" /* g13 = (g1+g3)/2 */
			  "      4 index 15 index add 0.5 mul\n" /* b13 = (b1+b3)/2 */
			  "      5 copy 5 copy 25 15 roll\n");

  /* at his point, stack = (V3) (V13) (V13) (V13) (V2) (V1) */

  gl2psPrintf("      9 index 30 index add 0.5 mul\n" /* x23 = (x2+x3)/2 */
			  "      9 index 30 index add 0.5 mul\n" /* y23 = (y2+y3)/2 */
			  "      9 index 30 index add 0.5 mul\n" /* r23 = (r2+r3)/2 */
			  "      9 index 30 index add 0.5 mul\n" /* g23 = (g2+g3)/2 */
			  "      9 index 30 index add 0.5 mul\n" /* b23 = (b2+b3)/2 */
			  "      5 copy 5 copy 35 5 roll 25 5 roll 15 5 roll\n");

  /* stack = (V3) (V13) (V23) (V13) (V23) (V13) (V23) (V2) (V1) */

  gl2psPrintf("      4 index 10 index add 0.5 mul\n" /* x12 = (x1+x2)/2 */
			  "      4 index 10 index add 0.5 mul\n" /* y12 = (y1+y2)/2 */
			  "      4 index 10 index add 0.5 mul\n" /* r12 = (r1+r2)/2 */
			  "      4 index 10 index add 0.5 mul\n" /* g12 = (g1+g2)/2 */
			  "      4 index 10 index add 0.5 mul\n" /* b12 = (b1+b2)/2 */
			  "      5 copy 5 copy 40 5 roll 25 5 roll 15 5 roll 25 5 roll\n");

  /* stack = (V3) (V13) (V23) (V13) (V12) (V23) (V13) (V1) (V12) (V23) (V12) (V2) */

  gl2psPrintf("      STnoshfill STnoshfill STnoshfill STnoshfill } BD\n");

  /* Gouraud shaded triangle using recursive subdivision until the difference
	 between corner colors does not exceed the thresholds:
		x3 y3 r3 g3 b3 x2 y2 r2 g2 b2 x1 y1 r1 g1 b1 STnoshfill  */

  gl2psPrintf("/STnoshfill {\n"
			  "      2 index 8 index sub abs rThreshold gt\n" /* |r1-r2|>rth */
			  "      { STsplit }\n"
			  "      { 1 index 7 index sub abs gThreshold gt\n" /* |g1-g2|>gth */
			  "        { STsplit }\n"
			  "        { dup 6 index sub abs bThreshold gt\n" /* |b1-b2|>bth */
			  "          { STsplit }\n"
			  "          { 2 index 13 index sub abs rThreshold gt\n" /* |r1-r3|>rht */
			  "            { STsplit }\n"
			  "            { 1 index 12 index sub abs gThreshold gt\n" /* |g1-g3|>gth */
			  "              { STsplit }\n"
			  "              { dup 11 index sub abs bThreshold gt\n" /* |b1-b3|>bth */
			  "                { STsplit }\n"
			  "                { 7 index 13 index sub abs rThreshold gt\n"); /* |r2-r3|>rht */
  gl2psPrintf("                  { STsplit }\n"
			  "                  { 6 index 12 index sub abs gThreshold gt\n" /* |g2-g3|>gth */
			  "                    { STsplit }\n"
			  "                    { 5 index 11 index sub abs bThreshold gt\n" /* |b2-b3|>bth */
			  "                      { STsplit }\n"
			  "                      { Tm }\n" /* all colors sufficiently similar */
			  "                      ifelse }\n"
			  "                    ifelse }\n"
			  "                  ifelse }\n"
			  "                ifelse }\n"
			  "              ifelse }\n"
			  "            ifelse }\n"
			  "          ifelse }\n"
			  "        ifelse }\n"
			  "      ifelse } BD\n");

  gl2psPrintf("tryPS3shading\n"
			  "{ /shfill where\n"
			  "  { /ST { STshfill } BD }\n"
			  "  { /ST { STnoshfill } BD }\n"
			  "  ifelse }\n"
			  "{ /ST { STnoshfill } BD }\n"
			  "ifelse\n");

  gl2psPrintf("end\n"
			  "%%%%EndProlog\n"
			  "%%%%BeginSetup\n"
			  "/DeviceRGB setcolorspace\n"
			  "gl2psdict begin\n"
			  "%%%%EndSetup\n"
			  "%%%%Page: 1 1\n"
			  "%%%%BeginPageSetup\n");

  if(gl2ps->options & GL2PS_LANDSCAPE){
	gl2psPrintf("%d 0 translate 90 rotate\n",
				(int)gl2ps->viewport[3]);
  }

  gl2psPrintf("%%%%EndPageSetup\n"
			  "mark\n"
			  "gsave\n"
			  "1.0 1.0 scale\n");

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	gl2psPrintf("%g %g %g C\n"
				"newpath %d %d moveto %d %d lineto %d %d lineto %d %d lineto\n"
				"closepath fill\n",
				gl2ps->bgcolor[0], gl2ps->bgcolor[1], gl2ps->bgcolor[2],
				(int)gl2ps->viewport[0], (int)gl2ps->viewport[1], (int)gl2ps->viewport[2],
				(int)gl2ps->viewport[1], (int)gl2ps->viewport[2], (int)gl2ps->viewport[3],
				(int)gl2ps->viewport[0], (int)gl2ps->viewport[3]);
  }
}

static void gl2psPrintPostScriptColor(GL2PSrgba rgba)
{
  if(!gl2psSameColor(gl2ps->lastrgba, rgba)){
	gl2psSetLastColor(rgba);
	gl2psPrintf("%g %g %g C\n", rgba[0], rgba[1], rgba[2]);
  }
}

static void gl2psResetPostScriptColor(void)
{
  gl2ps->lastrgba[0] = gl2ps->lastrgba[1] = gl2ps->lastrgba[2] = -1.;
}

static void gl2psEndPostScriptLine(void)
{
  int i;
  if(gl2ps->lastvertex.rgba[0] >= 0.){
	gl2psPrintf("%g %g LE\n", gl2ps->lastvertex.xyz[0], gl2ps->lastvertex.xyz[1]);
	for(i = 0; i < 3; i++)
	  gl2ps->lastvertex.xyz[i] = -1.;
	for(i = 0; i < 4; i++)
	  gl2ps->lastvertex.rgba[i] = -1.;
  }
}

static void gl2psParseStipplePattern(GLushort pattern, GLint factor,
									 int *nb, int array[10])
{
  int i, n;
  int on[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  int off[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  char tmp[16];

  /* extract the 16 bits from the OpenGL stipple pattern */
  for(n = 15; n >= 0; n--){
	tmp[n] = (char)(pattern & 0x01);
	pattern >>= 1;
  }
  /* compute the on/off pixel sequence */
  n = 0;
  for(i = 0; i < 8; i++){
	while(n < 16 && !tmp[n]){ off[i]++; n++; }
	while(n < 16 && tmp[n]){ on[i]++; n++; }
	if(n >= 15){ i++; break; }
  }

  /* store the on/off array from right to left, starting with off
	 pixels. The PostScript specification allows for at most 11
	 elements in the on/off array, so we limit ourselves to 5 on/off
	 couples (our longest possible array is thus [on4 off4 on3 off3
	 on2 off2 on1 off1 on0 off0]) */
  *nb = 0;
  for(n = i - 1; n >= 0; n--){
	array[(*nb)++] = factor * on[n];
	array[(*nb)++] = factor * off[n];
	if(*nb == 10) break;
  }
}

static int gl2psPrintPostScriptDash(GLushort pattern, GLint factor, const char *str)
{
  int len = 0, i, n, array[10];

  if(pattern == gl2ps->lastpattern && factor == gl2ps->lastfactor)
	return 0;

  gl2ps->lastpattern = pattern;
  gl2ps->lastfactor = factor;

  if(!pattern || !factor){
	/* solid line */
	len += gl2psPrintf("[] 0 %s\n", str);
  }
  else{
	gl2psParseStipplePattern(pattern, factor, &n, array);
	len += gl2psPrintf("[");
	for(i = 0; i < n; i++){
	  if(i) len += gl2psPrintf(" ");
	  len += gl2psPrintf("%d", array[i]);
	}
	len += gl2psPrintf("] 0 %s\n", str);
  }

  return len;
}

static void gl2psPrintPostScriptPrimitive(void *data)
{
  int newline;
  GL2PSprimitive *prim;

  prim = *(GL2PSprimitive**)data;

  if((gl2ps->options & GL2PS_OCCLUSION_CULL) && prim->culled) return;

  /* Every effort is made to draw lines as connected segments (i.e.,
	 using a single PostScript path): this is the only way to get nice
	 line joins and to not restart the stippling for every line
	 segment. So if the primitive to print is not a line we must first
	 finish the current line (if any): */
  if(prim->type != GL2PS_LINE) gl2psEndPostScriptLine();

  switch(prim->type){
  case GL2PS_POINT :
	gl2psPrintPostScriptColor(prim->verts[0].rgba);
	if(gl2ps->options & GL2PS_SQUARE_POINTS) {
	  gl2psPrintf("%g %g %g %g %g %g %g %g R\n",
				  prim->verts[0].xyz[0] - 0.5*prim->width,
				  prim->verts[0].xyz[1] - 0.5*prim->width,
				  prim->verts[0].xyz[0] - 0.5*prim->width,
				  prim->verts[0].xyz[1] + 0.5*prim->width,
				  prim->verts[0].xyz[0] + 0.5*prim->width,
				  prim->verts[0].xyz[1] + 0.5*prim->width,
				  prim->verts[0].xyz[0] + 0.5*prim->width,
				  prim->verts[0].xyz[1] - 0.5*prim->width);
	}
	else {
	  gl2psPrintf("%g %g %g P\n",
				  prim->verts[0].xyz[0], prim->verts[0].xyz[1],
				  0.5 * prim->width);
	}
	break;
  case GL2PS_LINE :
	if(!gl2psSamePosition(gl2ps->lastvertex.xyz, prim->verts[0].xyz) ||
	   !gl2psSameColor(gl2ps->lastrgba, prim->verts[0].rgba) ||
	   gl2ps->lastlinewidth != prim->width ||
	   gl2ps->lastlinecap != prim->linecap ||
	   gl2ps->lastlinejoin != prim->linejoin ||
	   gl2ps->lastpattern != prim->pattern ||
	   gl2ps->lastfactor != prim->factor){
	  /* End the current line if the new segment does not start where
		 the last one ended, or if the color, the width or the
		 stippling have changed (multi-stroking lines with changing
		 colors is necessary until we use /shfill for lines;
		 unfortunately this means that at the moment we can screw up
		 line stippling for smooth-shaded lines) */
	  gl2psEndPostScriptLine();
	  newline = 1;
	}
	else{
	  newline = 0;
	}
	if(gl2ps->lastlinewidth != prim->width){
	  gl2ps->lastlinewidth = prim->width;
	  gl2psPrintf("%g W\n", gl2ps->lastlinewidth);
	}
	if(gl2ps->lastlinecap != prim->linecap){
	  gl2ps->lastlinecap = prim->linecap;
	  gl2psPrintf("%d LC\n", gl2ps->lastlinecap);
	}
	if(gl2ps->lastlinejoin != prim->linejoin){
	  gl2ps->lastlinejoin = prim->linejoin;
	  gl2psPrintf("%d LJ\n", gl2ps->lastlinejoin);
	}
	gl2psPrintPostScriptDash(prim->pattern, prim->factor, "setdash");
	gl2psPrintPostScriptColor(prim->verts[0].rgba);
	gl2psPrintf("%g %g %s\n", prim->verts[0].xyz[0], prim->verts[0].xyz[1],
				newline ? "LS" : "L");
	gl2ps->lastvertex = prim->verts[1];
	break;
  case GL2PS_TRIANGLE :
	if(!gl2psVertsSameColor(prim)){
	  gl2psResetPostScriptColor();
	  gl2psPrintf("%g %g %g %g %g %g %g %g %g %g %g %g %g %g %g ST\n",
				  prim->verts[2].xyz[0], prim->verts[2].xyz[1],
				  prim->verts[2].rgba[0], prim->verts[2].rgba[1],
				  prim->verts[2].rgba[2], prim->verts[1].xyz[0],
				  prim->verts[1].xyz[1], prim->verts[1].rgba[0],
				  prim->verts[1].rgba[1], prim->verts[1].rgba[2],
				  prim->verts[0].xyz[0], prim->verts[0].xyz[1],
				  prim->verts[0].rgba[0], prim->verts[0].rgba[1],
				  prim->verts[0].rgba[2]);
	}
	else{
	  gl2psPrintPostScriptColor(prim->verts[0].rgba);
	  gl2psPrintf("%g %g %g %g %g %g T\n",
				  prim->verts[2].xyz[0], prim->verts[2].xyz[1],
				  prim->verts[1].xyz[0], prim->verts[1].xyz[1],
				  prim->verts[0].xyz[0], prim->verts[0].xyz[1]);
	}
	break;
  case GL2PS_QUADRANGLE :
	gl2psMsg(GL2PS_WARNING, "There should not be any quad left to print");
	break;
  case GL2PS_PIXMAP :
	gl2psPrintPostScriptPixmap(prim->verts[0].xyz[0], prim->verts[0].xyz[1],
							   prim->data.image);
	break;
  case GL2PS_IMAGEMAP :
	if(prim->data.image->type != GL2PS_IMAGEMAP_WRITTEN){
	  gl2psPrintPostScriptColor(prim->verts[0].rgba);
	  gl2psPrintPostScriptImagemap(prim->data.image->pixels[0],
								   prim->data.image->pixels[1],
								   prim->data.image->width, prim->data.image->height,
								   (const unsigned char*)(&(prim->data.image->pixels[2])));
	  prim->data.image->type = GL2PS_IMAGEMAP_WRITTEN;
	}
	break;
  case GL2PS_TEXT :
	gl2psPrintPostScriptColor(prim->verts[0].rgba);
	gl2psPrintf("(%s) ", prim->data.text->str);
	if(prim->data.text->angle)
	  gl2psPrintf("%g ", prim->data.text->angle);
	gl2psPrintf("%g %g %d /%s ",
				prim->verts[0].xyz[0], prim->verts[0].xyz[1],
				prim->data.text->fontsize, prim->data.text->fontname);
	switch(prim->data.text->alignment){
	case GL2PS_TEXT_C:
	  gl2psPrintf(prim->data.text->angle ? "SCCR\n" : "SCC\n");
	  break;
	case GL2PS_TEXT_CL:
	  gl2psPrintf(prim->data.text->angle ? "SCLR\n" : "SCL\n");
	  break;
	case GL2PS_TEXT_CR:
	  gl2psPrintf(prim->data.text->angle ? "SCRR\n" : "SCR\n");
	  break;
	case GL2PS_TEXT_B:
	  gl2psPrintf(prim->data.text->angle ? "SBCR\n" : "SBC\n");
	  break;
	case GL2PS_TEXT_BR:
	  gl2psPrintf(prim->data.text->angle ? "SBRR\n" : "SBR\n");
	  break;
	case GL2PS_TEXT_T:
	  gl2psPrintf(prim->data.text->angle ? "STCR\n" : "STC\n");
	  break;
	case GL2PS_TEXT_TL:
	  gl2psPrintf(prim->data.text->angle ? "STLR\n" : "STL\n");
	  break;
	case GL2PS_TEXT_TR:
	  gl2psPrintf(prim->data.text->angle ? "STRR\n" : "STR\n");
	  break;
	case GL2PS_TEXT_BL:
	default:
	  gl2psPrintf(prim->data.text->angle ? "SR\n" : "S\n");
	  break;
	}
	break;
  case GL2PS_SPECIAL :
	/* alignment contains the format for which the special output text
	   is intended */
	if(prim->data.text->alignment == GL2PS_PS ||
	   prim->data.text->alignment == GL2PS_EPS)
	  gl2psPrintf("%s\n", prim->data.text->str);
	break;
  default :
	break;
  }
}

static void gl2psPrintPostScriptFooter(void)
{
  gl2psPrintf("grestore\n"
			  "showpage\n"
			  "cleartomark\n"
			  "%%%%PageTrailer\n"
			  "%%%%Trailer\n"
			  "end\n"
			  "%%%%EOF\n");

  gl2psPrintGzipFooter();
}

static void gl2psPrintPostScriptBeginViewport(GLint viewport[4])
{
  GLint idx;
  GLfloat rgba[4];
  int x = viewport[0], y = viewport[1], w = viewport[2], h = viewport[3];

  glRenderMode(GL_FEEDBACK);

  if(gl2ps->header){
	gl2psPrintPostScriptHeader();
	gl2ps->header = GL_FALSE;
  }

  gl2psResetPostScriptColor();
  gl2psResetLineProperties();

  gl2psPrintf("gsave\n"
			  "1.0 1.0 scale\n");

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	if(gl2ps->colormode == GL_RGBA || gl2ps->colorsize == 0){
	  glGetFloatv(GL_COLOR_CLEAR_VALUE, rgba);
	}
	else{
	  glGetIntegerv(GL_INDEX_CLEAR_VALUE, &idx);
	  rgba[0] = gl2ps->colormap[idx][0];
	  rgba[1] = gl2ps->colormap[idx][1];
	  rgba[2] = gl2ps->colormap[idx][2];
	  rgba[3] = 1.0F;
	}
	gl2psPrintf("%g %g %g C\n"
				"newpath %d %d moveto %d %d lineto %d %d lineto %d %d lineto\n"
				"closepath fill\n",
				rgba[0], rgba[1], rgba[2],
				x, y, x+w, y, x+w, y+h, x, y+h);
  }

  gl2psPrintf("newpath %d %d moveto %d %d lineto %d %d lineto %d %d lineto\n"
			  "closepath clip\n",
			  x, y, x+w, y, x+w, y+h, x, y+h);

}

static GLint gl2psPrintPostScriptEndViewport(void)
{
  GLint res;

  res = gl2psPrintPrimitives();
  gl2psPrintf("grestore\n");
  return res;
}

static void gl2psPrintPostScriptFinalPrimitive(void)
{
  /* End any remaining line, if any */
  gl2psEndPostScriptLine();
}

/* definition of the PostScript and Encapsulated PostScript backends */

static GL2PSbackend gl2psPS = {
  gl2psPrintPostScriptHeader,
  gl2psPrintPostScriptFooter,
  gl2psPrintPostScriptBeginViewport,
  gl2psPrintPostScriptEndViewport,
  gl2psPrintPostScriptPrimitive,
  gl2psPrintPostScriptFinalPrimitive,
  "ps",
  "Postscript"
};

static GL2PSbackend gl2psEPS = {
  gl2psPrintPostScriptHeader,
  gl2psPrintPostScriptFooter,
  gl2psPrintPostScriptBeginViewport,
  gl2psPrintPostScriptEndViewport,
  gl2psPrintPostScriptPrimitive,
  gl2psPrintPostScriptFinalPrimitive,
  "eps",
  "Encapsulated Postscript"
};

/*********************************************************************
 *
 * LaTeX routines
 *
 *********************************************************************/

static void gl2psPrintTeXHeader(void)
{
  char name[256];
  time_t now;
  int i;
  GLfloat s;

  if(gl2ps->filename && strlen(gl2ps->filename) < 256){
	for(i = (int)strlen(gl2ps->filename) - 1; i >= 0; i--){
	  if(gl2ps->filename[i] == '.'){
		strncpy(name, gl2ps->filename, i);
		name[i] = '\0';
		break;
	  }
	}
	if(i <= 0) strcpy(name, gl2ps->filename);
  }
  else{
	strcpy(name, "untitled");
  }

  time(&now);

  fprintf(gl2ps->stream,
		  "%% Title: %s\n"
		  "%% Creator: GL2PS %d.%d.%d%s, %s\n"
		  "%% For: %s\n"
		  "%% CreationDate: %s",
		  gl2ps->title, GL2PS_MAJOR_VERSION, GL2PS_MINOR_VERSION,
		  GL2PS_PATCH_VERSION, GL2PS_EXTRA_VERSION, GL2PS_COPYRIGHT,
		  gl2ps->producer, ctime(&now));

  s = gl2ps->tex_scaling;
  if(s <= 0.) s = 1.;
  fprintf(gl2ps->stream,
		  "\\setlength{\\unitlength}{%gpt}\n"
		  "\\begin{picture}(0,0)\n"
		  "\\includegraphics[scale=%g]{%s}\n"
		  "\\end{picture}%%\n"
		  "%s\\begin{picture}(%d,%d)(0,0)\n",
		  s, s, name,
		  (gl2ps->options & GL2PS_LANDSCAPE) ? "\\rotatebox{90}{" : "",
		  (int)(gl2ps->viewport[2]), (int)(gl2ps->viewport[3]));
}

static void gl2psPrintTeXPrimitive(void *data)
{
  GL2PSprimitive *prim;

  prim = *(GL2PSprimitive**)data;

  switch(prim->type){
  case GL2PS_TEXT :
	if(!(gl2ps->options & GL2PS_NO_TEX_FONTSIZE))
	  fprintf(gl2ps->stream, "\\fontsize{%d}{0}\\selectfont",
			  prim->data.text->fontsize);
	fprintf(gl2ps->stream, "\\put(%g,%g)",
			prim->verts[0].xyz[0],
			prim->verts[0].xyz[1]);
	if(prim->data.text->angle)
	  fprintf(gl2ps->stream, "{\\rotatebox{%g}", prim->data.text->angle);
	fprintf(gl2ps->stream, "{\\makebox(0,0)");
	switch(prim->data.text->alignment){
	case GL2PS_TEXT_C:
	  fprintf(gl2ps->stream, "{");
	  break;
	case GL2PS_TEXT_CL:
	  fprintf(gl2ps->stream, "[l]{");
	  break;
	case GL2PS_TEXT_CR:
	  fprintf(gl2ps->stream, "[r]{");
	  break;
	case GL2PS_TEXT_B:
	  fprintf(gl2ps->stream, "[b]{");
	  break;
	case GL2PS_TEXT_BR:
	  fprintf(gl2ps->stream, "[br]{");
	  break;
	case GL2PS_TEXT_T:
	  fprintf(gl2ps->stream, "[t]{");
	  break;
	case GL2PS_TEXT_TL:
	  fprintf(gl2ps->stream, "[tl]{");
	  break;
	case GL2PS_TEXT_TR:
	  fprintf(gl2ps->stream, "[tr]{");
	  break;
	case GL2PS_TEXT_BL:
	default:
	  fprintf(gl2ps->stream, "[bl]{");
	  break;
	}
	fprintf(gl2ps->stream, "\\textcolor[rgb]{%g,%g,%g}{{%s}}",
			prim->verts[0].rgba[0], prim->verts[0].rgba[1], prim->verts[0].rgba[2],
			prim->data.text->str);
	if(prim->data.text->angle)
	  fprintf(gl2ps->stream, "}");
	fprintf(gl2ps->stream, "}}\n");
	break;
  case GL2PS_SPECIAL :
	/* alignment contains the format for which the special output text
	   is intended */
	if (prim->data.text->alignment == GL2PS_TEX)
	  fprintf(gl2ps->stream, "%s\n", prim->data.text->str);
	break;
  default :
	break;
  }
}

static void gl2psPrintTeXFooter(void)
{
  fprintf(gl2ps->stream, "\\end{picture}%s\n",
		  (gl2ps->options & GL2PS_LANDSCAPE) ? "}" : "");
}

static void gl2psPrintTeXBeginViewport(GLint viewport[4])
{
  (void) viewport;  /* not used */
  glRenderMode(GL_FEEDBACK);

  gl2psResetLineProperties();

  if(gl2ps->header){
	gl2psPrintTeXHeader();
	gl2ps->header = GL_FALSE;
  }
}

static GLint gl2psPrintTeXEndViewport(void)
{
  return gl2psPrintPrimitives();
}

static void gl2psPrintTeXFinalPrimitive(void)
{
}

/* definition of the LaTeX backend */

static GL2PSbackend gl2psTEX = {
  gl2psPrintTeXHeader,
  gl2psPrintTeXFooter,
  gl2psPrintTeXBeginViewport,
  gl2psPrintTeXEndViewport,
  gl2psPrintTeXPrimitive,
  gl2psPrintTeXFinalPrimitive,
  "tex",
  "LaTeX text"
};

/*********************************************************************
 *
 * PDF routines
 *
 *********************************************************************/

static int gl2psPrintPDFCompressorType(void)
{
#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	return fprintf(gl2ps->stream, "/Filter [/FlateDecode]\n");
  }
#endif
  return 0;
}

static int gl2psPrintPDFStrokeColor(GL2PSrgba rgba)
{
  int i, offs = 0;

  gl2psSetLastColor(rgba);
  for(i = 0; i < 3; ++i){
	if(GL2PS_ZERO(rgba[i]))
	  offs += gl2psPrintf("%.0f ", 0.);
	else if(rgba[i] < 1e-4 || rgba[i] > 1e6) /* avoid %e formatting */
	  offs += gl2psPrintf("%f ", rgba[i]);
	else
	  offs += gl2psPrintf("%g ", rgba[i]);
  }
  offs += gl2psPrintf("RG\n");
  return offs;
}

static int gl2psPrintPDFFillColor(GL2PSrgba rgba)
{
  int i, offs = 0;

  for(i = 0; i < 3; ++i){
	if(GL2PS_ZERO(rgba[i]))
	  offs += gl2psPrintf("%.0f ", 0.);
	else if(rgba[i] < 1e-4 || rgba[i] > 1e6) /* avoid %e formatting */
	  offs += gl2psPrintf("%f ", rgba[i]);
	else
	  offs += gl2psPrintf("%g ", rgba[i]);
  }
  offs += gl2psPrintf("rg\n");
  return offs;
}

static int gl2psPrintPDFLineWidth(GLfloat lw)
{
  if(GL2PS_ZERO(lw))
	return gl2psPrintf("%.0f w\n", 0.);
  else if(lw < 1e-4 || lw > 1e6) /* avoid %e formatting */
	return gl2psPrintf("%f w\n", lw);
  else
	return gl2psPrintf("%g w\n", lw);
}

static int gl2psPrintPDFLineCap(GLint lc)
{
  if(gl2ps->lastlinecap == lc)
	return 0;
  else
	return gl2psPrintf("%d J\n", lc);
}

static int gl2psPrintPDFLineJoin(GLint lj)
{
  if(gl2ps->lastlinejoin == lj)
	return 0;
  else
	return gl2psPrintf("%d j\n", lj);
}

static void gl2psPutPDFText(GL2PSstring *text, int cnt, GLfloat x, GLfloat y)
{
  GLfloat rad, crad, srad;

  if(text->angle == 0.0F){
	gl2ps->streamlength += gl2psPrintf
	  ("BT\n"
	   "/F%d %d Tf\n"
	   "%f %f Td\n"
	   "(%s) Tj\n"
	   "ET\n",
	   cnt, text->fontsize, x, y, text->str);
  }
  else{
	rad = (GLfloat)(3.141593F * text->angle / 180.0F);
	srad = (GLfloat)sin(rad);
	crad = (GLfloat)cos(rad);
	gl2ps->streamlength += gl2psPrintf
	  ("BT\n"
	   "/F%d %d Tf\n"
	   "%f %f %f %f %f %f Tm\n"
	   "(%s) Tj\n"
	   "ET\n",
	   cnt, text->fontsize, crad, srad, -srad, crad, x, y, text->str);
  }
}

/*
  This is used for producing aligned text in PDF. (x, y) is the anchor for the
  aligned text, (xbl, ybl) is the bottom left corner. Rotation happens
  around (x, y).*/
static void gl2psPutPDFTextBL(GL2PSstring *text, int cnt, GLfloat x, GLfloat y,
							  GLfloat xbl, GLfloat ybl)
{
  if(text->angle == 0.0F){
	gl2ps->streamlength += gl2psPrintf
	  ("BT\n"
	   "/F%d %d Tf\n"
	   "%f %f Td\n"
	   "(%s) Tj\n"
	   "ET\n",
	   cnt, text->fontsize, xbl, ybl, text->str);
  }
  else{
	GLfloat a, ca, sa;
	GLfloat pi = 3.141593F;
	GLfloat i = atan2(y - ybl, x - xbl);
	GLfloat r = sqrt((y - ybl) * (y - ybl) + (x - xbl) * (x - xbl));

	a = (GLfloat)(pi * text->angle / 180.0F);
	sa = (GLfloat)sin(a);
	ca = (GLfloat)cos(a);
	gl2ps->streamlength += gl2psPrintf
	  ("BT\n"
	   "/F%d %d Tf\n"
	   "%f %f %f %f %f %f Tm\n"
	   "(%s) Tj\n"
	   "ET\n",
	   cnt, text->fontsize,
	   ca, sa, -sa, ca,
	   xbl + r * (cos(i) - cos(i + a)), ybl + r * (sin(i) - sin(i+a)), text->str);
  }
}

static void gl2psPutPDFSpecial(int prim, int sec, GL2PSstring *text)
{
  gl2ps->streamlength += gl2psPrintf("/GS%d%d gs\n", prim, sec);
  gl2ps->streamlength += gl2psPrintf("%s\n", text->str);
}

static void gl2psPutPDFImage(GL2PSimage *image, int cnt, GLfloat x, GLfloat y)
{
  gl2ps->streamlength += gl2psPrintf
	("q\n"
	 "%d 0 0 %d %f %f cm\n"
	 "/Im%d Do\n"
	 "Q\n",
	 (int)(image->zoom_x * image->width), (int)(image->zoom_y * image->height),
	 x, y, cnt);
}

static void gl2psPDFstacksInit(void)
{
  gl2ps->objects_stack = 7 /* FIXED_XREF_ENTRIES */ + 1;
  gl2ps->extgs_stack = 0;
  gl2ps->font_stack = 0;
  gl2ps->im_stack = 0;
  gl2ps->trgroupobjects_stack = 0;
  gl2ps->shader_stack = 0;
  gl2ps->mshader_stack = 0;
}

static void gl2psPDFgroupObjectInit(GL2PSpdfgroup *gro)
{
  if(!gro)
	return;

  gro->ptrlist = NULL;
  gro->fontno = gro->gsno = gro->imno = gro->maskshno = gro->shno
	= gro->trgroupno = gro->fontobjno = gro->imobjno = gro->shobjno
	= gro->maskshobjno = gro->gsobjno = gro->trgroupobjno = -1;
}

/* Build up group objects and assign name and object numbers */

static void gl2psPDFgroupListInit(void)
{
  int i;
  GL2PSprimitive *p = NULL;
  GL2PSpdfgroup gro;
  int lasttype = GL2PS_NO_TYPE;
  GL2PSrgba lastrgba = {-1.0F, -1.0F, -1.0F, -1.0F};
  GLushort lastpattern = 0;
  GLint lastfactor = 0;
  GLfloat lastwidth = 1;
  GLint lastlinecap = 0;
  GLint lastlinejoin = 0;
  GL2PStriangle lastt, tmpt;
  int lastTriangleWasNotSimpleWithSameColor = 0;

  if(!gl2ps->pdfprimlist)
	return;

  gl2ps->pdfgrouplist = gl2psListCreate(500, 500, sizeof(GL2PSpdfgroup));
  gl2psInitTriangle(&lastt);

  for(i = 0; i < gl2psListNbr(gl2ps->pdfprimlist); ++i){
	p = *(GL2PSprimitive**)gl2psListPointer(gl2ps->pdfprimlist, i);
	switch(p->type){
	case GL2PS_PIXMAP:
	  gl2psPDFgroupObjectInit(&gro);
	  gro.ptrlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
	  gro.imno = gl2ps->im_stack++;
	  gl2psListAdd(gro.ptrlist, &p);
	  gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  break;
	case GL2PS_TEXT:
	  gl2psPDFgroupObjectInit(&gro);
	  gro.ptrlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
	  gro.fontno = gl2ps->font_stack++;
	  gl2psListAdd(gro.ptrlist, &p);
	  gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  break;
	case GL2PS_LINE:
	  if(lasttype != p->type || lastwidth != p->width ||
		 lastlinecap != p->linecap || lastlinejoin != p->linejoin ||
		 lastpattern != p->pattern || lastfactor != p->factor ||
		 !gl2psSameColor(p->verts[0].rgba, lastrgba)){
		gl2psPDFgroupObjectInit(&gro);
		gro.ptrlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
		gl2psListAdd(gro.ptrlist, &p);
		gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  }
	  else{
		gl2psListAdd(gro.ptrlist, &p);
	  }
	  lastpattern = p->pattern;
	  lastfactor = p->factor;
	  lastwidth = p->width;
	  lastlinecap = p->linecap;
	  lastlinejoin = p->linejoin;
	  lastrgba[0] = p->verts[0].rgba[0];
	  lastrgba[1] = p->verts[0].rgba[1];
	  lastrgba[2] = p->verts[0].rgba[2];
	  break;
	case GL2PS_POINT:
	  if(lasttype != p->type || lastwidth != p->width ||
		 !gl2psSameColor(p->verts[0].rgba, lastrgba)){
		gl2psPDFgroupObjectInit(&gro);
		gro.ptrlist = gl2psListCreate(1,2,sizeof(GL2PSprimitive*));
		gl2psListAdd(gro.ptrlist, &p);
		gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  }
	  else{
		gl2psListAdd(gro.ptrlist, &p);
	  }
	  lastwidth = p->width;
	  lastrgba[0] = p->verts[0].rgba[0];
	  lastrgba[1] = p->verts[0].rgba[1];
	  lastrgba[2] = p->verts[0].rgba[2];
	  break;
	case GL2PS_TRIANGLE:
	  gl2psFillTriangleFromPrimitive(&tmpt, p, GL_TRUE);
	  lastTriangleWasNotSimpleWithSameColor =
		!(tmpt.prop & T_CONST_COLOR && tmpt.prop & T_ALPHA_1) ||
		!gl2psSameColor(tmpt.vertex[0].rgba, lastt.vertex[0].rgba);
	  if(lasttype == p->type && tmpt.prop == lastt.prop &&
		 lastTriangleWasNotSimpleWithSameColor){
		/* TODO Check here for last alpha */
		gl2psListAdd(gro.ptrlist, &p);
	  }
	  else{
		gl2psPDFgroupObjectInit(&gro);
		gro.ptrlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
		gl2psListAdd(gro.ptrlist, &p);
		gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  }
	  lastt = tmpt;
	  break;
	case GL2PS_SPECIAL:
	  gl2psPDFgroupObjectInit(&gro);
	  gro.ptrlist = gl2psListCreate(1, 2, sizeof(GL2PSprimitive*));
	  gl2psListAdd(gro.ptrlist, &p);
	  gl2psListAdd(gl2ps->pdfgrouplist, &gro);
	  break;
	default:
	  break;
	}
	lasttype = p->type;
  }
}

static void gl2psSortOutTrianglePDFgroup(GL2PSpdfgroup *gro)
{
  GL2PStriangle t;
  GL2PSprimitive *prim = NULL;

  if(!gro)
	return;

  if(!gl2psListNbr(gro->ptrlist))
	return;

  prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, 0);

  if(prim->type != GL2PS_TRIANGLE)
	return;

  gl2psFillTriangleFromPrimitive(&t, prim, GL_TRUE);

  if(t.prop & T_CONST_COLOR && t.prop & T_ALPHA_LESS_1){
	gro->gsno = gl2ps->extgs_stack++;
	gro->gsobjno = gl2ps->objects_stack ++;
  }
  else if(t.prop & T_CONST_COLOR && t.prop & T_VAR_ALPHA){
	gro->gsno = gl2ps->extgs_stack++;
	gro->gsobjno = gl2ps->objects_stack++;
	gro->trgroupno = gl2ps->trgroupobjects_stack++;
	gro->trgroupobjno = gl2ps->objects_stack++;
	gro->maskshno = gl2ps->mshader_stack++;
	gro->maskshobjno = gl2ps->objects_stack++;
  }
  else if(t.prop & T_VAR_COLOR && t.prop & T_ALPHA_1){
	gro->shno = gl2ps->shader_stack++;
	gro->shobjno = gl2ps->objects_stack++;
  }
  else if(t.prop & T_VAR_COLOR && t.prop & T_ALPHA_LESS_1){
	gro->gsno = gl2ps->extgs_stack++;
	gro->gsobjno = gl2ps->objects_stack++;
	gro->shno = gl2ps->shader_stack++;
	gro->shobjno = gl2ps->objects_stack++;
  }
  else if(t.prop & T_VAR_COLOR && t.prop & T_VAR_ALPHA){
	gro->gsno = gl2ps->extgs_stack++;
	gro->gsobjno = gl2ps->objects_stack++;
	gro->shno = gl2ps->shader_stack++;
	gro->shobjno = gl2ps->objects_stack++;
	gro->trgroupno = gl2ps->trgroupobjects_stack++;
	gro->trgroupobjno = gl2ps->objects_stack++;
	gro->maskshno = gl2ps->mshader_stack++;
	gro->maskshobjno = gl2ps->objects_stack++;
  }
}

/* Main stream data */

static void gl2psPDFgroupListWriteMainStream(void)
{
  int i, j, lastel, count;
  GL2PSprimitive *prim = NULL, *prev = NULL;
  GL2PSpdfgroup *gro;
  GL2PStriangle t;

  if(!gl2ps->pdfgrouplist)
	return;

  count = gl2psListNbr(gl2ps->pdfgrouplist);

  for(i = 0; i < count; ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);

	lastel = gl2psListNbr(gro->ptrlist) - 1;
	if(lastel < 0)
	  continue;

	prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, 0);

	switch(prim->type){
	case GL2PS_POINT:
	  gl2ps->streamlength += gl2psPrintf("1 J\n");
	  gl2ps->streamlength += gl2psPrintPDFLineWidth(prim->width);
	  gl2ps->streamlength += gl2psPrintPDFStrokeColor(prim->verts[0].rgba);
	  for(j = 0; j <= lastel; ++j){
		prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		if(gl2ps->options & GL2PS_SQUARE_POINTS)
		  gl2ps->streamlength +=
			gl2psPrintf("%f %f 1 1 re\n", prim->verts[0].xyz[0],
						prim->verts[0].xyz[1]);
		else
		  gl2ps->streamlength +=
			gl2psPrintf("%f %f m %f %f l\n", prim->verts[0].xyz[0],
						prim->verts[0].xyz[1], prim->verts[0].xyz[0],
						prim->verts[0].xyz[1]);
	  }
	  gl2ps->streamlength += gl2psPrintf("S\n");
	  gl2ps->streamlength += gl2psPrintf("0 J\n");
	  break;
	case GL2PS_LINE:
	  /* We try to use as few paths as possible to draw lines, in
		 order to get nice stippling even when the individual segments
		 are smaller than the stipple */
	  gl2ps->streamlength += gl2psPrintPDFLineWidth(prim->width);
	  gl2ps->streamlength += gl2psPrintPDFLineCap(prim->linecap);
	  gl2ps->streamlength += gl2psPrintPDFLineJoin(prim->linejoin);
	  gl2ps->streamlength += gl2psPrintPDFStrokeColor(prim->verts[0].rgba);
	  gl2ps->streamlength += gl2psPrintPostScriptDash(prim->pattern, prim->factor, "d");
	  /* start new path */
	  gl2ps->streamlength +=
		gl2psPrintf("%f %f m\n",
					prim->verts[0].xyz[0], prim->verts[0].xyz[1]);

	  for(j = 1; j <= lastel; ++j){
		prev = prim;
		prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		if(!gl2psSamePosition(prim->verts[0].xyz, prev->verts[1].xyz)){
		  /* the starting point of the new segment does not match the
			 end point of the previous line, so we end the current
			 path and start a new one */
		  gl2ps->streamlength +=
			gl2psPrintf("%f %f l\n",
						prev->verts[1].xyz[0], prev->verts[1].xyz[1]);
		  gl2ps->streamlength +=
			gl2psPrintf("%f %f m\n",
						prim->verts[0].xyz[0], prim->verts[0].xyz[1]);
		}
		else{
		  /* the two segements are connected, so we just append to the
			 current path */
		  gl2ps->streamlength +=
			gl2psPrintf("%f %f l\n",
						prim->verts[0].xyz[0], prim->verts[0].xyz[1]);
		}
	  }
	  /* end last path */
	  gl2ps->streamlength +=
		gl2psPrintf("%f %f l\n",
					prim->verts[1].xyz[0], prim->verts[1].xyz[1]);
	  gl2ps->streamlength += gl2psPrintf("S\n");
	  break;
	case GL2PS_TRIANGLE:
	  gl2psFillTriangleFromPrimitive(&t, prim, GL_TRUE);
	  gl2psSortOutTrianglePDFgroup(gro);

	  /* No alpha and const color: Simple PDF draw orders  */
	  if(t.prop & T_CONST_COLOR && t.prop & T_ALPHA_1){
		gl2ps->streamlength += gl2psPrintPDFFillColor(t.vertex[0].rgba);
		for(j = 0; j <= lastel; ++j){
		  prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		  gl2psFillTriangleFromPrimitive(&t, prim, GL_FALSE);
		  gl2ps->streamlength
			+= gl2psPrintf("%f %f m\n"
						   "%f %f l\n"
						   "%f %f l\n"
						   "h f\n",
						   t.vertex[0].xyz[0], t.vertex[0].xyz[1],
						   t.vertex[1].xyz[0], t.vertex[1].xyz[1],
						   t.vertex[2].xyz[0], t.vertex[2].xyz[1]);
		}
	  }
	  /* Const alpha < 1 and const color: Simple PDF draw orders
		 and an extra extended Graphics State for the alpha const */
	  else if(t.prop & T_CONST_COLOR && t.prop & T_ALPHA_LESS_1){
		gl2ps->streamlength += gl2psPrintf("q\n"
										   "/GS%d gs\n",
										   gro->gsno);
		gl2ps->streamlength += gl2psPrintPDFFillColor(prim->verts[0].rgba);
		for(j = 0; j <= lastel; ++j){
		  prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		  gl2psFillTriangleFromPrimitive(&t, prim, GL_FALSE);
		  gl2ps->streamlength
			+= gl2psPrintf("%f %f m\n"
						   "%f %f l\n"
						   "%f %f l\n"
						   "h f\n",
						   t.vertex[0].xyz[0], t.vertex[0].xyz[1],
						   t.vertex[1].xyz[0], t.vertex[1].xyz[1],
						   t.vertex[2].xyz[0], t.vertex[2].xyz[1]);
		}
		gl2ps->streamlength += gl2psPrintf("Q\n");
	  }
	  /* Variable alpha and const color: Simple PDF draw orders
		 and an extra extended Graphics State + Xobject + Shader
		 object for the alpha mask */
	  else if(t.prop & T_CONST_COLOR && t.prop & T_VAR_ALPHA){
		gl2ps->streamlength += gl2psPrintf("q\n"
										   "/GS%d gs\n"
										   "/TrG%d Do\n",
										   gro->gsno, gro->trgroupno);
		gl2ps->streamlength += gl2psPrintPDFFillColor(prim->verts[0].rgba);
		for(j = 0; j <= lastel; ++j){
		  prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		  gl2psFillTriangleFromPrimitive(&t, prim, GL_FALSE);
		  gl2ps->streamlength
			+= gl2psPrintf("%f %f m\n"
						   "%f %f l\n"
						   "%f %f l\n"
						   "h f\n",
						   t.vertex[0].xyz[0], t.vertex[0].xyz[1],
						   t.vertex[1].xyz[0], t.vertex[1].xyz[1],
						   t.vertex[2].xyz[0], t.vertex[2].xyz[1]);
		}
		gl2ps->streamlength += gl2psPrintf("Q\n");
	  }
	  /* Variable color and no alpha: Shader Object for the colored
		 triangle(s) */
	  else if(t.prop & T_VAR_COLOR && t.prop & T_ALPHA_1){
		gl2ps->streamlength += gl2psPrintf("/Sh%d sh\n", gro->shno);
	  }
	  /* Variable color and const alpha < 1: Shader Object for the
		 colored triangle(s) and an extra extended Graphics State
		 for the alpha const */
	  else if(t.prop & T_VAR_COLOR && t.prop & T_ALPHA_LESS_1){
		gl2ps->streamlength += gl2psPrintf("q\n"
										   "/GS%d gs\n"
										   "/Sh%d sh\n"
										   "Q\n",
										   gro->gsno, gro->shno);
	  }
	  /* Variable alpha and color: Shader Object for the colored
		 triangle(s) and an extra extended Graphics State
		 + Xobject + Shader object for the alpha mask */
	  else if(t.prop & T_VAR_COLOR && t.prop & T_VAR_ALPHA){
		gl2ps->streamlength += gl2psPrintf("q\n"
										   "/GS%d gs\n"
										   "/TrG%d Do\n"
										   "/Sh%d sh\n"
										   "Q\n",
										   gro->gsno, gro->trgroupno, gro->shno);
	  }
	  break;
	case GL2PS_PIXMAP:
	  for(j = 0; j <= lastel; ++j){
		prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		gl2psPutPDFImage(prim->data.image, gro->imno, prim->verts[0].xyz[0],
						 prim->verts[0].xyz[1]);
	  }
	  break;
	case GL2PS_TEXT:
	  for(j = 0; j <= lastel; ++j){
		prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		gl2ps->streamlength += gl2psPrintPDFFillColor(prim->verts[0].rgba);
		if (prim->numverts == 2) {
		  gl2psPutPDFTextBL(prim->data.text, gro->fontno, prim->verts[0].xyz[0],
							prim->verts[0].xyz[1],
							prim->verts[1].xyz[0],
							prim->verts[1].xyz[1]);
		}
		else {
		  gl2psPutPDFText(prim->data.text, gro->fontno, prim->verts[0].xyz[0],
						  prim->verts[0].xyz[1]);
		}
	  }
	  break;
	case GL2PS_SPECIAL:
	  lastel = gl2psListNbr(gro->ptrlist) - 1;
	  if(lastel < 0)
		continue;

	  for(j = 0; j <= lastel; ++j){
		prim = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		gl2psPutPDFSpecial(i, j, prim->data.text);
	  }
	default:
	  break;
	}
  }
}

/* Graphics State names */

static int gl2psPDFgroupListWriteGStateResources(void)
{
  GL2PSpdfgroup *gro;
  int offs = 0;
  int i;

  offs += fprintf(gl2ps->stream,
				  "/ExtGState\n"
				  "<<\n"
				  "/GSa 7 0 R\n");
  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);
	if(gro->gsno >= 0)
	  offs += fprintf(gl2ps->stream, "/GS%d %d 0 R\n", gro->gsno, gro->gsobjno);
  }
  offs += fprintf(gl2ps->stream, ">>\n");
  return offs;
}

/* Main Shader names */

static int gl2psPDFgroupListWriteShaderResources(void)
{
  GL2PSpdfgroup *gro;
  int offs = 0;
  int i;

  offs += fprintf(gl2ps->stream,
				  "/Shading\n"
				  "<<\n");
  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);
	if(gro->shno >= 0)
	  offs += fprintf(gl2ps->stream, "/Sh%d %d 0 R\n", gro->shno, gro->shobjno);
	if(gro->maskshno >= 0)
	  offs += fprintf(gl2ps->stream, "/TrSh%d %d 0 R\n", gro->maskshno, gro->maskshobjno);
  }
  offs += fprintf(gl2ps->stream,">>\n");
  return offs;
}

/* Images & Mask Shader XObject names */
static int gl2psPDFgroupListWriteXObjectResources(void)
{
  int i;
  GL2PSprimitive *p = NULL;
  GL2PSpdfgroup *gro;
  int offs = 0;

  offs += fprintf(gl2ps->stream,
				  "/XObject\n"
				  "<<\n");

  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);
	if(!gl2psListNbr(gro->ptrlist))
	  continue;
	p = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, 0);
	switch(p->type){
	case GL2PS_PIXMAP:
	  gro->imobjno = gl2ps->objects_stack++;
	  if(GL_RGBA == p->data.image->format)  /* reserve one object for image mask */
		gl2ps->objects_stack++;
	  offs += fprintf(gl2ps->stream, "/Im%d %d 0 R\n", gro->imno, gro->imobjno);
	case GL2PS_TRIANGLE:
	  if(gro->trgroupno >=0)
		offs += fprintf(gl2ps->stream, "/TrG%d %d 0 R\n", gro->trgroupno, gro->trgroupobjno);
	  break;
	default:
	  break;
	}
  }
  offs += fprintf(gl2ps->stream,">>\n");
  return offs;
}

/* Font names */

static int gl2psPDFgroupListWriteFontResources(void)
{
  int i;
  GL2PSpdfgroup *gro;
  int offs = 0;

  offs += fprintf(gl2ps->stream, "/Font\n<<\n");

  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);
	if(gro->fontno < 0)
	  continue;
	gro->fontobjno = gl2ps->objects_stack++;
	offs += fprintf(gl2ps->stream, "/F%d %d 0 R\n", gro->fontno, gro->fontobjno);
  }
  offs += fprintf(gl2ps->stream, ">>\n");

  return offs;
}

static void gl2psPDFgroupListDelete(void)
{
  int i;
  GL2PSpdfgroup *gro = NULL;

  if(!gl2ps->pdfgrouplist)
	return;

  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist,i);
	gl2psListDelete(gro->ptrlist);
  }

  gl2psListDelete(gl2ps->pdfgrouplist);
  gl2ps->pdfgrouplist = NULL;
}

/* Print 1st PDF object - file info */

static int gl2psPrintPDFInfo(void)
{
  int offs;
  time_t now;
  struct tm *newtime;

  time(&now);
  newtime = gmtime(&now);

  offs = fprintf(gl2ps->stream,
				 "1 0 obj\n"
				 "<<\n"
				 "/Title (%s)\n"
				 "/Creator (GL2PS %d.%d.%d%s, %s)\n"
				 "/Producer (%s)\n",
				 gl2ps->title, GL2PS_MAJOR_VERSION, GL2PS_MINOR_VERSION,
				 GL2PS_PATCH_VERSION, GL2PS_EXTRA_VERSION, GL2PS_COPYRIGHT,
				 gl2ps->producer);

  if(!newtime){
	offs += fprintf(gl2ps->stream,
					">>\n"
					"endobj\n");
	return offs;
  }

  offs += fprintf(gl2ps->stream,
				  "/CreationDate (D:%d%02d%02d%02d%02d%02d)\n"
				  ">>\n"
				  "endobj\n",
				  newtime->tm_year+1900,
				  newtime->tm_mon+1,
				  newtime->tm_mday,
				  newtime->tm_hour,
				  newtime->tm_min,
				  newtime->tm_sec);
  return offs;
}

/* Create catalog and page structure - 2nd and 3th PDF object */

static int gl2psPrintPDFCatalog(void)
{
  return fprintf(gl2ps->stream,
				 "2 0 obj\n"
				 "<<\n"
				 "/Type /Catalog\n"
				 "/Pages 3 0 R\n"
				 ">>\n"
				 "endobj\n");
}

static int gl2psPrintPDFPages(void)
{
  return fprintf(gl2ps->stream,
				 "3 0 obj\n"
				 "<<\n"
				 "/Type /Pages\n"
				 "/Kids [6 0 R]\n"
				 "/Count 1\n"
				 ">>\n"
				 "endobj\n");
}

/* Open stream for data - graphical objects, fonts etc. PDF object 4 */

static int gl2psOpenPDFDataStream(void)
{
  int offs = 0;

  offs += fprintf(gl2ps->stream,
				  "4 0 obj\n"
				  "<<\n"
				  "/Length 5 0 R\n" );
  offs += gl2psPrintPDFCompressorType();
  offs += fprintf(gl2ps->stream,
				  ">>\n"
				  "stream\n");
  return offs;
}

/* Stream setup - Graphics state, fill background if allowed */

static int gl2psOpenPDFDataStreamWritePreface(void)
{
  int offs;

  offs = gl2psPrintf("/GSa gs\n");

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	offs += gl2psPrintPDFFillColor(gl2ps->bgcolor);
	offs += gl2psPrintf("%d %d %d %d re\n",
						(int)gl2ps->viewport[0], (int)gl2ps->viewport[1],
						(int)gl2ps->viewport[2], (int)gl2ps->viewport[3]);
	offs += gl2psPrintf("f\n");
  }
  return offs;
}

/* Use the functions above to create the first part of the PDF*/

static void gl2psPrintPDFHeader(void)
{
  int offs = 0;
  gl2ps->pdfprimlist = gl2psListCreate(500, 500, sizeof(GL2PSprimitive*));
  gl2psPDFstacksInit();

  gl2ps->xreflist = (int*)gl2psMalloc(sizeof(int) * gl2ps->objects_stack);

#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	gl2psSetupCompress();
  }
#endif
  gl2ps->xreflist[0] = 0;
  offs += fprintf(gl2ps->stream, "%%PDF-1.4\n");
  gl2ps->xreflist[1] = offs;

  offs += gl2psPrintPDFInfo();
  gl2ps->xreflist[2] = offs;

  offs += gl2psPrintPDFCatalog();
  gl2ps->xreflist[3] = offs;

  offs += gl2psPrintPDFPages();
  gl2ps->xreflist[4] = offs;

  offs += gl2psOpenPDFDataStream();
  gl2ps->xreflist[5] = offs; /* finished in gl2psPrintPDFFooter */
  gl2ps->streamlength = gl2psOpenPDFDataStreamWritePreface();
}

/* The central primitive drawing */

static void gl2psPrintPDFPrimitive(void *data)
{
  GL2PSprimitive *prim = *(GL2PSprimitive**)data;

  if((gl2ps->options & GL2PS_OCCLUSION_CULL) && prim->culled)
	return;

  prim = gl2psCopyPrimitive(prim); /* deep copy */
  gl2psListAdd(gl2ps->pdfprimlist, &prim);
}

/* close stream and ... */

static int gl2psClosePDFDataStream(void)
{
  int offs = 0;

#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	if(Z_OK != gl2psDeflate())
	  gl2psMsg(GL2PS_ERROR, "Zlib deflate error");
	else
	  fwrite(gl2ps->compress->dest, gl2ps->compress->destLen, 1, gl2ps->stream);
	gl2ps->streamlength += gl2ps->compress->destLen;

	offs += gl2ps->streamlength;
	gl2psFreeCompress();
  }
#endif

  offs += fprintf(gl2ps->stream,
				  "endstream\n"
				  "endobj\n");
  return offs;
}

/* ... write the now known length object */

static int gl2psPrintPDFDataStreamLength(int val)
{
  return fprintf(gl2ps->stream,
				 "5 0 obj\n"
				 "%d\n"
				 "endobj\n", val);
}

/* Put the info created before in PDF objects */

static int gl2psPrintPDFOpenPage(void)
{
  int offs;

  /* Write fixed part */

  offs = fprintf(gl2ps->stream,
				 "6 0 obj\n"
				 "<<\n"
				 "/Type /Page\n"
				 "/Parent 3 0 R\n"
				 "/MediaBox [%d %d %d %d]\n",
				 (int)gl2ps->viewport[0], (int)gl2ps->viewport[1],
				 (int)gl2ps->viewport[2], (int)gl2ps->viewport[3]);

  if(gl2ps->options & GL2PS_LANDSCAPE)
	offs += fprintf(gl2ps->stream, "/Rotate -90\n");

  offs += fprintf(gl2ps->stream,
				  "/Contents 4 0 R\n"
				  "/Resources\n"
				  "<<\n"
				  "/ProcSet [/PDF /Text /ImageB /ImageC]  %%/ImageI\n");

  return offs;

  /* End fixed part, proceeds in gl2psPDFgroupListWriteVariableResources() */
}

static int gl2psPDFgroupListWriteVariableResources(void)
{
  int offs = 0;

  /* a) Graphics States for shader alpha masks*/
  offs += gl2psPDFgroupListWriteGStateResources();

  /* b) Shader and shader masks */
  offs += gl2psPDFgroupListWriteShaderResources();

  /* c) XObjects (Images & Shader Masks) */
  offs += gl2psPDFgroupListWriteXObjectResources();

  /* d) Fonts */
  offs += gl2psPDFgroupListWriteFontResources();

  /* End resources and page */
  offs += fprintf(gl2ps->stream,
				  ">>\n"
				  ">>\n"
				  "endobj\n");
  return offs;
}

/* Standard Graphics State */

static int gl2psPrintPDFGSObject(void)
{
  return fprintf(gl2ps->stream,
				 "7 0 obj\n"
				 "<<\n"
				 "/Type /ExtGState\n"
				 "/SA false\n"
				 "/SM 0.02\n"
				 "/OP false\n"
				 "/op false\n"
				 "/OPM 0\n"
				 "/BG2 /Default\n"
				 "/UCR2 /Default\n"
				 "/TR2 /Default\n"
				 ">>\n"
				 "endobj\n");
}

/* Put vertex' edge flag (8bit) and coordinates (32bit) in shader stream */

static int gl2psPrintPDFShaderStreamDataCoord(GL2PSvertex *vertex,
											  int (*action)(unsigned long data, int size),
											  GLfloat dx, GLfloat dy,
											  GLfloat xmin, GLfloat ymin)
{
  int offs = 0;
  unsigned long imap;
  GLfloat diff;
  double dmax = ~1UL;
  char edgeflag = 0;

  /* FIXME: temp bux fix for 64 bit archs: */
  if(sizeof(unsigned long) == 8) dmax = dmax - 2048.;

  offs += (*action)(edgeflag, 1);

  /* The Shader stream in PDF requires to be in a 'big-endian'
	 order */

  if(GL2PS_ZERO(dx * dy)){
	offs += (*action)(0, 4);
	offs += (*action)(0, 4);
  }
  else{
	diff = (vertex->xyz[0] - xmin) / dx;
	if(diff > 1)
	  diff = 1.0F;
	else if(diff < 0)
	  diff = 0.0F;
	imap = (unsigned long)(diff * dmax);
	offs += (*action)(imap, 4);

	diff = (vertex->xyz[1] - ymin) / dy;
	if(diff > 1)
	  diff = 1.0F;
	else if(diff < 0)
	  diff = 0.0F;
	imap = (unsigned long)(diff * dmax);
	offs += (*action)(imap, 4);
  }

  return offs;
}

/* Put vertex' rgb value (8bit for every component) in shader stream */

static int gl2psPrintPDFShaderStreamDataRGB(GL2PSvertex *vertex,
											int (*action)(unsigned long data, int size))
{
  int offs = 0;
  unsigned long imap;
  double dmax = ~1UL;
  GLfloat tmp;

  /* FIXME: temp bux fix for 64 bit archs: */
  if(sizeof(unsigned long) == 8) dmax = dmax - 2048.;

  tmp = vertex->rgba[0];
  if(tmp > 1)
	tmp = 1.0F;
  else if(tmp < 0)
	tmp = 0.0F;
  imap = (unsigned long)(tmp * dmax);
  offs += (*action)(imap, 1);

  tmp = vertex->rgba[1];
  if(tmp > 1)
	tmp = 1.0F;
  else if(tmp < 0)
	tmp = 0.0F;
  imap = (unsigned long)(tmp * dmax);
  offs += (*action)(imap, 1);

  tmp = vertex->rgba[2];
  if(tmp > 1)
	tmp = 1.0F;
  else if(tmp < 0)
	tmp = 0.0F;
  imap = (unsigned long)(tmp * dmax);
  offs += (*action)(imap, 1);

  return offs;
}

/* Put vertex' alpha (8/16bit) in shader stream */

static int gl2psPrintPDFShaderStreamDataAlpha(GL2PSvertex *vertex,
											  int (*action)(unsigned long data, int size),
											  int sigbyte)
{
  int offs = 0;
  unsigned long imap;
  double dmax = ~1UL;
  GLfloat tmp;

  /* FIXME: temp bux fix for 64 bit archs: */
  if(sizeof(unsigned long) == 8) dmax = dmax - 2048.;

  if(sigbyte != 8 && sigbyte != 16)
	sigbyte = 8;

  sigbyte /= 8;

  tmp = vertex->rgba[3];
  if(tmp > 1)
	tmp = 1.0F;
  else if(tmp < 0)
	tmp = 0.0F;
  imap = (unsigned long)(tmp * dmax);

  offs += (*action)(imap, sigbyte);

  return offs;
}

/* Put a triangles raw data in shader stream */

static int gl2psPrintPDFShaderStreamData(GL2PStriangle *triangle,
										 GLfloat dx, GLfloat dy,
										 GLfloat xmin, GLfloat ymin,
										 int (*action)(unsigned long data, int size),
										 int gray)
{
  int i, offs = 0;
  GL2PSvertex v;

  if(gray && gray != 8 && gray != 16)
	gray = 8;

  for(i = 0; i < 3; ++i){
	offs += gl2psPrintPDFShaderStreamDataCoord(&triangle->vertex[i], action,
											   dx, dy, xmin, ymin);
	if(gray){
	  v = triangle->vertex[i];
	  offs += gl2psPrintPDFShaderStreamDataAlpha(&v, action, gray);
	}
	else{
	  offs += gl2psPrintPDFShaderStreamDataRGB(&triangle->vertex[i], action);
	}
  }

  return offs;
}

static void gl2psPDFRectHull(GLfloat *xmin, GLfloat *xmax,
							 GLfloat *ymin, GLfloat *ymax,
							 GL2PStriangle *triangles, int cnt)
{
  int i, j;

  *xmin = triangles[0].vertex[0].xyz[0];
  *xmax = triangles[0].vertex[0].xyz[0];
  *ymin = triangles[0].vertex[0].xyz[1];
  *ymax = triangles[0].vertex[0].xyz[1];

  for(i = 0; i < cnt; ++i){
	for(j = 0; j < 3; ++j){
	  if(*xmin > triangles[i].vertex[j].xyz[0])
		*xmin = triangles[i].vertex[j].xyz[0];
	  if(*xmax < triangles[i].vertex[j].xyz[0])
		*xmax = triangles[i].vertex[j].xyz[0];
	  if(*ymin > triangles[i].vertex[j].xyz[1])
		*ymin = triangles[i].vertex[j].xyz[1];
	  if(*ymax < triangles[i].vertex[j].xyz[1])
		*ymax = triangles[i].vertex[j].xyz[1];
	}
  }
}

/* Writes shaded triangle
   gray == 0 means write RGB triangles
   gray == 8             8bit-grayscale (for alpha masks)
   gray == 16            16bit-grayscale (for alpha masks) */

static int gl2psPrintPDFShader(int obj, GL2PStriangle *triangles,
							   int size, int gray)
{
  int i, offs = 0, vertexbytes, done = 0;
  GLfloat xmin, xmax, ymin, ymax;

  switch(gray){
  case 0:
	vertexbytes = 1+4+4+1+1+1;
	break;
  case 8:
	vertexbytes = 1+4+4+1;
	break;
  case 16:
	vertexbytes = 1+4+4+2;
	break;
  default:
	gray = 8;
	vertexbytes = 1+4+4+1;
	break;
  }

  gl2psPDFRectHull(&xmin, &xmax, &ymin, &ymax, triangles, size);

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<< "
				  "/ShadingType 4 "
				  "/ColorSpace %s "
				  "/BitsPerCoordinate 32 "
				  "/BitsPerComponent %d "
				  "/BitsPerFlag 8 "
				  "/Decode [%f %f %f %f 0 1 %s] ",
				  obj,
				  (gray) ? "/DeviceGray" : "/DeviceRGB",
				  (gray) ? gray : 8,
				  xmin, xmax, ymin, ymax,
				  (gray) ? "" : "0 1 0 1");

#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	gl2psAllocCompress(vertexbytes * size * 3);

	for(i = 0; i < size; ++i)
	  gl2psPrintPDFShaderStreamData(&triangles[i],
									xmax-xmin, ymax-ymin, xmin, ymin,
									gl2psWriteBigEndianCompress, gray);

	if(Z_OK == gl2psDeflate() && 23 + gl2ps->compress->destLen < gl2ps->compress->srcLen){
	  offs += gl2psPrintPDFCompressorType();
	  offs += fprintf(gl2ps->stream,
					  "/Length %d "
					  ">>\n"
					  "stream\n",
					  (int)gl2ps->compress->destLen);
	  offs += gl2ps->compress->destLen * fwrite(gl2ps->compress->dest,
												gl2ps->compress->destLen,
												1, gl2ps->stream);
	  done = 1;
	}
	gl2psFreeCompress();
  }
#endif

  if(!done){
	/* no compression, or too long after compression, or compress error
	   -> write non-compressed entry */
	offs += fprintf(gl2ps->stream,
					"/Length %d "
					">>\n"
					"stream\n",
					vertexbytes * 3 * size);
	for(i = 0; i < size; ++i)
	  offs += gl2psPrintPDFShaderStreamData(&triangles[i],
											xmax-xmin, ymax-ymin, xmin, ymin,
											gl2psWriteBigEndian, gray);
  }

  offs += fprintf(gl2ps->stream,
				  "\nendstream\n"
				  "endobj\n");

  return offs;
}

/* Writes a XObject for a shaded triangle mask */

static int gl2psPrintPDFShaderMask(int obj, int childobj)
{
  int offs = 0, len;

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<<\n"
				  "/Type /XObject\n"
				  "/Subtype /Form\n"
				  "/BBox [ %d %d %d %d ]\n"
				  "/Group \n<<\n/S /Transparency /CS /DeviceRGB\n"
				  ">>\n",
				  obj,
				  (int)gl2ps->viewport[0], (int)gl2ps->viewport[1],
				  (int)gl2ps->viewport[2], (int)gl2ps->viewport[3]);

  len = (childobj>0)
	? (int)strlen("/TrSh sh\n") + (int)log10((double)childobj)+1
	: (int)strlen("/TrSh0 sh\n");

  offs += fprintf(gl2ps->stream,
				  "/Length %d\n"
				  ">>\n"
				  "stream\n",
				  len);
  offs += fprintf(gl2ps->stream,
				  "/TrSh%d sh\n",
				  childobj);
  offs += fprintf(gl2ps->stream,
				  "endstream\n"
				  "endobj\n");

  return offs;
}

/* Writes a Extended graphics state for a shaded triangle mask if
   simplealpha ist true the childobj argument is ignored and a /ca
   statement will be written instead */

static int gl2psPrintPDFShaderExtGS(int obj, int childobj)
{
  int offs = 0;

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<<\n",
				  obj);

  offs += fprintf(gl2ps->stream,
				  "/SMask << /S /Alpha /G %d 0 R >> ",
				  childobj);

  offs += fprintf(gl2ps->stream,
				  ">>\n"
				  "endobj\n");
  return offs;
}

/* a simple graphics state */

static int gl2psPrintPDFShaderSimpleExtGS(int obj, GLfloat alpha)
{
  int offs = 0;

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<<\n"
				  "/ca %g"
				  ">>\n"
				  "endobj\n",
				  obj, alpha);
  return offs;
}

/* Similar groups of functions for pixmaps and text */

static int gl2psPrintPDFPixmapStreamData(GL2PSimage *im,
										 int (*action)(unsigned long data, int size),
										 int gray)
{
  int x, y, shift;
  GLfloat r, g, b, a;

  if(im->format != GL_RGBA && gray)
	return 0;

  if(gray && gray != 8 && gray != 16)
	gray = 8;

  gray /= 8;

  shift = (sizeof(unsigned long) - 1) * 8;

  for(y = 0; y < im->height; ++y){
	for(x = 0; x < im->width; ++x){
	  a = gl2psGetRGB(im, x, y, &r, &g, &b);
	  if(im->format == GL_RGBA && gray){
		(*action)((unsigned long)(a * 255) << shift, gray);
	  }
	  else{
		(*action)((unsigned long)(r * 255) << shift, 1);
		(*action)((unsigned long)(g * 255) << shift, 1);
		(*action)((unsigned long)(b * 255) << shift, 1);
	  }
	}
  }

  switch(gray){
  case 0: return 3 * im->width * im->height;
  case 1: return im->width * im->height;
  case 2: return 2 * im->width * im->height;
  default: return 3 * im->width * im->height;
  }
}

static int gl2psPrintPDFPixmap(int obj, int childobj, GL2PSimage *im, int gray)
{
  int offs = 0, done = 0, sigbytes = 3;

  if(gray && gray !=8 && gray != 16)
	gray = 8;

  if(gray)
	sigbytes = gray / 8;

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<<\n"
				  "/Type /XObject\n"
				  "/Subtype /Image\n"
				  "/Width %d\n"
				  "/Height %d\n"
				  "/ColorSpace %s \n"
				  "/BitsPerComponent 8\n",
				  obj,
				  (int)im->width, (int)im->height,
				  (gray) ? "/DeviceGray" : "/DeviceRGB" );
  if(GL_RGBA == im->format && gray == 0){
	offs += fprintf(gl2ps->stream,
					"/SMask %d 0 R\n",
					childobj);
  }

#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	gl2psAllocCompress((int)(im->width * im->height * sigbytes));

	gl2psPrintPDFPixmapStreamData(im, gl2psWriteBigEndianCompress, gray);

	if(Z_OK == gl2psDeflate() && 23 + gl2ps->compress->destLen < gl2ps->compress->srcLen){
	  offs += gl2psPrintPDFCompressorType();
	  offs += fprintf(gl2ps->stream,
					  "/Length %d "
					  ">>\n"
					  "stream\n",
					  (int)gl2ps->compress->destLen);
	  offs += gl2ps->compress->destLen * fwrite(gl2ps->compress->dest, gl2ps->compress->destLen,
												1, gl2ps->stream);
	  done = 1;
	}
	gl2psFreeCompress();
  }
#endif

  if(!done){
	/* no compression, or too long after compression, or compress error
	   -> write non-compressed entry */
	offs += fprintf(gl2ps->stream,
					"/Length %d "
					">>\n"
					"stream\n",
					(int)(im->width * im->height * sigbytes));
	offs += gl2psPrintPDFPixmapStreamData(im, gl2psWriteBigEndian, gray);
  }

  offs += fprintf(gl2ps->stream,
				  "\nendstream\n"
				  "endobj\n");

  return offs;
}

static int gl2psPrintPDFText(int obj, GL2PSstring *s, int fontnumber)
{
  int offs = 0;

  offs += fprintf(gl2ps->stream,
				  "%d 0 obj\n"
				  "<<\n"
				  "/Type /Font\n"
				  "/Subtype /Type1\n"
				  "/Name /F%d\n"
				  "/BaseFont /%s\n"
				  "/Encoding /MacRomanEncoding\n"
				  ">>\n"
				  "endobj\n",
				  obj, fontnumber, s->fontname);
  return offs;
}

/* Write the physical objects */

static int gl2psPDFgroupListWriteObjects(int entryoffs)
{
  int i,j;
  GL2PSprimitive *p = NULL;
  GL2PSpdfgroup *gro;
  int offs = entryoffs;
  GL2PStriangle *triangles;
  int size = 0;

  if(!gl2ps->pdfgrouplist)
	return offs;

  for(i = 0; i < gl2psListNbr(gl2ps->pdfgrouplist); ++i){
	gro = (GL2PSpdfgroup*)gl2psListPointer(gl2ps->pdfgrouplist, i);
	if(!gl2psListNbr(gro->ptrlist))
	  continue;
	p = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, 0);
	switch(p->type){
	case GL2PS_POINT:
	  break;
	case GL2PS_LINE:
	  break;
	case GL2PS_TRIANGLE:
	  size = gl2psListNbr(gro->ptrlist);
	  triangles = (GL2PStriangle*)gl2psMalloc(sizeof(GL2PStriangle) * size);
	  for(j = 0; j < size; ++j){
		p = *(GL2PSprimitive**)gl2psListPointer(gro->ptrlist, j);
		gl2psFillTriangleFromPrimitive(&triangles[j], p, GL_TRUE);
	  }
	  if(triangles[0].prop & T_VAR_COLOR){
		gl2ps->xreflist[gro->shobjno] = offs;
		offs += gl2psPrintPDFShader(gro->shobjno, triangles, size, 0);
	  }
	  if(triangles[0].prop & T_ALPHA_LESS_1){
		gl2ps->xreflist[gro->gsobjno] = offs;
		offs += gl2psPrintPDFShaderSimpleExtGS(gro->gsobjno, triangles[0].vertex[0].rgba[3]);
	  }
	  if(triangles[0].prop & T_VAR_ALPHA){
		gl2ps->xreflist[gro->gsobjno] = offs;
		offs += gl2psPrintPDFShaderExtGS(gro->gsobjno, gro->trgroupobjno);
		gl2ps->xreflist[gro->trgroupobjno] = offs;
		offs += gl2psPrintPDFShaderMask(gro->trgroupobjno, gro->maskshno);
		gl2ps->xreflist[gro->maskshobjno] = offs;
		offs += gl2psPrintPDFShader(gro->maskshobjno, triangles, size, 8);
	  }
	  gl2psFree(triangles);
	  break;
	case GL2PS_PIXMAP:
	  gl2ps->xreflist[gro->imobjno] = offs;
	  offs += gl2psPrintPDFPixmap(gro->imobjno, gro->imobjno+1, p->data.image, 0);
	  if(p->data.image->format == GL_RGBA){
		gl2ps->xreflist[gro->imobjno+1] = offs;
		offs += gl2psPrintPDFPixmap(gro->imobjno+1, -1, p->data.image, 8);
	  }
	  break;
	case GL2PS_TEXT:
	  gl2ps->xreflist[gro->fontobjno] = offs;
	  offs += gl2psPrintPDFText(gro->fontobjno,p->data.text,gro->fontno);
	  break;
	case GL2PS_SPECIAL :
	  /* alignment contains the format for which the special output text
		 is intended */
	  if(p->data.text->alignment == GL2PS_PDF)
		offs += fprintf(gl2ps->stream, "%s\n", p->data.text->str);
	  break;
	default:
	  break;
	}
  }
  return offs;
}

/* All variable data has been written at this point and all required
   functioninality has been gathered, so we can write now file footer
   with cross reference table and trailer */

static void gl2psPrintPDFFooter(void)
{
  int i, offs;

  gl2psPDFgroupListInit();
  gl2psPDFgroupListWriteMainStream();

  offs = gl2ps->xreflist[5] + gl2ps->streamlength;
  offs += gl2psClosePDFDataStream();
  gl2ps->xreflist[5] = offs;

  offs += gl2psPrintPDFDataStreamLength(gl2ps->streamlength);
  gl2ps->xreflist[6] = offs;
  gl2ps->streamlength = 0;

  offs += gl2psPrintPDFOpenPage();
  offs += gl2psPDFgroupListWriteVariableResources();
  gl2ps->xreflist = (int*)gl2psRealloc(gl2ps->xreflist,
									   sizeof(int) * (gl2ps->objects_stack + 1));
  gl2ps->xreflist[7] = offs;

  offs += gl2psPrintPDFGSObject();
  gl2ps->xreflist[8] = offs;

  gl2ps->xreflist[gl2ps->objects_stack] =
	gl2psPDFgroupListWriteObjects(gl2ps->xreflist[8]);

  /* Start cross reference table. The file has to been opened in
	 binary mode to preserve the 20 digit string length! */
  fprintf(gl2ps->stream,
		  "xref\n"
		  "0 %d\n"
		  "%010d 65535 f \n", gl2ps->objects_stack, 0);

  for(i = 1; i < gl2ps->objects_stack; ++i)
	fprintf(gl2ps->stream, "%010d 00000 n \n", gl2ps->xreflist[i]);

  fprintf(gl2ps->stream,
		  "trailer\n"
		  "<<\n"
		  "/Size %d\n"
		  "/Info 1 0 R\n"
		  "/Root 2 0 R\n"
		  ">>\n"
		  "startxref\n%d\n"
		  "%%%%EOF\n",
		  gl2ps->objects_stack, gl2ps->xreflist[gl2ps->objects_stack]);

  /* Free auxiliary lists and arrays */
  gl2psFree(gl2ps->xreflist);
  gl2psListAction(gl2ps->pdfprimlist, gl2psFreePrimitive);
  gl2psListDelete(gl2ps->pdfprimlist);
  gl2psPDFgroupListDelete();

#if defined(GL2PS_HAVE_ZLIB)
  if(gl2ps->options & GL2PS_COMPRESS){
	gl2psFreeCompress();
	gl2psFree(gl2ps->compress);
	gl2ps->compress = NULL;
  }
#endif
}

/* PDF begin viewport */

static void gl2psPrintPDFBeginViewport(GLint viewport[4])
{
  int offs = 0;
  GLint idx;
  GLfloat rgba[4];
  int x = viewport[0], y = viewport[1], w = viewport[2], h = viewport[3];

  glRenderMode(GL_FEEDBACK);

  gl2psResetLineProperties();

  if(gl2ps->header){
	gl2psPrintPDFHeader();
	gl2ps->header = GL_FALSE;
  }

  offs += gl2psPrintf("q\n");

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	if(gl2ps->colormode == GL_RGBA || gl2ps->colorsize == 0){
	  glGetFloatv(GL_COLOR_CLEAR_VALUE, rgba);
	}
	else{
	  glGetIntegerv(GL_INDEX_CLEAR_VALUE, &idx);
	  rgba[0] = gl2ps->colormap[idx][0];
	  rgba[1] = gl2ps->colormap[idx][1];
	  rgba[2] = gl2ps->colormap[idx][2];
	  rgba[3] = 1.0F;
	}
	offs += gl2psPrintPDFFillColor(rgba);
	offs += gl2psPrintf("%d %d %d %d re\n"
						"W\n"
						"f\n",
						x, y, w, h);
  }
  else{
	offs += gl2psPrintf("%d %d %d %d re\n"
						"W\n"
						"n\n",
						x, y, w, h);
  }

  gl2ps->streamlength += offs;
}

static GLint gl2psPrintPDFEndViewport(void)
{
  GLint res;

  res = gl2psPrintPrimitives();
  gl2ps->streamlength += gl2psPrintf("Q\n");
  return res;
}

static void gl2psPrintPDFFinalPrimitive(void)
{
}

/* definition of the PDF backend */

static GL2PSbackend gl2psPDF = {
  gl2psPrintPDFHeader,
  gl2psPrintPDFFooter,
  gl2psPrintPDFBeginViewport,
  gl2psPrintPDFEndViewport,
  gl2psPrintPDFPrimitive,
  gl2psPrintPDFFinalPrimitive,
  "pdf",
  "Portable Document Format"
};

/*********************************************************************
 *
 * SVG routines
 *
 *********************************************************************/

static void gl2psSVGGetCoordsAndColors(int n, GL2PSvertex *verts,
									   GL2PSxyz *xyz, GL2PSrgba *rgba)
{
  int i, j;

  for(i = 0; i < n; i++){
	xyz[i][0] = verts[i].xyz[0];
	xyz[i][1] = gl2ps->viewport[3] - verts[i].xyz[1];
	xyz[i][2] = 0.0F;
	for(j = 0; j < 4; j++)
	  rgba[i][j] = verts[i].rgba[j];
  }
}

static void gl2psSVGGetColorString(GL2PSrgba rgba, char str[32])
{
  int r = (int)(255. * rgba[0]);
  int g = (int)(255. * rgba[1]);
  int b = (int)(255. * rgba[2]);
  int rc = (r < 0) ? 0 : (r > 255) ? 255 : r;
  int gc = (g < 0) ? 0 : (g > 255) ? 255 : g;
  int bc = (b < 0) ? 0 : (b > 255) ? 255 : b;
  sprintf(str, "#%2.2x%2.2x%2.2x", rc, gc, bc);
}

static void gl2psPrintSVGHeader(void)
{
  int x, y, width, height;
  char col[32];
  time_t now;

  time(&now);

  if (gl2ps->options & GL2PS_LANDSCAPE){
	x = (int)gl2ps->viewport[1];
	y = (int)gl2ps->viewport[0];
	width = (int)gl2ps->viewport[3];
	height = (int)gl2ps->viewport[2];
  }
  else{
	x = (int)gl2ps->viewport[0];
	y = (int)gl2ps->viewport[1];
	width = (int)gl2ps->viewport[2];
	height = (int)gl2ps->viewport[3];
  }

  /* Compressed SVG files (.svgz) are simply gzipped SVG files */
  gl2psPrintGzipHeader();

  gl2psPrintf("<?xml version=\"1.0\" encoding=\"UTF-8\" standalone=\"no\"?>\n");
  gl2psPrintf("<svg xmlns=\"http://www.w3.org/2000/svg\"\n");
  gl2psPrintf("     xmlns:xlink=\"http://www.w3.org/1999/xlink\"\n"
			  "     width=\"%dpt\" height=\"%dpt\" viewBox=\"%d %d %d %d\">\n",
			  width, height, x, y, width, height);
  gl2psPrintf("<title>%s</title>\n", gl2ps->title);
  gl2psPrintf("<desc>\n");
  gl2psPrintf("Creator: GL2PS %d.%d.%d%s, %s\n"
			  "For: %s\n"
			  "CreationDate: %s",
			  GL2PS_MAJOR_VERSION, GL2PS_MINOR_VERSION, GL2PS_PATCH_VERSION,
			  GL2PS_EXTRA_VERSION, GL2PS_COPYRIGHT, gl2ps->producer, ctime(&now));
  gl2psPrintf("</desc>\n");
  gl2psPrintf("<defs>\n");
  gl2psPrintf("</defs>\n");

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	gl2psSVGGetColorString(gl2ps->bgcolor, col);
	gl2psPrintf("<polygon fill=\"%s\" points=\"%d,%d %d,%d %d,%d %d,%d\"/>\n", col,
				(int)gl2ps->viewport[0], (int)gl2ps->viewport[1],
				(int)gl2ps->viewport[2], (int)gl2ps->viewport[1],
				(int)gl2ps->viewport[2], (int)gl2ps->viewport[3],
				(int)gl2ps->viewport[0], (int)gl2ps->viewport[3]);
  }

  /* group all the primitives and disable antialiasing */
  gl2psPrintf("<g>\n");
}

static void gl2psPrintSVGSmoothTriangle(GL2PSxyz xyz[3], GL2PSrgba rgba[3])
{
  int i;
  GL2PSxyz xyz2[3];
  GL2PSrgba rgba2[3];
  char col[32];

  /* Apparently there is no easy way to do Gouraud shading in SVG
	 without explicitly pre-defining gradients, so for now we just do
	 recursive subdivision */

  if(gl2psSameColorThreshold(3, rgba, gl2ps->threshold)){
	gl2psSVGGetColorString(rgba[0], col);
	gl2psPrintf("<polygon fill=\"%s\" ", col);
	if(rgba[0][3] < 1.0F) gl2psPrintf("fill-opacity=\"%g\" ", rgba[0][3]);
	gl2psPrintf("shape-rendering=\"crispEdges\" ");
	gl2psPrintf("points=\"%g,%g %g,%g %g,%g\"/>\n", xyz[0][0], xyz[0][1],
				xyz[1][0], xyz[1][1], xyz[2][0], xyz[2][1]);
  }
  else{
	/* subdivide into 4 subtriangles */
	for(i = 0; i < 3; i++){
	  xyz2[0][i] = xyz[0][i];
	  xyz2[1][i] = 0.5F * (xyz[0][i] + xyz[1][i]);
	  xyz2[2][i] = 0.5F * (xyz[0][i] + xyz[2][i]);
	}
	for(i = 0; i < 4; i++){
	  rgba2[0][i] = rgba[0][i];
	  rgba2[1][i] = 0.5F * (rgba[0][i] + rgba[1][i]);
	  rgba2[2][i] = 0.5F * (rgba[0][i] + rgba[2][i]);
	}
	gl2psPrintSVGSmoothTriangle(xyz2, rgba2);
	for(i = 0; i < 3; i++){
	  xyz2[0][i] = 0.5F * (xyz[0][i] + xyz[1][i]);
	  xyz2[1][i] = xyz[1][i];
	  xyz2[2][i] = 0.5F * (xyz[1][i] + xyz[2][i]);
	}
	for(i = 0; i < 4; i++){
	  rgba2[0][i] = 0.5F * (rgba[0][i] + rgba[1][i]);
	  rgba2[1][i] = rgba[1][i];
	  rgba2[2][i] = 0.5F * (rgba[1][i] + rgba[2][i]);
	}
	gl2psPrintSVGSmoothTriangle(xyz2, rgba2);
	for(i = 0; i < 3; i++){
	  xyz2[0][i] = 0.5F * (xyz[0][i] + xyz[2][i]);
	  xyz2[1][i] = xyz[2][i];
	  xyz2[2][i] = 0.5F * (xyz[1][i] + xyz[2][i]);
	}
	for(i = 0; i < 4; i++){
	  rgba2[0][i] = 0.5F * (rgba[0][i] + rgba[2][i]);
	  rgba2[1][i] = rgba[2][i];
	  rgba2[2][i] = 0.5F * (rgba[1][i] + rgba[2][i]);
	}
	gl2psPrintSVGSmoothTriangle(xyz2, rgba2);
	for(i = 0; i < 3; i++){
	  xyz2[0][i] = 0.5F * (xyz[0][i] + xyz[1][i]);
	  xyz2[1][i] = 0.5F * (xyz[1][i] + xyz[2][i]);
	  xyz2[2][i] = 0.5F * (xyz[0][i] + xyz[2][i]);
	}
	for(i = 0; i < 4; i++){
	  rgba2[0][i] = 0.5F * (rgba[0][i] + rgba[1][i]);
	  rgba2[1][i] = 0.5F * (rgba[1][i] + rgba[2][i]);
	  rgba2[2][i] = 0.5F * (rgba[0][i] + rgba[2][i]);
	}
	gl2psPrintSVGSmoothTriangle(xyz2, rgba2);
  }
}

static void gl2psPrintSVGDash(GLushort pattern, GLint factor)
{
  int i, n, array[10];

  if(!pattern || !factor) return; /* solid line */

  gl2psParseStipplePattern(pattern, factor, &n, array);
  gl2psPrintf("stroke-dasharray=\"");
  for(i = 0; i < n; i++){
	if(i) gl2psPrintf(",");
	gl2psPrintf("%d", array[i]);
  }
  gl2psPrintf("\" ");
}

static void gl2psEndSVGLine(void)
{
  int i;
  if(gl2ps->lastvertex.rgba[0] >= 0.){
	gl2psPrintf("%g,%g\"/>\n", gl2ps->lastvertex.xyz[0],
				gl2ps->viewport[3] - gl2ps->lastvertex.xyz[1]);
	for(i = 0; i < 3; i++)
	  gl2ps->lastvertex.xyz[i] = -1.;
	for(i = 0; i < 4; i++)
	  gl2ps->lastvertex.rgba[i] = -1.;
  }
}

static void gl2psPrintSVGPixmap(GLfloat x, GLfloat y, GL2PSimage *pixmap)
{
#if defined(GL2PS_HAVE_LIBPNG)
  GL2PSlist *png;
  unsigned char c;
  int i;

  /* The only image types supported by the SVG standard are JPEG, PNG
	 and SVG. Here we choose PNG, and since we want to embed the image
	 directly in the SVG stream (and not link to an external image
	 file), we need to encode the pixmap into PNG in memory, then
	 encode it into base64. */

  png = gl2psListCreate(pixmap->width * pixmap->height * 3, 1000,
						sizeof(unsigned char));
  gl2psConvertPixmapToPNG(pixmap, png);
  gl2psListEncodeBase64(png);

  /* Use "transform" attribute to scale and translate the image from
	 the coordinates origin (0,0) */
  y -= pixmap->zoom_y * (GLfloat)pixmap->height;
  gl2psPrintf("<image x=\"%g\" y=\"%g\" width=\"%d\" height=\"%d\"\n",
			  0., 0., pixmap->width, pixmap->height);
  gl2psPrintf("transform=\"matrix(%g,0,0,%g,%g,%g)\"\n",
			  pixmap->zoom_x, pixmap->zoom_y, x, y);
  gl2psPrintf("xlink:href=\"data:image/png;base64,");
  for(i = 0; i < gl2psListNbr(png); i++){
	gl2psListRead(png, i, &c);
	gl2psPrintf("%c", c);
  }
  gl2psPrintf("\"/>\n");
  gl2psListDelete(png);
#else
  (void) x; (void) y; (void) pixmap;  /* not used */
  gl2psMsg(GL2PS_WARNING, "GL2PS must be compiled with PNG support in "
		   "order to embed images in SVG streams");
#endif
}

static void gl2psPrintSVGPrimitive(void *data)
{
  GL2PSprimitive *prim;
  GL2PSxyz xyz[4];
  GL2PSrgba rgba[4];
  char col[32];
  char lcap[7], ljoin[7];
  int newline;

  prim = *(GL2PSprimitive**)data;

  if((gl2ps->options & GL2PS_OCCLUSION_CULL) && prim->culled) return;

  /* We try to draw connected lines as a single path to get nice line
	 joins and correct stippling. So if the primitive to print is not
	 a line we must first finish the current line (if any): */
  if(prim->type != GL2PS_LINE) gl2psEndSVGLine();

  gl2psSVGGetCoordsAndColors(prim->numverts, prim->verts, xyz, rgba);

  switch(prim->type){
  case GL2PS_POINT :
	gl2psSVGGetColorString(rgba[0], col);
	if(gl2ps->options & GL2PS_SQUARE_POINTS){
	  gl2psPrintf("<rect fill=\"%s\" ", col);
	  if (rgba[0][3] < 1.0F) gl2psPrintf("fill-opacity=\"%g\" ", rgba[0][3]);
	  gl2psPrintf("x=\"%g\" y=\"%g\" width=\"%g\" height=\"%g\"/>\n",
				  xyz[0][0] - 0.5*prim->width, xyz[0][1] - 0.5*prim->width,
				  prim->width, prim->width);
	}
	else {
	  gl2psPrintf("<circle fill=\"%s\" ", col);
	  if (rgba[0][3] < 1.0F) gl2psPrintf("fill-opacity=\"%g\" ", rgba[0][3]);
	  gl2psPrintf("cx=\"%g\" cy=\"%g\" r=\"%g\"/>\n",
				  xyz[0][0], xyz[0][1], 0.5 * prim->width);
	}
	break;
  case GL2PS_LINE :
	if(!gl2psSamePosition(gl2ps->lastvertex.xyz, prim->verts[0].xyz) ||
	   !gl2psSameColor(gl2ps->lastrgba, prim->verts[0].rgba) ||
	   gl2ps->lastlinewidth != prim->width ||
	   gl2ps->lastlinecap != prim->linecap ||
	   gl2ps->lastlinejoin != prim->linejoin ||
	   gl2ps->lastpattern != prim->pattern ||
	   gl2ps->lastfactor != prim->factor){
	  /* End the current line if the new segment does not start where
		 the last one ended, or if the color, the width or the
		 stippling have changed (we will need to use multi-point
		 gradients for smooth-shaded lines) */
	  gl2psEndSVGLine();
	  newline = 1;
	}
	else{
	  newline = 0;
	}
	gl2ps->lastvertex = prim->verts[1];
	gl2psSetLastColor(prim->verts[0].rgba);
	gl2ps->lastlinewidth = prim->width;
	gl2ps->lastlinecap = prim->linecap;
	gl2ps->lastlinejoin = prim->linejoin;
	gl2ps->lastpattern = prim->pattern;
	gl2ps->lastfactor = prim->factor;
	if(newline){
	  gl2psSVGGetColorString(rgba[0], col);
	  gl2psPrintf("<polyline fill=\"none\" stroke=\"%s\" stroke-width=\"%g\" ",
				  col, prim->width);
	  switch (prim->linecap){
	  case GL2PS_LINE_CAP_BUTT:
		sprintf (lcap, "%s", "butt");
		break;
	  case GL2PS_LINE_CAP_ROUND:
		sprintf (lcap, "%s", "round");
		break;
	  case GL2PS_LINE_CAP_SQUARE:
		sprintf (lcap, "%s", "square");
		break;
	  }
	  switch (prim->linejoin){
	  case GL2PS_LINE_JOIN_MITER:
		sprintf (ljoin, "%s", "miter");
		break;
	  case GL2PS_LINE_JOIN_ROUND:
		sprintf (ljoin, "%s", "round");
		break;
	  case GL2PS_LINE_JOIN_BEVEL:
		sprintf (ljoin, "%s", "bevel");
		break;
	  }
	  gl2psPrintf("stroke-linecap=\"%s\" stroke-linejoin=\"%s\" ",
				  lcap, ljoin);
	  if(rgba[0][3] < 1.0F) gl2psPrintf("stroke-opacity=\"%g\" ", rgba[0][3]);
	  gl2psPrintSVGDash(prim->pattern, prim->factor);
	  gl2psPrintf("points=\"%g,%g ", xyz[0][0], xyz[0][1]);
	}
	else{
	  gl2psPrintf("%g,%g ", xyz[0][0], xyz[0][1]);
	}
	break;
  case GL2PS_TRIANGLE :
	gl2psPrintSVGSmoothTriangle(xyz, rgba);
	break;
  case GL2PS_QUADRANGLE :
	gl2psMsg(GL2PS_WARNING, "There should not be any quad left to print");
	break;
  case GL2PS_PIXMAP :
	gl2psPrintSVGPixmap(xyz[0][0], xyz[0][1], prim->data.image);
	break;
  case GL2PS_TEXT :
	gl2psSVGGetColorString(prim->verts[0].rgba, col);
	gl2psPrintf("<text fill=\"%s\" x=\"%g\" y=\"%g\" font-size=\"%d\" ",
				col, xyz[0][0], xyz[0][1], prim->data.text->fontsize);
	if(prim->data.text->angle)
	  gl2psPrintf("transform=\"rotate(%g, %g, %g)\" ",
				  -prim->data.text->angle, xyz[0][0], xyz[0][1]);
	switch(prim->data.text->alignment){
	case GL2PS_TEXT_C:
	  gl2psPrintf("text-anchor=\"middle\" dy=\"%d\" ",
				  prim->data.text->fontsize / 2);
	  break;
	case GL2PS_TEXT_CL:
	  gl2psPrintf("text-anchor=\"start\" dy=\"%d\" ",
				  prim->data.text->fontsize / 2);
	  break;
	case GL2PS_TEXT_CR:
	  gl2psPrintf("text-anchor=\"end\" dy=\"%d\" ",
				  prim->data.text->fontsize / 2);
	  break;
	case GL2PS_TEXT_B:
	  gl2psPrintf("text-anchor=\"middle\" dy=\"0\" ");
	  break;
	case GL2PS_TEXT_BR:
	  gl2psPrintf("text-anchor=\"end\" dy=\"0\" ");
	  break;
	case GL2PS_TEXT_T:
	  gl2psPrintf("text-anchor=\"middle\" dy=\"%d\" ",
				  prim->data.text->fontsize);
	  break;
	case GL2PS_TEXT_TL:
	  gl2psPrintf("text-anchor=\"start\" dy=\"%d\" ",
				  prim->data.text->fontsize);
	  break;
	case GL2PS_TEXT_TR:
	  gl2psPrintf("text-anchor=\"end\" dy=\"%d\" ",
				  prim->data.text->fontsize);
	  break;
	case GL2PS_TEXT_BL:
	default: /* same as GL2PS_TEXT_BL */
	  gl2psPrintf("text-anchor=\"start\" dy=\"0\" ");
	  break;
	}
	if(!strcmp(prim->data.text->fontname, "Times-Roman"))
	  gl2psPrintf("font-family=\"Times\">");
	else if(!strcmp(prim->data.text->fontname, "Times-Bold"))
	  gl2psPrintf("font-family=\"Times\" font-weight=\"bold\">");
	else if(!strcmp(prim->data.text->fontname, "Times-Italic"))
	  gl2psPrintf("font-family=\"Times\" font-style=\"italic\">");
	else if(!strcmp(prim->data.text->fontname, "Times-BoldItalic"))
	  gl2psPrintf("font-family=\"Times\" font-style=\"italic\" font-weight=\"bold\">");
	else if(!strcmp(prim->data.text->fontname, "Helvetica-Bold"))
	  gl2psPrintf("font-family=\"Helvetica\" font-weight=\"bold\">");
	else if(!strcmp(prim->data.text->fontname, "Helvetica-Oblique"))
	  gl2psPrintf("font-family=\"Helvetica\" font-style=\"oblique\">");
	else if(!strcmp(prim->data.text->fontname, "Helvetica-BoldOblique"))
	  gl2psPrintf("font-family=\"Helvetica\" font-style=\"oblique\" font-weight=\"bold\">");
	else if(!strcmp(prim->data.text->fontname, "Courier-Bold"))
	  gl2psPrintf("font-family=\"Courier\" font-weight=\"bold\">");
	else if(!strcmp(prim->data.text->fontname, "Courier-Oblique"))
	  gl2psPrintf("font-family=\"Courier\" font-style=\"oblique\">");
	else if(!strcmp(prim->data.text->fontname, "Courier-BoldOblique"))
	  gl2psPrintf("font-family=\"Courier\" font-style=\"oblique\" font-weight=\"bold\">");
	else
	  gl2psPrintf("font-family=\"%s\">", prim->data.text->fontname);
	gl2psPrintf("%s</text>\n", prim->data.text->str);
	break;
  case GL2PS_SPECIAL :
	/* alignment contains the format for which the special output text
	   is intended */
	if(prim->data.text->alignment == GL2PS_SVG)
	  gl2psPrintf("%s\n", prim->data.text->str);
	break;
  default :
	break;
  }
}

static void gl2psPrintSVGFooter(void)
{
  gl2psPrintf("</g>\n");
  gl2psPrintf("</svg>\n");

  gl2psPrintGzipFooter();
}

static void gl2psPrintSVGBeginViewport(GLint viewport[4])
{
  GLint idx;
  char col[32];
  GLfloat rgba[4];
  int x = viewport[0], y = viewport[1], w = viewport[2], h = viewport[3];

  glRenderMode(GL_FEEDBACK);

  gl2psResetLineProperties();

  if(gl2ps->header){
	gl2psPrintSVGHeader();
	gl2ps->header = GL_FALSE;
  }

  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	if(gl2ps->colormode == GL_RGBA || gl2ps->colorsize == 0){
	  glGetFloatv(GL_COLOR_CLEAR_VALUE, rgba);
	}
	else{
	  glGetIntegerv(GL_INDEX_CLEAR_VALUE, &idx);
	  rgba[0] = gl2ps->colormap[idx][0];
	  rgba[1] = gl2ps->colormap[idx][1];
	  rgba[2] = gl2ps->colormap[idx][2];
	  rgba[3] = 1.0F;
	}
	gl2psSVGGetColorString(rgba, col);
	gl2psPrintf("<polygon fill=\"%s\" points=\"%d,%d %d,%d %d,%d %d,%d\" ", col,
				x, gl2ps->viewport[3] - y,
				x + w, gl2ps->viewport[3] - y,
				x + w, gl2ps->viewport[3] - (y + h),
				x, gl2ps->viewport[3] - (y + h));
	gl2psPrintf("shape-rendering=\"crispEdges\"/>\n");
  }

  gl2psPrintf("<clipPath id=\"cp%d%d%d%d\">\n", x, y, w, h);
  gl2psPrintf("  <polygon points=\"%d,%d %d,%d %d,%d %d,%d\"/>\n",
			  x, gl2ps->viewport[3] - y,
			  x + w, gl2ps->viewport[3] - y,
			  x + w, gl2ps->viewport[3] - (y + h),
			  x, gl2ps->viewport[3] - (y + h));
  gl2psPrintf("</clipPath>\n");
  gl2psPrintf("<g clip-path=\"url(#cp%d%d%d%d)\">\n", x, y, w, h);
}

static GLint gl2psPrintSVGEndViewport(void)
{
  GLint res;

  res = gl2psPrintPrimitives();
  gl2psPrintf("</g>\n");
  return res;
}

static void gl2psPrintSVGFinalPrimitive(void)
{
  /* End any remaining line, if any */
  gl2psEndSVGLine();
}

/* definition of the SVG backend */

static GL2PSbackend gl2psSVG = {
  gl2psPrintSVGHeader,
  gl2psPrintSVGFooter,
  gl2psPrintSVGBeginViewport,
  gl2psPrintSVGEndViewport,
  gl2psPrintSVGPrimitive,
  gl2psPrintSVGFinalPrimitive,
  "svg",
  "Scalable Vector Graphics"
};

/*********************************************************************
 *
 * PGF routines
 *
 *********************************************************************/

static void gl2psPrintPGFColor(GL2PSrgba rgba)
{
  if(!gl2psSameColor(gl2ps->lastrgba, rgba)){
	gl2psSetLastColor(rgba);
	fprintf(gl2ps->stream, "\\color[rgb]{%f,%f,%f}\n", rgba[0], rgba[1], rgba[2]);
  }
}

static void gl2psPrintPGFHeader(void)
{
  time_t now;

  time(&now);

  fprintf(gl2ps->stream,
		  "%% Title: %s\n"
		  "%% Creator: GL2PS %d.%d.%d%s, %s\n"
		  "%% For: %s\n"
		  "%% CreationDate: %s",
		  gl2ps->title, GL2PS_MAJOR_VERSION, GL2PS_MINOR_VERSION,
		  GL2PS_PATCH_VERSION, GL2PS_EXTRA_VERSION, GL2PS_COPYRIGHT,
		  gl2ps->producer, ctime(&now));

  fprintf(gl2ps->stream, "\\begin{pgfpicture}\n");
  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	gl2psPrintPGFColor(gl2ps->bgcolor);
	fprintf(gl2ps->stream,
			"\\pgfpathrectanglecorners{"
			"\\pgfpoint{%dpt}{%dpt}}{\\pgfpoint{%dpt}{%dpt}}\n"
			"\\pgfusepath{fill}\n",
			(int)gl2ps->viewport[0], (int)gl2ps->viewport[1],
			(int)gl2ps->viewport[2], (int)gl2ps->viewport[3]);
  }
}

static void gl2psPrintPGFDash(GLushort pattern, GLint factor)
{
  int i, n, array[10];

  if(pattern == gl2ps->lastpattern && factor == gl2ps->lastfactor)
	return;

  gl2ps->lastpattern = pattern;
  gl2ps->lastfactor = factor;

  if(!pattern || !factor){
	/* solid line */
	fprintf(gl2ps->stream, "\\pgfsetdash{}{0pt}\n");
  }
  else{
	gl2psParseStipplePattern(pattern, factor, &n, array);
	fprintf(gl2ps->stream, "\\pgfsetdash{");
	for(i = 0; i < n; i++) fprintf(gl2ps->stream, "{%dpt}", array[i]);
	fprintf(gl2ps->stream, "}{0pt}\n");
  }
}

static const char *gl2psPGFTextAlignment(int align)
{
  switch(align){
  case GL2PS_TEXT_C  : return "center";
  case GL2PS_TEXT_CL : return "west";
  case GL2PS_TEXT_CR : return "east";
  case GL2PS_TEXT_B  : return "south";
  case GL2PS_TEXT_BR : return "south east";
  case GL2PS_TEXT_T  : return "north";
  case GL2PS_TEXT_TL : return "north west";
  case GL2PS_TEXT_TR : return "north east";
  case GL2PS_TEXT_BL :
  default            : return "south west";
  }
}

static void gl2psPrintPGFPrimitive(void *data)
{
  GL2PSprimitive *prim;

  prim = *(GL2PSprimitive**)data;

  switch(prim->type){
  case GL2PS_POINT :
	/* Points in openGL are rectangular */
	gl2psPrintPGFColor(prim->verts[0].rgba);
	if(gl2ps->options & GL2PS_SQUARE_POINTS)
	  fprintf(gl2ps->stream, "\\pgfpathrectangle{\\pgfpoint{%fpt}{%fpt}}"
			  "{\\pgfpoint{%fpt}{%fpt}}\n\\pgfusepath{fill}\n",
			  prim->verts[0].xyz[0]-0.5*prim->width,
			  prim->verts[0].xyz[1]-0.5*prim->width,
			  prim->width, prim->width);
	else
	  fprintf(gl2ps->stream, "\\pgfpathcircle{\\pgfpoint{%fpt}{%fpt}}"
			  "{%fpt}\n\\pgfusepath{fill}\n",
			  prim->verts[0].xyz[0], prim->verts[0].xyz[1], 0.5*prim->width);
	break;
  case GL2PS_LINE :
	gl2psPrintPGFColor(prim->verts[0].rgba);
	if(gl2ps->lastlinewidth != prim->width){
	  gl2ps->lastlinewidth = prim->width;
	  fprintf(gl2ps->stream, "\\pgfsetlinewidth{%fpt}\n", gl2ps->lastlinewidth);
	}
	if(gl2ps->lastlinecap != prim->linecap){
	  gl2ps->lastlinecap = prim->linecap;
	  switch (prim->linecap){
	  case GL2PS_LINE_CAP_BUTT:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "buttcap");
		break;
	  case GL2PS_LINE_CAP_ROUND:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "roundcap");
		break;
	  case GL2PS_LINE_CAP_SQUARE:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "rectcap");
		break;
	  }
	}
	if(gl2ps->lastlinejoin != prim->linejoin){
	  gl2ps->lastlinejoin = prim->linejoin;
	  switch (prim->linejoin){
	  case GL2PS_LINE_JOIN_MITER:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "miterjoin");
		break;
	  case GL2PS_LINE_JOIN_ROUND:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "roundjoin");
		break;
	  case GL2PS_LINE_JOIN_BEVEL:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "beveljoin");
		break;
	  }
	}
	gl2psPrintPGFDash(prim->pattern, prim->factor);
	fprintf(gl2ps->stream,
			"\\pgfpathmoveto{\\pgfpoint{%fpt}{%fpt}}\n"
			"\\pgflineto{\\pgfpoint{%fpt}{%fpt}}\n"
			"\\pgfusepath{stroke}\n",
			prim->verts[1].xyz[0], prim->verts[1].xyz[1],
			prim->verts[0].xyz[0], prim->verts[0].xyz[1]);
	break;
  case GL2PS_TRIANGLE :
	if(gl2ps->lastlinewidth != 0){
	  gl2ps->lastlinewidth = 0;
	  fprintf(gl2ps->stream, "\\pgfsetlinewidth{0.01pt}\n");
	}
	if(gl2ps->lastlinecap != prim->linecap){
	  gl2ps->lastlinecap = prim->linecap;
	  switch (prim->linecap){
	  case GL2PS_LINE_CAP_BUTT:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "buttcap");
		break;
	  case GL2PS_LINE_CAP_ROUND:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "roundcap");
		break;
	  case GL2PS_LINE_CAP_SQUARE:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "rectcap");
		break;
	  }
	}
	if(gl2ps->lastlinejoin != prim->linejoin){
	  gl2ps->lastlinejoin = prim->linejoin;
	  switch (prim->linejoin){
	  case GL2PS_LINE_JOIN_MITER:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "miterjoin");
		break;
	  case GL2PS_LINE_JOIN_ROUND:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "roundjoin");
		break;
	  case GL2PS_LINE_JOIN_BEVEL:
		fprintf(gl2ps->stream, "\\pgfset%s\n", "beveljoin");
		break;
	  }
	}
	gl2psPrintPGFColor(prim->verts[0].rgba);
	fprintf(gl2ps->stream,
			"\\pgfpathmoveto{\\pgfpoint{%fpt}{%fpt}}\n"
			"\\pgflineto{\\pgfpoint{%fpt}{%fpt}}\n"
			"\\pgflineto{\\pgfpoint{%fpt}{%fpt}}\n"
			"\\pgfpathclose\n"
			"\\pgfusepath{fill,stroke}\n",
			prim->verts[2].xyz[0], prim->verts[2].xyz[1],
			prim->verts[1].xyz[0], prim->verts[1].xyz[1],
			prim->verts[0].xyz[0], prim->verts[0].xyz[1]);
	break;
  case GL2PS_TEXT :
	fprintf(gl2ps->stream, "{\n\\pgftransformshift{\\pgfpoint{%fpt}{%fpt}}\n",
			prim->verts[0].xyz[0], prim->verts[0].xyz[1]);

	if(prim->data.text->angle)
	  fprintf(gl2ps->stream, "\\pgftransformrotate{%f}{", prim->data.text->angle);

	fprintf(gl2ps->stream, "\\pgfnode{rectangle}{%s}{\\fontsize{%d}{0}\\selectfont",
			gl2psPGFTextAlignment(prim->data.text->alignment),
			prim->data.text->fontsize);

	fprintf(gl2ps->stream, "\\textcolor[rgb]{%g,%g,%g}{{%s}}",
			prim->verts[0].rgba[0], prim->verts[0].rgba[1],
			prim->verts[0].rgba[2], prim->data.text->str);

	fprintf(gl2ps->stream, "}{}{\\pgfusepath{discard}}");

	if(prim->data.text->angle)
	   fprintf(gl2ps->stream, "}");

	fprintf(gl2ps->stream, "\n}\n");
	break;
  case GL2PS_SPECIAL :
	/* alignment contains the format for which the special output text
	   is intended */
	if (prim->data.text->alignment == GL2PS_PGF)
	  fprintf(gl2ps->stream, "%s\n", prim->data.text->str);
	break;
  default :
	break;
  }
}

static void gl2psPrintPGFFooter(void)
{
  fprintf(gl2ps->stream, "\\end{pgfpicture}\n");
}

static void gl2psPrintPGFBeginViewport(GLint viewport[4])
{
  GLint idx;
  GLfloat rgba[4];
  int x = viewport[0], y = viewport[1], w = viewport[2], h = viewport[3];

  glRenderMode(GL_FEEDBACK);

  gl2psResetLineProperties();

  if(gl2ps->header){
	gl2psPrintPGFHeader();
	gl2ps->header = GL_FALSE;
  }

  fprintf(gl2ps->stream, "\\begin{pgfscope}\n");
  if(gl2ps->options & GL2PS_DRAW_BACKGROUND){
	if(gl2ps->colormode == GL_RGBA || gl2ps->colorsize == 0){
	  glGetFloatv(GL_COLOR_CLEAR_VALUE, rgba);
	}
	else{
	  glGetIntegerv(GL_INDEX_CLEAR_VALUE, &idx);
	  rgba[0] = gl2ps->colormap[idx][0];
	  rgba[1] = gl2ps->colormap[idx][1];
	  rgba[2] = gl2ps->colormap[idx][2];
	  rgba[3] = 1.0F;
	}
	gl2psPrintPGFColor(rgba);
	fprintf(gl2ps->stream,
			"\\pgfpathrectangle{\\pgfpoint{%dpt}{%dpt}}"
			"{\\pgfpoint{%dpt}{%dpt}}\n"
			"\\pgfusepath{fill}\n",
			x, y, w, h);
  }

  fprintf(gl2ps->stream,
		  "\\pgfpathrectangle{\\pgfpoint{%dpt}{%dpt}}"
		  "{\\pgfpoint{%dpt}{%dpt}}\n"
		  "\\pgfusepath{clip}\n",
		  x, y, w, h);
}

static GLint gl2psPrintPGFEndViewport(void)
{
  GLint res;
  res = gl2psPrintPrimitives();
  fprintf(gl2ps->stream, "\\end{pgfscope}\n");
  return res;
}

static void gl2psPrintPGFFinalPrimitive(void)
{
}

/* definition of the PGF backend */

static GL2PSbackend gl2psPGF = {
  gl2psPrintPGFHeader,
  gl2psPrintPGFFooter,
  gl2psPrintPGFBeginViewport,
  gl2psPrintPGFEndViewport,
  gl2psPrintPGFPrimitive,
  gl2psPrintPGFFinalPrimitive,
  "tex",
  "PGF Latex Graphics"
};

/*********************************************************************
 *
 * General primitive printing routine
 *
 *********************************************************************/

/* Warning: the ordering of the backends must match the format
   #defines in gl2ps.h */

static GL2PSbackend *gl2psbackends[] = {
  &gl2psPS,  /* 0 */
  &gl2psEPS, /* 1 */
  &gl2psTEX, /* 2 */
  &gl2psPDF, /* 3 */
  &gl2psSVG, /* 4 */
  &gl2psPGF  /* 5 */
};

static void gl2psComputeTightBoundingBox(void *data)
{
  GL2PSprimitive *prim;
  int i;

  prim = *(GL2PSprimitive**)data;

  for(i = 0; i < prim->numverts; i++){
	if(prim->verts[i].xyz[0] < gl2ps->viewport[0])
	  gl2ps->viewport[0] = (GLint)prim->verts[i].xyz[0];
	if(prim->verts[i].xyz[0] > gl2ps->viewport[2])
	  gl2ps->viewport[2] = (GLint)(prim->verts[i].xyz[0] + 0.5F);
	if(prim->verts[i].xyz[1] < gl2ps->viewport[1])
	  gl2ps->viewport[1] = (GLint)prim->verts[i].xyz[1];
	if(prim->verts[i].xyz[1] > gl2ps->viewport[3])
	  gl2ps->viewport[3] = (GLint)(prim->verts[i].xyz[1] + 0.5F);
  }
}

static GLint gl2psPrintPrimitives(void)
{
  GL2PSbsptree *root;
  GL2PSxyz eye = {0.0F, 0.0F, 100.0F * GL2PS_ZSCALE};
  GLint used = 0;

  if ((gl2ps->options & GL2PS_NO_OPENGL_CONTEXT) == GL2PS_NONE) {
	used = glRenderMode(GL_RENDER);
  }

  if(used < 0){
	gl2psMsg(GL2PS_INFO, "OpenGL feedback buffer overflow");
	return GL2PS_OVERFLOW;
  }

  if(used > 0)
	gl2psParseFeedbackBuffer(used);

  gl2psRescaleAndOffset();

  if(gl2ps->header){
	if(gl2psListNbr(gl2ps->primitives) &&
	   (gl2ps->options & GL2PS_TIGHT_BOUNDING_BOX)){
	  gl2ps->viewport[0] = gl2ps->viewport[1] = 100000;
	  gl2ps->viewport[2] = gl2ps->viewport[3] = -100000;
	  gl2psListAction(gl2ps->primitives, gl2psComputeTightBoundingBox);
	}
	(gl2psbackends[gl2ps->format]->printHeader)();
	gl2ps->header = GL_FALSE;
  }

  if(!gl2psListNbr(gl2ps->primitives)){
	/* empty feedback buffer and/or nothing else to print */
	return GL2PS_NO_FEEDBACK;
  }

  switch(gl2ps->sort){
  case GL2PS_NO_SORT :
	gl2psListAction(gl2ps->primitives, gl2psbackends[gl2ps->format]->printPrimitive);
	gl2psListAction(gl2ps->primitives, gl2psFreePrimitive);
	/* reset the primitive list, waiting for the next viewport */
	gl2psListReset(gl2ps->primitives);
	break;
  case GL2PS_SIMPLE_SORT :
	gl2psListAssignSortIds(gl2ps->primitives);
	gl2psListSort(gl2ps->primitives, gl2psCompareDepth);
	if(gl2ps->options & GL2PS_OCCLUSION_CULL){
	  gl2psListActionInverse(gl2ps->primitives, gl2psAddInImageTree);
	  gl2psFreeBspImageTree(&gl2ps->imagetree);
	}
	gl2psListAction(gl2ps->primitives, gl2psbackends[gl2ps->format]->printPrimitive);
	gl2psListAction(gl2ps->primitives, gl2psFreePrimitive);
	/* reset the primitive list, waiting for the next viewport */
	gl2psListReset(gl2ps->primitives);
	break;
  case GL2PS_BSP_SORT :
	root = (GL2PSbsptree*)gl2psMalloc(sizeof(GL2PSbsptree));
	gl2psBuildBspTree(root, gl2ps->primitives);
	if(GL_TRUE == gl2ps->boundary) gl2psBuildPolygonBoundary(root);
	if(gl2ps->options & GL2PS_OCCLUSION_CULL){
	  gl2psTraverseBspTree(root, eye, -GL2PS_EPSILON, gl2psLess,
						   gl2psAddInImageTree, 1);
	  gl2psFreeBspImageTree(&gl2ps->imagetree);
	}
	gl2psTraverseBspTree(root, eye, GL2PS_EPSILON, gl2psGreater,
						 gl2psbackends[gl2ps->format]->printPrimitive, 0);
	gl2psFreeBspTree(&root);
	/* reallocate the primitive list (it's been deleted by
	   gl2psBuildBspTree) in case there is another viewport */
	gl2ps->primitives = gl2psListCreate(500, 500, sizeof(GL2PSprimitive*));
	break;
  }
  gl2psbackends[gl2ps->format]->printFinalPrimitive();

  return GL2PS_SUCCESS;
}

static GLboolean gl2psCheckOptions(GLint options, GLint colormode)
{
  if (options & GL2PS_NO_OPENGL_CONTEXT) {
	if (options & GL2PS_DRAW_BACKGROUND) {
	  gl2psMsg(GL2PS_ERROR, "Options GL2PS_NO_OPENGL_CONTEXT and "
							"GL2PS_DRAW_BACKGROUND are incompatible.");
	  return GL_FALSE;
	}
	if (options & GL2PS_USE_CURRENT_VIEWPORT) {
	  gl2psMsg(GL2PS_ERROR, "Options GL2PS_NO_OPENGL_CONTEXT and "
							"GL2PS_USE_CURRENT_VIEWPORT are incompatible.");
	  return GL_FALSE;
	}
	if ((options & GL2PS_NO_BLENDING) == GL2PS_NONE) {
	  gl2psMsg(GL2PS_ERROR, "Option GL2PS_NO_OPENGL_CONTEXT requires "
							"option GL2PS_NO_BLENDING.");
	  return GL_FALSE;
	}
	if (colormode != GL_RGBA) {
	  gl2psMsg(GL2PS_ERROR, "Option GL2PS_NO_OPENGL_CONTEXT requires colormode "
							"to be GL_RGBA.");
	  return GL_FALSE;
	}
  }

  return GL_TRUE;
}

/*********************************************************************
 *
 * Public routines
 *
 *********************************************************************/

GL2PSDLL_API GLint gl2psBeginPage(const char *title, const char *producer,
								  GLint viewport[4], GLint format, GLint sort,
								  GLint options, GLint colormode,
								  GLint colorsize, GL2PSrgba *colormap,
								  GLint nr, GLint ng, GLint nb, GLint buffersize,
								  FILE *stream, const char *filename)
{
  GLint idx;
  int i;

  if(gl2ps){
	gl2psMsg(GL2PS_ERROR, "gl2psBeginPage called in wrong program state");
	return GL2PS_ERROR;
  }

  gl2ps = (GL2PScontext*)gl2psMalloc(sizeof(GL2PScontext));

  /* Validate options */
  if (gl2psCheckOptions(options, colormode) == GL_FALSE) {
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  if(format >= 0 && format < (GLint)(sizeof(gl2psbackends) / sizeof(gl2psbackends[0]))){
	gl2ps->format = format;
  }
  else {
	gl2psMsg(GL2PS_ERROR, "Unknown output format: %d", format);
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  switch(sort){
  case GL2PS_NO_SORT :
  case GL2PS_SIMPLE_SORT :
  case GL2PS_BSP_SORT :
	gl2ps->sort = sort;
	break;
  default :
	gl2psMsg(GL2PS_ERROR, "Unknown sorting algorithm: %d", sort);
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  if(stream){
	gl2ps->stream = stream;
  }
  else{
	gl2psMsg(GL2PS_ERROR, "Bad file pointer");
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  gl2ps->header = GL_TRUE;
  gl2ps->forcerasterpos = GL_FALSE;
  gl2ps->maxbestroot = 10;
  gl2ps->options = options;
  gl2ps->compress = NULL;
  gl2ps->imagemap_head = NULL;
  gl2ps->imagemap_tail = NULL;

  if(gl2ps->options & GL2PS_USE_CURRENT_VIEWPORT){
	glGetIntegerv(GL_VIEWPORT, gl2ps->viewport);
  }
  else{
	for(i = 0; i < 4; i++){
	  gl2ps->viewport[i] = viewport[i];
	}
  }

  if(!gl2ps->viewport[2] || !gl2ps->viewport[3]){
	gl2psMsg(GL2PS_ERROR, "Incorrect viewport (x=%d, y=%d, width=%d, height=%d)",
			 gl2ps->viewport[0], gl2ps->viewport[1],
			 gl2ps->viewport[2], gl2ps->viewport[3]);
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  gl2ps->threshold[0] = nr ? 1.0F / (GLfloat)nr : 0.064F;
  gl2ps->threshold[1] = ng ? 1.0F / (GLfloat)ng : 0.034F;
  gl2ps->threshold[2] = nb ? 1.0F / (GLfloat)nb : 0.100F;
  gl2ps->colormode = colormode;
  gl2ps->buffersize = buffersize > 0 ? buffersize : 2048 * 2048;
  for(i = 0; i < 3; i++){
	gl2ps->lastvertex.xyz[i] = -1.0F;
  }
  for(i = 0; i < 4; i++){
	gl2ps->lastvertex.rgba[i] = -1.0F;
	gl2ps->lastrgba[i] = -1.0F;
  }
  gl2ps->lastlinewidth = -1.0F;
  gl2ps->lastlinecap = 0;
  gl2ps->lastlinejoin = 0;
  gl2ps->lastpattern = 0;
  gl2ps->lastfactor = 0;
  gl2ps->imagetree = NULL;
  gl2ps->primitivetoadd = NULL;
  gl2ps->zerosurfacearea = GL_FALSE;
  gl2ps->pdfprimlist = NULL;
  gl2ps->pdfgrouplist = NULL;
  gl2ps->xreflist = NULL;

  /* get default blending mode from current OpenGL state (enabled by
	 default for SVG) */
  if ((gl2ps->options & GL2PS_NO_BLENDING) == GL2PS_NONE) {
	gl2ps->blending = (gl2ps->format == GL2PS_SVG) ? GL_TRUE
												   : glIsEnabled(GL_BLEND);
	glGetIntegerv(GL_BLEND_SRC, &gl2ps->blendfunc[0]);
	glGetIntegerv(GL_BLEND_DST, &gl2ps->blendfunc[1]);
  }
  else {
	gl2ps->blending = GL_FALSE;
  }

  if(gl2ps->colormode == GL_RGBA){
	gl2ps->colorsize = 0;
	gl2ps->colormap = NULL;
	if ((gl2ps->options & GL2PS_NO_OPENGL_CONTEXT) == GL2PS_NONE) {
	  glGetFloatv(GL_COLOR_CLEAR_VALUE, gl2ps->bgcolor);
	}
  }
  else if(gl2ps->colormode == GL_COLOR_INDEX){
	if(!colorsize || !colormap){
	  gl2psMsg(GL2PS_ERROR, "Missing colormap for GL_COLOR_INDEX rendering");
	  gl2psFree(gl2ps);
	  gl2ps = NULL;
	  return GL2PS_ERROR;
	}
	gl2ps->colorsize = colorsize;
	gl2ps->colormap = (GL2PSrgba*)gl2psMalloc(gl2ps->colorsize * sizeof(GL2PSrgba));
	memcpy(gl2ps->colormap, colormap, gl2ps->colorsize * sizeof(GL2PSrgba));
	glGetIntegerv(GL_INDEX_CLEAR_VALUE, &idx);
	gl2ps->bgcolor[0] = gl2ps->colormap[idx][0];
	gl2ps->bgcolor[1] = gl2ps->colormap[idx][1];
	gl2ps->bgcolor[2] = gl2ps->colormap[idx][2];
	gl2ps->bgcolor[3] = 1.0F;
  }
  else{
	gl2psMsg(GL2PS_ERROR, "Unknown color mode in gl2psBeginPage");
	gl2psFree(gl2ps);
	gl2ps = NULL;
	return GL2PS_ERROR;
  }

  if(!title){
	gl2ps->title = (char*)gl2psMalloc(sizeof(char));
	gl2ps->title[0] = '\0';
  }
  else{
	gl2ps->title = (char*)gl2psMalloc((strlen(title)+1)*sizeof(char));
	strcpy(gl2ps->title, title);
  }

  if(!producer){
	gl2ps->producer = (char*)gl2psMalloc(sizeof(char));
	gl2ps->producer[0] = '\0';
  }
  else{
	gl2ps->producer = (char*)gl2psMalloc((strlen(producer)+1)*sizeof(char));
	strcpy(gl2ps->producer, producer);
  }

  if(!filename){
	gl2ps->filename = (char*)gl2psMalloc(sizeof(char));
	gl2ps->filename[0] = '\0';
  }
  else{
	gl2ps->filename = (char*)gl2psMalloc((strlen(filename)+1)*sizeof(char));
	strcpy(gl2ps->filename, filename);
  }

  gl2ps->primitives = gl2psListCreate(500, 500, sizeof(GL2PSprimitive*));
  gl2ps->auxprimitives = gl2psListCreate(100, 100, sizeof(GL2PSprimitive*));

  if ((gl2ps->options & GL2PS_NO_OPENGL_CONTEXT) == GL2PS_NONE) {
	gl2ps->feedback = (GLfloat*)gl2psMalloc(gl2ps->buffersize * sizeof(GLfloat));
	glFeedbackBuffer(gl2ps->buffersize, GL_3D_COLOR, gl2ps->feedback);
	glRenderMode(GL_FEEDBACK);
  }
  else {
	gl2ps->feedback = NULL;
	gl2ps->buffersize = 0;
  }

  gl2ps->tex_scaling = 1.;

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psEndPage(void)
{
  GLint res;

  if(!gl2ps) return GL2PS_UNINITIALIZED;

  res = gl2psPrintPrimitives();

  if(res != GL2PS_OVERFLOW)
	(gl2psbackends[gl2ps->format]->printFooter)();

  fflush(gl2ps->stream);

  gl2psListDelete(gl2ps->primitives);
  gl2psListDelete(gl2ps->auxprimitives);
  gl2psFreeImagemap(gl2ps->imagemap_head);
  gl2psFree(gl2ps->colormap);
  gl2psFree(gl2ps->title);
  gl2psFree(gl2ps->producer);
  gl2psFree(gl2ps->filename);
  gl2psFree(gl2ps->feedback);
  gl2psFree(gl2ps);
  gl2ps = NULL;

  return res;
}

GL2PSDLL_API GLint gl2psBeginViewport(GLint viewport[4])
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  (gl2psbackends[gl2ps->format]->beginViewport)(viewport);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psEndViewport(void)
{
  GLint res;

  if(!gl2ps) return GL2PS_UNINITIALIZED;

  res = (gl2psbackends[gl2ps->format]->endViewport)();

  /* reset last used colors, line widths */
  gl2psResetLineProperties();

  return res;
}

GL2PSDLL_API GLint gl2psSorting(GLint mode)
{
  GLint res;

  if(!gl2ps) return GL2PS_UNINITIALIZED;

  switch(mode){
  case GL2PS_NO_SORT :
  case GL2PS_SIMPLE_SORT :
  case GL2PS_BSP_SORT :
	gl2ps->sort = mode;
	res = GL2PS_SUCCESS;
	break;
  default :
	gl2psMsg(GL2PS_ERROR, "Unknown sorting algorithm: %d", mode);
	gl2psFree(gl2ps);
	gl2ps = NULL;
	res = GL2PS_ERROR;
  }

  return res;
}

GL2PSDLL_API GLint gl2psTextOptColor(const char *str, const char *fontname,
									 GLshort fontsize, GLint alignment, GLfloat angle,
									 GL2PSrgba color)
{
  return gl2psAddText(GL2PS_TEXT, str, fontname, fontsize, alignment, angle,
					  color, GL_FALSE, 0, 0);
}

/**
 * This version of gl2psTextOptColor is used to go around the
 * fact that PDF does not support text alignment. The extra parameters
 * (blx, bly) represent the bottom left corner of the text bounding box.
 */
GL2PSDLL_API GLint gl2psTextOptColorBL(const char *str, const char *fontname,
									   GLshort fontsize, GLint alignment, GLfloat angle,
									   GL2PSrgba color, GLfloat blx, GLfloat bly)
{
  return gl2psAddText(GL2PS_TEXT, str, fontname, fontsize, alignment, angle,
					  color, GL_TRUE, blx, bly);
}

GL2PSDLL_API GLint gl2psTextOpt(const char *str, const char *fontname,
								GLshort fontsize, GLint alignment, GLfloat angle)
{
  return gl2psAddText(GL2PS_TEXT, str, fontname, fontsize, alignment, angle, NULL, GL_FALSE, 0, 0);
}

GL2PSDLL_API GLint gl2psText(const char *str, const char *fontname, GLshort fontsize)
{
  return gl2psAddText(GL2PS_TEXT, str, fontname, fontsize, GL2PS_TEXT_BL, 0.0F,
					  NULL, GL_FALSE, 0, 0);
}

GL2PSDLL_API GLint gl2psSpecial(GLint format, const char *str)
{
  return gl2psAddText(GL2PS_SPECIAL, str, "", 0, format, 0.0F, NULL, GL_FALSE, 0, 0);
}

GL2PSDLL_API GLint gl2psSpecialColor(GLint format, const char *str, GL2PSrgba rgba)
{
  return gl2psAddText(GL2PS_SPECIAL, str, "", 0, format, 0.0F, rgba, GL_FALSE, 0, 0);
}

GL2PSDLL_API GLint gl2psDrawPixels(GLsizei width, GLsizei height,
								   GLint xorig, GLint yorig,
								   GLenum format, GLenum type,
								   const void *pixels)
{
  int size, i;
  const GLfloat *piv;
  GLfloat pos[4], zoom_x, zoom_y;
  GL2PSprimitive *prim;
  GLboolean valid;

  if(!gl2ps || !pixels) return GL2PS_UNINITIALIZED;

  if((width <= 0) || (height <= 0)) return GL2PS_ERROR;

  if(gl2ps->options & GL2PS_NO_PIXMAP) return GL2PS_SUCCESS;

  if((format != GL_RGB && format != GL_RGBA) || type != GL_FLOAT){
	gl2psMsg(GL2PS_ERROR, "gl2psDrawPixels only implemented for "
			 "GL_RGB/GL_RGBA, GL_FLOAT pixels");
	return GL2PS_ERROR;
  }

  if (gl2ps->forcerasterpos) {
	pos[0] = gl2ps->rasterpos.xyz[0];
	pos[1] = gl2ps->rasterpos.xyz[1];
	pos[2] = gl2ps->rasterpos.xyz[2];
	pos[3] = 1.f;
	/* Hardcode zoom factors (for now?) */
	zoom_x = 1.f;
	zoom_y = 1.f;
  }
  else {
	glGetBooleanv(GL_CURRENT_RASTER_POSITION_VALID, &valid);
	if(GL_FALSE == valid) return GL2PS_SUCCESS; /* the primitive is culled */
	glGetFloatv(GL_CURRENT_RASTER_POSITION, pos);
	glGetFloatv(GL_ZOOM_X, &zoom_x);
	glGetFloatv(GL_ZOOM_Y, &zoom_y);
  }

  prim = (GL2PSprimitive*)gl2psMalloc(sizeof(GL2PSprimitive));
  prim->type = GL2PS_PIXMAP;
  prim->boundary = 0;
  prim->numverts = 1;
  prim->verts = (GL2PSvertex*)gl2psMalloc(sizeof(GL2PSvertex));
  prim->verts[0].xyz[0] = pos[0] + xorig;
  prim->verts[0].xyz[1] = pos[1] + yorig;
  prim->verts[0].xyz[2] = pos[2];
  prim->culled = 0;
  prim->offset = 0;
  prim->ofactor = 0.0;
  prim->ounits = 0.0;
  prim->pattern = 0;
  prim->factor = 0;
  prim->width = 1;
  if (gl2ps->forcerasterpos) {
	prim->verts[0].rgba[0] = gl2ps->rasterpos.rgba[0];
	prim->verts[0].rgba[1] = gl2ps->rasterpos.rgba[1];
	prim->verts[0].rgba[2] = gl2ps->rasterpos.rgba[2];
	prim->verts[0].rgba[3] = gl2ps->rasterpos.rgba[3];
  }
  else {
	glGetFloatv(GL_CURRENT_RASTER_COLOR, prim->verts[0].rgba);
  }
  prim->data.image = (GL2PSimage*)gl2psMalloc(sizeof(GL2PSimage));
  prim->data.image->width = width;
  prim->data.image->height = height;
  prim->data.image->zoom_x = zoom_x;
  prim->data.image->zoom_y = zoom_y;
  prim->data.image->format = format;
  prim->data.image->type = type;

  gl2ps->forcerasterpos = GL_FALSE;

  switch(format){
  case GL_RGBA:
	if(gl2ps->options & GL2PS_NO_BLENDING || !gl2ps->blending){
	  /* special case: blending turned off */
	  prim->data.image->format = GL_RGB;
	  size = height * width * 3;
	  prim->data.image->pixels = (GLfloat*)gl2psMalloc(size * sizeof(GLfloat));
	  piv = (const GLfloat*)pixels;
	  for(i = 0; i < size; ++i, ++piv){
		prim->data.image->pixels[i] = *piv;
		if(!((i + 1) % 3))
		  ++piv;
	  }
	}
	else{
	  size = height * width * 4;
	  prim->data.image->pixels = (GLfloat*)gl2psMalloc(size * sizeof(GLfloat));
	  memcpy(prim->data.image->pixels, pixels, size * sizeof(GLfloat));
	}
	break;
  case GL_RGB:
  default:
	size = height * width * 3;
	prim->data.image->pixels = (GLfloat*)gl2psMalloc(size * sizeof(GLfloat));
	memcpy(prim->data.image->pixels, pixels, size * sizeof(GLfloat));
	break;
  }

  /* If no OpenGL context, just add directly to primitives */
  if ((gl2ps->options & GL2PS_NO_OPENGL_CONTEXT) == GL2PS_NONE) {
	gl2psListAdd(gl2ps->auxprimitives, &prim);
	glPassThrough(GL2PS_DRAW_PIXELS_TOKEN);
  }
  else {
	gl2psListAdd(gl2ps->primitives, &prim);
  }

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psDrawImageMap(GLsizei width, GLsizei height,
									 const GLfloat position[3],
									 const unsigned char *imagemap){
  int size, i;
  int sizeoffloat = sizeof(GLfloat);

  if(!gl2ps || !imagemap) return GL2PS_UNINITIALIZED;

  if((width <= 0) || (height <= 0)) return GL2PS_ERROR;

  size = height + height * ((width - 1) / 8);
  glPassThrough(GL2PS_IMAGEMAP_TOKEN);
  glBegin(GL_POINTS);
  glVertex3f(position[0], position[1],position[2]);
  glEnd();
  glPassThrough((GLfloat)width);
  glPassThrough((GLfloat)height);
  for(i = 0; i < size; i += sizeoffloat){
	const float *value = (const float*)imagemap;
	glPassThrough(*value);
	imagemap += sizeoffloat;
  }
  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psEnable(GLint mode)
{
  GLint tmp;
  GLfloat tmp2;

  if(!gl2ps) return GL2PS_UNINITIALIZED;

  switch(mode){
  case GL2PS_POLYGON_OFFSET_FILL :
	glPassThrough(GL2PS_BEGIN_OFFSET_TOKEN);
	glGetFloatv(GL_POLYGON_OFFSET_FACTOR, &tmp2);
	glPassThrough(tmp2);
	glGetFloatv(GL_POLYGON_OFFSET_UNITS, &tmp2);
	glPassThrough(tmp2);
	break;
  case GL2PS_POLYGON_BOUNDARY :
	glPassThrough(GL2PS_BEGIN_BOUNDARY_TOKEN);
	break;
  case GL2PS_LINE_STIPPLE :
	glPassThrough(GL2PS_BEGIN_STIPPLE_TOKEN);
	glGetIntegerv(GL_LINE_STIPPLE_PATTERN, &tmp);
	glPassThrough((GLfloat)tmp);
	glGetIntegerv(GL_LINE_STIPPLE_REPEAT, &tmp);
	glPassThrough((GLfloat)tmp);
	break;
  case GL2PS_BLEND :
	glPassThrough(GL2PS_BEGIN_BLEND_TOKEN);
	break;
  default :
	gl2psMsg(GL2PS_WARNING, "Unknown mode in gl2psEnable: %d", mode);
	return GL2PS_WARNING;
  }

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psDisable(GLint mode)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  switch(mode){
  case GL2PS_POLYGON_OFFSET_FILL :
	glPassThrough(GL2PS_END_OFFSET_TOKEN);
	break;
  case GL2PS_POLYGON_BOUNDARY :
	glPassThrough(GL2PS_END_BOUNDARY_TOKEN);
	break;
  case GL2PS_LINE_STIPPLE :
	glPassThrough(GL2PS_END_STIPPLE_TOKEN);
	break;
  case GL2PS_BLEND :
	glPassThrough(GL2PS_END_BLEND_TOKEN);
	break;
  default :
	gl2psMsg(GL2PS_WARNING, "Unknown mode in gl2psDisable: %d", mode);
	return GL2PS_WARNING;
  }

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psPointSize(GLfloat value)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  glPassThrough(GL2PS_POINT_SIZE_TOKEN);
  glPassThrough(value);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psLineCap(GLint value)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  glPassThrough(GL2PS_LINE_CAP_TOKEN);
  glPassThrough(value);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psLineJoin(GLint value)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  glPassThrough(GL2PS_LINE_JOIN_TOKEN);
  glPassThrough(value);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psLineWidth(GLfloat value)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  glPassThrough(GL2PS_LINE_WIDTH_TOKEN);
  glPassThrough(value);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psBlendFunc(GLenum sfactor, GLenum dfactor)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  if(GL_FALSE == gl2psSupportedBlendMode(sfactor, dfactor))
	return GL2PS_WARNING;

  glPassThrough(GL2PS_SRC_BLEND_TOKEN);
  glPassThrough((GLfloat)sfactor);
  glPassThrough(GL2PS_DST_BLEND_TOKEN);
  glPassThrough((GLfloat)dfactor);

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psSetOptions(GLint options)
{
  if(!gl2ps) return GL2PS_UNINITIALIZED;

  if(gl2psCheckOptions(options, gl2ps->colormode) == GL_FALSE) {
	return GL2PS_ERROR;
  }

  gl2ps->options = options;

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psGetOptions(GLint *options)
{
  if(!gl2ps) {
	*options = 0;
	return GL2PS_UNINITIALIZED;
  }

  *options = gl2ps->options;

  return GL2PS_SUCCESS;
}

GL2PSDLL_API const char *gl2psGetFileExtension(GLint format)
{
  if(format >= 0 && format < (GLint)(sizeof(gl2psbackends) / sizeof(gl2psbackends[0])))
	return gl2psbackends[format]->file_extension;
  else
	return "Unknown format";
}

GL2PSDLL_API const char *gl2psGetFormatDescription(GLint format)
{
  if(format >= 0 && format < (GLint)(sizeof(gl2psbackends) / sizeof(gl2psbackends[0])))
	return gl2psbackends[format]->description;
  else
	return "Unknown format";
}

GL2PSDLL_API GLint gl2psGetFileFormat()
{
  if(!gl2ps) {
	return GL2PS_UNINITIALIZED;
  }

  return gl2ps->format;
}

GL2PSDLL_API GLint gl2psForceRasterPos(GL2PSvertex *vert)
{

  if(!gl2ps) {
	return GL2PS_UNINITIALIZED;
  }

  gl2ps->forcerasterpos = GL_TRUE;
  gl2ps->rasterpos.xyz[0] = vert->xyz[0];
  gl2ps->rasterpos.xyz[1] = vert->xyz[1];
  gl2ps->rasterpos.xyz[2] = vert->xyz[2];
  gl2ps->rasterpos.rgba[0] = vert->rgba[0];
  gl2ps->rasterpos.rgba[1] = vert->rgba[1];
  gl2ps->rasterpos.rgba[2] = vert->rgba[2];
  gl2ps->rasterpos.rgba[3] = vert->rgba[3];

  return GL2PS_SUCCESS;
}

GL2PSDLL_API GLint gl2psSetTexScaling(GLfloat scaling)
{

  if(!gl2ps) {
	return GL2PS_UNINITIALIZED;
  }
  gl2ps->tex_scaling = scaling;

  return GL2PS_SUCCESS;
}

/*** End of inlined file: gl2ps.c ***/


/*** Start of inlined file: qwt3d_axis.cpp ***/
#include <QOpenGLFunctions>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>

class Qwt3DAxis::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DAxis)

public:
	PrivateData(Qwt3DAxis* q)
		: q_ptr(q)
		, m_scaleNumberAnchor(Center)
		, m_beg(0.0, 0.0, 0.0)
		, m_end(0.0, 0.0, 0.0)
		, m_start(0.0)
		, m_stop(0.0)
		, m_autoStart(0.0)
		, m_autoStop(0.0)
		, m_lmaj(0.0)
		, m_lmin(0.0)
		, m_orientation(0.0, 0.0, 0.0)
		, m_majorIntervals(0)
		, m_minorIntervals(0)
		, m_lineWidth(1.0)
		, m_majLineWidth(0.9)
		, m_minLineWidth(0.5)
		, m_symtics(false)
		, m_drawNumbers(false)
		, m_drawTics(false)
		, m_drawLabel(false)
		, m_autoScale(true)
		, m_numberFont("Courier", 12)
		, m_labelFont("Courier", 14)
		, m_numberColor(0, 0, 0, 0)
		, m_numberGap(0)
		, m_labelGap(0)
	{
	}

	ANCHOR m_scaleNumberAnchor;
	Qwt3DLabel m_label;
	std::vector< Qwt3DLabel > m_markerLabel;
	Triple m_beg;
	Triple m_end;
	TripleField m_majorPos;
	TripleField m_minorPos;
	Triple m_ncubeBeg;
	Triple m_ncubeEnd;
	double m_start;
	double m_stop;
	double m_autoStart;
	double m_autoStop;
	double m_lmaj;
	double m_lmin;
	Triple m_orientation;
	int m_majorIntervals;
	int m_minorIntervals;
	double m_lineWidth;
	double m_majLineWidth;
	double m_minLineWidth;
	bool m_symtics;
	bool m_drawNumbers;
	bool m_drawTics;
	bool m_drawLabel;
	bool m_autoScale;
	QFont m_numberFont;
	QFont m_labelFont;
	RGBA m_numberColor;
	int m_numberGap;
	int m_labelGap;
	Qwt3DClonePtr< Qwt3DScale > m_scale;
};

/**
 * @brief Default constructor
 * @details Constructs an uninitialized axis with default parameters.
 */
Qwt3DAxis::Qwt3DAxis() : QWT_PIMPL_CONSTRUCT
{
	init();
}

/**
 * @brief Destructor
 */
Qwt3DAxis::~Qwt3DAxis()
{
}

/**
 * @brief Constructs an axis with specified start and end positions
 * @param beg Start position of the axis
 * @param end End position of the axis
 */
Qwt3DAxis::Qwt3DAxis(Triple beg, Triple end) : QWT_PIMPL_CONSTRUCT
{
	init();
	setPosition(beg, end);
}

void Qwt3DAxis::init()
{
	QWT_D(d);

	detachAll();

	d->m_scale = Qwt3DClonePtr< Qwt3DScale >(new Qwt3DLinearScale);

	d->m_beg = Triple(0.0, 0.0, 0.0);
	d->m_end = d->m_beg;

	d->m_majorIntervals = 0;
	d->m_minorIntervals = 0;
	setMajors(1);
	setMinors(1);
	setLimits(0, 0);

	setTicOrientation(0.0, 0.0, 0.0);
	setTicLength(0.0, 0.0);
	setColor(0.0, 0.0, 0.0);
	setLineWidth(1.0);
	d->m_symtics     = false;
	d->m_drawNumbers = false;
	d->m_drawLabel   = false;

	d->m_drawTics  = false;
	d->m_autoScale = true;
	d->m_markerLabel.clear();
	d->m_numberFont = QFont("Courier", 12);
	setLabelFont(QFont("Courier", 14));

	d->m_numberColor = RGBA(0, 0, 0, 0);

	setNumberAnchor(Center);

	d->m_numberGap = 0;
	d->m_labelGap  = 0;
}

void Qwt3DAxis::position(Triple& beg, Triple& end) const
{
	QWT_DC(d);
	beg = d->m_beg;
	end = d->m_end;
}

Triple Qwt3DAxis::begin() const
{
	QWT_DC(d);
	return d->m_beg;
}

Triple Qwt3DAxis::end() const
{
	QWT_DC(d);
	return d->m_end;
}

double Qwt3DAxis::length() const
{
	QWT_DC(d);
	return (d->m_end - d->m_beg).length();
}

void Qwt3DAxis::setPosition(const Triple& beg, const Triple& end)
{
	QWT_D(d);
	d->m_beg = beg;
	d->m_end = end;
}

void Qwt3DAxis::setMajors(int val)
{
	QWT_D(d);
	if (val == d->m_majorIntervals)
		return;

	d->m_majorIntervals = (val <= 0) ? 1 : val;
}

void Qwt3DAxis::setMinors(int val)
{
	QWT_D(d);
	if (val == d->m_minorIntervals)
		return;

	d->m_minorIntervals = (val <= 0) ? 1 : val;
}

void Qwt3DAxis::setTicLength(double majorl, double minorl)
{
	QWT_D(d);
	d->m_lmaj = majorl;
	d->m_lmin = minorl;
}

void Qwt3DAxis::ticLength(double& majorl, double& minorl) const
{
	QWT_DC(d);
	majorl = d->m_lmaj;
	minorl = d->m_lmin;
}

void Qwt3DAxis::setTicOrientation(double tx, double ty, double tz)
{
	setTicOrientation(Triple(tx, ty, tz));
}

void Qwt3DAxis::setTicOrientation(const Triple& val)
{
	QWT_D(d);
	d->m_orientation = val;
	d->m_orientation.normalize();
}

Triple Qwt3DAxis::ticOrientation() const
{
	QWT_DC(d);
	return d->m_orientation;
}

void Qwt3DAxis::setSymmetricTics(bool b)
{
	QWT_D(d);
	d->m_symtics = b;
}

void Qwt3DAxis::setLineWidth(double val, double majfac, double minfac)
{
	QWT_D(d);
	d->m_lineWidth    = val;
	d->m_majLineWidth = majfac * d->m_lineWidth;
	d->m_minLineWidth = minfac * d->m_lineWidth;
}

double Qwt3DAxis::lineWidth() const
{
	QWT_DC(d);
	return d->m_lineWidth;
}

double Qwt3DAxis::majLineWidth() const
{
	QWT_DC(d);
	return d->m_majLineWidth;
}

double Qwt3DAxis::minLineWidth() const
{
	QWT_DC(d);
	return d->m_minLineWidth;
}

void Qwt3DAxis::setLimits(double start, double stop)
{
	QWT_D(d);
	d->m_start = start;
	d->m_stop  = stop;
}

void Qwt3DAxis::limits(double& start, double& stop) const
{
	QWT_DC(d);
	start = d->m_start;
	stop  = d->m_stop;
}

int Qwt3DAxis::majors() const
{
	QWT_DC(d);
	return d->m_majorIntervals;
}

int Qwt3DAxis::minors() const
{
	QWT_DC(d);
	return d->m_minorIntervals;
}

TripleField const& Qwt3DAxis::majorPositions() const
{
	QWT_DC(d);
	return d->m_majorPos;
}

TripleField const& Qwt3DAxis::minorPositions() const
{
	QWT_DC(d);
	return d->m_minorPos;
}

void Qwt3DAxis::setLabel(bool val)
{
	QWT_D(d);
	d->m_drawLabel = val;
}

void Qwt3DAxis::adjustLabel(int val)
{
	QWT_D(d);
	d->m_labelGap = val;
}

void Qwt3DAxis::setScaling(bool val)
{
	QWT_D(d);
	d->m_drawTics = val;
}

bool Qwt3DAxis::scaling() const
{
	QWT_DC(d);
	return d->m_drawTics;
}

void Qwt3DAxis::setNumbers(bool val)
{
	QWT_D(d);
	d->m_drawNumbers = val;
}

bool Qwt3DAxis::numbers() const
{
	QWT_DC(d);
	return d->m_drawNumbers;
}

RGBA Qwt3DAxis::numberColor() const
{
	QWT_DC(d);
	return d->m_numberColor;
}

QFont const& Qwt3DAxis::numberFont() const
{
	QWT_DC(d);
	return d->m_numberFont;
}

QFont const& Qwt3DAxis::labelFont() const
{
	QWT_DC(d);
	return d->m_labelFont;
}

void Qwt3DAxis::setNumberAnchor(ANCHOR a)
{
	QWT_D(d);
	d->m_scaleNumberAnchor = a;
}

void Qwt3DAxis::adjustNumbers(int val)
{
	QWT_D(d);
	d->m_numberGap = val;
}

void Qwt3DAxis::setAutoScale(bool val)
{
	QWT_D(d);
	d->m_autoScale = val;
}

bool Qwt3DAxis::autoScale() const
{
	QWT_DC(d);
	return d->m_autoScale;
}

void Qwt3DAxis::setNumberFont(QString const& family, int pointSize, int weight, bool italic)
{
	QWT_D(d);
	d->m_numberFont = QFont(family, pointSize, weight, italic);
}

void Qwt3DAxis::setNumberFont(QFont const& font)
{
	QWT_D(d);
	d->m_numberFont = font;
}

void Qwt3DAxis::setNumberColor(RGBA col)
{
	QWT_D(d);
	d->m_numberColor = col;
}

void Qwt3DAxis::setLabelFont(QString const& family, int pointSize, int weight, bool italic)
{
	QWT_D(d);
	d->m_labelFont = QFont(family, pointSize, weight, italic);
	d->m_label.setFont(family, pointSize, weight, italic);
}

void Qwt3DAxis::setLabelFont(QFont const& font)
{
	setLabelFont(font.family(), font.pointSize(), font.weight(), font.italic());
}

void Qwt3DAxis::setLabelString(QString const& name)
{
	QWT_D(d);
	d->m_label.setString(name);
	// Setting a title implies the intent to show it; label drawing is
	// off by default and was easy to leave off silently.
	if (!name.isEmpty())
		d->m_drawLabel = true;
}

/**
 * @brief Returns whether the axis title is drawn
 * @return True after setLabel(true) or after setting a non-empty label string
 */
bool Qwt3DAxis::label() const
{
	QWT_DC(d);
	return d->m_drawLabel;
}

/**
 * @brief 返回轴标签文本
 * @return 标签字符串
 */
QString Qwt3DAxis::labelString() const
{
	QWT_DC(d);
	return d->m_label.string();
}

void Qwt3DAxis::setLabelPosition(const Triple& pos, ANCHOR an)
{
	QWT_D(d);
	d->m_label.setPosition(pos, an);
}

void Qwt3DAxis::setLabelColor(RGBA col)
{
	QWT_D(d);
	d->m_label.setColor(col);
}

/**
 * @brief 返回轴标签颜色
 * @return RGBA 颜色值
 * @details 委托到内部 Qwt3DLabel 的 color() getter（Qwt3DDrawable 的公有 getter）。
 *          setLabelColor() 通过 d->m_label.setColor(col) 设置，
 *          此处返回 d->m_label.color()。
 *          Qwt3DDrawable::color 是 protected 成员，Qwt3DAxis 和 Qwt3DLabel 是兄弟关系，
 *          C++ 规则下 Qwt3DAxis 不能直接通过 Qwt3DLabel 对象访问 protected 成员，
 *          必须使用公有 color() getter。
 */
RGBA Qwt3DAxis::labelColor() const
{
	QWT_DC(d);
	return d->m_label.color();
}

void Qwt3DAxis::setScale(Qwt3DScale* val)
{
	QWT_D(d);
	d->m_scale = Qwt3DClonePtr< Qwt3DScale >(val);
}

/**
 * @brief Returns the active scale object
 * @return Const pointer to the scale clone stored by setScale()
 */
const Qwt3DScale* Qwt3DAxis::scale() const
{
	QWT_DC(d);
	return &*d->m_scale;
}

void Qwt3DAxis::setScale(SCALETYPE val)
{
	switch (val) {
	case LINEARSCALE:
		setScale(new Qwt3DLinearScale);
		break;
	case LOG10SCALE:
		setScale(new Qwt3DLogScale);
		setMinors(9);
		break;
	default:
		break;
	}
}

/**
 * @brief Helper: draws a set of line segments using VBO + line shader
 * @param ctx Render context providing shader and matrices
 * @param vertices Interleaved vertex data: 7 floats per vertex (pos.xyz + color.rgba)
 * @param lineWidth Line width in pixels (TODO: may not be supported > 1.0 in Core Profile)
 */
void Qwt3DAxis::drawLines(const Qwt3DRenderContext& ctx, const QVector<float>& vertices, double lineWidth)
{
	if (vertices.isEmpty())
		return;

	if (ctx.vectorExport) {
		// gl2ps captures from the feedback buffer, where the shader colors are
		// invisible: emit the lines with explicit per vertex colors instead
		qwt3dEmitVerticesForVectorExport(GL_LINES, vertices.constData(), vertices.size() / 7,
										 nullptr, 0, nullptr,
										 ctx.modelView.constData(), ctx.projection.constData());
		return;
	}

	auto* shader = ctx.lineShader;
	if (!shader)
		return;

	auto* f = QOpenGLContext::currentContext()->functions();

	// TODO: glLineWidth > 1.0 is not guaranteed in Core Profile (Plan B)
	f->glLineWidth(static_cast< GLfloat >(std::max(1.0, lineWidth)));

	QOpenGLBuffer vbo(QOpenGLBuffer::VertexBuffer);
	vbo.create();
	vbo.bind();
	vbo.allocate(vertices.constData(), vertices.size() * sizeof(float));

	shader->bind();
	shader->setUniformValue("uModelView", ctx.modelView);
	shader->setUniformValue("uProjection", ctx.projection);

	int stride = 7 * sizeof(float);
	shader->enableAttributeArray(0);
	shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
	shader->enableAttributeArray(1);
	shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 4, stride);

	f->glDrawArrays(GL_LINES, 0, vertices.size() / 7);

	shader->disableAttributeArray(0);
	shader->disableAttributeArray(1);
	shader->release();
	vbo.release();
	vbo.destroy();
}

/**
 * @brief Draws the axis including base line, tics, and label
 * @param ctx Render context providing shaders, matrices, and coordinate conversion
 * @details Uses VBO + line shader for line geometry. Labels are drawn
 *          via Qwt3DLabel::draw() which uses its own texture-based rendering.
 */
void Qwt3DAxis::draw(const Qwt3DRenderContext& ctx)
{
	// Draw children first
	Qwt3DDrawable::draw(ctx);

	QWT_D(d);

	// Collect and draw base line
	{
		QVector<float> verts;
		// vertex: pos.xyz(3) + color.rgba(4) = 7 floats
		float r = static_cast< float >(m_color.r);
		float g = static_cast< float >(m_color.g);
		float b = static_cast< float >(m_color.b);
		float a = static_cast< float >(m_color.a);
		verts << static_cast< float >(d->m_beg.x) << static_cast< float >(d->m_beg.y) << static_cast< float >(d->m_beg.z) << r << g << b << a;
		verts << static_cast< float >(d->m_end.x) << static_cast< float >(d->m_end.y) << static_cast< float >(d->m_end.z) << r << g << b << a;
		drawLines(ctx, verts, d->m_lineWidth);
	}

	drawTics(ctx);
	drawLabel(ctx);
}

void Qwt3DAxis::drawLabel(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	if (!d->m_drawLabel)
		return;

	Triple diff   = end() - begin();
	Triple center = begin() + diff / 2;

	Triple bnumber = biggestNumberString(ctx);

	switch (d->m_scaleNumberAnchor) {
	case BottomLeft:
	case TopLeft:
	case CenterLeft:
		bnumber.y = 0;
		break;
	case BottomRight:
	case TopRight:
	case CenterRight:
		bnumber.x = -bnumber.x;
		bnumber.y = 0;
		break;
	case TopCenter:
		bnumber.x = 0;
		bnumber.y = -bnumber.y;
		break;
	case BottomCenter:
		bnumber.x = 0;
		break;
	default:
		break;
	}

	QPointF screen = ctx.worldToScreen(center + ticOrientation() * d->m_lmaj);
	Triple pos = ctx.screenToWorld(screen + QPointF(bnumber.x, bnumber.y));
	setLabelPosition(pos, d->m_scaleNumberAnchor);

	d->m_label.adjust(d->m_labelGap);
	d->m_label.draw(ctx);
}

void Qwt3DAxis::drawBase(const Qwt3DRenderContext& ctx)
{
	// Base line is now drawn directly in draw() via drawLines()
	// This method is kept for API compatibility but does nothing
	(void)ctx;
}

bool Qwt3DAxis::prepTicCalculation(Triple& startpoint)
{
	QWT_D(d);

	if (isPracticallyZero(d->m_start, d->m_stop))
		return false;

	d->m_autoStart = d->m_start;
	d->m_autoStop  = d->m_stop;

	if (autoScale()) {
		setMajors(d->m_scale->autoscale(d->m_autoStart, d->m_autoStop, d->m_start, d->m_stop, majors()));
		if (isPracticallyZero(d->m_autoStart, d->m_autoStop))
			return false;
	}

	d->m_scale->setLimits(d->m_start, d->m_stop);
	d->m_scale->setMajors(majors());
	d->m_scale->setMinors(minors());
	d->m_scale->setMajorLimits(d->m_autoStart, d->m_autoStop);
	d->m_scale->calculate();

	startpoint = d->m_end - d->m_beg;

	d->m_majorPos.clear();
	d->m_minorPos.clear();

	return true;
}

void Qwt3DAxis::recalculateTics()
{
	QWT_D(d);

	Triple runningpoint;
	if (false == prepTicCalculation(runningpoint))
		return;

	unsigned int i;

	const auto& majorsVec = d->m_scale->majorTicks();
	const auto& minorsVec = d->m_scale->minorTicks();
	for (i = 0; i != majorsVec.size(); ++i) {
		double t = (majorsVec[ i ] - d->m_start) / (d->m_stop - d->m_start);
		d->m_majorPos.push_back(d->m_beg + t * runningpoint);
	}
	for (i = 0; i != minorsVec.size(); ++i) {
		double t = (minorsVec[ i ] - d->m_start) / (d->m_stop - d->m_start);
		d->m_minorPos.push_back(d->m_beg + t * runningpoint);
	}
}

void Qwt3DAxis::drawTics(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	Triple runningpoint;
	if (!d->m_drawTics || false == prepTicCalculation(runningpoint))
		return;

	unsigned int i;
	Triple nadir;

	const auto& majorsVec = d->m_scale->majorTicks();
	const auto& minorsVec = d->m_scale->minorTicks();
	d->m_markerLabel.resize(majorsVec.size());

	float r = static_cast< float >(m_color.r);
	float g = static_cast< float >(m_color.g);
	float b = static_cast< float >(m_color.b);
	float a = static_cast< float >(m_color.a);

	// Collect and draw major tics
	{
		QVector<float> verts;
		for (i = 0; i != majorsVec.size(); ++i) {
			double t = (majorsVec[ i ] - d->m_start) / (d->m_stop - d->m_start);
			nadir    = d->m_beg + t * runningpoint;
			d->m_majorPos.push_back(nadir);

			double ilen = (d->m_symtics) ? -d->m_lmaj : 0.0;
			Triple p1 = nadir + ilen * d->m_orientation;
			Triple p2 = nadir + d->m_lmaj * d->m_orientation;
			verts << static_cast< float >(p1.x) << static_cast< float >(p1.y) << static_cast< float >(p1.z) << r << g << b << a;
			verts << static_cast< float >(p2.x) << static_cast< float >(p2.y) << static_cast< float >(p2.z) << r << g << b << a;
		}
		drawLines(ctx, verts, d->m_majLineWidth);

		// Draw tic labels
		for (i = 0; i != majorsVec.size(); ++i) {
			double t = (majorsVec[ i ] - d->m_start) / (d->m_stop - d->m_start);
			nadir    = d->m_beg + t * runningpoint;
			drawTicLabel(ctx, nadir + 1.2 * d->m_lmaj * d->m_orientation, static_cast< int >(i));
		}
	}

	// Collect and draw minor tics
	{
		QVector<float> verts;
		for (i = 0; i != minorsVec.size(); ++i) {
			double t = (minorsVec[ i ] - d->m_start) / (d->m_stop - d->m_start);
			nadir    = d->m_beg + t * runningpoint;
			d->m_minorPos.push_back(nadir);

			double ilen = (d->m_symtics) ? -d->m_lmin : 0.0;
			Triple p1 = nadir + ilen * d->m_orientation;
			Triple p2 = nadir + d->m_lmin * d->m_orientation;
			verts << static_cast< float >(p1.x) << static_cast< float >(p1.y) << static_cast< float >(p1.z) << r << g << b << a;
			verts << static_cast< float >(p2.x) << static_cast< float >(p2.y) << static_cast< float >(p2.z) << r << g << b << a;
		}
		drawLines(ctx, verts, d->m_minLineWidth);
	}
}

void Qwt3DAxis::drawTicLabel(const Qwt3DRenderContext& ctx, Triple pos, int mtic)
{
	QWT_D(d);

	if (!d->m_drawNumbers || (mtic < 0) || mtic >= static_cast< int >(d->m_markerLabel.size()))
		return;

	d->m_markerLabel[ mtic ].setFont(
		d->m_numberFont.family(), d->m_numberFont.pointSize(), d->m_numberFont.weight(), d->m_numberFont.italic());
	d->m_markerLabel[ mtic ].setColor(d->m_numberColor);
	d->m_markerLabel[ mtic ].setString(d->m_scale->ticLabel(mtic));
	d->m_markerLabel[ mtic ].setPosition(pos, d->m_scaleNumberAnchor);
	d->m_markerLabel[ mtic ].adjust(d->m_numberGap);
	d->m_markerLabel[ mtic ].draw(ctx);
}

Triple Qwt3DAxis::drawTic(Triple nadir, double length)
{
	// This method is no longer used for direct GL drawing.
	// Tic geometry is now collected and drawn via drawLines() in drawTics().
	// Kept for API compatibility — returns the nadir position.
	QWT_D(d);
	(void)length;
	(void)d;
	return nadir;
}

Triple Qwt3DAxis::biggestNumberString(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	Triple ret;

	size_t size = d->m_markerLabel.size();

	for (unsigned i = 0; i != size; ++i) {
		QPointF first = ctx.worldToScreen(d->m_markerLabel[ i ].first());
		QPointF second = ctx.worldToScreen(d->m_markerLabel[ i ].second());

		double width = fabs(second.x() - first.x());
		double height = fabs(second.y() - first.y());

		if (width > ret.x)
			ret.x = width + d->m_markerLabel[ i ].gap();
		if (height > ret.y)
			ret.y = height + d->m_markerLabel[ i ].gap();
	}
	return ret;
}

/*** End of inlined file: qwt3d_axis.cpp ***/


/*** Start of inlined file: qwt3d_color.cpp ***/
#include <qcolor.h>
#include <qstring.h>

class Qwt3DStandardColor::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DStandardColor)

public:
	PrivateData(Qwt3DStandardColor* q) : q_ptr(q)
	{
	}

	ColorVector m_colors;
	QString m_presetName;
	double m_alpha = 1.0;
};

/**
 * @brief Constructs a Qwt3DStandardColor object
 * @param size Number of color entries in the color vector
 * @details Creates a standard color mapping with the specified size and resets
 *          the color vector to default gradient values. The z-range used for
 *          color normalization is pushed in by the owning Qwt3DPlotItem via
 *          setActiveRange() (defaults to [0, 1] until set).
 */
Qwt3DStandardColor::Qwt3DStandardColor(unsigned size) : QWT_PIMPL_CONSTRUCT
{
	reset(size);
}

Qwt3DStandardColor::~Qwt3DStandardColor() = default;

/**
 * @brief Resets the color vector to the default colormap
 * @param size Number of color entries to generate
 * @details Creates a color vector of the given size sampled from the viridis
 *          colormap, the modern perceptually-uniform default.
 */
void Qwt3DStandardColor::reset(unsigned size)
{
	setPreset(QStringLiteral("viridis"), size);
}

/**
 * @brief Assigns a new ColorVector
 * @param cv The new color vector (also overwrites the constructor's size argument)
 * @details This is a silent mutation: the owning Qwt3DPlotItem is not notified.
 *          Call Qwt3DSurface::invalidateColors() afterwards to trigger a VBO
 *          rebuild.
 */
void Qwt3DStandardColor::setColorVector(ColorVector const& cv)
{
	QWT_D(d);
	d->m_presetName.clear();
	d->m_colors = cv;
}

/**
 * @brief Sets the alpha value for all colors
 * @param a Alpha value (0.0 to 1.0)
 * @details Silent mutation: call Qwt3DSurface::invalidateColors() to rebuild.
 */
void Qwt3DStandardColor::setAlpha(double a)
{
	QWT_D(d);
	if (a < 0 || a > 1)
		return;

	d->m_alpha = a;

	RGBA elem;

	for (unsigned int i = 0; i != d->m_colors.size(); ++i) {
		elem             = d->m_colors[ i ];
		elem.a           = a;
		d->m_colors[ i ] = elem;
	}
}

/**
 * @brief Creates color vector for Qwt3DColorLegend - essentially a copy from the internal vector
 * @param vec The vector to fill
 * @return Reference to the filled color vector
 */
ColorVector& Qwt3DStandardColor::createVector(ColorVector& vec)
{
	QWT_D(d);
	vec = d->m_colors;
	return vec;
}

/**
 * @brief Returns the color for a given z value
 * @param z The z coordinate value for color lookup
 * @return RGBA color corresponding to the z value
 * @details Maps the z value to a color index based on the active z-range
 *          pushed in by the owning Qwt3DPlotItem via setActiveRange().
 */
RGBA Qwt3DStandardColor::operator()(double, double, double z) const
{
	QWT_DC(d);
	const double zMin = activeZMin();
	const double zMax = activeZMax();
	int index = static_cast< int >((d->m_colors.size() - 1) * (z - zMin) / (zMax - zMin));
	if (index < 0)
		index = 0;
	if (static_cast< unsigned int >(index) > d->m_colors.size() - 1)
		index = static_cast< int >(d->m_colors.size() - 1);
	return d->m_colors[ index ];
}

/**
 * @brief Set colormap from a preset name
 * @param presetName Name of the colormap preset (e.g. "viridis", "plasma", "jet")
 * @param size Number of color stops to sample from the colormap
 * @details Uses QwtColorMapPreset to create a QwtLinearColorMap and samples it
 *          at the specified number of points to fill the internal color vector.
 */
void Qwt3DStandardColor::setPreset(const QString& presetName, unsigned size)
{
	QWT_D(d);

	d->m_presetName = presetName;

	auto colorMap = QwtColorMapPreset::create(presetName);

	d->m_colors.resize(size);
	for (unsigned i = 0; i < size; ++i) {
		const double t     = (size > 1) ? static_cast< double >(i) / (size - 1) : 0.5;
		const QColor color = colorMap->color(0.0, 1.0, t);

		RGBA rgba;
		rgba.r = color.redF();
		rgba.g = color.greenF();
		rgba.b = color.blueF();
		rgba.a = color.alphaF();

		d->m_colors[ i ] = rgba;
	}
}

/**
 * @brief 返回当前 preset 名称
 * @return preset 名称字符串，如果通过 setColorVector() 设置则返回空字符串
 */
QString Qwt3DStandardColor::presetName() const
{
	QWT_DC(d);
	return d->m_presetName;
}

/**
 * @brief 返回颜色向量中的颜色数量
 * @return 颜色数量
 */
unsigned Qwt3DStandardColor::colorCount() const
{
	QWT_DC(d);
	return static_cast< unsigned >(d->m_colors.size());
}

/**
 * @brief 返回上次 setAlpha() 设置的 alpha 值
 * @return alpha 值（0.0 ~ 1.0），默认 1.0
 */
double Qwt3DStandardColor::alpha() const
{
	QWT_DC(d);
	return d->m_alpha;
}

/*** End of inlined file: qwt3d_color.cpp ***/


/*** Start of inlined file: qwt3d_coordsys.cpp ***/
#include <QOpenGLFunctions>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>

#include <cmath>

using namespace std;

class Qwt3DCoordinateSystem::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DCoordinateSystem)

public:
	PrivateData(Qwt3DCoordinateSystem* p)
		: q_ptr(p)
		, m_style(BOX)
		, m_smooth(true)
		, m_autodecoration(true)
		, m_majorgridlines(false)
		, m_minorgridlines(false)
		, m_sides(0)
		, m_tickPosition(TICK_BOTTOM)
		, m_interiorMajor(false)
		, m_interiorMinor(false)
		, m_interiorSides(NO_INTERIOR)
		, m_interiorMajWidth(0.5)
		, m_interiorMinWidth(0.3)
	{
	}

	Triple m_first, m_second;
	COORDSTYLE m_style;
	RGBA m_axesColor;
	RGBA m_numberColor;
	RGBA m_labelColor;
	RGBA m_gridlinecolor;
	bool m_smooth;
	bool m_autodecoration;
	bool m_majorgridlines, m_minorgridlines;
	int m_sides;
	TICKPOSITION m_tickPosition;
	bool m_interiorMajor, m_interiorMinor;
	int m_interiorSides;
	RGBA m_interiorGridColor;
	double m_interiorMajWidth, m_interiorMinWidth;

	// Tic-length model: automatic per-axis derivation (scale-based) by default,
	// or an explicit manual override that survives init() (data changes).
	double m_ticLengthScale = 0.015;   // auto: fraction of per-axis perpendicular range
	bool m_manualTicLength = false;     // user set an explicit length via setTicLength()
	double m_manualMajorTic = 0.0;
	double m_manualMinorTic = 0.0;
};

Qwt3DCoordinateSystem::Qwt3DCoordinateSystem(Triple first, Triple second, COORDSTYLE st) : QWT_PIMPL_CONSTRUCT
{
	axes = std::vector< Qwt3DAxis >(12);
	setStyle(st);
	init(first, second);

	setAxesColor(RGBA(0, 0, 0, 1));
	setGridLinesColor(RGBA(0.2, 0.2, 0.2, 1));
	setNumberFont("Courier", 12);
	setNumberColor(RGBA(0, 0, 0));
	setLabelFont("Courier", 14, QFont::Bold);
	setGridLines(false, false);
	setInteriorGridLinesColor(RGBA(0.6, 0.6, 0.6, 0.5));
}

Qwt3DCoordinateSystem::~Qwt3DCoordinateSystem()
{
	destroy();
}

void Qwt3DCoordinateSystem::destroy()
{
	// NOTE: axis titles are user configuration. init() calls destroy() on
	// every coordinate system recreation (for items with a drifting hull:
	// every data update), so clearing the label strings here silently
	// removed the X/Y/Z axis titles from live plots.
	detachAll();
}

void Qwt3DCoordinateSystem::init(Triple first, Triple second)
{
	QWT_D(d);

	destroy();

	// NOTE: the per-axis scale objects are user configuration (scale type,
	// Qwt3DTextScale labels, ...) and are created by the Qwt3DAxis ctor.
	// init() rebuilds geometry only; resetting the scales here would silently
	// discard user settings on every coordinate system recreation (which for
	// items with a drifting hull happens on every data update).

	Triple dv = second - first;

	setPosition(first, second);

	axes[ X1 ].setPosition(first, first + Triple(dv.x, 0, 0));
	axes[ Y1 ].setPosition(first, first + Triple(0, dv.y, 0));
	axes[ Z1 ].setPosition(first + Triple(0, dv.y, 0), first + Triple(0, dv.y, dv.z));
	axes[ X1 ].setTicOrientation(0, -1, 0);
	axes[ Y1 ].setTicOrientation(-1, 0, 0);
	axes[ Z1 ].setTicOrientation(-1, 0, 0);

	axes[ X1 ].setLimits(first.x, second.x);
	axes[ X2 ].setLimits(first.x, second.x);
	axes[ X3 ].setLimits(first.x, second.x);
	axes[ X4 ].setLimits(first.x, second.x);

	axes[ Y1 ].setLimits(first.y, second.y);
	axes[ Y2 ].setLimits(first.y, second.y);
	axes[ Y3 ].setLimits(first.y, second.y);
	axes[ Y4 ].setLimits(first.y, second.y);

	axes[ Z1 ].setLimits(first.z, second.z);
	axes[ Z2 ].setLimits(first.z, second.z);
	axes[ Z3 ].setLimits(first.z, second.z);
	axes[ Z4 ].setLimits(first.z, second.z);

	axes[ X2 ].setPosition(first + Triple(0, 0, dv.z), first + Triple(dv.x, 0, dv.z));
	axes[ X3 ].setPosition(first + Triple(0, dv.y, dv.z), second);
	axes[ X4 ].setPosition(first + Triple(0, dv.y, 0), first + Triple(dv.x, dv.y, 0));
	axes[ X2 ].setTicOrientation(0, -1, 0);
	axes[ X3 ].setTicOrientation(0, 1, 0);
	axes[ X4 ].setTicOrientation(0, 1, 0);

	axes[ Y2 ].setPosition(first + Triple(dv.x, 0, 0), first + Triple(dv.x, dv.y, 0));
	axes[ Y3 ].setPosition(first + Triple(dv.x, 0, dv.z), second);
	axes[ Y4 ].setPosition(first + Triple(0, 0, dv.z), first + Triple(0, dv.y, dv.z));
	axes[ Y2 ].setTicOrientation(1, 0, 0);
	axes[ Y3 ].setTicOrientation(1, 0, 0);
	axes[ Y4 ].setTicOrientation(-1, 0, 0);

	axes[ Z2 ].setPosition(first, first + Triple(0, 0, dv.z));
	axes[ Z4 ].setPosition(first + Triple(dv.x, dv.y, 0), second);
	axes[ Z3 ].setPosition(first + Triple(dv.x, 0, 0), first + Triple(dv.x, 0, dv.z));
	axes[ Z2 ].setTicOrientation(-1, 0, 0);
	axes[ Z4 ].setTicOrientation(1, 0, 0);
	axes[ Z3 ].setTicOrientation(1, 0, 0);

	// Apply the tic-length model now that all orientations are set. This respects
	// an explicit override (setTicLength) and otherwise derives per-axis lengths
	// from the data range in each tick's pointing direction (anisotropy-proof).
	applyTicLengths();

	setStyle(d->m_style);
}

/**
 * @brief Helper: draws a set of line segments using VBO + line shader
 * @param ctx Render context providing shader and matrices
 */
void Qwt3DCoordinateSystem::drawGridLines(const Qwt3DRenderContext& ctx, const QVector<float>& vertices, double lineWidth)
{
	if (vertices.isEmpty())
		return;

	if (ctx.vectorExport) {
		// gl2ps captures from the feedback buffer, where the shader colors are
		// invisible: emit the lines with explicit per vertex colors instead
		qwt3dEmitVerticesForVectorExport(GL_LINES, vertices.constData(), vertices.size() / 7,
										 nullptr, 0, nullptr,
										 ctx.modelView.constData(), ctx.projection.constData());
		return;
	}

	auto* shader = ctx.lineShader;
	if (!shader)
		return;

	auto* f = QOpenGLContext::currentContext()->functions();

	// TODO: glLineWidth > 1.0 not guaranteed in Core Profile (Plan B)
	f->glLineWidth(static_cast< GLfloat >(std::max(1.0, lineWidth)));

	QOpenGLBuffer vbo(QOpenGLBuffer::VertexBuffer);
	vbo.create();
	vbo.bind();
	vbo.allocate(vertices.constData(), vertices.size() * sizeof(float));

	shader->bind();
	shader->setUniformValue("uModelView", ctx.modelView);
	shader->setUniformValue("uProjection", ctx.projection);

	int stride = 7 * sizeof(float);
	shader->enableAttributeArray(0);
	shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
	shader->enableAttributeArray(1);
	shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 4, stride);

	f->glDrawArrays(GL_LINES, 0, vertices.size() / 7);

	shader->disableAttributeArray(0);
	shader->disableAttributeArray(1);
	shader->release();
	vbo.release();
	vbo.destroy();
}

/**
 * @brief Draws the coordinate system, including grid lines if enabled
 * @param ctx Render context providing shaders, matrices, and coordinate conversion
 */
void Qwt3DCoordinateSystem::draw(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	if (d->m_autodecoration)
		chooseAxes(ctx);

	Qwt3DDrawable::draw(ctx);

	if (d->m_style == NOCOORD)
		return;

	if (d->m_majorgridlines || d->m_minorgridlines
		|| d->m_interiorMajor || d->m_interiorMinor)
		recalculateAxesTics();
	if (d->m_majorgridlines)
		drawMajorGridLines(ctx);
	if (d->m_minorgridlines)
		drawMinorGridLines(ctx);
	if (d->m_interiorMajor)
		drawInteriorMajorGridLines(ctx);
	if (d->m_interiorMinor)
		drawInteriorMinorGridLines(ctx);
}

void Qwt3DCoordinateSystem::chooseAxes(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	vector< QPointF > beg(axes.size());
	vector< QPointF > end(axes.size());
	vector< Tuple > src(2 * axes.size());

	unsigned i;
	for (i = 0; i != axes.size(); ++i) {
		if (d->m_style != NOCOORD)
			attach(&axes[ i ]);

		beg[ i ]               = ctx.worldToScreen(axes[ i ].begin());
		end[ i ]               = ctx.worldToScreen(axes[ i ].end());
		src[ i ]               = Tuple(beg[ i ].x(), beg[ i ].y());
		src[ axes.size() + i ] = Tuple(end[ i ].x(), end[ i ].y());

		axes[ i ].setScaling(false);
		axes[ i ].setNumbers(false);
		axes[ i ].setLabel(false);
	}

	vector< unsigned > idx;
	convexhull2d(idx, src);

	int rem_x = -1;
	int rem_y = -1;
	int rem_z = -1;

	bool left = false;

	int choice_x = -1;
	int choice_y = -1;
	int choice_z = -1;

	int other_x = -1;
	int other_y = -1;
	int other_z = -1;

	for (unsigned k = 0; k != idx.size(); ++k) {
		QPointF one, two;

		if (idx[ k ] >= axes.size())
			one = end[ idx[ k ] - axes.size() ];
		else
			one = beg[ idx[ k ] ];

		unsigned int next = idx[ (k + 1) % idx.size() ];

		if (next >= axes.size())
			two = end[ next - axes.size() ];
		else
			two = beg[ next ];

		for (i = 0; i != axes.size(); ++i) {
			if ((one == beg[ i ] && two == end[ i ]) || (two == beg[ i ] && one == end[ i ])) {
				if (i == X1 || i == X2 || i == X3 || i == X4)
				{
					if (rem_x >= 0)
					{
						// Screen y increases downward; max y = visually lower, min y = visually upper
						double y;
						if (d->m_tickPosition == TICK_BOTTOM) {
							y = max(max(end[ rem_x ].y(), end[ i ].y()), max(beg[ rem_x ].y(), beg[ i ].y()));
						} else {
							y = min(min(end[ rem_x ].y(), end[ i ].y()), min(beg[ rem_x ].y(), beg[ i ].y()));
						}
						choice_x = (y == beg[ i ].y() || y == end[ i ].y()) ? static_cast< int >(i) : rem_x;

						other_x = (choice_x == static_cast< int >(i)) ? rem_x : static_cast< int >(i);
						left = (beg[ choice_x ].x() < beg[ other_x ].x() || end[ choice_x ].x() < end[ other_x ].x()) ? true : false;

						autoDecorateExposedAxis(ctx, axes[ choice_x ], left);

						rem_x = -1;
					} else {
						rem_x = static_cast< int >(i);
					}
				} else if (i == Y1 || i == Y2 || i == Y3 || i == Y4) {
					if (rem_y >= 0) {
						// Screen y increases downward; max y = visually lower, min y = visually upper
						double y;
						if (d->m_tickPosition == TICK_BOTTOM) {
							y = max(max(end[ rem_y ].y(), end[ i ].y()), max(beg[ rem_y ].y(), beg[ i ].y()));
						} else {
							y = min(min(end[ rem_y ].y(), end[ i ].y()), min(beg[ rem_y ].y(), beg[ i ].y()));
						}
						choice_y = (y == beg[ i ].y() || y == end[ i ].y()) ? static_cast< int >(i) : rem_y;

						other_y = (choice_y == static_cast< int >(i)) ? rem_y : static_cast< int >(i);
						left = (beg[ choice_y ].x() < beg[ other_y ].x() || end[ choice_y ].x() < end[ other_y ].x()) ? true : false;
						autoDecorateExposedAxis(ctx, axes[ choice_y ], left);

						rem_y = -1;
					} else {
						rem_y = static_cast< int >(i);
					}
				} else if (i == Z1 || i == Z2 || i == Z3 || i == Z4) {
					if (rem_z >= 0) {
						// Two Z axes found on hull — track for post-loop connection check
						choice_z = rem_z;
						other_z = static_cast< int >(i);
						rem_z = -1;
					} else {
						rem_z = static_cast< int >(i);
					}
				}
			}
		}
	}

	if (choice_x >= 0 && choice_y >= 0 && choice_z >= 0) {
		if (static_cast< int >(axes[ choice_z ].begin() == axes[ choice_x ].begin() ||
			axes[ choice_z ].begin() == axes[ choice_x ].end() ||
			axes[ choice_z ].begin() == axes[ choice_y ].begin() ||
			axes[ choice_z ].begin() == axes[ choice_y ].end() ||
			axes[ choice_z ].end() == axes[ choice_x ].begin() ||
			axes[ choice_z ].end() == axes[ choice_x ].end() ||
			axes[ choice_z ].end() == axes[ choice_y ].begin() ||
			axes[ choice_z ].end() == axes[ choice_y ].end()))
		{
			autoDecorateExposedAxis(ctx, axes[ choice_z ], left);
		}
		else
		{
			autoDecorateExposedAxis(ctx, axes[ other_z ], !left);
			choice_z = other_z;
		}
	}

	if (d->m_style == FRAME) {
		for (i = 0; i != axes.size(); ++i) {
			if (static_cast< int >(i) != choice_x && static_cast< int >(i) != choice_y && static_cast< int >(i) != choice_z)
				detach(&axes[ i ]);
		}
	}
}

void Qwt3DCoordinateSystem::autoDecorateExposedAxis(const Qwt3DRenderContext& ctx, Qwt3DAxis& ax, bool left)
{
	(void)left;  // polarity is now derived from the outward direction below

	// The exposed axis lies on the projected box silhouette, so the screen
	// vector from the box center to the axis midpoint always points outward.
	// This is independent of the axis' own screen direction (which is what the
	// previous sina-vs-SQRT_2 heuristic used) and therefore does not flip when
	// the axis projects near 45 degrees or when the viewport aspect changes.
	Triple midWorld = ax.begin() + (ax.end() - ax.begin()) / 2.0;
	Triple centerWorld = first() + (second() - first()) / 2.0;
	QPointF midScreen = ctx.worldToScreen(midWorld);
	QPointF centerScreen = ctx.worldToScreen(centerWorld);
	QPointF outward = midScreen - centerScreen;  // screen y grows downward

	double s = sqrt(outward.x() * outward.x() + outward.y() * outward.y());

	if (!s)
		return;

	ax.setScaling(true);
	ax.setNumbers(true);
	ax.setLabel(true);

	// Map the outward screen direction to an anchor so the label text extends
	// outward (away from the box). Screen y is downward, hence outward.y() > 0
	// means the axis is visually below the center and the text must extend
	// further down; the horizontal cases are symmetric.
	if (fabs(outward.y()) >= fabs(outward.x()))
		ax.setNumberAnchor(outward.y() > 0 ? BottomCenter : TopCenter);
	else
		ax.setNumberAnchor(outward.x() > 0 ? CenterLeft : CenterRight);
}

void Qwt3DCoordinateSystem::setPosition(Triple first, Triple second)
{
	QWT_D(d);
	d->m_first  = first;
	d->m_second = second;
}

void Qwt3DCoordinateSystem::setTicLength(double major, double minor)
{
	QWT_D(d);
	// Store as an explicit override so init() (re-run on every data change) honors
	// it instead of clobbering it with the automatic per-axis derivation.
	d->m_manualTicLength = true;
	d->m_manualMajorTic = major;
	d->m_manualMinorTic = minor;
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setTicLength(major, minor);
}

/**
 * @brief 返回显式设置的 tic 长度
 * @param[out] major 主刻度长度
 * @param[out] minor 次刻度长度
 * @details 仅返回通过 setTicLength() 设置的值。如果使用自动模式
 *          (ticLengthScale())，返回的值为上次显式设置或默认值 0。
 */
void Qwt3DCoordinateSystem::ticLength(double& major, double& minor) const
{
	QWT_DC(d);
	major = d->m_manualMajorTic;
	minor = d->m_manualMinorTic;
}

void Qwt3DCoordinateSystem::setTicLengthScale(double scale)
{
	QWT_D(d);
	if (scale < 0.0)
		scale = 0.0;
	d->m_ticLengthScale = scale;
	d->m_manualTicLength = false;  // back to automatic per-axis derivation
	applyTicLengths();
}

double Qwt3DCoordinateSystem::ticLengthScale() const
{
	QWT_DC(d);
	return d->m_ticLengthScale;
}

void Qwt3DCoordinateSystem::setAutoTicLength()
{
	QWT_D(d);
	d->m_manualTicLength = false;
	applyTicLengths();
}

void Qwt3DCoordinateSystem::applyTicLengths()
{
	QWT_D(d);

	if (d->m_manualTicLength) {
		// Explicit user override: identical length on every axis, preserved across init()
		for (unsigned i = 0; i != axes.size(); ++i)
			axes[ i ].setTicLength(d->m_manualMajorTic, d->m_manualMinorTic);
		return;
	}

	// Automatic per-axis derivation: each tick's length is a fraction of the data
	// range in the direction the tick points. Under AUTOFILL the visual length
	// then collapses to scale * maxRange on every axis (anisotropy-proof); under
	// DATARATIO it is scale * that axis's own range (consistent per axis).
	const Triple dv = d->m_second - d->m_first;
	const double scale = d->m_ticLengthScale;
	for (unsigned i = 0; i != axes.size(); ++i) {
		const Triple o = axes[ i ].ticOrientation();
		double rangeDir = std::abs(o.x) * dv.x + std::abs(o.y) * dv.y + std::abs(o.z) * dv.z;
		if (!(rangeDir > 0.0))
			rangeDir = 1.0;
		const double majl = scale * rangeDir;
		axes[ i ].setTicLength(majl, 0.6 * majl);
	}
}

void Qwt3DCoordinateSystem::adjustNumbers(int val)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].adjustNumbers(val);
}

void Qwt3DCoordinateSystem::adjustLabels(int val)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].adjustLabel(val);
}

void Qwt3DCoordinateSystem::setAutoScale(bool val)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setAutoScale(val);
}

/**
 * @brief 返回是否启用自动缩放
 * @return true 如果自动缩放已启用（委托到第一个轴的 autoScale()）
 */
bool Qwt3DCoordinateSystem::autoScale() const
{
	return axes[ 0 ].autoScale();
}

void Qwt3DCoordinateSystem::setAxesColor(RGBA val)
{
	QWT_D(d);
	d->m_axesColor = val;
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setColor(val);
}

/**
 * @brief 返回轴线颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DCoordinateSystem::axesColor() const
{
	QWT_DC(d);
	return d->m_axesColor;
}

void Qwt3DCoordinateSystem::recalculateAxesTics()
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].recalculateTics();
}

void Qwt3DCoordinateSystem::setNumberFont(QString const& family, int pointSize, int weight, bool italic)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setNumberFont(family, pointSize, weight, italic);
}

void Qwt3DCoordinateSystem::setNumberFont(QFont const& font)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setNumberFont(font);
}

/**
 * @brief 返回数字字体
 * @return QFont 值（委托到第一个轴的 numberFont()）
 * @details setNumberFont() 统一设置所有轴的数字字体，因此读取 axes[0] 即可代表当前值。
 */
QFont Qwt3DCoordinateSystem::numberFont() const
{
	return axes[ 0 ].numberFont();
}

void Qwt3DCoordinateSystem::setNumberColor(RGBA val)
{
	QWT_D(d);
	d->m_numberColor = val;
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setNumberColor(val);
}

/**
 * @brief 返回数字颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DCoordinateSystem::numberColor() const
{
	QWT_DC(d);
	return d->m_numberColor;
}

void Qwt3DCoordinateSystem::setStandardScale()
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setScale(LINEARSCALE);
}

void Qwt3DCoordinateSystem::setLabelFont(QFont const& font)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setLabelFont(font);
}

/**
 * @brief 返回标签字体
 * @return QFont 值（委托到第一个轴的 labelFont()）
 */
QFont Qwt3DCoordinateSystem::labelFont() const
{
	return axes[ 0 ].labelFont();
}

void Qwt3DCoordinateSystem::setLabelFont(QString const& family, int pointSize, int weight, bool italic)
{
	setLabelFont(QFont(family, pointSize, weight, italic));
}

void Qwt3DCoordinateSystem::setLabelColor(RGBA val)
{
	QWT_D(d);
	d->m_labelColor = val;
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setLabelColor(val);
}

/**
 * @brief 返回标签颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DCoordinateSystem::labelColor() const
{
	QWT_DC(d);
	return d->m_labelColor;
}

void Qwt3DCoordinateSystem::setLineWidth(double val, double majfac, double minfac)
{
	for (unsigned i = 0; i != axes.size(); ++i)
		axes[ i ].setLineWidth(val, majfac, minfac);
}

void Qwt3DCoordinateSystem::setStyle(COORDSTYLE s, AXIS frame_1, AXIS frame_2, AXIS frame_3)
{
	QWT_D(d);
	d->m_style = s;

	switch (s) {
	case NOCOORD: {
		for (unsigned i = 0; i != axes.size(); ++i)
			detach(&axes[ i ]);
	} break;
	case BOX: {
		for (unsigned i = 0; i != axes.size(); ++i)
			attach(&axes[ i ]);
	} break;
	case FRAME: {
		for (unsigned i = 0; i != axes.size(); ++i)
			detach(&axes[ i ]);
		if (!d->m_autodecoration) {
			attach(&axes[ frame_1 ]);
			attach(&axes[ frame_2 ]);
			attach(&axes[ frame_3 ]);
		}
	} break;
	default:
		break;
	}
}

void Qwt3DCoordinateSystem::setGridLines(bool majors, bool minors, int sides)
{
	QWT_D(d);
	d->m_sides          = sides;
	d->m_majorgridlines = majors;
	d->m_minorgridlines = minors;
}

void Qwt3DCoordinateSystem::drawMajorGridLines(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	QVector<float> verts;

	if (d->m_sides & FLOOR) {
		drawMajorGridLines(axes[ X1 ], axes[ X4 ], verts);
		drawMajorGridLines(axes[ Y1 ], axes[ Y2 ], verts);
	}
	if (d->m_sides & CEIL) {
		drawMajorGridLines(axes[ X2 ], axes[ X3 ], verts);
		drawMajorGridLines(axes[ Y3 ], axes[ Y4 ], verts);
	}
	if (d->m_sides & LEFT) {
		drawMajorGridLines(axes[ Y1 ], axes[ Y4 ], verts);
		drawMajorGridLines(axes[ Z1 ], axes[ Z2 ], verts);
	}
	if (d->m_sides & RIGHT) {
		drawMajorGridLines(axes[ Y2 ], axes[ Y3 ], verts);
		drawMajorGridLines(axes[ Z3 ], axes[ Z4 ], verts);
	}
	if (d->m_sides & FRONT) {
		drawMajorGridLines(axes[ X1 ], axes[ X2 ], verts);
		drawMajorGridLines(axes[ Z2 ], axes[ Z3 ], verts);
	}
	if (d->m_sides & BACK) {
		drawMajorGridLines(axes[ X3 ], axes[ X4 ], verts);
		drawMajorGridLines(axes[ Z4 ], axes[ Z1 ], verts);
	}

	drawGridLines(ctx, verts, axes[ X1 ].majLineWidth());
}

void Qwt3DCoordinateSystem::drawMinorGridLines(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	QVector<float> verts;

	if (d->m_sides & FLOOR) {
		drawMinorGridLines(axes[ X1 ], axes[ X4 ], verts);
		drawMinorGridLines(axes[ Y1 ], axes[ Y2 ], verts);
	}
	if (d->m_sides & CEIL) {
		drawMinorGridLines(axes[ X2 ], axes[ X3 ], verts);
		drawMinorGridLines(axes[ Y3 ], axes[ Y4 ], verts);
	}
	if (d->m_sides & LEFT) {
		drawMinorGridLines(axes[ Y1 ], axes[ Y4 ], verts);
		drawMinorGridLines(axes[ Z1 ], axes[ Z2 ], verts);
	}
	if (d->m_sides & RIGHT) {
		drawMinorGridLines(axes[ Y2 ], axes[ Y3 ], verts);
		drawMinorGridLines(axes[ Z3 ], axes[ Z4 ], verts);
	}
	if (d->m_sides & FRONT) {
		drawMinorGridLines(axes[ X1 ], axes[ X2 ], verts);
		drawMinorGridLines(axes[ Z2 ], axes[ Z3 ], verts);
	}
	if (d->m_sides & BACK) {
		drawMinorGridLines(axes[ X3 ], axes[ X4 ], verts);
		drawMinorGridLines(axes[ Z4 ], axes[ Z1 ], verts);
	}

	drawGridLines(ctx, verts, axes[ X1 ].minLineWidth());
}

void Qwt3DCoordinateSystem::drawMajorGridLines(Qwt3DAxis& a0, Qwt3DAxis& a1, QVector<float>& verts)
{
	QWT_D(d);
	Triple diff = a1.begin() - a0.begin();

	for (unsigned int i = 0; i != a0.majorPositions().size(); ++i) {
		const Triple& p = a0.majorPositions()[ i ];
		verts << static_cast< float >(p.x) << static_cast< float >(p.y) << static_cast< float >(p.z);
		verts << static_cast< float >(d->m_gridlinecolor.r) << static_cast< float >(d->m_gridlinecolor.g)
			  << static_cast< float >(d->m_gridlinecolor.b) << static_cast< float >(d->m_gridlinecolor.a);
		verts << static_cast< float >(p.x + diff.x) << static_cast< float >(p.y + diff.y) << static_cast< float >(p.z + diff.z);
		verts << static_cast< float >(d->m_gridlinecolor.r) << static_cast< float >(d->m_gridlinecolor.g)
			  << static_cast< float >(d->m_gridlinecolor.b) << static_cast< float >(d->m_gridlinecolor.a);
	}
}

void Qwt3DCoordinateSystem::drawMinorGridLines(Qwt3DAxis& a0, Qwt3DAxis& a1, QVector<float>& verts)
{
	QWT_D(d);
	Triple diff = a1.begin() - a0.begin();

	for (unsigned int i = 0; i != a0.minorPositions().size(); ++i) {
		const Triple& p = a0.minorPositions()[ i ];
		verts << static_cast< float >(p.x) << static_cast< float >(p.y) << static_cast< float >(p.z);
		verts << static_cast< float >(d->m_gridlinecolor.r) << static_cast< float >(d->m_gridlinecolor.g)
			  << static_cast< float >(d->m_gridlinecolor.b) << static_cast< float >(d->m_gridlinecolor.a);
		verts << static_cast< float >(p.x + diff.x) << static_cast< float >(p.y + diff.y) << static_cast< float >(p.z + diff.z);
		verts << static_cast< float >(d->m_gridlinecolor.r) << static_cast< float >(d->m_gridlinecolor.g)
			  << static_cast< float >(d->m_gridlinecolor.b) << static_cast< float >(d->m_gridlinecolor.a);
	}
}

void Qwt3DCoordinateSystem::drawInteriorMajorGridLines(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	QVector<float> verts;

	if (d->m_interiorSides & Z_INNER) {
		drawInteriorGridLines(axes[ X1 ], axes[ Y1 ], 2, true, verts);
	}
	if (d->m_interiorSides & X_INNER) {
		drawInteriorGridLines(axes[ Y1 ], axes[ Z2 ], 0, true, verts);
	}
	if (d->m_interiorSides & Y_INNER) {
		drawInteriorGridLines(axes[ X1 ], axes[ Z2 ], 1, true, verts);
	}

	drawGridLines(ctx, verts, d->m_interiorMajWidth);
}

void Qwt3DCoordinateSystem::drawInteriorMinorGridLines(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	QVector<float> verts;

	if (d->m_interiorSides & Z_INNER) {
		drawInteriorGridLines(axes[ X1 ], axes[ Y1 ], 2, false, verts);
	}
	if (d->m_interiorSides & X_INNER) {
		drawInteriorGridLines(axes[ Y1 ], axes[ Z2 ], 0, false, verts);
	}
	if (d->m_interiorSides & Y_INNER) {
		drawInteriorGridLines(axes[ X1 ], axes[ Z2 ], 1, false, verts);
	}

	drawGridLines(ctx, verts, d->m_interiorMinWidth);
}

void Qwt3DCoordinateSystem::drawInteriorGridLines(
	Qwt3DAxis& axisA, Qwt3DAxis& axisB, int dirAxis, bool major, QVector<float>& verts)
{
	QWT_D(d);

	Triple begA = axisA.begin(), endA = axisA.end();
	Triple begB = axisB.begin(), endB = axisB.end();

	int dimA = (!isPracticallyZero(endA.x - begA.x)) ? 0
			 : (!isPracticallyZero(endA.y - begA.y)) ? 1 : 2;
	int dimB = (!isPracticallyZero(endB.x - begB.x)) ? 0
			 : (!isPracticallyZero(endB.y - begB.y)) ? 1 : 2;

	if (dimA == dirAxis || dimB == dirAxis || dimA == dimB)
		return;

	Triple bmin = first();
	Triple bmax = second();

	float r = static_cast< float >(d->m_interiorGridColor.r);
	float g = static_cast< float >(d->m_interiorGridColor.g);
	float bl = static_cast< float >(d->m_interiorGridColor.b);
	float al = static_cast< float >(d->m_interiorGridColor.a);

	const auto& positionsA = major ? axisA.majorPositions() : axisA.minorPositions();
	const auto& positionsB = major ? axisB.majorPositions() : axisB.minorPositions();

	for (const auto& pa : positionsA) {
		double coordA = (dimA == 0) ? pa.x : (dimA == 1) ? pa.y : pa.z;
		for (const auto& pb : positionsB) {
			double coordB = (dimB == 0) ? pb.x : (dimB == 1) ? pb.y : pb.z;

			Triple p1 = bmin;
			Triple p2 = bmax;

			if (dimA == 0) { p1.x = coordA; p2.x = coordA; }
			else if (dimA == 1) { p1.y = coordA; p2.y = coordA; }
			else { p1.z = coordA; p2.z = coordA; }

			if (dimB == 0) { p1.x = coordB; p2.x = coordB; }
			else if (dimB == 1) { p1.y = coordB; p2.y = coordB; }
			else { p1.z = coordB; p2.z = coordB; }

			verts << static_cast< float >(p1.x) << static_cast< float >(p1.y) << static_cast< float >(p1.z)
				  << r << g << bl << al;
			verts << static_cast< float >(p2.x) << static_cast< float >(p2.y) << static_cast< float >(p2.z)
				  << r << g << bl << al;
		}
	}
}

COORDSTYLE Qwt3DCoordinateSystem::style() const
{
	QWT_DC(d);
	return d->m_style;
}

void Qwt3DCoordinateSystem::setGridLinesColor(RGBA val)
{
	QWT_D(d);
	d->m_gridlinecolor = val;
}

/**
 * @brief 返回网格线颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DCoordinateSystem::gridLinesColor() const
{
	QWT_DC(d);
	return d->m_gridlinecolor;
}

void Qwt3DCoordinateSystem::setInteriorGridLines(bool majors, bool minors, int directions)
{
	QWT_D(d);
	d->m_interiorSides  = directions;
	d->m_interiorMajor  = majors;
	d->m_interiorMinor  = minors;
}

int Qwt3DCoordinateSystem::interiorGrids() const
{
	QWT_DC(d);
	return d->m_interiorSides;
}

void Qwt3DCoordinateSystem::setInteriorGridLinesColor(RGBA val)
{
	QWT_D(d);
	d->m_interiorGridColor = val;
}

/**
 * @brief 返回内部网格线颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DCoordinateSystem::interiorGridLinesColor() const
{
	QWT_DC(d);
	return d->m_interiorGridColor;
}

void Qwt3DCoordinateSystem::setInteriorGridLinesWidth(double major, double minor)
{
	QWT_D(d);
	d->m_interiorMajWidth = major;
	d->m_interiorMinWidth = minor;
}

Triple Qwt3DCoordinateSystem::first() const
{
	QWT_DC(d);
	return d->m_first;
}

Triple Qwt3DCoordinateSystem::second() const
{
	QWT_DC(d);
	return d->m_second;
}

void Qwt3DCoordinateSystem::setAutoDecoration(bool val)
{
	QWT_D(d);
	d->m_autodecoration = val;
}

bool Qwt3DCoordinateSystem::autoDecoration() const
{
	QWT_DC(d);
	return d->m_autodecoration;
}

void Qwt3DCoordinateSystem::setTickPosition(TICKPOSITION val)
{
	QWT_D(d);
	d->m_tickPosition = val;
}

TICKPOSITION Qwt3DCoordinateSystem::tickPosition() const
{
	QWT_DC(d);
	return d->m_tickPosition;
}

void Qwt3DCoordinateSystem::setLineSmooth(bool val)
{
	QWT_D(d);
	d->m_smooth = val;
}

bool Qwt3DCoordinateSystem::lineSmooth() const
{
	QWT_DC(d);
	return d->m_smooth;
}

int Qwt3DCoordinateSystem::grids() const
{
	QWT_DC(d);
	return d->m_sides;
}

/*** End of inlined file: qwt3d_coordsys.cpp ***/


/*** Start of inlined file: qwt3d_drawable.cpp ***/
#include <algorithm>
#include <list>

class Qwt3DDrawable::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DDrawable)

public:
	PrivateData(Qwt3DDrawable* q) : q_ptr(q)
	{
	}

	std::list< Qwt3DDrawable* > m_dlist;
};

Qwt3DDrawable::Qwt3DDrawable() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DDrawable::Qwt3DDrawable(Qwt3DDrawable&& other) noexcept
	: m_data(std::move(other.m_data)), m_color(other.m_color)
{
}

Qwt3DDrawable& Qwt3DDrawable::operator=(Qwt3DDrawable&& other) noexcept
{
	if (this != &other) {
		m_data = std::move(other.m_data);
		m_color = other.m_color;
	}
	return *this;
}

Qwt3DDrawable::~Qwt3DDrawable()
{
	detachAll();
}

void Qwt3DDrawable::attach(Qwt3DDrawable* dr)
{
	// A moved-from drawable has a null m_data (its PIMPL was moved out by the
	// move constructor/assignment). All m_data access must tolerate this empty,
	// moved-from state — otherwise destroying the moved-from elements left
	// behind by std::vector reallocation (e.g. growing std::vector<Qwt3DLabel>
	// in Qwt3DAxis::drawTics) dereferences null and crashes.
	if (!m_data || !dr)
		return;

	QWT_D(d);

	if (d->m_dlist.end() == std::find(d->m_dlist.begin(), d->m_dlist.end(), dr))
		d->m_dlist.push_back(dr);
}

void Qwt3DDrawable::detach(Qwt3DDrawable* dr)
{
	if (!m_data)
		return;

	QWT_D(d);

	std::list< Qwt3DDrawable* >::iterator it = std::find(d->m_dlist.begin(), d->m_dlist.end(), dr);

	if (it != d->m_dlist.end()) {
		d->m_dlist.erase(it);
	}
}

void Qwt3DDrawable::detachAll()
{
	if (!m_data)
		return;

	QWT_D(d);
	d->m_dlist.clear();
}

void Qwt3DDrawable::draw(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	for (auto* drawable : d->m_dlist) {
		drawable->draw(ctx);
	}
}

void Qwt3DDrawable::setColor(double r, double g, double b, double a)
{
	m_color = RGBA(r, g, b, a);
}

void Qwt3DDrawable::setColor(RGBA rgba)
{
	m_color = rgba;
}

/**
 * @brief 返回 drawable 的颜色
 * @return RGBA 颜色值
 * @details 返回 protected 成员 m_color。添加此公有 getter 是为了让兄弟类
 *          （如 Qwt3DAxis 访问 Qwt3DLabel 的 color）能跨对象读取颜色值，
 *          而无需直接访问 protected 成员。C++ 规则下，派生类只能通过 this
 *          访问自身基类的 protected 成员，不能通过另一个兄弟类对象访问。
 */
RGBA Qwt3DDrawable::color() const
{
	return m_color;
}

/*** End of inlined file: qwt3d_drawable.cpp ***/


/*** Start of inlined file: qwt3d_mousekeyboard.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif


/*** Start of inlined file: qwt3d_plot_p.h ***/
#ifndef QWT3D_PLOT_P_H
#define QWT3D_PLOT_P_H


/*** Start of inlined file: qwt3d_textbatch.h ***/
#ifndef QWT3D_TEXTBATCH_H
#define QWT3D_TEXTBATCH_H

#include <QHash>
#include <QImage>
#include <QRect>
#include <QRectF>
#include <QSize>
#include <QVector>

class QMatrix4x4;
class QOpenGLBuffer;
class QOpenGLContext;
class QOpenGLShaderProgram;
class QOpenGLTexture;

/**
 * @brief Collects the screen aligned label quads of one frame into a single draw call
 * @details Every 3D label is a screen aligned textured quad. Drawing them one by
 *          one costs a vertex buffer upload, a texture bind and a draw call per
 *          label, which dominates the frame time of text heavy plots.
 *
 *          The batch packs all label images into one atlas texture and collects
 *          the quads while the drawables are traversed, so Qwt3DPlot can flush
 *          them with a single draw call per draw phase.
 *
 *          Labels own their image and rasterize it themselves; the batch only
 *          takes a copy of the pixels into the atlas. Images are cached by key
 *          (the label) together with a stamp: the expensive repack/composite
 *          only happens when the label reports a new stamp, i.e. when its text
 *          was rasterized again.
 *
 * @code
 * // in Qwt3DPlot::paintGL()
 * ctx.textBatch = &d->m_textBatch;
 * d->m_coordinates.draw(ctx);
 * d->m_textBatch.flush(d->m_textShader.get(), ctx.modelView, ctx.projection);
 * @endcode
 */
class QWT3D_EXPORT Qwt3DTextBatch
{
public:
	Qwt3DTextBatch();
	~Qwt3DTextBatch();

	Qwt3DTextBatch(const Qwt3DTextBatch&)            = delete;
	Qwt3DTextBatch& operator=(const Qwt3DTextBatch&) = delete;

	// Drops all GL resources; call when the GL context was (re)created
	void invalidate();

	// Copies the label image into the atlas and returns its normalized texture rect
	bool addLabel(const void* key, const QImage& image, quint64 stamp, QRectF& uv);

	// Appends one screen aligned quad (triangle list) to the batch
	void addQuad(const Triple& bl, const Triple& tl, const Triple& br, const Triple& tr, const QRectF& uv, const RGBA& color);

	// True while no quad has been submitted since the last flush
	bool isEmpty() const;

	// Draws all submitted quads in one call and clears the batch
	void flush(QOpenGLShaderProgram* shader, const QMatrix4x4& modelView, const QMatrix4x4& projection);

private:
	struct Entry
	{
		QRect cell;  //!< allocated area in the atlas (pixels)
		QSize size;  //!< area the label image actually uses
		quint64 stamp = 0;
	};

	struct Shelf
	{
		int y      = 0;
		int height = 0;
		int used   = 0;
	};

	bool pack(const QSize& size, QRect& rect);
	void grow();
	void composite(const QRect& rect, const QImage& image);
	bool ensureTexture();
	void releaseGL();

	QImage m_image;
	QSize m_size = QSize(1024, 256);
	QHash< const void*, Entry > m_entries;
	QVector< Shelf > m_shelves;
	int m_usedHeight = 0;

	QVector< float > m_vertices;
	bool m_imageDirty  = false;
	bool m_growPending = false;

	QOpenGLTexture* m_texture = nullptr;
	QOpenGLBuffer* m_vbo      = nullptr;
	QOpenGLContext* m_context = nullptr;
};

#endif  // QWT3D_TEXTBATCH_H

/*** End of inlined file: qwt3d_textbatch.h ***/

#include <QPoint>
#include <QMatrix4x4>
#include <QList>
#include <QOpenGLShaderProgram>
#include <memory>

class Qwt3DPlotItem;

class Qwt3DPlot::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DPlot)

public:
	PrivateData(Qwt3DPlot* q);

	struct Light
	{
		Light()
			: unlit(true)
			, ambient(0.3, 0.3, 0.3, 1.0)
			, diffuse(1.0, 1.0, 1.0, 1.0)
			, specular(1.0, 1.0, 1.0, 1.0)
		{
		}

		bool unlit;
		Triple rot;
		Triple shift;

		// RGBA components (GL_AMBIENT / GL_DIFFUSE / GL_SPECULAR), uploaded to
		// the surface shader uniforms
		RGBA ambient;
		RGBA diffuse;
		RGBA specular;
	};

	struct Material
	{
		Material()
			: ambient(1.0, 1.0, 1.0, 1.0)
			, diffuse(1.0, 1.0, 1.0, 1.0)
			, specular(0.5, 0.5, 0.5, 1.0)
			, shininess(32.0)
		{
		}

		// the defaults reproduce the hardcoded parameters of the shader
		RGBA ambient;
		RGBA diffuse;
		RGBA specular;
		double shininess;
	};

	Qwt3DCoordinateSystem m_coordinates;

	std::vector< Light > m_lights;
	Material m_material;

	double m_xRot, m_yRot, m_zRot;
	double m_xShift, m_yShift, m_zShift;
	double m_zoom;
	double m_xScale, m_yScale, m_zScale;
	double m_xVPShift, m_yVPShift;

	RGBA m_bgColor;
	bool m_ortho;
	ASPECTRATIOMODE m_aspectRatioMode = AUTOFILL;

	bool m_displayLegend;

	ParallelEpiped m_hull;

	Qwt3DColorLegend m_legend;

	Qwt3DLabel m_title;
	Tuple m_titleRel;
	ANCHOR m_titleAnchor;

	QPoint m_lastMouseMovePosition;
	bool m_pressed;

	Qwt3DMouseState m_xrotMState, m_yrotMState, m_zrotMState;
	Qwt3DMouseState m_xscaleMState, m_yscaleMState, m_zscaleMState;
	Qwt3DMouseState m_zoomMState;
	Qwt3DMouseState m_xshiftMState, m_yshiftMState;
	Qwt3DMouseState m_rollMState;

	// Mouse drag speeds: turns per widget dimension (rotation), exponential gain
	// (scaling) and world units per widget dimension (shifting)
	double m_mouseRotSpeed, m_mouseScaleSpeed, m_mouseShiftSpeed;

	bool m_mouseInputEnabled;

	Qwt3DKeyboardState m_xrotKState[ 2 ], m_yrotKState[ 2 ], m_zrotKState[ 2 ];
	Qwt3DKeyboardState m_xscaleKState[ 2 ], m_yscaleKState[ 2 ], m_zscaleKState[ 2 ];
	Qwt3DKeyboardState m_zoomKState[ 2 ];
	Qwt3DKeyboardState m_xshiftKState[ 2 ], m_yshiftKState[ 2 ];

	bool m_kPressed;
	bool m_kbdInputEnabled;
	double m_kbdRotSpeed, m_kbdScaleSpeed, m_kbdShiftSpeed;

	bool m_lightingEnabled;

	// set in paintGL(): true while the scene is replayed for the gl2ps
	// vector capture (GL render mode GL_FEEDBACK)
	bool m_vectorExport;
	bool m_initializedGL;
	bool m_renderPixmapRequest;

	Qwt3DTheme m_theme;

	// CPU-side transformation matrices
	QMatrix4x4 m_modelView;
	QMatrix4x4 m_projection;

	// Viewport dimensions
	int m_viewportWidth = 0;
	int m_viewportHeight = 0;

	// Shared generic shaders
	std::unique_ptr< QOpenGLShaderProgram > m_lineShader;
	std::unique_ptr< QOpenGLShaderProgram > m_pointShader;
	std::unique_ptr< QOpenGLShaderProgram > m_polygonShader;
	std::unique_ptr< QOpenGLShaderProgram > m_textShader;

	// Atlas batch for the label quads (one draw call per draw phase)
	Qwt3DTextBatch m_textBatch;

	// Attached items list (sorted by z-order)
	QList< Qwt3DPlotItem* > m_items;
};

#endif  // QWT3D_PLOT_P_H

/*** End of inlined file: qwt3d_plot_p.h ***/

#include <algorithm>
#include <cmath>

using std::max;

namespace
{

/**
		Wraps an angle into [0, 360) without quantizing it. Quantizing the stored
		angle to whole degrees would discard the sub degree motion of a slow
		drag, which makes the scene stick on wide widgets or high resolution
		mice.
*/
double wrapAngle(double degrees)
{
	degrees = std::fmod(degrees, 360.0);
	return (degrees < 0.0) ? degrees + 360.0 : degrees;
}

} // namespace

/**
		Standard mouse button Function. Prepares the call to mouseMoveEvent
		@see mouseMoveEvent()
*/
void Qwt3DPlot::mousePressEvent(QMouseEvent* e)
{
	QWT_D(d);
	d->m_lastMouseMovePosition = qwt::compat::eventPos(e);
	d->m_pressed               = true;
}

/**
		Standard mouse button Function. Completes the call to mouseMoveEvent
		@see mouseMoveEvent()
*/
void Qwt3DPlot::mouseReleaseEvent(QMouseEvent*)
{
	QWT_D(d);
	d->m_pressed = false;
}

/**
		Standard mouse button Function
		@see assignMouse()
*/
void Qwt3DPlot::mouseMoveEvent(QMouseEvent* e)
{
	QWT_D(d);
	if (!d->m_pressed || !mouseEnabled()) {
		e->ignore();
		return;
	}

	Qwt3DMouseState bstate(e->buttons(), e->modifiers());

	QPoint diff = qwt::compat::eventPos(e) - d->m_lastMouseMovePosition;

	setRotationMouse(bstate, d->m_mouseRotSpeed, diff);
	setScaleMouse(bstate, d->m_mouseScaleSpeed, diff);
	setShiftMouse(bstate, d->m_mouseShiftSpeed, diff);

	d->m_lastMouseMovePosition = qwt::compat::eventPos(e);
}

void Qwt3DPlot::setRotationMouse(Qwt3DMouseState bstate, double accel, QPoint diff)
{
	QWT_D(d);
	// Rotation
	double w = max(1, width());
	double h = max(1, height());

	double relx  = accel * 360 * diff.x() / w;
	double relyz = accel * 360 * diff.y() / h;

	double new_xrot = xRotation();
	double new_yrot = yRotation();
	double new_zrot = zRotation();

	if (bstate == d->m_xrotMState)
		new_xrot = wrapAngle(new_xrot + relyz);
	if (bstate == d->m_yrotMState || bstate == d->m_rollMState)
		new_yrot = wrapAngle(new_yrot + relx);
	if (bstate == d->m_zrotMState)
		new_zrot = wrapAngle(new_zrot + relx);

	setRotation(new_xrot, new_yrot, new_zrot);
}

void Qwt3DPlot::setScaleMouse(Qwt3DMouseState bstate, double accel, QPoint diff)
{
	QWT_D(d);
	// Scale
	double w = max(1, width());
	double h = max(1, height());

	double relx  = diff.x() * accel / w;
	relx         = exp(relx) - 1;
	double relyz = diff.y() * accel / h;
	relyz        = exp(relyz) - 1;

	double new_xscale = xScale();
	double new_yscale = yScale();
	double new_zscale = zScale();

	if (bstate == d->m_xscaleMState)
		new_xscale = max(0.0, xScale() + relx);
	if (bstate == d->m_yscaleMState)
		new_yscale = max(0.0, yScale() - relyz);
	if (bstate == d->m_zscaleMState)
		new_zscale = max(0.0, zScale() - relyz);

	setScale(new_xscale, new_yscale, new_zscale);

	if (bstate == d->m_zoomMState)
		setZoom(max(0.0, zoom() - relyz));
}

void Qwt3DPlot::setShiftMouse(Qwt3DMouseState bstate, double accel, QPoint diff)
{
	QWT_D(d);
	// Shift
	double w = max(1, width());
	double h = max(1, height());

	double relx  = diff.x() * accel / w;
	double relyz = diff.y() * accel / h;

	double new_xshift = xViewportShift();
	double new_yshift = yViewportShift();

	if (bstate == d->m_xshiftMState)
		new_xshift = xViewportShift() + relx;
	if (bstate == d->m_yshiftMState)
		new_yshift = yViewportShift() - relyz;

	setViewportShift(new_xshift, new_yshift);
}

/**
		Standard wheel Function - zoom (wheel only) or z-scale (shift+wheel)
*/
void Qwt3DPlot::wheelEvent(QWheelEvent* e)
{
	if (!mouseEnabled())
		return;

	double accel = 0.05;

	double step = accel * qwt::compat::wheelEventDelta(e) / WHEEL_DELTA;
	step        = exp(step) - 1;

	if (e->modifiers() & Qt::ShiftModifier)
		setScale(xScale(), yScale(), max(0.0, zScale() + step));
	else
		setZoom(max(0.0, zoom() + step));
}

/**
		Sets the key/mousebutton combination for data/coordinatesystem moves inside the widget\n\n
		default behaviour:\n

		@verbatim
		rotate around x axis: Qt::LeftButton
		rotate around y axis: Qt::LeftButton | Qt::ShiftButton
		rotate around z axis: Qt::LeftButton
		roll (y axis) extra:  Qt::MiddleButton (setRollMouse())
		scale x:              Qt::LeftButton | Qt::AltButton
		scale y:              Qt::LeftButton | Qt::AltButton
		scale z:              Qt::LeftButton | Qt::AltButton | Qt::ShiftButton
		zoom:                 Qt::LeftButton | Qt::AltButton | Qt::ControlButton
		shifting along x:     Qt::LeftButton | Qt::ControlButton
		shifting along y:     Qt::LeftButton | Qt::ControlButton
		@endverbatim

		mouseMoveEvent() evaluates this function - if overridden, their usefulness becomes somehow
   limited
*/
void Qwt3DPlot::assignMouse(Qwt3DMouseState xrot,
							Qwt3DMouseState yrot,
							Qwt3DMouseState zrot,
							Qwt3DMouseState xscale,
							Qwt3DMouseState yscale,
							Qwt3DMouseState zscale,
							Qwt3DMouseState zoom,
							Qwt3DMouseState xshift,
							Qwt3DMouseState yshift)
{
	QWT_D(d);
	d->m_xrotMState   = xrot;
	d->m_yrotMState   = yrot;
	d->m_zrotMState   = zrot;
	d->m_xscaleMState = xscale;
	d->m_yscaleMState = yscale;
	d->m_zscaleMState = zscale;
	d->m_zoomMState   = zoom;
	d->m_xshiftMState = xshift;
	d->m_yshiftMState = yshift;
}

/**
The function has no effect if you derive from Qwt3DPlot and overrides the mouse Function too careless.
In this case check first against mouseEnabled() in your version of mouseMoveEvent() and
wheelEvent(). A more fine grained input control can be achieved by combining assignMouse() with
enableMouse().
*/
void Qwt3DPlot::enableMouse(bool val)
{
	QWT_D(d);
	d->m_mouseInputEnabled = val;
}

/**
@see enableMouse()
*/
void Qwt3DPlot::disableMouse(bool val)
{
	QWT_D(d);
	d->m_mouseInputEnabled = !val;
}

bool Qwt3DPlot::mouseEnabled() const
{
	QWT_DC(d);
	return d->m_mouseInputEnabled;
}

void Qwt3DPlot::keyPressEvent(QKeyEvent* e)
{
	QWT_D(d);
	if (!keyboardEnabled()) {
		e->ignore();
		return;
	}

	Qwt3DKeyboardState keyseq(e->key(), e->modifiers());

	setRotationKeyboard(keyseq, d->m_kbdRotSpeed);
	setScaleKeyboard(keyseq, d->m_kbdScaleSpeed);
	setShiftKeyboard(keyseq, d->m_kbdShiftSpeed);
}

void Qwt3DPlot::setRotationKeyboard(Qwt3DKeyboardState kseq, double speed)
{
	QWT_D(d);
	// Rotation
	double w = max(1, width());
	double h = max(1, height());

	double relx  = speed * 360 / w;
	double relyz = speed * 360 / h;

	double new_xrot = xRotation();
	double new_yrot = yRotation();
	double new_zrot = zRotation();

	if (kseq == d->m_xrotKState[ 0 ])
		new_xrot = wrapAngle(xRotation() + relyz);
	if (kseq == d->m_xrotKState[ 1 ])
		new_xrot = wrapAngle(xRotation() - relyz);
	if (kseq == d->m_yrotKState[ 0 ])
		new_yrot = wrapAngle(yRotation() + relx);
	if (kseq == d->m_yrotKState[ 1 ])
		new_yrot = wrapAngle(yRotation() - relx);
	if (kseq == d->m_zrotKState[ 0 ])
		new_zrot = wrapAngle(zRotation() + relx);
	if (kseq == d->m_zrotKState[ 1 ])
		new_zrot = wrapAngle(zRotation() - relx);

	setRotation(new_xrot, new_yrot, new_zrot);
}

void Qwt3DPlot::setScaleKeyboard(Qwt3DKeyboardState kseq, double speed)
{
	QWT_D(d);
	// Scale
	double w = max(1, width());
	double h = max(1, height());

	double relx  = speed / w;
	relx         = exp(relx) - 1;
	double relyz = speed / h;
	relyz        = exp(relyz) - 1;

	double new_xscale = xScale();
	double new_yscale = yScale();
	double new_zscale = zScale();

	if (kseq == d->m_xscaleKState[ 0 ])
		new_xscale = max(0.0, xScale() + relx);
	if (kseq == d->m_xscaleKState[ 1 ])
		new_xscale = max(0.0, xScale() - relx);
	if (kseq == d->m_yscaleKState[ 0 ])
		new_yscale = max(0.0, yScale() - relyz);
	if (kseq == d->m_yscaleKState[ 1 ])
		new_yscale = max(0.0, yScale() + relyz);
	if (kseq == d->m_zscaleKState[ 0 ])
		new_zscale = max(0.0, zScale() - relyz);
	if (kseq == d->m_zscaleKState[ 1 ])
		new_zscale = max(0.0, zScale() + relyz);

	setScale(new_xscale, new_yscale, new_zscale);

	if (kseq == d->m_zoomKState[ 0 ])
		setZoom(max(0.0, zoom() - relyz));
	if (kseq == d->m_zoomKState[ 1 ])
		setZoom(max(0.0, zoom() + relyz));
}

void Qwt3DPlot::setShiftKeyboard(Qwt3DKeyboardState kseq, double speed)
{
	QWT_D(d);
	// Shift
	double w = max(1, width());
	double h = max(1, height());

	double relx  = speed / w;
	double relyz = speed / h;

	double new_xshift = xViewportShift();
	double new_yshift = yViewportShift();

	if (kseq == d->m_xshiftKState[ 0 ])
		new_xshift = xViewportShift() + relx;
	if (kseq == d->m_xshiftKState[ 1 ])
		new_xshift = xViewportShift() - relx;
	if (kseq == d->m_yshiftKState[ 0 ])
		new_yshift = yViewportShift() - relyz;
	if (kseq == d->m_yshiftKState[ 1 ])
		new_yshift = yViewportShift() + relyz;

	setViewportShift(new_xshift, new_yshift);
}

/**
		Sets the keybutton combination for data/coordinatesystem moves inside the widget\n\n
		default behaviour:\n

		@verbatim
		rotate around x axis: [Key_Down, Key_Up]
		rotate around y axis: SHIFT+[Key_Right, Key_Left]
		rotate around z axis: [Key_Right, Key_Left]
		scale x:              ALT+[Key_Right, Key_Left]
		scale y:              ALT+[Key_Up, Key_Down]
		scale z:              ALT+SHIFT[Key_Down, Key_Up]
		zoom:                 ALT+CTRL+[Key_Down, Key_Up]
		shifting along x:     CTRL+[Key_Right, Key_Left]
		shifting along z:     CTRL+[Key_Down, Key_Up]
		@endverbatim
*/
void Qwt3DPlot::assignKeyboard(Qwt3DKeyboardState xrot_n,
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
							   Qwt3DKeyboardState yshift_p)
{
	QWT_D(d);
	d->m_xrotKState[ 0 ] = xrot_n;
	d->m_yrotKState[ 0 ] = yrot_n;
	d->m_zrotKState[ 0 ] = zrot_n;
	d->m_xrotKState[ 1 ] = xrot_p;
	d->m_yrotKState[ 1 ] = yrot_p;
	d->m_zrotKState[ 1 ] = zrot_p;

	d->m_xscaleKState[ 0 ] = xscale_n;
	d->m_yscaleKState[ 0 ] = yscale_n;
	d->m_zscaleKState[ 0 ] = zscale_n;
	d->m_xscaleKState[ 1 ] = xscale_p;
	d->m_yscaleKState[ 1 ] = yscale_p;
	d->m_zscaleKState[ 1 ] = zscale_p;

	d->m_zoomKState[ 0 ]   = zoom_n;
	d->m_xshiftKState[ 0 ] = xshift_n;
	d->m_yshiftKState[ 0 ] = yshift_n;
	d->m_zoomKState[ 1 ]   = zoom_p;
	d->m_xshiftKState[ 1 ] = xshift_p;
	d->m_yshiftKState[ 1 ] = yshift_p;
}

/**
The function has no effect if you derive from Qwt3DPlot and overrides the keyboard Functions too
careless. In this case check first against keyboardEnabled() in your version of keyPressEvent() A
more fine grained input control can be achieved by combining assignKeyboard() with enableKeyboard().
*/
void Qwt3DPlot::enableKeyboard(bool val)
{
	QWT_D(d);
	d->m_kbdInputEnabled = val;
}

/**
@see enableKeyboard()
*/
void Qwt3DPlot::disableKeyboard(bool val)
{
	QWT_D(d);
	d->m_kbdInputEnabled = !val;
}

bool Qwt3DPlot::keyboardEnabled() const
{
	QWT_DC(d);
	return d->m_kbdInputEnabled;
}

/**
Values < 0 are ignored. Default is (3,5,5)
*/
void Qwt3DPlot::setKeySpeed(double rot, double scale, double shift)
{
	QWT_D(d);
	if (rot > 0)
		d->m_kbdRotSpeed = rot;
	if (scale > 0)
		d->m_kbdScaleSpeed = scale;
	if (shift > 0)
		d->m_kbdShiftSpeed = shift;
}

void Qwt3DPlot::keySpeed(double& rot, double& scale, double& shift) const
{
	QWT_DC(d);
	rot   = d->m_kbdRotSpeed;
	scale = d->m_kbdScaleSpeed;
	shift = d->m_kbdShiftSpeed;
}

/**
  @brief Sets the mouse drag speeds
  @param rot Full turns a drag across the whole widget rotates the scene around an axis
  @param scale Exponential gain of the drag driven scaling
  @param shift World units of the drag driven shifting per widget dimension
  @details Values <= 0 are ignored, so the current setting is kept. The defaults are
  (0.5, 5, 2): a rotation drag covers half a turn per widget dimension, i.e. the
  same sensitivity as the 3D rotation of matplotlib, and a drag of one widget
  dimension scales by exp(5) - 1.
  @see mouseSpeed(), setKeySpeed()
*/
void Qwt3DPlot::setMouseSpeed(double rot, double scale, double shift)
{
	QWT_D(d);
	if (rot > 0)
		d->m_mouseRotSpeed = rot;
	if (scale > 0)
		d->m_mouseScaleSpeed = scale;
	if (shift > 0)
		d->m_mouseShiftSpeed = shift;
}

/**
  @brief Returns the mouse drag speeds
  @param[out] rot Turns per widget dimension
  @param[out] scale Exponential gain of the drag driven scaling
  @param[out] shift World units of the drag driven shifting per widget dimension
  @see setMouseSpeed()
*/
void Qwt3DPlot::mouseSpeed(double& rot, double& scale, double& shift) const
{
	QWT_DC(d);
	rot   = d->m_mouseRotSpeed;
	scale = d->m_mouseScaleSpeed;
	shift = d->m_mouseShiftSpeed;
}

/**
  @brief Sets an additional mouse gesture for the y axis rotation
  @param state Mouse state that rolls the scene (rotation around the y axis)
  @details The y rotation is the one rotation a plain left drag cannot reach: the
  horizontal drag component drives the z rotation and the vertical one the x
  rotation. assignMouse() holds a single state for the y rotation
  (@c Qt::LeftButton @c | @c Qt::ShiftModifier by default), so the constructor binds
  the middle button here as an extra roll gesture. Pass Qwt3DMouseState() to turn
  the extra gesture off again.
  @see rollMouse(), assignMouse()
*/
void Qwt3DPlot::setRollMouse(Qwt3DMouseState state)
{
	QWT_D(d);
	d->m_rollMState = state;
}

/**
  @brief Returns the additional roll gesture
  @return Mouse state set with setRollMouse()
  @see setRollMouse()
*/
Qwt3DMouseState Qwt3DPlot::rollMouse() const
{
	QWT_DC(d);
	return d->m_rollMState;
}

/*** End of inlined file: qwt3d_mousekeyboard.cpp ***/


/*** Start of inlined file: qwt3d_movements.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif

#include <cfloat>

/**
  Set the rotation angle of the object. If you look along the respective axis towards ascending
  values, the rotation is performed in mathematical \e negative sense @param xVal angle in \e degree
  to rotate around the X axis @param yVal angle in \e degree to rotate around the Y axis @param zVal
  angle in \e degree to rotate around the Z axis
*/
void Qwt3DPlot::setRotation(double xVal, double yVal, double zVal)
{
	QWT_D(d);
	if (d->m_xRot == xVal && d->m_yRot == yVal && d->m_zRot == zVal)
		return;

	d->m_xRot = xVal;
	d->m_yRot = yVal;
	d->m_zRot = zVal;

	update();
	emit rotationChanged(xVal, yVal, zVal);
}

/**
  Set the shift in object (world) coordinates.
		@param xVal shift along (world) X axis
		@param yVal shift along (world) Y axis
		@param zVal shift along (world) Z axis
		@see setViewportShift()
*/
void Qwt3DPlot::setShift(double xVal, double yVal, double zVal)
{
	QWT_D(d);
	if (d->m_xShift == xVal && d->m_yShift == yVal && d->m_zShift == zVal)
		return;

	d->m_xShift = xVal;
	d->m_yShift = yVal;
	d->m_zShift = zVal;
	update();
	emit shiftChanged(xVal, yVal, zVal);
}

/**
  Performs shifting along screen axes.
  The shift moves points inside a sphere,
  which encloses the unscaled and unzoomed data
		by multiples of the spheres diameter

		@param xVal shift along (view) X axis
		@param yVal shift along (view) Y axis
		@see setShift()
*/
void Qwt3DPlot::setViewportShift(double xVal, double yVal)
{
	QWT_D(d);
	if (d->m_xVPShift == xVal && d->m_yVPShift == yVal)
		return;

	d->m_xVPShift = xVal;
	d->m_yVPShift = yVal;

	update();
	emit vieportShiftChanged(d->m_xVPShift, d->m_yVPShift);
}

/**
  Set the scale in object (world) coordinates.
		@param xVal scaling for X values
		@param yVal scaling for Y values
		@param zVal scaling for Z values

		A respective value of 1 represents no scaling;
*/
void Qwt3DPlot::setScale(double xVal, double yVal, double zVal)
{
	QWT_D(d);
	if (d->m_xScale == xVal && d->m_yScale == yVal && d->m_zScale == zVal)
		return;

	d->m_xScale = (xVal < DBL_EPSILON) ? DBL_EPSILON : xVal;
	d->m_yScale = (yVal < DBL_EPSILON) ? DBL_EPSILON : yVal;
	d->m_zScale = (zVal < DBL_EPSILON) ? DBL_EPSILON : zVal;

	update();
	emit scaleChanged(xVal, yVal, zVal);
}

/**
  Set the (zoom in addition to scale).
		@param val zoom value (value == 1 indicates no zooming)
*/
void Qwt3DPlot::setZoom(double val)
{
	QWT_D(d);
	if (d->m_zoom == val)
		return;

	d->m_zoom = (val < DBL_EPSILON) ? DBL_EPSILON : val;
	update();
	emit zoomChanged(val);
}

/*** End of inlined file: qwt3d_movements.cpp ***/


/*** Start of inlined file: qwt3d_lighting.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif

/**
 * @brief Enable or disable lighting
 * @param val True to enable, false to disable
 * @details Lighting parameters are stored on CPU only. No GL_LIGHTING
 *          glEnable/glDisable calls are made. Shader-based lighting
 *          will use these stored parameters as uniform values.
 */
void Qwt3DPlot::enableLighting(bool val)
{
	QWT_D(d);
	if (d->m_lightingEnabled == val)
		return;

	d->m_lightingEnabled = val;

	if (!initializedGL())
		return;
	update();
}

void Qwt3DPlot::disableLighting(bool val)
{
	enableLighting(!val);
}

bool Qwt3DPlot::lightingEnabled() const
{
	QWT_DC(d);
	return d->m_lightingEnabled;
}

/**
  @param light light number [0..7]
  @see setLight
*/
void Qwt3DPlot::illuminate(unsigned light)
{
	QWT_D(d);
	if (light > 7)
		return;
	d->m_lights[ light ].unlit = false;
	update();
}

/**
  @param light light number [0..7]
  @see setLight
*/
void Qwt3DPlot::blowout(unsigned light)
{
	QWT_D(d);
	if (light > 7)
		return;
	d->m_lights[ light ].unlit = true;
	update();
}

/**
  @brief Sets material component (RGBA)
  @details Parameters are stored on CPU for future shader uniform upload.
		   No glMaterialfv calls are made.
*/
void Qwt3DPlot::setMaterialComponent(unsigned int property, double r, double g, double b, double a)
{
	QWT_D(d);

	RGBA* component = nullptr;
	if (property == GL_AMBIENT)
		component = &d->m_material.ambient;
	else if (property == GL_DIFFUSE)
		component = &d->m_material.diffuse;
	else if (property == GL_SPECULAR)
		component = &d->m_material.specular;

	if (!component)
		return;

	*component = RGBA(r, g, b, a);
	update();
}

/**
  @brief Sets material component (intensity)
  @details Convenience function: sets r=g=b=intensity, a=1.0
*/
void Qwt3DPlot::setMaterialComponent(unsigned int property, double intensity)
{
	setMaterialComponent(property, intensity, intensity, intensity, 1.0);
}

/**
  @brief Sets shininess exponent
  @details Parameter is stored on CPU for future shader uniform upload.
		   No glMaterialf calls are made.
*/
void Qwt3DPlot::setShininess(double exponent)
{
	QWT_D(d);
	d->m_material.shininess = exponent;
	update();
}

/**
  @brief Sets light component (RGBA)
  @details Parameters are stored on CPU for future shader uniform upload.
		   No glLightfv calls are made.
*/
void Qwt3DPlot::setLightComponent(unsigned int property, double r, double g, double b, double a, unsigned light)
{
	QWT_D(d);
	if (light > 7)
		return;

	RGBA* component = nullptr;
	if (property == GL_AMBIENT)
		component = &d->m_lights[ light ].ambient;
	else if (property == GL_DIFFUSE)
		component = &d->m_lights[ light ].diffuse;
	else if (property == GL_SPECULAR)
		component = &d->m_lights[ light ].specular;

	if (!component)
		return;

	*component = RGBA(r, g, b, a);
	update();
}

/**
  @brief Sets light component (intensity)
  @details Convenience function: sets r=g=b=intensity, a=1.0
*/
void Qwt3DPlot::setLightComponent(unsigned int property, double intensity, unsigned light)
{
	setLightComponent(property, intensity, intensity, intensity, 1.0, light);
}

/**
  @brief Returns, whether light idx is switched on
  @details The modernized renderer uses a single light; the per light flags of
		   the classic API are still stored and illuminate()/blowout() switch
		   light 0 on and off.
  @param idx light number [0..7]
  @return true, when light idx is switched on
*/
bool Qwt3DPlot::isLightIlluminated(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? !d->m_lights[ idx ].unlit : false;
}

/**
  @brief Returns a stored light component (RGBA)
  @param property GL_AMBIENT, GL_DIFFUSE or GL_SPECULAR
  @param light light number [0..7]
  @return the component; white when the property is unknown
*/
RGBA Qwt3DPlot::lightComponent(unsigned int property, unsigned light) const
{
	QWT_DC(d);
	if (light > 7)
		return RGBA(1.0, 1.0, 1.0, 1.0);

	switch (property) {
	case GL_AMBIENT:
		return d->m_lights[ light ].ambient;
	case GL_DIFFUSE:
		return d->m_lights[ light ].diffuse;
	case GL_SPECULAR:
		return d->m_lights[ light ].specular;
	default:
		break;
	}

	return RGBA(1.0, 1.0, 1.0, 1.0);
}

/**
  @brief Returns a stored material component (RGBA)
  @param property GL_AMBIENT, GL_DIFFUSE or GL_SPECULAR
  @return the component; white when the property is unknown
*/
RGBA Qwt3DPlot::materialComponent(unsigned int property) const
{
	QWT_DC(d);

	switch (property) {
	case GL_AMBIENT:
		return d->m_material.ambient;
	case GL_DIFFUSE:
		return d->m_material.diffuse;
	case GL_SPECULAR:
		return d->m_material.specular;
	default:
		break;
	}

	return RGBA(1.0, 1.0, 1.0, 1.0);
}

/**
  @brief Returns the shininess exponent of the material
*/
double Qwt3DPlot::shininess() const
{
	QWT_DC(d);
	return d->m_material.shininess;
}

/**
  @brief Set the rotation angle of the light source
  @param xVal angle in degree to rotate around the X axis
  @param yVal angle in degree to rotate around the Y axis
  @param zVal angle in degree to rotate around the Z axis
  @param light light number
*/
void Qwt3DPlot::setLightRotation(double xVal, double yVal, double zVal, unsigned light)
{
	QWT_D(d);
	if (light > 7)
		return;
	d->m_lights[ light ].rot.x = xVal;
	d->m_lights[ light ].rot.y = yVal;
	d->m_lights[ light ].rot.z = zVal;
}

/**
  @brief Set the shift in light source (world) coordinates
  @param xVal shift along (world) X axis
  @param yVal shift along (world) Y axis
  @param zVal shift along (world) Z axis
  @param light light number
*/
void Qwt3DPlot::setLightShift(double xVal, double yVal, double zVal, unsigned light)
{
	QWT_D(d);
	if (light > 7)
		return;
	d->m_lights[ light ].shift.x = xVal;
	d->m_lights[ light ].shift.y = yVal;
	d->m_lights[ light ].shift.z = zVal;
}

/**
 * @brief Apply light parameters (CPU-side only)
 * @details No GL light calls. Light parameters are stored in the Light struct
 *          and will be uploaded as shader uniforms in the modernization task.
 */
void Qwt3DPlot::applyLight(unsigned)
{
	// No GL calls — lighting params stored on CPU for shader uniform upload
}

/**
 * @brief Apply all light parameters (CPU-side only)
 * @details No GL light/material calls. Iterates lights to ensure all
 *          parameters are up to date on CPU side.
 */
void Qwt3DPlot::applyLights()
{
	// No GL calls — lighting handled via CPU-stored parameters
	// Shader-based lighting will read these as uniforms
}

/*** End of inlined file: qwt3d_lighting.cpp ***/


/*** Start of inlined file: qwt3d_colorlegend.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#endif

#include <QOpenGLFunctions>
#include <QOpenGLBuffer>
#include <QOpenGLShaderProgram>

class Qwt3DColorLegend::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DColorLegend)

public:
	PrivateData(Qwt3DColorLegend* p) : q_ptr(p)
	{
		m_axisposition = Qwt3DColorLegend::Left;
		m_orientation  = Qwt3DColorLegend::BottomTop;
		m_showaxis     = true;
		m_position     = Qwt3DColorLegend::PosCustom;
		m_useAbsolute  = false;
	}

	Qwt3DLabel m_caption;
	ParallelEpiped m_pe;
	Tuple m_relMin, m_relMax;
	Qwt3DAxis m_axis;
	Qwt3DColorLegend::SCALEPOSITION m_axisposition;
	Qwt3DColorLegend::ORIENTATION m_orientation;
	bool m_showaxis;
	Qwt3DColorLegend::Position m_position;
	QRectF m_absoluteRect;
	bool m_useAbsolute;
};

Qwt3DColorLegend::Qwt3DColorLegend() : QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	d->m_axis.setNumbers(true);
	d->m_axis.setScaling(true);
	d->m_axis.setNumberColor(RGBA(0, 0, 0, 1));
	d->m_axis.setNumberAnchor(CenterRight);
	d->m_axis.setNumberFont(QFont("Courier", 8));

	d->m_caption.setFont("Courier", 10, QFont::Bold);
	d->m_caption.setColor(RGBA(0, 0, 0, 1));
	setRelPosition(Tuple(0.94, 1 - 0.36), Tuple(0.97, 1 - 0.04));
}

Qwt3DColorLegend::~Qwt3DColorLegend() = default;

void Qwt3DColorLegend::setTitleString(QString const& s)
{
	QWT_D(d);
	d->m_caption.setString(s);
}

void Qwt3DColorLegend::setTitleFont(QString const& family, int pointSize, int weight, bool italic)
{
	QWT_D(d);
	d->m_caption.setFont(family, pointSize, weight, italic);
}

void Qwt3DColorLegend::setLimits(double start, double stop)
{
	QWT_D(d);
	d->m_axis.setLimits(start, stop);
}

void Qwt3DColorLegend::setMajors(int majors)
{
	QWT_D(d);
	d->m_axis.setMajors(majors);
}

void Qwt3DColorLegend::setMinors(int minors)
{
	QWT_D(d);
	d->m_axis.setMinors(minors);
}

void Qwt3DColorLegend::setAutoScale(bool val)
{
	QWT_D(d);
	d->m_axis.setAutoScale(val);
}

void Qwt3DColorLegend::setScale(SCALETYPE val)
{
	QWT_D(d);
	d->m_axis.setScale(val);
}

void Qwt3DColorLegend::setScale(Qwt3DScale* val)
{
	QWT_D(d);
	d->m_axis.setScale(val);
}

void Qwt3DColorLegend::setOrientation(ORIENTATION orientation, SCALEPOSITION pos)
{
	QWT_D(d);
	d->m_orientation  = orientation;
	d->m_axisposition = pos;

	if (d->m_orientation == BottomTop) {
		if (d->m_axisposition == Bottom || d->m_axisposition == Top)
			d->m_axisposition = Left;
	} else {
		if (d->m_axisposition == Left || d->m_axisposition == Right)
			d->m_axisposition = Bottom;
	}
}

void Qwt3DColorLegend::setRelPosition(Tuple relMin, Tuple relMax)
{
	QWT_D(d);
	d->m_relMin = relMin;
	d->m_relMax = relMax;
	d->m_position = PosCustom;
	d->m_useAbsolute = false;
}

void Qwt3DColorLegend::setPosition(Position pos)
{
	QWT_D(d);
	d->m_position = pos;
	d->m_useAbsolute = false;

	// Default legend dimensions (relative to viewport)
	const double margin = 0.02;
	const double legendW = 0.03;
	const double legendH = 0.32;

	if (pos == PosCustom)
		return;

	double left, right, top, bottom;

	// Horizontal placement
	switch (pos) {
	case PosTopLeft: case PosLeftCenter: case PosBottomLeft:
		left = margin;
		right = margin + legendW;
		break;
	case PosTopCenter: case PosCenter: case PosBottomCenter:
		left = 0.5 - legendW / 2;
		right = 0.5 + legendW / 2;
		break;
	case PosTopRight: case PosRightCenter: case PosBottomRight:
		right = 1.0 - margin;
		left = right - legendW;
		break;
	default:
		return;
	}

	// Vertical placement (rel.y: 0 = top, 1 = bottom, Qt convention)
	switch (pos) {
	case PosTopLeft: case PosTopCenter: case PosTopRight:
		top = margin;
		bottom = margin + legendH;
		break;
	case PosLeftCenter: case PosCenter: case PosRightCenter:
		top = 0.5 - legendH / 2;
		bottom = 0.5 + legendH / 2;
		break;
	case PosBottomLeft: case PosBottomCenter: case PosBottomRight:
		bottom = 1.0 - margin;
		top = bottom - legendH;
		break;
	default:
		return;
	}

	d->m_relMin = Tuple(left, top);
	d->m_relMax = Tuple(right, bottom);
}

void Qwt3DColorLegend::setAbsolutePosition(const QRectF& pixelRect)
{
	QWT_D(d);
	d->m_absoluteRect = pixelRect;
	d->m_useAbsolute = true;
	d->m_position = PosCustom;
}

Qwt3DColorLegend::Position Qwt3DColorLegend::position() const
{
	QWT_DC(d);
	return d->m_position;
}

/**
 * @brief 返回绝对像素位置
 * @return 绝对像素矩形
 */
QRectF Qwt3DColorLegend::absolutePosition() const
{
	QWT_DC(d);
	return d->m_absoluteRect;
}

/**
 * @brief 返回是否使用绝对定位
 * @return true 如果使用绝对像素坐标定位
 */
bool Qwt3DColorLegend::useAbsolutePosition() const
{
	QWT_DC(d);
	return d->m_useAbsolute;
}

/**
 * @brief 返回图例方向
 * @return ORIENTATION 枚举值
 */
Qwt3DColorLegend::ORIENTATION Qwt3DColorLegend::orientation() const
{
	QWT_DC(d);
	return d->m_orientation;
}

/**
 * @brief 返回刻度位置
 * @return SCALEPOSITION 枚举值
 */
Qwt3DColorLegend::SCALEPOSITION Qwt3DColorLegend::scalePosition() const
{
	QWT_DC(d);
	return d->m_axisposition;
}

/**
 * @brief 返回是否绘制刻度
 * @return true 如果绘制刻度
 */
bool Qwt3DColorLegend::drawScale() const
{
	QWT_DC(d);
	return d->m_showaxis;
}

/**
 * @brief 返回刻度范围
 * @param[out] start 起始值
 * @param[out] stop 终止值
 */
void Qwt3DColorLegend::limits(double& start, double& stop) const
{
	QWT_DC(d);
	d->m_axis.limits(start, stop);
}

/**
 * @brief 返回主刻度数
 * @return 主刻度数
 */
int Qwt3DColorLegend::majors() const
{
	QWT_DC(d);
	return d->m_axis.majors();
}

/**
 * @brief 返回次刻度数
 * @return 次刻度数
 */
int Qwt3DColorLegend::minors() const
{
	QWT_DC(d);
	return d->m_axis.minors();
}

/**
 * @brief 返回图例标题文本
 * @return 标题字符串
 */
QString Qwt3DColorLegend::titleString() const
{
	QWT_DC(d);
	return d->m_caption.string();
}

void Qwt3DColorLegend::setGeometryInternal(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	Tuple relMin = d->m_relMin;
	Tuple relMax = d->m_relMax;

	// Convert absolute pixel coordinates to relative on each draw
	// so the legend tracks viewport resize correctly
	if (d->m_useAbsolute) {
		if (ctx.viewport.width() > 0 && ctx.viewport.height() > 0) {
			relMin = Tuple(d->m_absoluteRect.left() / ctx.viewport.width(),
						   d->m_absoluteRect.top() / ctx.viewport.height());
			relMax = Tuple(d->m_absoluteRect.right() / ctx.viewport.width(),
						   d->m_absoluteRect.bottom() / ctx.viewport.height());
		}
	}

	d->m_pe.minVertex = ctx.relativePosition(Triple(relMin.x, relMin.y, 0.99));
	d->m_pe.maxVertex = ctx.relativePosition(Triple(relMax.x, relMax.y, 0.99));

	double diff = 0;
	Triple b;
	Triple e;

	switch (d->m_axisposition) {
	case Qwt3DColorLegend::Left:
		b   = d->m_pe.minVertex;
		e   = d->m_pe.maxVertex;
		e.x = b.x;
		d->m_axis.setTicOrientation(-1, 0, 0);
		d->m_axis.setNumberAnchor(CenterRight);
		diff = d->m_pe.maxVertex.x - d->m_pe.minVertex.x;
		break;
	case Qwt3DColorLegend::Right:
		e   = d->m_pe.maxVertex;
		b   = d->m_pe.minVertex;
		b.x = e.x;
		d->m_axis.setTicOrientation(+1, 0, 0);
		d->m_axis.setNumberAnchor(CenterLeft);
		diff = d->m_pe.maxVertex.x - d->m_pe.minVertex.x;
		break;
	case Qwt3DColorLegend::Top:
		e   = d->m_pe.maxVertex;
		b   = d->m_pe.minVertex;
		b.z = e.z;
		d->m_axis.setTicOrientation(0, 0, +1);
		d->m_axis.setNumberAnchor(BottomCenter);
		diff = d->m_pe.maxVertex.z - d->m_pe.minVertex.z;
		break;
	case Qwt3DColorLegend::Bottom:
		b   = d->m_pe.minVertex;
		e   = d->m_pe.maxVertex;
		e.z = b.z;
		d->m_axis.setTicOrientation(0, 0, -1);
		d->m_axis.setNumberAnchor(TopCenter);
		diff = d->m_pe.maxVertex.z - d->m_pe.minVertex.z;
		break;
	default:
		break;
	}

	d->m_axis.setPosition(b, e);
	diff /= 10;

	d->m_axis.setTicLength(diff, 0.6 * diff);

	Triple c;
	c.x = d->m_pe.minVertex.x + ((d->m_pe.maxVertex - d->m_pe.minVertex) / 2).x;
	c.z = d->m_pe.maxVertex.z;
	c.z += (d->m_pe.maxVertex.z - d->m_pe.minVertex.z) / 20;
	c.y = d->m_pe.maxVertex.y;

	d->m_caption.setPosition(c, BottomCenter);
}

ParallelEpiped Qwt3DColorLegend::geometry() const
{
	QWT_DC(d);
	return d->m_pe;
}

void Qwt3DColorLegend::drawScale(bool val)
{
	QWT_D(d);
	d->m_showaxis = val;
}

void Qwt3DColorLegend::drawNumbers(bool val)
{
	QWT_D(d);
	d->m_axis.setNumbers(val);
}

/**
 * @brief Draws the color legend using VBO + polygon/line shaders
 * @param ctx Render context providing shaders, matrices, and coordinate conversion
 * @details Renders the color bar as a set of quads using VBO + polygon shader,
 *          the border outline using VBO + line shader, then delegates axis
 *          and caption drawing to their respective draw() methods.
 */
void Qwt3DColorLegend::draw(const Qwt3DRenderContext& ctx)
{
	if (colors.empty())
		return;

	QWT_D(d);

	setGeometryInternal(ctx);

	Triple one = d->m_pe.minVertex;
	Triple two = d->m_pe.maxVertex;

	double h = (d->m_orientation == Qwt3DColorLegend::BottomTop) ? (two - one).z / colors.size()
															: (two - one).x / colors.size();

	// --- Draw color bar quads using VBO + polygon shader ---
	{
		auto* polyShader = ctx.polygonShader;
		auto* lineShader = ctx.lineShader;
		auto* f = QOpenGLContext::currentContext()->functions();

		if (polyShader) {
			// Build quad vertices: position(3) + color(4) = 7 floats per vertex
			QVector<float> verts;
			size_t size = colors.size();

			if (d->m_orientation == Qwt3DColorLegend::BottomTop) {
				for (unsigned i = 1; i <= size; ++i) {
					const RGBA& rgb = colors[ i - 1 ];
					float cr = static_cast< float >(rgb.r);
					float cg = static_cast< float >(rgb.g);
					float cb = static_cast< float >(rgb.b);
					float ca = static_cast< float >(rgb.a);

					// Quad: BL, TL, BR, TR (triangle strip)
					// BL
					verts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(one.z + (i - 1) * h)
						  << cr << cg << cb << ca;
					// TL
					verts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(one.z + i * h)
						  << cr << cg << cb << ca;
					// BR
					verts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(one.z + (i - 1) * h)
						  << cr << cg << cb << ca;
					// TR
					verts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(one.z + i * h)
						  << cr << cg << cb << ca;
				}
			} else {
				for (unsigned i = 1; i <= size; ++i) {
					const RGBA& rgb = colors[ i - 1 ];
					float cr = static_cast< float >(rgb.r);
					float cg = static_cast< float >(rgb.g);
					float cb = static_cast< float >(rgb.b);
					float ca = static_cast< float >(rgb.a);

					// BL
					verts << static_cast< float >(one.x + (i - 1) * h) << static_cast< float >(one.y) << static_cast< float >(one.z)
						  << cr << cg << cb << ca;
					// TL
					verts << static_cast< float >(one.x + (i - 1) * h) << static_cast< float >(one.y) << static_cast< float >(two.z)
						  << cr << cg << cb << ca;
					// BR
					verts << static_cast< float >(one.x + i * h) << static_cast< float >(one.y) << static_cast< float >(one.z)
						  << cr << cg << cb << ca;
					// TR
					verts << static_cast< float >(one.x + i * h) << static_cast< float >(one.y) << static_cast< float >(two.z)
						  << cr << cg << cb << ca;
				}
			}

			QOpenGLBuffer vbo(QOpenGLBuffer::VertexBuffer);
			vbo.create();
			vbo.bind();
			vbo.allocate(verts.constData(), verts.size() * sizeof(float));

			polyShader->bind();
			polyShader->setUniformValue("uModelView", ctx.modelView);
			polyShader->setUniformValue("uProjection", ctx.projection);
			polyShader->setUniformValue("uAlpha", 1.0f);

			int stride = 7 * sizeof(float);
			polyShader->enableAttributeArray(0);
			polyShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
			polyShader->enableAttributeArray(1);
			polyShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 4, stride);

			// Draw each quad as a triangle strip
			int vertsPerQuad = 4;
			if (ctx.vectorExport) {
				// gl2ps cannot see the shader colors: feed the quads directly
				for (int i = 0; i < static_cast< int >(colors.size()); ++i) {
					qwt3dEmitVerticesForVectorExport(GL_TRIANGLE_STRIP,
													 verts.constData() + static_cast< qsizetype >(i) * vertsPerQuad * 7,
													 vertsPerQuad, nullptr, 0, nullptr,
													 ctx.modelView.constData(), ctx.projection.constData());
				}
			} else {
				for (int i = 0; i < static_cast< int >(colors.size()); ++i) {
					f->glDrawArrays(GL_TRIANGLE_STRIP, i * vertsPerQuad, vertsPerQuad);
				}
			}

			polyShader->disableAttributeArray(0);
			polyShader->disableAttributeArray(1);
			polyShader->release();
			vbo.release();
			vbo.destroy();
		}

		// --- Draw border outline using VBO + line shader ---
		if (lineShader) {
			float br = 0.0f, bg = 0.0f, bb = 0.0f, ba = 1.0f;  // black border
			QVector<float> lineVerts;
			// BL -> TL
			lineVerts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(one.z) << br << bg << bb << ba;
			lineVerts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(two.z) << br << bg << bb << ba;
			// TL -> TR
			lineVerts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(two.z) << br << bg << bb << ba;
			lineVerts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(two.z) << br << bg << bb << ba;
			// TR -> BR
			lineVerts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(two.z) << br << bg << bb << ba;
			lineVerts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(one.z) << br << bg << bb << ba;
			// BR -> BL
			lineVerts << static_cast< float >(two.x) << static_cast< float >(one.y) << static_cast< float >(one.z) << br << bg << bb << ba;
			lineVerts << static_cast< float >(one.x) << static_cast< float >(one.y) << static_cast< float >(one.z) << br << bg << bb << ba;

			QOpenGLBuffer vbo(QOpenGLBuffer::VertexBuffer);
			vbo.create();
			vbo.bind();
			vbo.allocate(lineVerts.constData(), lineVerts.size() * sizeof(float));

			lineShader->bind();
			lineShader->setUniformValue("uModelView", ctx.modelView);
			lineShader->setUniformValue("uProjection", ctx.projection);

			int stride = 7 * sizeof(float);
			lineShader->enableAttributeArray(0);
			lineShader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
			lineShader->enableAttributeArray(1);
			lineShader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 4, stride);

			if (ctx.vectorExport) {
				qwt3dEmitVerticesForVectorExport(GL_LINES, lineVerts.constData(), lineVerts.size() / 7,
												 nullptr, 0, nullptr,
												 ctx.modelView.constData(), ctx.projection.constData());
			} else {
				f->glLineWidth(1.0f);
				f->glDrawArrays(GL_LINES, 0, lineVerts.size() / 7);
			}

			lineShader->disableAttributeArray(0);
			lineShader->disableAttributeArray(1);
			lineShader->release();
			vbo.release();
			vbo.destroy();
		}
	}

	// Draw axis and caption
	if (d->m_showaxis)
		d->m_axis.draw(ctx);

	d->m_caption.draw(ctx);
}

/*** End of inlined file: qwt3d_colorlegend.cpp ***/


/*** Start of inlined file: qwt3d_plot.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif

#include <algorithm>
#include <cfloat>
#include <cmath>

Qwt3DPlot::PrivateData::PrivateData(Qwt3DPlot* q)
	: q_ptr(q)
	, m_coordinates(Triple(0, 0, 0), Triple(0, 0, 0))
	, m_xRot(0.0)
	, m_yRot(0.0)
	, m_zRot(0.0)
	, m_xShift(0.0)
	, m_yShift(0.0)
	, m_zShift(0.0)
	, m_zoom(1.0)
	, m_xScale(1.0)
	, m_yScale(1.0)
	, m_zScale(1.0)
	, m_xVPShift(0.0)
	, m_yVPShift(0.0)
	, m_bgColor(RGBA(1.0, 1.0, 1.0, 1.0))
	, m_ortho(true)
	, m_displayLegend(false)
	, m_titleAnchor(TopCenter)
	, m_lastMouseMovePosition(0, 0)
	, m_pressed(false)
	, m_mouseRotSpeed(0.5)
	, m_mouseScaleSpeed(5.0)
	, m_mouseShiftSpeed(2.0)
	, m_mouseInputEnabled(true)
	, m_kPressed(false)
	, m_kbdInputEnabled(true)
	, m_kbdRotSpeed(3.0)
	, m_kbdScaleSpeed(5.0)
	, m_kbdShiftSpeed(5.0)
	, m_lightingEnabled(false)
	, m_vectorExport(false)
	, m_initializedGL(false)
	, m_renderPixmapRequest(false)
{
	m_lights.resize(8);
}

/**
 * @brief Constructs a Qwt3DPlot widget
 * @param parent Parent widget
 */
Qwt3DPlot::Qwt3DPlot(QWidget* parent) : QOpenGLWidget(parent), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);

	d->m_title.setFont("Courier", 16, QFont::Bold);
	d->m_title.setString("");

	setTitlePosition(0.95);

	setFocusPolicy(Qt::StrongFocus);
	assignMouse(Qt::LeftButton,
				Qwt3DMouseState(Qt::LeftButton, Qt::ShiftModifier),
				Qt::LeftButton,
				Qwt3DMouseState(Qt::LeftButton, Qt::AltModifier),
				Qwt3DMouseState(Qt::LeftButton, Qt::AltModifier),
				Qwt3DMouseState(Qt::LeftButton, Qt::AltModifier | Qt::ShiftModifier),
				Qwt3DMouseState(Qt::LeftButton, Qt::AltModifier | Qt::ControlModifier),
				Qwt3DMouseState(Qt::LeftButton, Qt::ControlModifier),
				Qwt3DMouseState(Qt::LeftButton, Qt::ControlModifier));
	// The roll is the one rotation a plain left drag cannot reach: the middle
	// button is bound to it in addition to the Shift+left assignment above.
	setRollMouse(Qwt3DMouseState(Qt::MiddleButton));

	assignKeyboard(Qt::Key_Down,
				   Qt::Key_Up,
				   Qwt3DKeyboardState(Qt::Key_Right, Qt::ShiftModifier),
				   Qwt3DKeyboardState(Qt::Key_Left, Qt::ShiftModifier),
				   Qt::Key_Right,
				   Qt::Key_Left,
				   Qwt3DKeyboardState(Qt::Key_Right, Qt::AltModifier),
				   Qwt3DKeyboardState(Qt::Key_Left, Qt::AltModifier),
				   Qwt3DKeyboardState(Qt::Key_Down, Qt::AltModifier),
				   Qwt3DKeyboardState(Qt::Key_Up, Qt::AltModifier),
				   Qwt3DKeyboardState(Qt::Key_Down, Qt::AltModifier | Qt::ShiftModifier),
				   Qwt3DKeyboardState(Qt::Key_Up, Qt::AltModifier | Qt::ShiftModifier),
				   Qwt3DKeyboardState(Qt::Key_Down, Qt::AltModifier | Qt::ControlModifier),
				   Qwt3DKeyboardState(Qt::Key_Up, Qt::AltModifier | Qt::ControlModifier),
				   Qwt3DKeyboardState(Qt::Key_Right, Qt::ControlModifier),
				   Qwt3DKeyboardState(Qt::Key_Left, Qt::ControlModifier),
				   Qwt3DKeyboardState(Qt::Key_Down, Qt::ControlModifier),
				   Qwt3DKeyboardState(Qt::Key_Up, Qt::ControlModifier));
	setKeySpeed(3, 5, 5);

	d->m_legend.setLimits(0, 100);
	d->m_legend.setMajors(10);
	d->m_legend.setMinors(2);
	d->m_legend.setOrientation(Qwt3DColorLegend::BottomTop, Qwt3DColorLegend::Left);

	disableLighting();
}

/**
 * @brief Destructor
 */
Qwt3DPlot::~Qwt3DPlot()
{
	// Detach all items (do not delete them — items own their lifetime)
	QWT_D(d);
	while (!d->m_items.isEmpty())
		d->m_items.first()->detach();
}

// Inline getter/setter implementations

Qwt3DCoordinateSystem* Qwt3DPlot::coordinates()
{
	QWT_D(d);
	return &d->m_coordinates;
}

Qwt3DColorLegend* Qwt3DPlot::legend()
{
	QWT_D(d);
	return &d->m_legend;
}

double Qwt3DPlot::xRotation() const
{
	QWT_DC(d);
	return d->m_xRot;
}

double Qwt3DPlot::yRotation() const
{
	QWT_DC(d);
	return d->m_yRot;
}

double Qwt3DPlot::zRotation() const
{
	QWT_DC(d);
	return d->m_zRot;
}

double Qwt3DPlot::xShift() const
{
	QWT_DC(d);
	return d->m_xShift;
}

double Qwt3DPlot::yShift() const
{
	QWT_DC(d);
	return d->m_yShift;
}

double Qwt3DPlot::zShift() const
{
	QWT_DC(d);
	return d->m_zShift;
}

double Qwt3DPlot::xViewportShift() const
{
	QWT_DC(d);
	return d->m_xVPShift;
}

double Qwt3DPlot::yViewportShift() const
{
	QWT_DC(d);
	return d->m_yVPShift;
}

double Qwt3DPlot::xScale() const
{
	QWT_DC(d);
	return d->m_xScale;
}

double Qwt3DPlot::yScale() const
{
	QWT_DC(d);
	return d->m_yScale;
}

double Qwt3DPlot::zScale() const
{
	QWT_DC(d);
	return d->m_zScale;
}

double Qwt3DPlot::zoom() const
{
	QWT_DC(d);
	return d->m_zoom;
}

bool Qwt3DPlot::ortho() const
{
	QWT_DC(d);
	return d->m_ortho;
}

ASPECTRATIOMODE Qwt3DPlot::aspectRatioMode() const
{
	QWT_DC(d);
	return d->m_aspectRatioMode;
}

RGBA Qwt3DPlot::backgroundRGBAColor() const
{
	QWT_DC(d);
	return d->m_bgColor;
}

ParallelEpiped Qwt3DPlot::hull() const
{
	QWT_DC(d);
	return d->m_hull;
}

void Qwt3DPlot::setTitleColor(RGBA col)
{
	QWT_D(d);
	d->m_title.setColor(col);
}

void Qwt3DPlot::setTitle(const QString& title)
{
	QWT_D(d);
	d->m_title.setString(title);
}

/**
 * @brief 返回标题文本
 * @return 标题字符串
 * @details 委托到内部 Qwt3DLabel 的 string() getter。
 *          setTitle() 通过 d->m_title.setString(title) 设置，此处返回 d->m_title.string()。
 */
QString Qwt3DPlot::title() const
{
	QWT_DC(d);
	return d->m_title.string();
}

void Qwt3DPlot::setTheme(const Qwt3DTheme& theme)
{
	QWT_D(d);
	d->m_theme = theme;
	theme.apply(this);
}

Qwt3DTheme Qwt3DPlot::theme() const
{
	QWT_DC(d);
	return d->m_theme;
}

void Qwt3DPlot::applyTheme(Qwt3DTheme::Preset preset)
{
	setTheme(Qwt3DTheme::create(preset));
}

void Qwt3DPlot::applyTheme(const QString& presetName)
{
	setTheme(Qwt3DTheme::create(presetName));
}

double Qwt3DPlot::xLightRotation(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].rot.x : 0;
}

double Qwt3DPlot::yLightRotation(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].rot.y : 0;
}

double Qwt3DPlot::zLightRotation(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].rot.z : 0;
}

double Qwt3DPlot::xLightShift(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].shift.x : 0;
}

double Qwt3DPlot::yLightShift(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].shift.y : 0;
}

double Qwt3DPlot::zLightShift(unsigned idx) const
{
	QWT_DC(d);
	return (idx < 8) ? d->m_lights[ idx ].shift.z : 0;
}

bool Qwt3DPlot::hasItems() const
{
	QWT_DC(d);
	return !d->m_items.isEmpty();
}

bool Qwt3DPlot::initializedGL() const
{
	QWT_DC(d);
	return d->m_initializedGL;
}

/**
 * @brief Returns the current model-view matrix
 * @return The model-view matrix computed during the last paintGL() call
 * @details Items use this matrix in their shader uniforms to transform
 *          vertex positions from model space to view space.
 */
QMatrix4x4 Qwt3DPlot::modelViewMatrix() const
{
	QWT_DC(d);
	return d->m_modelView;
}

/**
 * @brief Returns the current projection matrix
 * @return The projection matrix computed during the last paintGL() call
 * @details Items use this matrix in their shader uniforms to transform
 *          vertex positions from view space to clip space.
 */
QMatrix4x4 Qwt3DPlot::projectionMatrix() const
{
	QWT_DC(d);
	return d->m_projection;
}

/**
 * @brief Sets up the OpenGL rendering state
 * @details Compiles shared GLSL shaders (line, point, polygon, text) for use
 *          by drawables and items. Enables blend and depth test.
 */
void Qwt3DPlot::initializeGL()
{
	QWT_D(d);

	glEnable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);

	// Compile shared generic shaders
	auto compileShader = [](const QString& vertPath, const QString& fragPath) -> std::unique_ptr< QOpenGLShaderProgram > {
		auto program = qwt_make_unique< QOpenGLShaderProgram >();
		if (!program->addShaderFromSourceFile(QOpenGLShader::Vertex, vertPath)) {
			qWarning("Failed to compile vertex shader %s: %s", vertPath.toLatin1().constData(),
					 program->log().toLatin1().constData());
			return nullptr;
		}
		if (!program->addShaderFromSourceFile(QOpenGLShader::Fragment, fragPath)) {
			qWarning("Failed to compile fragment shader %s: %s", fragPath.toLatin1().constData(),
					 program->log().toLatin1().constData());
			return nullptr;
		}
		if (!program->link()) {
			qWarning("Failed to link shader program: %s", program->log().toLatin1().constData());
			return nullptr;
		}
		return program;
	};

	d->m_lineShader = compileShader(":/shaders/line.vert", ":/shaders/line.frag");
	d->m_pointShader = compileShader(":/shaders/point.vert", ":/shaders/point.frag");
	d->m_polygonShader = compileShader(":/shaders/polygon.vert", ":/shaders/polygon.frag");
	d->m_textShader = compileShader(":/shaders/text.vert", ":/shaders/text.frag");

	// a (re)created context invalidates the GL objects of the text batch
	d->m_textBatch.invalidate();

	d->m_initializedGL = true;
	if (d->m_renderPixmapRequest) {
		update();
		d->m_renderPixmapRequest = false;
	}
}

/**
 * @brief Paints the widget's content
 * @details Uses CPU-side QMatrix4x4 for view/projection calculation.
 *          All rendering uses VBO/VAO + GLSL shaders.
 */
/**
 * @brief Tells, whether the scene is being replayed for the vector export
 * @return true while the GL render mode is GL_FEEDBACK
 * @details The gl2ps vector writer captures the scene from the GL feedback
 *          buffer, where the per vertex color is the fixed-function current
 *          color - which the shader based render path never writes. Items
 *          query this flag and switch to the immediate mode export path
 *          (qwt3dEmitVerticesForVectorExport()) then.
 */
bool Qwt3DPlot::isVectorExportActive() const
{
	QWT_DC(d);
	return d->m_vectorExport;
}

void Qwt3DPlot::paintGL()
{
	QWT_D(d);

	// While gl2ps replays the scene (GL_FEEDBACK) the feedback buffer records
	// the fixed-function current color per vertex; the shader paths never
	// publish their colors there, so the items take their export path.
	GLint renderMode = GL_RENDER;
	glGetIntegerv(GL_RENDER_MODE, &renderMode);
	d->m_vectorExport = (renderMode == GL_FEEDBACK);

	glClearColor(d->m_bgColor.r, d->m_bgColor.g, d->m_bgColor.b, d->m_bgColor.a);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Calculate view transform on CPU (no glRotatef/glTranslatef/glPushMatrix)
	Triple beg = d->m_coordinates.first();
	Triple end = d->m_coordinates.second();
	Triple center = beg + (end - beg) / 2;
	Triple dv = end - beg;

	double normX = 1.0, normY = 1.0, normZ = 1.0;
	double radius;

	if (d->m_aspectRatioMode == AUTOFILL) {
		double maxRange = std::max({dv.x, dv.y, dv.z});
		if (maxRange > 0) {
			normX = (dv.x > 0) ? maxRange / dv.x : 1.0;
			normY = (dv.y > 0) ? maxRange / dv.y : 1.0;
			normZ = (dv.z > 0) ? maxRange / dv.z : 1.0;
		}
		radius = (maxRange > 0) ? maxRange * sqrt(3.0) / 2.0 : 1.0;
	} else {
		radius = (center - beg).length();
	}

	QMatrix4x4 modelView;
	modelView.setToIdentity();
	modelView.rotate(d->m_xRot - 90, 1.0f, 0.0f, 0.0f);
	modelView.rotate(d->m_yRot, 0.0f, 1.0f, 0.0f);
	modelView.rotate(d->m_zRot, 0.0f, 0.0f, 1.0f);
	modelView.scale(static_cast< float >(d->m_zoom * d->m_xScale * normX),
					static_cast< float >(d->m_zoom * d->m_yScale * normY),
					static_cast< float >(d->m_zoom * d->m_zScale * normZ));
	modelView.translate(static_cast< float >(d->m_xShift - center.x),
						 static_cast< float >(d->m_yShift - center.y),
						 static_cast< float >(d->m_zShift - center.z));
	d->m_modelView = modelView;

	QMatrix4x4 projection;
	projection.setToIdentity();
	if (beg != end) {
		if (d->m_ortho) {
			projection.ortho(-radius, +radius, -radius, +radius, 0, 40 * radius);
		} else {
			projection.frustum(-radius, +radius, -radius, +radius, 5 * radius, 400 * radius);
		}
	} else {
		if (d->m_ortho)
			projection.ortho(-1.0, 1.0, -1.0, 1.0, 10.0, 100.0);
		else
			projection.frustum(-1.0, 1.0, -1.0, 1.0, 10.0, 100.0);
	}
	projection.translate(static_cast< float >(d->m_xVPShift * 2 * radius),
						  static_cast< float >(d->m_yVPShift * 2 * radius),
						  static_cast< float >(-7 * radius));
	d->m_projection = projection;

	// Build render context for the user-rotation phase (items + coordinate system)
	Qwt3DRenderContext ctx;
	ctx.modelView = d->m_modelView;
	ctx.projection = d->m_projection;
	ctx.viewport = viewportSize();
	ctx.lineShader = d->m_lineShader.get();
	ctx.polygonShader = d->m_polygonShader.get();
	ctx.textShader = d->m_textShader.get();
	ctx.textBatch = &d->m_textBatch;
	ctx.vectorExport = d->m_vectorExport;

	// Render all attached items (sorted by z-order)
	for (Qwt3DPlotItem* item : d->m_items) {
		if (item->isVisible())
			item->draw();
	}

	// Draw coordinate system
	d->m_coordinates.draw(ctx);

	// All labels of this phase were collected by the batch, draw them at once.
	// During the gl2ps capture the scene is replayed in GL_FEEDBACK mode, where a
	// shader based draw is not defined - the vector writer emits the labels itself.
	if (!d->m_vectorExport)
		d->m_textBatch.flush(d->m_textShader.get(), ctx.modelView, ctx.projection);

	// Draw legend and title with a FIXED modelview (no user rotation)
	// so they stay anchored to the screen regardless of 3D scene rotation.
	// This matches the original libqwtplot3d behavior where legend/title
	// were drawn before user rotation was applied to the modelview matrix.
	QMatrix4x4 savedModelView = d->m_modelView;
	d->m_modelView.setToIdentity();
	d->m_modelView.rotate(-90.0f, 1.0f, 0.0f, 0.0f);

	// Build context for the fixed-MV phase (legend + title)
	Qwt3DRenderContext ctxFixed = ctx;
	ctxFixed.modelView = d->m_modelView;

	if (d->m_displayLegend) {
		for (Qwt3DPlotItem* item : d->m_items)
			item->populateLegendColors(d->m_legend.colors);
		d->m_legend.draw(ctxFixed);
	}

	d->m_title.setRelPosition(d->m_titleRel, d->m_titleAnchor, ctxFixed);
	d->m_title.draw(ctxFixed);

	if (!d->m_vectorExport)
		d->m_textBatch.flush(d->m_textShader.get(), ctxFixed.modelView, ctxFixed.projection);

	// Restore user modelview for subsequent operations (mouse picking, etc.)
	d->m_modelView = savedModelView;
}

/**
 * @brief Sets up the OpenGL view port
 * @param w New width
 * @param h New height
 */
void Qwt3DPlot::resizeGL(int w, int h)
{
	QWT_D(d);
	d->m_viewportWidth = w;
	d->m_viewportHeight = h;
	glViewport(0, 0, w, h);
	paintGL();
}

/**
 * @brief Creates a coordinate system with generating corners beg and end
 * @param beg Minimum vertex of the coordinate system
 * @param end Maximum vertex of the coordinate system
 */
void Qwt3DPlot::createCoordinateSystem(Triple beg, Triple end)
{
	QWT_D(d);
	if (beg != d->m_coordinates.first() || end != d->m_coordinates.second())
		d->m_coordinates.init(beg, end);
}

/**
 * @brief Shows or hides the color legend
 * @param show True to show, false to hide
 * @details The color legend colors are populated from attached items'
 *          dataColor functors during paintGL.
 */
void Qwt3DPlot::showColorLegend(bool show)
{
	QWT_D(d);
	d->m_displayLegend = show;
	update();
}

/**
 * @brief 返回颜色图例是否显示
 * @return true 如果颜色图例已显示
 * @details 返回 d->m_displayLegend。showColorLegend(bool) 通过
 *          d->m_displayLegend = show 设置，此处返回该值。
 */
bool Qwt3DPlot::isColorLegendShown() const
{
	QWT_DC(d);
	return d->m_displayLegend;
}

void Qwt3DPlot::setLegendPosition(Qwt3DColorLegend::Position pos)
{
	QWT_D(d);
	d->m_legend.setPosition(pos);
	update();
}

void Qwt3DPlot::setLegendAbsolutePosition(const QRectF& pixelRect)
{
	QWT_D(d);
	d->m_legend.setAbsolutePosition(pixelRect);
	update();
}

/**
 * @brief Sets the background color
 * @param rgba Background color as RGBA value
 */
void Qwt3DPlot::setBackgroundColor(RGBA rgba)
{
	QWT_D(d);
	d->m_bgColor = rgba;
}

/**
 * @brief Sets up orthogonal or perspective mode and updates widget
 * @param val True for orthogonal projection, false for perspective
 */
void Qwt3DPlot::setOrtho(bool val)
{
	QWT_D(d);
	if (val == d->m_ortho)
		return;
	d->m_ortho = val;
	update();

	emit projectionChanged(val);
}

/**
 * @brief Sets the aspect ratio mode for the 3D coordinate box
 * @param mode AUTOFILL to independently scale each axis to fill the viewport,
 *             DATARATIO to preserve original data proportions
 * @details In AUTOFILL mode (default), each axis is normalized to the same
 *          visual length so the coordinate box appears as a cube, making the
 *          plot fill the viewport. In DATARATIO mode, the original data
 *          proportions are preserved (equal aspect ratio), similar to
 *          matplotlib's plt.axis('equal').
 */
void Qwt3DPlot::setAspectRatioMode(ASPECTRATIOMODE mode)
{
	QWT_D(d);
	if (mode == d->m_aspectRatioMode)
		return;
	d->m_aspectRatioMode = mode;
	update();

	emit aspectRatioModeChanged(mode);
}

/**
 * @brief Sets relative caption position
 * @param rely Relative Y position (0-1). (0.5,0.5) means the anchor point lies in the center of the screen.
 * @param relx Relative X position (0-1)
 * @param anchor Anchor type for title alignment
 */
void Qwt3DPlot::setTitlePosition(double rely, double relx, ANCHOR anchor)
{
	QWT_D(d);
	d->m_titleRel.y = (rely < 0 || rely > 1) ? 0.5 : rely;
	d->m_titleRel.x = (relx < 0 || relx > 1) ? 0.5 : relx;

	d->m_titleAnchor = anchor;
}

/**
 * @brief Sets the caption font
 * @param family Font family name
 * @param pointSize Font point size
 * @param weight Font weight
 * @param italic Whether font is italic
 */
void Qwt3DPlot::setTitleFont(const QString& family, int pointSize, int weight, bool italic)
{
	QWT_D(d);
	d->m_title.setFont(family, pointSize, weight, italic);
}

/**
 * @brief Renders the plot to a pixmap
 * @param w Width (0 for default)
 * @param h Height (0 for default)
 * @param useContext Whether to use existing GL context
 * @return QPixmap of the rendered scene
 */
QPixmap Qwt3DPlot::renderPixmap(int w, int h, bool useContext)
{
	// the pixmap always has the size of the current framebuffer
	Q_UNUSED(w);
	Q_UNUSED(h);

	QWT_D(d);
	if (useContext && d->m_initializedGL) {
		return QPixmap::fromImage(grabFramebuffer());
	} else {
		d->m_renderPixmapRequest = true;
		return QPixmap::fromImage(grabFramebuffer());
	}
}

/**
 * @brief Converts a world coordinate to screen (viewport) coordinates
 * @param world World-space triple
 * @return Screen-space QPointF (pixel coordinates)
 * @details Uses the CPU-side modelView and projection matrices to transform
 *          world coordinates to normalized device coordinates, then maps
 *          to viewport pixels. Replaces the legacy gluProject call.
 */
QPointF Qwt3DPlot::worldToScreen(const Triple& world) const
{
	QWT_DC(d);
	QVector4D worldVec(static_cast< float >(world.x), static_cast< float >(world.y), static_cast< float >(world.z), 1.0f);
	QVector4D clipVec = d->m_projection.map(d->m_modelView.map(worldVec));

	if (clipVec.w() == 0.0f)
		return QPointF(0, 0);

	float ndcX = clipVec.x() / clipVec.w();
	float ndcY = clipVec.y() / clipVec.w();

	int w = (d->m_viewportWidth > 0) ? d->m_viewportWidth : width();
	int h = (d->m_viewportHeight > 0) ? d->m_viewportHeight : height();

	float screenX = (ndcX + 1.0f) * 0.5f * w;
	float screenY = (1.0f - (ndcY + 1.0f) * 0.5f) * h;

	return QPointF(screenX, screenY);
}

/**
 * @brief Converts screen (viewport) coordinates to a world coordinate
 * @param screen Screen-space point (pixel coordinates)
 * @return World-space Triple
 * @details Uses the inverse of the CPU-side modelView and projection matrices
 *          to unproject screen coordinates. The z-component is determined
 *          by the near plane (z=0 in NDC). Replaces the legacy gluUnProject call.
 */
Triple Qwt3DPlot::screenToWorld(const QPointF& screen) const
{
	QWT_DC(d);
	int w = (d->m_viewportWidth > 0) ? d->m_viewportWidth : width();
	int h = (d->m_viewportHeight > 0) ? d->m_viewportHeight : height();

	if (w <= 0 || h <= 0)
		return Triple(0, 0, 0);

	float ndcX = 2.0f * static_cast< float >(screen.x()) / w - 1.0f;
	float ndcY = 1.0f - 2.0f * static_cast< float >(screen.y()) / h;

	QVector3D clipVec(ndcX, ndcY, 0.0f);

	QMatrix4x4 invMVP = (d->m_projection * d->m_modelView).inverted();
	QVector3D worldVec = invMVP.map(clipVec);

	return Triple(worldVec.x(), worldVec.y(), worldVec.z());
}

/**
 * @brief Returns the viewport size in pixels
 */
QSize Qwt3DPlot::viewportSize() const
{
	QWT_DC(d);
	int w = (d->m_viewportWidth > 0) ? d->m_viewportWidth : width();
	int h = (d->m_viewportHeight > 0) ? d->m_viewportHeight : height();
	return QSize(w, h);
}

/**
 * @brief Returns the shared line shader program
 */
QOpenGLShaderProgram* Qwt3DPlot::lineShader() const
{
	QWT_DC(d);
	return d->m_lineShader.get();
}

/**
 * @brief Returns the shared point shader program
 */
QOpenGLShaderProgram* Qwt3DPlot::pointShader() const
{
	QWT_DC(d);
	return d->m_pointShader.get();
}

/**
 * @brief Returns the shared polygon shader program
 */
QOpenGLShaderProgram* Qwt3DPlot::polygonShader() const
{
	QWT_DC(d);
	return d->m_polygonShader.get();
}

/**
 * @brief Returns the shared text shader program
 */
QOpenGLShaderProgram* Qwt3DPlot::textShader() const
{
	QWT_DC(d);
	return d->m_textShader.get();
}

// --- Item list management ---

/**
 * @brief Recalculates the scene from the attached items
 * @details Sorts the item list by z-order, recomputes the plot hull as the
 *          union of all item hulls and recreates the coordinate system.
 *          Shared by attach(), detach() and itemChanged() so that the scene
 *          reflects the items even when no itemChanged() follows the list
 *          mutation (e.g. data was loaded before attach()).
 *          With an empty item list the hull resets to (0,0,0)-(0,0,0).
 */
void Qwt3DPlot::recalculateScene()
{
	QWT_D(d);
	// Re-sort by z-order
	std::sort(d->m_items.begin(), d->m_items.end(),
		[](const Qwt3DPlotItem* a, const Qwt3DPlotItem* b) {
			return a->z() < b->z();
		});

	// Recalculate hull from all items' hulls
	if (!d->m_items.isEmpty()) {
		Triple minV(DBL_MAX, DBL_MAX, DBL_MAX);
		Triple maxV(-DBL_MAX, -DBL_MAX, -DBL_MAX);
		for (const Qwt3DPlotItem* item : qwt_as_const(d->m_items)) {
			ParallelEpiped h = item->hull();
			minV.x = std::min(minV.x, h.minVertex.x);
			minV.y = std::min(minV.y, h.minVertex.y);
			minV.z = std::min(minV.z, h.minVertex.z);
			maxV.x = std::max(maxV.x, h.maxVertex.x);
			maxV.y = std::max(maxV.y, h.maxVertex.y);
			maxV.z = std::max(maxV.z, h.maxVertex.z);
		}
		d->m_hull = ParallelEpiped(minV, maxV);
		createCoordinateSystem(minV, maxV);
	} else {
		d->m_hull = ParallelEpiped(Triple(0, 0, 0), Triple(0, 0, 0));
	}
}

/**
 * @brief Attach a plot item to this plot
 * @param item Pointer to the item to attach
 * @details Inserts the item into the internal list, recalculates the scene
 *          (z-order sort, hull union, coordinate system) and triggers a repaint.
 *          If the item is already attached, nothing happens.
 *          The scene recalculation makes the plot show items whose data was
 *          loaded before attach() even when no further itemChanged() follows.
 */
void Qwt3DPlot::attach(Qwt3DPlotItem* item)
{
	QWT_D(d);
	if (!item || d->m_items.contains(item))
		return;

	d->m_items.append(item);
	recalculateScene();

	update();
}

/**
 * @brief Detach a plot item from this plot
 * @param item Pointer to the item to detach
 * @details Removes the item from the internal list, recalculates the scene
 *          (the hull shrinks to the union of the remaining items) and
 *          triggers a repaint. Does not delete the item.
 */
void Qwt3DPlot::detach(Qwt3DPlotItem* item)
{
	QWT_D(d);
	if (!item)
		return;

	d->m_items.removeAll(item);
	recalculateScene();

	update();
}

/**
 * @brief Returns the list of attached items (sorted by z-order)
 */
const QList< Qwt3DPlotItem* >& Qwt3DPlot::itemList() const
{
	QWT_DC(d);
	return d->m_items;
}

/**
 * @brief Called by Qwt3DPlotItem when its data or properties change
 * @param item The item that changed
 * @details Re-sorts the item list by z-order, recalculates the plot hull
 *          as the union of all items' hulls, updates the coordinate system,
 *          and triggers a repaint.
 */
void Qwt3DPlot::itemChanged(Qwt3DPlotItem*)
{
	recalculateScene();

	update();
}

/*** End of inlined file: qwt3d_plot.cpp ***/


/*** Start of inlined file: qwt3d_textbatch.cpp ***/
#include <QMatrix4x4>
#include <QOpenGLBuffer>
#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QOpenGLShaderProgram>
#include <QOpenGLTexture>
#include <QPainter>

namespace
{
//! Interleaved vertex layout: position(3) + texcoord(2) + color(4)
const int VERTEX_FLOATS = 9;

const int ATLAS_MAX_HEIGHT = 2048;

//! Deletes a GL object, but only while the context that owns it is current
/*!
  When the owning context is already gone the GL name died with it, so
  dropping the handle is enough - and avoids Qt's warnings about objects
  that are not valid in the current context.
 */
template< typename T >
void releaseGLObject(T*& object, QOpenGLContext* owner)
{
	if (object == nullptr)
		return;

	if (owner != nullptr && QOpenGLContext::currentContext() == owner)
		delete object;

	object = nullptr;
}
}

Qwt3DTextBatch::Qwt3DTextBatch() = default;

Qwt3DTextBatch::~Qwt3DTextBatch()
{
	releaseGL();
}

/*!
  Drops the GL resources after the context was recreated. The atlas image and
  the packed cells are kept: the labels do not need to be rasterized or packed
  again, only the texture is uploaded anew on the next flush.
 */
void Qwt3DTextBatch::invalidate()
{
	releaseGL();
}

/*!
  Copies \a image into the atlas and returns its normalized texture rectangle.
  The image is only repacked/composited when \a stamp differs from the stamp of
  the previous call, so calling this for every label on every frame is cheap.

  @return false when the image does not fit into the atlas (yet); the caller
		  should draw the label directly for this frame.
 */
bool Qwt3DTextBatch::addLabel(const void* key, const QImage& image, quint64 stamp, QRectF& uv)
{
	if (key == nullptr || image.isNull())
		return false;

	if (image.width() > m_size.width() || image.height() > m_size.height())
		return false;

	Entry& entry = m_entries[ key ];

	if (!entry.cell.isNull() && entry.cell.width() >= image.width() && entry.cell.height() >= image.height()) {
		// the cell is large enough, also after the label text became shorter
		if (entry.stamp != stamp || entry.size != image.size()) {
			entry.stamp = stamp;
			entry.size  = image.size();
			composite(QRect(entry.cell.topLeft(), entry.size), image);
		}
	} else {
		QRect cell;
		if (!pack(image.size(), cell)) {
			m_entries.remove(key);
			m_growPending = true;
			return false;
		}

		entry.cell  = cell;
		entry.size  = image.size();
		entry.stamp = stamp;
		composite(QRect(cell.topLeft(), entry.size), image);
	}

	const QRect used(entry.cell.topLeft(), entry.size);
	uv = QRectF(double(used.x()) / m_size.width(),
				double(used.y()) / m_size.height(),
				double(used.width()) / m_size.width(),
				double(used.height()) / m_size.height());
	return true;
}

/*!
  Appends one screen aligned quad as two triangles.
 */
void Qwt3DTextBatch::addQuad(const Triple& bl,
							 const Triple& tl,
							 const Triple& br,
							 const Triple& tr,
							 const QRectF& uv,
							 const RGBA& color)
{
	const float u0 = static_cast< float >(uv.left());
	const float v0 = static_cast< float >(uv.top());
	const float u1 = static_cast< float >(uv.right());
	const float v1 = static_cast< float >(uv.bottom());

	const float r = static_cast< float >(color.r);
	const float g = static_cast< float >(color.g);
	const float b = static_cast< float >(color.b);
	const float a = static_cast< float >(color.a);

	// vertex order and texture coordinates match the per label path:
	// BL -> (u0, v1), TL -> (u0, v0), BR -> (u1, v1), TR -> (u1, v0)
	auto vertex = [ & ](const Triple& p, float u, float v) {
		m_vertices << static_cast< float >(p.x) << static_cast< float >(p.y) << static_cast< float >(p.z) << u << v << r
				   << g << b << a;
	};

	vertex(bl, u0, v1);
	vertex(tl, u0, v0);
	vertex(br, u1, v1);

	vertex(tl, u0, v0);
	vertex(tr, u1, v0);
	vertex(br, u1, v1);
}

bool Qwt3DTextBatch::isEmpty() const
{
	return m_vertices.isEmpty();
}

/*!
  Draws all submitted quads with one draw call and clears the batch.
 */
void Qwt3DTextBatch::flush(QOpenGLShaderProgram* shader, const QMatrix4x4& modelView, const QMatrix4x4& projection)
{
	if (m_vertices.isEmpty()) {
		if (m_growPending)
			grow();

		return;
	}

	QOpenGLContext* context = QOpenGLContext::currentContext();
	if (context == nullptr || shader == nullptr) {
		m_vertices.clear();
		return;
	}

	if (m_context != context) {
		releaseGL();
		m_context = context;
	}

	if (!ensureTexture()) {
		m_vertices.clear();
		return;
	}

	if (m_vbo == nullptr) {
		m_vbo = new QOpenGLBuffer(QOpenGLBuffer::VertexBuffer);
		m_vbo->create();
	}

	auto* f = context->functions();

	m_vbo->bind();
	m_vbo->allocate(m_vertices.constData(), static_cast< int >(m_vertices.size() * sizeof(float)));

	shader->bind();
	shader->setUniformValue("uModelView", modelView);
	shader->setUniformValue("uProjection", projection);
	shader->setUniformValue("uTextTexture", 0);

	m_texture->bind(0);

	const int stride = VERTEX_FLOATS * sizeof(float);
	shader->enableAttributeArray(0);
	shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
	shader->enableAttributeArray(1);
	shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, stride);
	shader->enableAttributeArray(2);
	shader->setAttributeBuffer(2, GL_FLOAT, 5 * sizeof(float), 4, stride);

	f->glEnable(GL_BLEND);
	f->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	f->glDisable(GL_DEPTH_TEST);
	f->glDrawArrays(GL_TRIANGLES, 0, static_cast< int >(m_vertices.size() / VERTEX_FLOATS));
	f->glEnable(GL_DEPTH_TEST);

	shader->disableAttributeArray(0);
	shader->disableAttributeArray(1);
	shader->disableAttributeArray(2);
	shader->release();
	m_texture->release();
	m_vbo->release();

	m_vertices.clear();

	// the atlas was full: grow it for the next frame, the labels that did not
	// fit were drawn directly and are packed again then
	if (m_growPending)
		grow();
}

////////////////////////////////////////////////////////////////////////////////
// atlas internals
////////////////////////////////////////////////////////////////////////////////

bool Qwt3DTextBatch::pack(const QSize& size, QRect& rect)
{
	for (int i = 0; i < m_shelves.size(); ++i) {
		Shelf& shelf = m_shelves[ i ];
		if (shelf.height >= size.height() && shelf.used + size.width() <= m_size.width()) {
			rect = QRect(shelf.used, shelf.y, size.width(), size.height());
			shelf.used += size.width();
			return true;
		}
	}

	if (m_usedHeight + size.height() > m_size.height())
		return false;

	Shelf shelf;
	shelf.y      = m_usedHeight;
	shelf.height = size.height();
	shelf.used   = size.width();
	m_shelves.append(shelf);
	m_usedHeight += size.height();

	rect = QRect(0, shelf.y, size.width(), size.height());
	return true;
}

void Qwt3DTextBatch::grow()
{
	m_growPending = false;

	if (m_size.height() >= ATLAS_MAX_HEIGHT)
		return;

	m_size.setHeight(qMin(ATLAS_MAX_HEIGHT, m_size.height() * 2));

	// cells are re-packed from the label images of the next frame
	m_entries.clear();
	m_shelves.clear();
	m_usedHeight = 0;

	m_image = QImage(m_size, QImage::Format_ARGB32_Premultiplied);
	m_image.fill(Qt::transparent);
	m_imageDirty = true;
}

void Qwt3DTextBatch::composite(const QRect& rect, const QImage& image)
{
	if (m_image.size() != m_size) {
		m_image = QImage(m_size, QImage::Format_ARGB32_Premultiplied);
		m_image.fill(Qt::transparent);
	}

	QPainter painter(&m_image);
	painter.setCompositionMode(QPainter::CompositionMode_Source);
	painter.drawImage(rect.topLeft(), image);
	painter.end();

	m_imageDirty = true;
}

bool Qwt3DTextBatch::ensureTexture()
{
	if (m_image.size() != m_size) {
		m_image = QImage(m_size, QImage::Format_ARGB32_Premultiplied);
		m_image.fill(Qt::transparent);
		m_imageDirty = true;
	}

	const bool sizeChanged = m_texture != nullptr
							 && (m_texture->width() != m_size.width() || m_texture->height() != m_size.height());

	if (m_texture == nullptr || sizeChanged || m_imageDirty) {
		delete m_texture;
		m_texture = new QOpenGLTexture(m_image);
		m_texture->setMinificationFilter(QOpenGLTexture::Linear);
		m_texture->setMagnificationFilter(QOpenGLTexture::Linear);
		m_texture->setWrapMode(QOpenGLTexture::ClampToEdge);
		m_imageDirty = false;
	}

	return m_texture != nullptr && m_texture->isCreated();
}

void Qwt3DTextBatch::releaseGL()
{
	releaseGLObject(m_texture, m_context);
	releaseGLObject(m_vbo, m_context);
	m_context = nullptr;
}

/*** End of inlined file: qwt3d_textbatch.cpp ***/


/*** Start of inlined file: qwt3d_label.cpp ***/
#include <QOpenGLFunctions>
#include <QOpenGLBuffer>
#include <QOpenGLTexture>
#include <QOpenGLShaderProgram>
#include <QGuiApplication>
#include <QScreen>

#include <algorithm>
#include <cmath>

namespace
{
bool deviceFonts = false;

//! DPI the rasterized label text currently depends on
/*!
  The text is rasterized into an offscreen QPixmap, whose paint device
  resolves a point sized font against the primary screen - the widget the
  label is finally drawn on does not take part in it. A screen change can
  therefore change the pixel size of the glyphs without touching the font,
  the string or the color of the label.
 */
qreal labelFontDpi()
{
	const QScreen* screen = QGuiApplication::primaryScreen();
	return screen != nullptr ? screen->logicalDotsPerInch() : 96.0;
}

bool sameColor(const RGBA& lhs, const RGBA& rhs)
{
	return lhs.r == rhs.r && lhs.g == rhs.g && lhs.b == rhs.b && lhs.a == rhs.a;
}

//! Releases a label texture
/*!
  The GL name can only be deleted while the context that created it is
  current. When that context is already gone the name died with it, so
  dropping the handle is enough - and avoids Qt's warnings about textures
  that are not valid in the current context.
 */
void destroyTexture(QOpenGLTexture*& texture, QOpenGLContext* ownerContext)
{
	if (texture == nullptr)
		return;

	if (ownerContext != nullptr && QOpenGLContext::currentContext() == ownerContext)
		delete texture;

	texture = nullptr;
}
}

class Qwt3DLabel::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DLabel)

public:
	PrivateData(Qwt3DLabel* q)
		: q_ptr(q)
		, m_beg(0.0, 0.0, 0.0)
		, m_end(0.0, 0.0, 0.0)
		, m_pos(0.0, 0.0, 0.0)
		, m_font()
		, m_anchor(BottomLeft)
		, m_gap(0)
		, m_flagForUpdate(true)
	{
	}

	Triple m_beg;
	Triple m_end;
	Triple m_pos;
	QImage m_buf;
	QImage m_tex;
	QFont m_font;
	QString m_text;
	ANCHOR m_anchor;
	int m_gap;
	bool m_flagForUpdate;
	float m_ndcZ                     = 0.0f;
	qreal m_fontDpi                  = 0.0;
	quint64 m_stamp                  = 0;
	QOpenGLTexture* m_texture        = nullptr;
	QOpenGLContext* m_textureContext = nullptr;
	bool m_textureDirty              = true;
};

Qwt3DLabel::Qwt3DLabel() : QWT_PIMPL_CONSTRUCT
{
	init();
}

Qwt3DLabel::Qwt3DLabel(const QString& family, int pointSize, int weight, bool italic) : QWT_PIMPL_CONSTRUCT
{
	init(family, pointSize, weight, italic);
}

Qwt3DLabel::~Qwt3DLabel()
{
	// A moved-from label has no PrivateData left (see Qwt3DDrawable::attach)
	if (!m_data)
		return;

	QWT_D(d);
	destroyTexture(d->m_texture, d->m_textureContext);
}

Qwt3DLabel::Qwt3DLabel(const Qwt3DLabel& other) : Qwt3DDrawable(), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	const PrivateData* od = other.d_func();
	d->m_beg              = od->m_beg;
	d->m_end              = od->m_end;
	d->m_pos              = od->m_pos;
	d->m_buf              = od->m_buf;
	d->m_tex              = od->m_tex;
	d->m_font             = od->m_font;
	d->m_text             = od->m_text;
	d->m_anchor           = od->m_anchor;
	d->m_gap              = od->m_gap;
	d->m_flagForUpdate    = od->m_flagForUpdate;
	d->m_fontDpi          = od->m_fontDpi;
	m_color               = other.m_color;

	// the GL texture belongs to the source label, this one builds its own
	d->m_texture        = nullptr;
	d->m_textureContext = nullptr;
	d->m_textureDirty   = true;
}

Qwt3DLabel::Qwt3DLabel(Qwt3DLabel&& other) noexcept : Qwt3DDrawable(std::move(other)), m_data(std::move(other.m_data))
{
}

Qwt3DLabel& Qwt3DLabel::operator=(const Qwt3DLabel& other)
{
	if (this != &other) {
		QWT_D(d);
		const PrivateData* od = other.d_func();
		d->m_beg              = od->m_beg;
		d->m_end              = od->m_end;
		d->m_pos              = od->m_pos;
		d->m_buf              = od->m_buf;
		d->m_tex              = od->m_tex;
		d->m_font             = od->m_font;
		d->m_text             = od->m_text;
		d->m_anchor           = od->m_anchor;
		d->m_gap              = od->m_gap;
		d->m_flagForUpdate    = od->m_flagForUpdate;
		d->m_fontDpi          = od->m_fontDpi;
		m_color               = other.m_color;

		// the GL texture belongs to the source label, this one builds its own
		destroyTexture(d->m_texture, d->m_textureContext);
		d->m_textureContext = nullptr;
		d->m_textureDirty   = true;
	}
	return *this;
}

Qwt3DLabel& Qwt3DLabel::operator=(Qwt3DLabel&& other) noexcept
{
	if (this != &other) {
		Qwt3DDrawable::operator=(std::move(other));
		m_data = std::move(other.m_data);
	}
	return *this;
}

void Qwt3DLabel::init(const QString& family, int pointSize, int weight, bool italic)
{
	init();
	QWT_D(d);
	d->m_font = QFont(family, pointSize, weight, italic);
}

void Qwt3DLabel::init()
{
	QWT_D(d);
	d->m_beg = Triple(0.0, 0.0, 0.0);
	d->m_end = d->m_beg;
	d->m_pos = d->m_beg;
	setColor(0, 0, 0);
	d->m_font          = QFont();
	d->m_anchor        = BottomLeft;
	d->m_gap           = 0;
	d->m_flagForUpdate = true;
}

void Qwt3DLabel::useDeviceFonts(bool val)
{
	deviceFonts = val;
}

/**
 * @brief Sets the label font
 * @details Assigning the font that is already active is a no-op: the axis
 *          redraw path reapplies font, color and text of every tic label on
 *          each frame, and re-rasterizing the text for unchanged properties
 *          is pure overhead (Qwt3DAxis::drawTicLabel()).
 */
void Qwt3DLabel::setFont(const QString& family, int pointSize, int weight, bool italic)
{
	QWT_D(d);

	const QFont font(family, pointSize, weight, italic);
	if (d->m_font == font)
		return;

	d->m_font          = font;
	d->m_flagForUpdate = true;
}

/**
 * @brief Sets the label text
 * @details Setting the string that is already active is a no-op, see setFont().
 */
void Qwt3DLabel::setString(QString const& s)
{
	QWT_D(d);

	if (d->m_text == s)
		return;

	d->m_text          = s;
	d->m_flagForUpdate = true;
}

/**
 * @brief 返回标签文本
 * @return 当前标签文本字符串
 */
QString Qwt3DLabel::string() const
{
	QWT_DC(d);
	return d->m_text;
}

/**
 * @brief Sets the label color
 * @details Setting the color that is already active is a no-op, see setFont().
 */
void Qwt3DLabel::setColor(double r, double g, double b, double a)
{
	if (sameColor(m_color, RGBA(r, g, b, a)))
		return;

	Qwt3DDrawable::setColor(r, g, b, a);
	QWT_D(d);
	d->m_flagForUpdate = true;
}

/**
 * @brief Sets the label color
 * @details Setting the color that is already active is a no-op, see setFont().
 */
void Qwt3DLabel::setColor(RGBA rgba)
{
	if (sameColor(m_color, rgba))
		return;

	Qwt3DDrawable::setColor(rgba);
	QWT_D(d);
	d->m_flagForUpdate = true;
}

void Qwt3DLabel::setPosition(Triple pos, ANCHOR a)
{
	QWT_D(d);
	d->m_anchor = a;
	d->m_pos    = pos;
}

void Qwt3DLabel::setRelPosition(Tuple rpos, ANCHOR a, const Qwt3DRenderContext& ctx)
{
	QWT_D(d);
	d->m_anchor = a;
	d->m_beg    = ctx.relativePosition(Triple(rpos.x, rpos.y, 0.99));
	setPosition(d->m_beg, a);
}

/**
 * @brief Renders the label text into the internal texture image
 * @details The text is painted with antialiasing into a transparent image.
 *          The alpha channel of that image is what the text shader samples,
 *          so no 1 bit mask is involved: a mask rasterizes the glyphs in
 *          monochrome, which does not match the antialiased text and made the
 *          labels look doubled and aliased.
 */
void Qwt3DLabel::update()
{
	QWT_D(d);

	d->m_fontDpi      = labelFontDpi();
	d->m_textureDirty = true;
	++d->m_stamp;

	if (d->m_text.isEmpty()) {
		d->m_buf = QImage();
		d->m_tex = QImage();
		return;
	}

	QFontMetrics fm(d->m_font);

	QRect r = QRect(QPoint(0, 0), fm.size(SingleLine, d->m_text));
	r.translate(0, -r.top());

	const int w = std::max(1, r.width());
	const int h = std::max(1, r.height());

	QImage canvas(w, h, QImage::Format_ARGB32_Premultiplied);
	canvas.fill(Qt::transparent);

	// QPixmap keeps the font metrics / DPI behavior of the label, the
	// transparent base image gives it the alpha channel.
	QPixmap pm = QPixmap::fromImage(canvas);

	QPainter p(&pm);
	p.setRenderHint(QPainter::TextAntialiasing, true);
	p.setFont(d->m_font);
	p.setPen(GL2Qt(m_color.r, m_color.g, m_color.b));
	p.drawText(0, r.height() - fm.descent() - 1, d->m_text);
	p.end();

	d->m_buf = pm.toImage();
#if QT_VERSION >= QT_VERSION_CHECK(6, 9, 0)
	// QImage::mirrored() is deprecated since Qt 6.9 in favor of flipped();
	// the vertical flip matches the OpenGL texture origin.
	d->m_tex = d->m_buf.flipped(Qt::Vertical);
#else
	d->m_tex = d->m_buf.mirrored();
#endif
}

void Qwt3DLabel::adjust(int gap)
{
	QWT_D(d);
	d->m_gap = gap;
}

void Qwt3DLabel::convert2screen(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);

	const QMatrix4x4 mvp = ctx.projection * ctx.modelView;

	// Compute NDC z of the label position
	QVector4D posVec(
		static_cast< float >(d->m_pos.x), static_cast< float >(d->m_pos.y), static_cast< float >(d->m_pos.z), 1.0f);
	QVector4D clip = mvp.map(posVec);
	d->m_ndcZ      = 0.0f;
	if (clip.w() != 0.0f)
		d->m_ndcZ = clip.z() / clip.w();

	if (ctx.viewport.width() <= 0 || ctx.viewport.height() <= 0)
		return;

	const QMatrix4x4 invMvp = mvp.inverted();

	// Helper to convert screen + NDC z back to world
	auto screenToWorldZ = [ & ](const QPointF& s) -> Triple {
		float ndcX = 2.0f * static_cast< float >(s.x()) / ctx.viewport.width() - 1.0f;
		float ndcY = 1.0f - 2.0f * static_cast< float >(s.y()) / ctx.viewport.height();
		QVector4D ndc(ndcX, ndcY, d->m_ndcZ, 1.0f);
		QVector4D world = invMvp.map(ndc);
		if (world.w() != 0.0f)
			return Triple(world.x() / world.w(), world.y() / world.w(), world.z() / world.w());
		return Triple(0, 0, 0);
	};

	const double w = width();
	const double h = height();

	QPointF beg = ctx.worldToScreen(d->m_pos);

	switch (d->m_anchor) {
	case BottomLeft:
		break;
	case BottomRight:
		beg -= QPointF(w + d->m_gap, 0);
		break;
	case BottomCenter:
		beg -= QPointF(w / 2, -d->m_gap);
		break;
	case TopRight:
		beg -= QPointF(w + d->m_gap, h);
		break;
	case TopLeft:
		beg -= QPointF(-d->m_gap, h);
		break;
	case TopCenter:
		beg -= QPointF(w / 2, h + d->m_gap);
		break;
	case CenterLeft:
		beg -= QPointF(-d->m_gap, h / 2);
		break;
	case CenterRight:
		beg -= QPointF(w + d->m_gap, h / 2);
		break;
	case Center:
		beg -= QPointF(w / 2, h / 2);
		break;
	default:
		break;
	}

	// The label is a screen aligned textured quad drawn 1:1 in device pixels.
	// Take the label rectangle as integral pixel rectangle, otherwise the
	// bilinear texture filter spreads every glyph edge over two pixels, which
	// reads as blurred, doubled text.
	beg = QPointF(std::round(beg.x()), std::round(beg.y()));

	d->m_beg = screenToWorldZ(beg);
	d->m_end = screenToWorldZ(beg + QPointF(w, h));
}

/**
 * @brief Draws the label using a texture quad with GLSL text shader
 * @param ctx Render context providing shaders, matrices, and coordinate conversion
 * @details Renders the text to a QImage, creates an OpenGL texture,
 *          and draws a textured quad using VBO + text.vert/text.frag shaders.
 *          For gl2ps vector export (deviceFonts mode), falls back to
 *          drawDeviceText.
 */
void Qwt3DLabel::draw(const Qwt3DRenderContext& ctx)
{
	QWT_D(d);
	if (d->m_flagForUpdate || d->m_fontDpi != labelFontDpi()) {
		update();
		d->m_flagForUpdate = false;
	}

	if (d->m_buf.isNull())
		return;

	convert2screen(ctx);

	// gl2ps vector export path: use device text for vector output
	if (deviceFonts) {
		drawDeviceText(QWT3DLOCAL8BIT(d->m_text), "Courier", d->m_font.pointSize(), d->m_pos, m_color, d->m_anchor, d->m_gap);
		return;
	}

	// Compute all four quad corners via screen-to-world conversion.
	// m_beg and m_end are two diagonal corners (BL, TR) in world space,
	// but the other two corners cannot be synthesized by mixing x/y/z
	// components - they must be computed independently from screen space.
	// The rectangle is rebuilt from the pixel snapped origin of m_beg, so the
	// quad always covers exactly width() x height() device pixels.
	const QMatrix4x4 mvp    = ctx.projection * ctx.modelView;
	const QMatrix4x4 invMvp = mvp.inverted();
	const QSize vp          = ctx.viewport;

	auto screenToWorldZ = [ & ](const QPointF& s) -> Triple {
		if (vp.width() <= 0 || vp.height() <= 0)
			return Triple(0, 0, 0);
		float ndcX = 2.0f * static_cast< float >(s.x()) / vp.width() - 1.0f;
		float ndcY = 1.0f - 2.0f * static_cast< float >(s.y()) / vp.height();
		QVector4D ndc(ndcX, ndcY, d->m_ndcZ, 1.0f);
		QVector4D world = invMvp.map(ndc);
		if (world.w() != 0.0f)
			return Triple(world.x() / world.w(), world.y() / world.w(), world.z() / world.w());
		return Triple(0, 0, 0);
	};

	const QPointF begWorld = ctx.worldToScreen(d->m_beg);
	const QPointF begScreen(std::round(begWorld.x()), std::round(begWorld.y()));
	const QPointF endScreen = begScreen + QPointF(width(), height());

	const Triple bl = screenToWorldZ(begScreen);
	const Triple tr = screenToWorldZ(endScreen);
	const Triple tl = screenToWorldZ(QPointF(begScreen.x(), endScreen.y()));
	const Triple br = screenToWorldZ(QPointF(endScreen.x(), begScreen.y()));

	// Batched path: the quad is collected by the plot and drawn together with
	// all other labels in one call. Falls back to the per label path when the
	// atlas has no room left - it grows for the next frame then.
	if (ctx.textBatch != nullptr) {
		QRectF uv;
		if (ctx.textBatch->addLabel(this, d->m_tex, d->m_stamp, uv)) {
			ctx.textBatch->addQuad(bl, tl, br, tr, uv, m_color);
			return;
		}
	}

	auto* shader = ctx.textShader;
	if (!shader)
		return;

	auto* context = QOpenGLContext::currentContext();
	if (context == nullptr)
		return;

	auto* f = context->functions();

	// The texture is only rebuilt when the text image or the GL context
	// changed: creating and uploading a texture for every label on every
	// frame was the dominant cost of the 3D text rendering.
	if (d->m_texture == nullptr || d->m_textureContext != context || d->m_textureDirty) {
		destroyTexture(d->m_texture, d->m_textureContext);

		d->m_texture = new QOpenGLTexture(d->m_tex);
		d->m_texture->setMinificationFilter(QOpenGLTexture::Linear);
		d->m_texture->setMagnificationFilter(QOpenGLTexture::Linear);
		d->m_texture->setWrapMode(QOpenGLTexture::ClampToEdge);

		d->m_textureContext = context;
		d->m_textureDirty   = false;
	}
	QOpenGLTexture* texture = d->m_texture;

	// Build quad vertices: position(3) + texcoord(2) = 5 floats per vertex
	// Triangle strip order: BL, TL, BR, TR
	QVector< float > verts;
	// Bottom-left
	verts << static_cast< float >(bl.x) << static_cast< float >(bl.y) << static_cast< float >(bl.z) << 0.0f << 1.0f;
	// Top-left
	verts << static_cast< float >(tl.x) << static_cast< float >(tl.y) << static_cast< float >(tl.z) << 0.0f << 0.0f;
	// Bottom-right
	verts << static_cast< float >(br.x) << static_cast< float >(br.y) << static_cast< float >(br.z) << 1.0f << 1.0f;
	// Top-right
	verts << static_cast< float >(tr.x) << static_cast< float >(tr.y) << static_cast< float >(tr.z) << 1.0f << 0.0f;

	QOpenGLBuffer vbo(QOpenGLBuffer::VertexBuffer);
	vbo.create();
	vbo.bind();
	vbo.allocate(verts.constData(), verts.size() * sizeof(float));

	shader->bind();
	shader->setUniformValue("uModelView", ctx.modelView);
	shader->setUniformValue("uProjection", ctx.projection);
	shader->setUniformValue("uTextTexture", 0);

	// the color is a vertex attribute; a single label has the same color for
	// all of its vertices, so a generic attribute value is enough
	shader->disableAttributeArray(2);
	shader->setAttributeValue(2,
							  QVector4D(static_cast< float >(m_color.r),
										static_cast< float >(m_color.g),
										static_cast< float >(m_color.b),
										static_cast< float >(m_color.a)));

	texture->bind(0);

	int stride = 5 * sizeof(float);
	shader->enableAttributeArray(0);
	shader->setAttributeBuffer(0, GL_FLOAT, 0, 3, stride);
	shader->enableAttributeArray(1);
	shader->setAttributeBuffer(1, GL_FLOAT, 3 * sizeof(float), 2, stride);

	f->glEnable(GL_BLEND);
	f->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	f->glDisable(GL_DEPTH_TEST);
	f->glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
	f->glEnable(GL_DEPTH_TEST);

	shader->disableAttributeArray(0);
	shader->disableAttributeArray(1);
	shader->release();
	texture->release();
	vbo.release();
	vbo.destroy();
}

double Qwt3DLabel::width() const
{
	QWT_DC(d);
	return d->m_buf.width();
}

double Qwt3DLabel::height() const
{
	QWT_DC(d);
	return d->m_buf.height();
}

double Qwt3DLabel::gap() const
{
	QWT_DC(d);
	return d->m_gap;
}

Triple Qwt3DLabel::first() const
{
	QWT_DC(d);
	return d->m_beg;
}

Triple Qwt3DLabel::second() const
{
	QWT_DC(d);
	return d->m_end;
}

ANCHOR Qwt3DLabel::anchor() const
{
	QWT_DC(d);
	return d->m_anchor;
}

/*** End of inlined file: qwt3d_label.cpp ***/


/*** Start of inlined file: qwt3d_types.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#include <cstdlib>  // qsort
#include <algorithm>
#include <cfloat>

#include <cmath>

#ifndef QWT3D_NOT_FOR_DOXYGEN

class Qwt3DData::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DData)

public:
	PrivateData(Qwt3DData* q) : q_ptr(q)
	{
	}

	ParallelEpiped m_hull;
};

Qwt3DData::Qwt3DData() : QWT_PIMPL_CONSTRUCT, datatype(POLYGON)
{
}

Qwt3DData::~Qwt3DData() = default;

void Qwt3DData::setHull(ParallelEpiped const& h)
{
	QWT_D(d);
	d->m_hull = h;
}

ParallelEpiped const& Qwt3DData::hull() const
{
	QWT_DC(d);
	return d->m_hull;
}

class Qwt3DGridData::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DGridData)

public:
	PrivateData(Qwt3DGridData* q) : q_ptr(q), m_uperiodic(false), m_vperiodic(false)
	{
	}

	bool m_uperiodic;
	bool m_vperiodic;
};

namespace
{
// convex hull

using coordinate_type = double;

int ccw(coordinate_type** P, int i, int j, int k)
{
	coordinate_type a = P[ i ][ 0 ] - P[ j ][ 0 ], b = P[ i ][ 1 ] - P[ j ][ 1 ], c = P[ k ][ 0 ] - P[ j ][ 0 ],
					d = P[ k ][ 1 ] - P[ j ][ 1 ];
	return a * d - b * c <= 0; /* true if points i, j, k counterclockwise */
}

#define CMPM(c, A, B)                                                                                                  \
	v = (*static_cast< coordinate_type* const* >(A))[ c ] - (*static_cast< coordinate_type* const* >(B))[ c ];         \
	if (v > 0)                                                                                                         \
		return 1;                                                                                                      \
	if (v < 0)                                                                                                         \
		return -1;

int cmpl(const void* a, const void* b)
{
	double v;
	CMPM(0, a, b);
	CMPM(1, b, a);
	return 0;
}

int cmph(const void* a, const void* b)
{
	return cmpl(b, a);
}

int make_chain(coordinate_type** V, int n, int (*cmp)(const void*, const void*))
{
	int i, j, s = 1;
	coordinate_type* t;

	qsort(V, n, sizeof(coordinate_type*), cmp);
	for (i = 2; i < n; i++) {
		for (j = s; j >= 1 && ccw(V, i, j, j - 1); j--) { }
		s      = j + 1;
		t      = V[ s ];
		V[ s ] = V[ i ];
		V[ i ] = t;
	}
	return s;
}

int _ch2d(coordinate_type** P, int n)
{
	int u = make_chain(P, n, cmpl); /* make lower hull */
	if (!n)
		return 0;
	P[ n ] = P[ 0 ];
	return u + make_chain(P + u, n - u + 1, cmph); /* make upper hull */
}

}  // ns anon

Qwt3DGridData::Qwt3DGridData() : QWT_PIMPL_CONSTRUCT
{
	datatype = GRID;
	setSize(0, 0);
	setPeriodic(false, false);
}

Qwt3DGridData::Qwt3DGridData(unsigned int columns, unsigned int rows) : QWT_PIMPL_CONSTRUCT
{
	datatype = GRID;
	setSize(columns, rows);
	setPeriodic(false, false);
}

Qwt3DGridData::~Qwt3DGridData()
{
	// Direct (non virtual) call: the virtual dispatch is bypassed during
	// destruction anyway, and calling clear() here is flagged by the clang
	// analyzer (VirtualCall).
	releaseData();
}

int Qwt3DGridData::columns() const
{
	return (empty()) ? 0 : static_cast< int >(vertices[ 0 ].size());
}

int Qwt3DGridData::rows() const
{
	return static_cast< int >(vertices.size());
}

bool Qwt3DGridData::empty() const
{
	return vertices.empty();
}

void Qwt3DGridData::setPeriodic(bool u, bool v)
{
	QWT_D(d);
	d->m_uperiodic = u;
	d->m_vperiodic = v;
}

bool Qwt3DGridData::uperiodic() const
{
	QWT_DC(d);
	return d->m_uperiodic;
}

bool Qwt3DGridData::vperiodic() const
{
	QWT_DC(d);
	return d->m_vperiodic;
}

void Qwt3DGridData::clear()
{
	setHull(ParallelEpiped());
	releaseData();
}

void Qwt3DGridData::releaseData()
{
	{
		for (unsigned i = 0; i != vertices.size(); ++i) {
			for (unsigned j = 0; j != vertices[ i ].size(); ++j) {
				delete[] vertices[ i ][ j ];
			}
			vertices[ i ].clear();
		}
	}

	vertices.clear();

	{
		for (unsigned i = 0; i != normals.size(); ++i) {
			for (unsigned j = 0; j != normals[ i ].size(); ++j) {
				delete[] normals[ i ][ j ];
			}
			normals[ i ].clear();
		}
	}

	normals.clear();
}

void Qwt3DGridData::setSize(unsigned int columns, unsigned int rows)
{
	// Same as clear() but without the virtual dispatch: setSize() is also
	// called from the constructor, where a virtual call would bypass the
	// dispatch (flagged by the clang analyzer as VirtualCall).
	setHull(ParallelEpiped());
	releaseData();

	// matrix[row][column]: the outer dimension is the y direction (rows)
	vertices = std::vector< DataRow >(rows);
	{
		for (unsigned int j = 0; j != vertices.size(); ++j) {
			vertices[ j ] = DataRow(columns);
			for (unsigned int i = 0; i != vertices[ j ].size(); ++i) {
				vertices[ j ][ i ] = new double[ 3 ];
			}
		}
	}
	normals = std::vector< DataRow >(rows);
	{
		for (unsigned int j = 0; j != normals.size(); ++j) {
			normals[ j ] = DataRow(columns);
			for (unsigned int i = 0; i != normals[ j ].size(); ++i) {
				normals[ j ][ i ] = new double[ 3 ];
			}
		}
	}
}

Triple const& Qwt3DCellData::operator()(unsigned cellnumber, unsigned vertexnumber)
{
	return nodes[ cells[ cellnumber ][ vertexnumber ] ];
}

void Qwt3DCellData::clear()
{
	setHull(ParallelEpiped());
	cells.clear();
	nodes.clear();
	normals.clear();
}

/**
 * @brief Converts GL double color components to Qt QColor
 * @param r Red component (0.0-1.0)
 * @param g Green component (0.0-1.0)
 * @param b Blue component (0.0-1.0)
 * @return QColor with components scaled to 0-255 range
 */
QColor GL2Qt(double r, double g, double b)
{
	return QColor(static_cast< int >(std::round(r * 255)),
				  static_cast< int >(std::round(g * 255)),
				  static_cast< int >(std::round(b * 255)));
}

/**
 * @brief Converts Qt QColor to GL RGBA structure
 * @param col Qt QColor to convert
 * @return RGBA structure with components scaled to 0.0-1.0 range
 */
RGBA Qt2GL(QColor col)
{
	QRgb qrgb = col.rgb();
	RGBA rgba;
	rgba.r = qRed(qrgb) / 255.0;
	rgba.g = qGreen(qrgb) / 255.0;
	rgba.b = qBlue(qrgb) / 255.0;
	rgba.a = qAlpha(qrgb) / 255.0;
	return rgba;
}

/**
 * @brief Calculates 2D convex hull indices from a set of points
 * @param[out] idx Output vector of indices into src forming the convex hull
 * @param src Source vector of Tuple points
 */
void convexhull2d(std::vector< unsigned >& idx, const std::vector< Tuple >& src)
{
	idx.clear();
	if (src.empty())
		return;
	if (src.size() == 1) {
		idx.push_back(0);
		return;
	}
	coordinate_type** points = new coordinate_type*[ src.size() + 1 ];
	coordinate_type* P       = new coordinate_type[ src.size() * 2 ];

	size_t i;
	for (i = 0; i < src.size(); ++i) {
		points[ i ]      = &P[ 2 * i ];
		points[ i ][ 0 ] = src[ i ].x;
		points[ i ][ 1 ] = src[ i ].y;
	}

	coordinate_type* start = points[ 0 ];
	size_t m               = _ch2d(points, static_cast< int >(src.size()));
	idx.resize(m);

	for (i = 0; i < m; ++i) {
		idx[ i ] = (points[ i ] - start) / 2;
	}
	delete[] points;
	delete[] P;
}

/**
 * @brief Returns total size of tesselation
 * @param t Cell field to measure
 * @return Sum of all cell sizes in the field
 */
unsigned tesselationSize(CellField const& t)
{
	size_t ret = 0;

	for (size_t i = 0; i < t.size(); ++i)
		ret += t[ i ].size();

	return static_cast< unsigned >(ret);
}

#endif  // QWT3D_NOT_FOR_DOXYGEN

/*** End of inlined file: qwt3d_types.cpp ***/


/*** Start of inlined file: qwt3d_enrichment_std.cpp ***/
#include <cmath>

/////////////////////////////////////////////////////////////////
//
//   Qwt3DCrossHair
//
/////////////////////////////////////////////////////////////////

class Qwt3DCrossHair::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DCrossHair)

public:
	PrivateData(Qwt3DCrossHair* q)
		: q_ptr(q), m_boxed(false), m_smooth(false), m_linewidth(1.0), m_radius(0.0)
	{
	}

	bool m_boxed;
	bool m_smooth;
	double m_linewidth;
	double m_radius;
};

Qwt3DCrossHair::Qwt3DCrossHair() : QWT_PIMPL_CONSTRUCT
{
	configure(0, 1, false, false);
}

Qwt3DCrossHair::Qwt3DCrossHair(double rad, double linewidth, bool smooth, bool boxed) : QWT_PIMPL_CONSTRUCT
{
	configure(rad, linewidth, smooth, boxed);
}

Qwt3DCrossHair::Qwt3DCrossHair(const Qwt3DCrossHair& other) : Qwt3DVertexEnrichment(other), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	const PrivateData* od = other.d_func();
	d->m_boxed            = od->m_boxed;
	d->m_smooth           = od->m_smooth;
	d->m_linewidth        = od->m_linewidth;
	d->m_radius           = od->m_radius;
}

Qwt3DCrossHair::~Qwt3DCrossHair() = default;

Qwt3DEnrichment* Qwt3DCrossHair::clone() const
{
	return new Qwt3DCrossHair(*this);
}

void Qwt3DCrossHair::configure(double rad, double linewidth, bool smooth, bool boxed)
{
	QWT_D(d);
	d->m_radius    = rad;
	d->m_linewidth = linewidth;
	d->m_smooth    = smooth;
	d->m_boxed     = boxed;
}

// Stubs — full implementations disabled during Plot+Item refactor.
// Will be reimplemented when enrichment system works with Qwt3DPlotItem.
void Qwt3DCrossHair::drawBegin() {}
void Qwt3DCrossHair::drawEnd() {}
void Qwt3DCrossHair::draw(Triple const&) {}

/////////////////////////////////////////////////////////////////
//
//   Qwt3DDot
//
/////////////////////////////////////////////////////////////////

class Qwt3DDot::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DDot)

public:
	PrivateData(Qwt3DDot* q) : q_ptr(q), m_smooth(false), m_pointsize(1.0)
	{
	}

	bool m_smooth;
	double m_pointsize;
};

Qwt3DDot::Qwt3DDot() : QWT_PIMPL_CONSTRUCT
{
	configure(1, false);
}

Qwt3DDot::Qwt3DDot(double pointsize, bool smooth) : QWT_PIMPL_CONSTRUCT
{
	configure(pointsize, smooth);
}

Qwt3DDot::Qwt3DDot(const Qwt3DDot& other) : Qwt3DVertexEnrichment(other), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	const PrivateData* od = other.d_func();
	d->m_smooth           = od->m_smooth;
	d->m_pointsize        = od->m_pointsize;
}

Qwt3DDot::~Qwt3DDot() = default;

Qwt3DEnrichment* Qwt3DDot::clone() const
{
	return new Qwt3DDot(*this);
}

void Qwt3DDot::configure(double pointsize, bool smooth)
{
	QWT_D(d);
	d->m_pointsize = pointsize;
	d->m_smooth    = smooth;
}

// Stubs — disabled during refactor
void Qwt3DDot::drawBegin() {}
void Qwt3DDot::drawEnd() {}
void Qwt3DDot::draw(Triple const&) {}

/////////////////////////////////////////////////////////////////
//
//   Qwt3DCone
//
/////////////////////////////////////////////////////////////////

class Qwt3DCone::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DCone)

public:
	PrivateData(Qwt3DCone* q) : q_ptr(q), m_quality(3), m_radius(0.0)
	{
	}

	unsigned m_quality;
	double m_radius;
};

Qwt3DCone::Qwt3DCone() : QWT_PIMPL_CONSTRUCT
{
	configure(0, 3);
}

Qwt3DCone::Qwt3DCone(double rad, unsigned quality) : QWT_PIMPL_CONSTRUCT
{
	configure(rad, quality);
}

Qwt3DCone::Qwt3DCone(const Qwt3DCone& other) : Qwt3DVertexEnrichment(other), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	const PrivateData* od = other.d_func();
	d->m_quality          = od->m_quality;
	d->m_radius           = od->m_radius;
}

Qwt3DCone::~Qwt3DCone() = default;

Qwt3DEnrichment* Qwt3DCone::clone() const
{
	return new Qwt3DCone(*this);
}

void Qwt3DCone::configure(double rad, unsigned quality)
{
	QWT_D(d);
	d->m_radius   = rad;
	d->m_quality  = quality;
}

// Stub — disabled during refactor.
// When implemented: CPU-generate cone triangle mesh, upload to VBO,
// render with polygon shader.
void Qwt3DCone::draw(Triple const&) {}

/////////////////////////////////////////////////////////////////
//
//   Qwt3DArrow
//
/////////////////////////////////////////////////////////////////

class Qwt3DArrow::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DArrow)

public:
	PrivateData(Qwt3DArrow* q)
		: q_ptr(q)
		, m_segments(3)
		, m_relConeLength(0.4)
		, m_relConeRadius(0.06)
		, m_relStemRadius(0.02)
	{
	}

	int m_segments;
	double m_relConeLength;
	double m_relConeRadius;
	double m_relStemRadius;

	Triple m_top;
	RGBA m_rgba;
};

Qwt3DArrow::Qwt3DArrow() : QWT_PIMPL_CONSTRUCT
{
	configure(3, 0.4, 0.06, 0.02);
}

Qwt3DArrow::Qwt3DArrow(const Qwt3DArrow& other) : Qwt3DVertexEnrichment(other), QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	const PrivateData* od = other.d_func();
	d->m_segments         = od->m_segments;
	d->m_relConeLength    = od->m_relConeLength;
	d->m_relConeRadius    = od->m_relConeRadius;
	d->m_relStemRadius    = od->m_relStemRadius;
	d->m_top              = od->m_top;
	d->m_rgba             = od->m_rgba;
}

Qwt3DArrow::~Qwt3DArrow() = default;

Qwt3DEnrichment* Qwt3DArrow::clone() const
{
	return new Qwt3DArrow(*this);
}

void Qwt3DArrow::configure(int segs, double relconelength, double relconerad, double relstemrad)
{
	QWT_D(d);
	d->m_segments      = segs;
	d->m_relConeLength = relconelength;
	d->m_relConeRadius = relconerad;
	d->m_relStemRadius = relstemrad;
}

void Qwt3DArrow::setQuality(int val)
{
	QWT_D(d);
	d->m_segments = val;
}

void Qwt3DArrow::setTop(Triple t)
{
	QWT_D(d);
	d->m_top = t;
}

void Qwt3DArrow::setColor(RGBA rgba)
{
	QWT_D(d);
	d->m_rgba = rgba;
}

// Stub — disabled during refactor.
// When implemented: CPU-generate cone + cylinder triangle mesh,
// upload to VBO, render with polygon shader.
void Qwt3DArrow::draw(Triple const&) {}

double Qwt3DArrow::calcRotation(Triple& axis, FreeVector const& vec)
{
	// Stub implementation — returns 0 rotation during refactor
	(void)axis;
	(void)vec;
	return 0.0;
}

/*** End of inlined file: qwt3d_enrichment_std.cpp ***/


/*** Start of inlined file: qwt3d_autoscaler.cpp ***/
namespace
{

double floorExt(int& exponent, double x, std::vector< double >& sortedmantissi)
{
	if (x == 0.0) {
		exponent = 0;
		return 0.0;
	}

	double sign = (x > 0) ? 1.0 : -1.0;
	double lx   = log10(fabs(x));
	exponent    = static_cast< int >(floor(lx));

	double fr = pow(10.0, lx - exponent);
	if (fr >= 10.0) {
		fr = 1.0;
		++exponent;
	} else {
		for (int i = static_cast< int >(sortedmantissi.size()) - 1; i >= 0; --i) {
			if (fr >= sortedmantissi[ i ]) {
				fr = sortedmantissi[ i ];
				break;
			}
		}
	}
	return sign * fr;
}

}  // anon ns

/****************************
 *
 * Qwt3DLinearAutoScaler::PrivateData
 *
 ****************************/

class Qwt3DLinearAutoScaler::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DLinearAutoScaler)
public:
	explicit PrivateData(Qwt3DLinearAutoScaler* p);

	double m_start, m_stop;
	int m_intervals;
	std::vector< double > m_mantissi;
};

Qwt3DLinearAutoScaler::PrivateData::PrivateData(Qwt3DLinearAutoScaler* p) : q_ptr(p), m_start(0.), m_stop(0.), m_intervals(0)
{
}

/****************************
 *
 * Qwt3DLinearAutoScaler
 *
 ****************************/

//! Initializes with an {1,2,5} sequence of mantissas
Qwt3DLinearAutoScaler::Qwt3DLinearAutoScaler() : QWT_PIMPL_CONSTRUCT
{
	init(0, 1, 1);
	QWT_D(d);
	d->m_mantissi      = std::vector< double >(3);
	d->m_mantissi[ 0 ] = 1;
	d->m_mantissi[ 1 ] = 2;
	d->m_mantissi[ 2 ] = 5;
}

//! Initialize with interval [0,1] and one requested interval
/*!
val mantisse A increasing ordered vector of values representing
mantisse values between 1 and 9.
*/
Qwt3DLinearAutoScaler::Qwt3DLinearAutoScaler(std::vector< double >& mantisse) : QWT_PIMPL_CONSTRUCT
{
	QWT_D(d);
	init(0, 1, 1);
	if (mantisse.empty()) {
		d->m_mantissi      = std::vector< double >(3);
		d->m_mantissi[ 0 ] = 1;
		d->m_mantissi[ 1 ] = 2;
		d->m_mantissi[ 2 ] = 5;
		return;
	}
	d->m_mantissi = mantisse;
}

Qwt3DLinearAutoScaler::~Qwt3DLinearAutoScaler() = default;

/**
 * @brief Copies internal state from another Qwt3DLinearAutoScaler
 * @param other Source object to copy state from
 * @details Used by Qwt3DLinearScale::clone() to copy autoscaler state
 *          without requiring a copy constructor or assignment operator.
 */
void Qwt3DLinearAutoScaler::copyStateFrom(const Qwt3DLinearAutoScaler& other)
{
	QWT_D(d);
	const auto* od = other.d_func();
	d->m_start     = od->m_start;
	d->m_stop      = od->m_stop;
	d->m_intervals = od->m_intervals;
	d->m_mantissi  = od->m_mantissi;
}

/**
 * @brief Returns a deep copy of this autoscaler
 * @return A new Qwt3DLinearAutoScaler with identical state
 */
Qwt3DAutoScaler* Qwt3DLinearAutoScaler::clone() const
{
	auto* copy = new Qwt3DLinearAutoScaler();
	QWT_DC(d);
	auto* copyD        = copy->d_func();
	copyD->m_start     = d->m_start;
	copyD->m_stop      = d->m_stop;
	copyD->m_intervals = d->m_intervals;
	copyD->m_mantissi  = d->m_mantissi;
	return copy;
}

//! Initialize with interval [start,stop] and number of requested intervals
/**
		Switchs start and stop, if stop < start and sets intervals = 1 if ivals < 1
*/
void Qwt3DLinearAutoScaler::init(double start, double stop, int ivals)
{
	QWT_D(d);
	d->m_start     = start;
	d->m_stop      = stop;
	d->m_intervals = ivals;

	if (d->m_start > d->m_stop) {
		double tmp = d->m_start;
		d->m_start = d->m_stop;
		d->m_stop  = tmp;
	}
	if (d->m_intervals < 1)
		d->m_intervals = 1;
}

/*!
@return Anchor value

@verbatim
|_______|____________ _ _ _ _  _____|_____________|________________

0     m*10^n                      start         anchor := c*m*10^n

c 'minimal' (anchor-start < m*10^n)
@endverbatim
*/
double Qwt3DLinearAutoScaler::anchorvalue(double start, double m, int n)
{
	double stepval = m * pow(10.0, n);
	return stepval * ceil(start / stepval);
}

/*!
@return New number of intervals (:= l_intervals + r_intervals)
@param l_intervals  Number of intervals left from anchor
@param r_intervals  Number of intervals right from anchor

@verbatim
						  -l_intervals * i    -2 * i    -i                 +r_intervals * i
																				   |
|______|_______ _ _ _ ____|____|___ _ _ _ _ _ _ _|_______|_______|_ _ _ _ _ _ _____|__|_____
	   |                  |                                      |                    |
0   i := m*10^n         start                                  anchor	              stop

c 'minimal' (anchor-start < m*10^n)
@endverbatim
*/
int Qwt3DLinearAutoScaler::segments(int& l_intervals, int& r_intervals, double start, double stop, double anchor, double m, int n)
{
	double val   = m * pow(10.0, n);
	double delta = (stop - anchor) / val;

	r_intervals = static_cast< int >(floor(delta));  // right side intervals

	delta = (anchor - start) / val;

	l_intervals = static_cast< int >(floor(delta));  // left side intervals

	return r_intervals + l_intervals;
}

/*!
		@brief Does the actual scaling
		@return Number of intervals after rescaling. This will in the most cases differ
		from the requested interval number!  Always >0.
		@param a Start value after scaling (always >= start)
		@param b Stop value after scaling  (always <= stop)
  @param start Start value
  @param stop Stop value
  @param ivals Requested intervals
  @return Number of intervals after autoscaling

		If the given interval has zero length the function returns the current
		interval number and a and b remain unchanged.
*/
int Qwt3DLinearAutoScaler::execute(double& a, double& b, double start, double stop, int ivals)
{
	init(start, stop, ivals);

	QWT_D(d);

	double delta = d->m_stop - d->m_start;

	if (isPracticallyZero(delta))
		return d->m_intervals;

	double c;
	int n;

	c = floorExt(n, delta, d->m_mantissi);

	int l_ival, r_ival;

	double anchor = anchorvalue(d->m_start, c, n);
	int ival      = segments(l_ival, r_ival, d->m_start, d->m_stop, anchor, c, n);

	if (ival >= d->m_intervals) {
		a              = anchor - l_ival * c * pow(10.0, n);
		b              = anchor + r_ival * c * pow(10.0, n);
		d->m_intervals = ival;
		return d->m_intervals;
	}

	int prev_ival, prev_l_ival, prev_r_ival;
	double prev_anchor;
	double prev_c;
	int prev_n;

	while (1) {
		prev_c      = c;
		prev_n      = n;
		prev_anchor = anchor;
		prev_ival   = ival;
		prev_l_ival = l_ival;
		prev_r_ival = r_ival;

		if (int(c) == 1) {
			c = d->m_mantissi.back();
			--n;
		} else {
			for (size_t i = d->m_mantissi.size() - 1; i > 0; --i) {
				if (int(c) == d->m_mantissi[ i ]) {
					c = d->m_mantissi[ i - 1 ];
					break;
				}
			}
		}

		anchor = anchorvalue(d->m_start, c, n);
		ival   = segments(l_ival, r_ival, d->m_start, d->m_stop, anchor, c, n);

		int prev_diff   = d->m_intervals - prev_ival;
		int actual_diff = ival - d->m_intervals;

		if (prev_diff >= 0 && actual_diff >= 0) {
			if (prev_diff < actual_diff) {
				c      = prev_c;
				n      = prev_n;
				anchor = prev_anchor;
				ival   = prev_ival;
				l_ival = prev_l_ival;
				r_ival = prev_r_ival;
			}
			a              = anchor - l_ival * c * pow(10.0, n);
			b              = anchor + r_ival * c * pow(10.0, n);
			d->m_intervals = ival;
			break;
		}
	}
	return d->m_intervals;
}

/*** End of inlined file: qwt3d_autoscaler.cpp ***/


/*** Start of inlined file: qwt3d_io_reader.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#include <qtextstream.h>

#include <cfloat>
#include <cstdio>

const char* Qwt3DNativeReader::magicstring = "jk:11051895-17021986";

class Qwt3DNativeReader::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DNativeReader)

public:
	PrivateData(Qwt3DNativeReader* q) : q_ptr(q), m_minZ(-DBL_MAX), m_maxZ(DBL_MAX)
	{
	}

	double m_minZ;
	double m_maxZ;
};

namespace
{
FILE* open(QString fname)
{
	FILE* file = fopen(QWT3DLOCAL8BIT(fname), "r");
	if (!file) {
		fprintf(stderr, "Qwt3DNativeReader::read: cannot open data file \"%s\"\n", QWT3DLOCAL8BIT(fname));
	}
	return file;
}

int read_char(FILE* fp, bool skipcomments = true)
{
	int c;

	if ((c = fgetc(fp)) == EOF)
		return (c);
	if (skipcomments) {
		if (c == '#') {
			do {
				if ((c = fgetc(fp)) == EOF)
					return (c);
			} while (c != '\n' && c != '\r');
		}
	}
	return (c);
}

char* read_field(FILE* fp, bool skipcomments = true)
{
	static char buf[ 71 ];
	int c, i;

	do {
		if ((c = read_char(fp, skipcomments)) == EOF)
			return (nullptr);
	} while (isspace(c));
	for (i = 0; i < 70 && !isspace(c); ++i) {
		buf[ i ] = c;
		if ((c = read_char(fp, skipcomments)) == EOF)
			break;
	}
	buf[ i ] = '\0';
	return (buf);
}

// set to data begin
bool extract_info(FILE* fp, unsigned int& xmesh, unsigned int& ymesh, double& xmin, double& xmax, double& ymin, double& ymax)
{
	char* p;

	// find out the size
	if ((p = read_field(fp)) == nullptr)
		return false;
	xmesh = static_cast< unsigned int >(atoi(p));

	if ((p = read_field(fp)) == nullptr)
		return false;
	ymesh = static_cast< unsigned int >(atoi(p));

	if (xmesh < 1 || ymesh < 1)
		return false;

	// ... and the limits
	if ((p = read_field(fp)) == nullptr)
		return false;
	xmin = atof(p);

	if ((p = read_field(fp)) == nullptr)
		return false;
	xmax = atof(p);

	if ((p = read_field(fp)) == nullptr)
		return false;
	ymin = atof(p);

	if ((p = read_field(fp)) == nullptr)
		return false;
	ymax = atof(p);

	if (xmin > xmax || ymin > ymax)
		return false;

	return true;
}

// find out what the magic string is and compare
bool check_magic(FILE* fp, const char* val)
{
	char* p;
	if ((p = read_field(fp, false)) == nullptr)
		return false;

	if (strcmp(p, val) != 0)
		return false;
	return true;
}

// find out what the type is
bool check_type(FILE* fp, const char* val)
{
	char* p;
	if ((p = read_field(fp)) == nullptr)
		return false;

	if (strcmp(p, val) != 0)
		return false;
	return true;
}

/// Allocates a z matrix indexed as data[row][column] (row = y, column = x)
double** allocateData(int columns, int rows)
{
	double** data = new double*[ rows ];

	for (int j = 0; j < rows; ++j) {
		data[ j ] = new double[ columns ];
	}
	return data;
}

void deleteData(double** data, int rows)
{
	for (int j = 0; j < rows; j++) {
		delete[] data[ j ];
	}
	delete[] data;
}
}

/**
 * @brief Default constructor
 */
Qwt3DNativeReader::Qwt3DNativeReader() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DNativeReader::~Qwt3DNativeReader() = default;

Qwt3DIO::Functor* Qwt3DNativeReader::clone() const
{
	auto* copy = new Qwt3DNativeReader();
	QWT_DC(d);
	auto* copyD   = copy->d_func();
	copyD->m_minZ = d->m_minZ;
	copyD->m_maxZ = d->m_maxZ;
	return copy;
}

/**
 * @brief Collects information about the data file
 * @param[out] file File pointer (opened on success)
 * @param fname File name to read
 * @param[out] xmesh Number of columns in mesh
 * @param[out] ymesh Number of rows in mesh
 * @param[out] minx Minimum x value
 * @param[out] maxx Maximum x value
 * @param[out] miny Minimum y value
 * @param[out] maxy Maximum y value
 * @return True on success, false if file cannot be opened or has invalid format
 */
bool Qwt3DNativeReader::collectInfo(FILE*& file,
							   QString const& fname,
							   unsigned& xmesh,
							   unsigned& ymesh,
							   double& minx,
							   double& maxx,
							   double& miny,
							   double& maxy)
{
	if (fname.isEmpty())
		return false;

	file = open(fname);

	if (!file)
		return false;

	if ((!check_magic(file, magicstring)) || (!check_type(file, "MESH"))
		|| (!extract_info(file, xmesh, ymesh, minx, maxx, miny, maxy))) {
		fclose(file);
		return false;
	}

	return true;
}

/**
 * @brief Reads native format data into a Qwt3DPlot widget
 * @param plot Target Qwt3DPlot widget
 * @param fname File name to read
 * @return True on success, false on file error or data format error
 */
bool Qwt3DNativeReader::operator()(Qwt3DPlot* plot, QString const& fname)
{
	QWT_D(d);

	FILE* file;
	unsigned int xmesh, ymesh;
	double minx, maxx, miny, maxy;

	if (!collectInfo(file, fname, xmesh, ymesh, minx, maxx, miny, maxy))
		return false;

	/* allocate some space for the mesh */
	double** data = allocateData(xmesh, ymesh);

	for (unsigned int j = 0; j < ymesh; j++) {
		for (unsigned int i = 0; i < xmesh; i++) {
			// The file stores one y row after another (x varying fastest),
			// which maps onto the data[row][column] layout directly.
			if (fscanf(file, "%lf", &data[ j ][ i ]) != 1) {
				fprintf(stderr, "Qwt3DNativeReader::read: error in data file \"%s\"\n", QWT3DLOCAL8BIT(fname));
				return false;
			}

			if (data[ j ][ i ] > d->m_maxZ)
				data[ j ][ i ] = d->m_maxZ;
			else if (data[ j ][ i ] < d->m_minZ)
				data[ j ][ i ] = d->m_minZ;
		}
	}

	/* close the file */
	fclose(file);

	// Find the first Qwt3DSurface item attached to the plot
	Qwt3DSurface* surface = nullptr;
	for (Qwt3DPlotItem* item : plot->itemList()) {
		surface = dynamic_cast<Qwt3DSurface*>(item);
		if (surface)
			break;
	}
	if (!surface) {
		fprintf(stderr, "Qwt3DNativeReader::read: no Qwt3DSurface item attached to plot\n");
		deleteData(data, ymesh);
		return false;
	}

	surface->loadFromData(data, xmesh, ymesh, minx, maxx, miny, maxy);
	deleteData(data, ymesh);

	return true;
}

/*** End of inlined file: qwt3d_io_reader.cpp ***/


/*** Start of inlined file: qwt3d_io.cpp ***/
#include <QDebug>
#include <QImageWriter>

#include <ctime>

class Qwt3DPixmapWriter::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DPixmapWriter)

public:
	PrivateData(Qwt3DPixmapWriter* q) : q_ptr(q), m_quality(-1)
	{
	}

	QString m_fmt;
	int m_quality;
};

Qwt3DPixmapWriter::Qwt3DPixmapWriter() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DPixmapWriter::~Qwt3DPixmapWriter() = default;

Qwt3DIO::Functor* Qwt3DPixmapWriter::clone() const
{
	auto* copy = new Qwt3DPixmapWriter();
	QWT_DC(d);
	auto* copyD      = copy->d_func();
	copyD->m_fmt     = d->m_fmt;
	copyD->m_quality = d->m_quality;
	return copy;
}

Qwt3DIO::Entry::Entry() : iofunc(nullptr)
{
}

Qwt3DIO::Entry::~Entry()
{
	delete iofunc;
}

Qwt3DIO::Entry::Entry(Qwt3DIO::Entry const& e)
{
	if (this == &e)
		return;

	fmt    = e.fmt;
	iofunc = e.iofunc->clone();
}

void Qwt3DIO::Entry::operator=(Qwt3DIO::Entry const& e)
{
	if (this == &e)
		return;

	delete iofunc;
	fmt    = e.fmt;
	iofunc = e.iofunc->clone();
}

Qwt3DIO::Entry::Entry(QString const& s, Functor const& f) : fmt(s)
{
	iofunc = f.clone();
}

Qwt3DIO::Entry::Entry(QString const& s, Function f) : fmt(s)
{
	Wrapper w(f);
	iofunc = w.clone();
}

Qwt3DIO::FormatCompare::FormatCompare(Qwt3DIO::Entry const& e)
{
	e_ = e;
}

bool Qwt3DIO::FormatCompare::operator()(Qwt3DIO::Entry const& e)
{
	return (e.fmt.compare(e_.fmt, Qt::CaseInsensitive) == 0);
}

Qwt3DIO::FormatCompare2::FormatCompare2(QString s)
{
	s_ = s;
}

bool Qwt3DIO::FormatCompare2::operator()(Qwt3DIO::Entry const& e)
{
	return (e.fmt.compare(s_, Qt::CaseInsensitive) == 0);
}

bool Qwt3DIO::add_unique(Container& l, Entry const& e)
{
	FormatCompare comp(e);
	l.erase(std::remove_if(l.begin(), l.end(), comp), l.end());
	l.push_back(e);

	return true;
}

Qwt3DIO::IT Qwt3DIO::find(Container& l, QString const& fmt)
{
	FormatCompare2 comp(fmt);
	return std::find_if(l.begin(), l.end(), comp);
}

Qwt3DIO::Container& Qwt3DIO::rlist()
{
	static Container rl = Container();
	static bool rfirst  = true;
	if (rfirst) {
		rfirst = false;
		setupHandler();
	}
	return rl;
}

Qwt3DIO::Container& Qwt3DIO::wlist()
{
	static Container wl = Container();
	static bool wfirst  = true;
	if (wfirst) {
		wfirst = false;
		setupHandler();
	}
	return wl;
}

/**
 * @brief Registers a new Qwt3DIO::Function for data input
 * @param format Format string identifier
 * @param func Input handler function
 * @return True on successful registration
 * @details Every call overwrites a formerly registered handler for the same format string (case insensitive).
 */
bool Qwt3DIO::defineInputHandler(QString const& format, Qwt3DIO::Function func)
{
	return add_unique(rlist(), Entry(format, func));
}

/**
 * @brief Registers a new Functor for data input
 * @param format Format string identifier
 * @param func Input handler functor
 * @return True on successful registration
 * @details Every call overwrites a formerly registered handler for the same format string (case insensitive).
 */
bool Qwt3DIO::defineInputHandler(QString const& format, Qwt3DIO::Functor const& func)
{
	return add_unique(rlist(), Entry(format, func));
}

/**
 * @brief Registers a new Qwt3DIO::Function for data output
 * @param format Format string identifier
 * @param func Output handler function
 * @return True on successful registration
 * @details Every call overwrites a formerly registered handler for the same format string (case insensitive).
 */
bool Qwt3DIO::defineOutputHandler(QString const& format, Qwt3DIO::Function func)
{
	return add_unique(wlist(), Entry(format, func));
}

/**
 * @brief Registers a new Functor for data output
 * @param format Format string identifier
 * @param func Output handler functor
 * @return True on successful registration
 * @details Every call overwrites a formerly registered handler for the same format string (case insensitive).
 */
bool Qwt3DIO::defineOutputHandler(QString const& format, Qwt3DIO::Functor const& func)
{
	return add_unique(wlist(), Entry(format, func));
}

/**
 * @brief Applies a reading Qwt3DIO::Function or Qwt3DIO::Functor
 * @param plot Plot with the content that should be loaded
 * @param fname File name
 * @param format Input format
 * @return The return value from the called Function/Functor.
 *         Returns false if no registered handler could be found.
 */
bool Qwt3DIO::load(Qwt3DPlot* plot, QString const& fname, QString const& format)
{
	IT it = Qwt3DIO::find(rlist(), format);

	if (it == rlist().end()) {
		qWarning("Qwt3DIO::load: no handler for format '%s' (registered: %s)",
				 qPrintable(format), qPrintable(inputFormatList().join(QStringLiteral(", "))));
		return false;
	}

	return (*it->iofunc)(plot, fname);
}

/**
 * @brief Applies a writing Qwt3DIO::Function or Qwt3DIO::Functor
 * @param plot Plot with the content that should be saved
 * @param fname File name
 * @param format Output format
 * @return The return value from the called Function/Functor.
 *         Returns false if no registered handler could be found.
 */
bool Qwt3DIO::save(Qwt3DPlot* plot, QString const& fname, QString const& format)
{
	IT it = Qwt3DIO::find(wlist(), format);

	if (it == wlist().end()) {
		qWarning("Qwt3DIO::save: no handler for format '%s' (registered: %s)",
				 qPrintable(format), qPrintable(outputFormatList().join(QStringLiteral(", "))));
		return false;
	}

	return (*it->iofunc)(plot, fname);
}

/**
 * @brief Returns a list of currently registered input formats
 * @return List of input format strings
 */
QStringList Qwt3DIO::inputFormatList()
{
	QStringList list;
	for (IT it = rlist().begin(); it != rlist().end(); ++it)
		list.append(it->fmt);

	return list;
}

/**
 * @brief Returns a list of currently registered output formats
 * @return List of output format strings
 */
QStringList Qwt3DIO::outputFormatList()
{
	QStringList list;
	for (IT it = wlist().begin(); it != wlist().end(); ++it)
		list.append(it->fmt);

	return list;
}

/**
 * @brief Returns the input functor in charge for format
 * @param format Format string identifier
 * @return Pointer to the input functor, or 0 if non-existent
 */
Qwt3DIO::Functor* Qwt3DIO::inputHandler(QString const& format)
{
	Qwt3DIO::IT it = Qwt3DIO::find(rlist(), format);

	if (it == rlist().end())
		return nullptr;

	return it->iofunc;
}

/**
 * @brief Returns the output functor in charge for format
 * @param format Format string identifier
 * @return Pointer to the output functor, or 0 if non-existent
 */
Qwt3DIO::Functor* Qwt3DIO::outputHandler(QString const& format)
{
	Qwt3DIO::IT it = Qwt3DIO::find(wlist(), format);

	if (it == wlist().end())
		return nullptr;

	return it->iofunc;
}

bool Qwt3DPixmapWriter::operator()(Qwt3DPlot* plot, QString const& fname)
{
	QWT_D(d);
	QImage im = plot->grabFramebuffer();

	QImageWriter iio;
	iio.setFormat(QWT3DLOCAL8BIT(d->m_fmt));
	iio.setQuality(d->m_quality);
	iio.setFileName(fname);
	return iio.write(im);
}

/**
 * @brief Calls Qt's QImageIO::setQuality() function
 * @param val Quality value
 */
void Qwt3DPixmapWriter::setQuality(int val)
{
	QWT_D(d);
	d->m_quality = val;
}

void Qwt3DIO::setupHandler()
{
	const QList< QByteArray > list = QImageWriter::supportedImageFormats();
	Qwt3DPixmapWriter qtw;
	for (const auto& fmt : list) {
		qtw.d_func()->m_fmt = fmt;
		defineOutputHandler(fmt, qtw);
	}
	Qwt3DVectorWriter vecfunc;
	vecfunc.setCompressed(false);
	vecfunc.setFormat("EPS");
	defineOutputHandler("EPS", vecfunc);
	vecfunc.setFormat("PS");
	defineOutputHandler("PS", vecfunc);

#ifdef GL2PS_HAVE_ZLIB
	vecfunc.setCompressed(true);
	vecfunc.setFormat("EPS_GZ");
	defineOutputHandler("EPS_GZ", vecfunc);
	vecfunc.setFormat("PS_GZ");
	defineOutputHandler("PS_GZ", vecfunc);
#endif
	vecfunc.setFormat("PDF");
	defineOutputHandler("PDF", vecfunc);
	vecfunc.setFormat("SVG");
	defineOutputHandler("SVG", vecfunc);
	vecfunc.setFormat("PGF");
	defineOutputHandler("PGF", vecfunc);

	defineInputHandler("mes", Qwt3DNativeReader());
	defineInputHandler("MES", Qwt3DNativeReader());
}

/**
 * @brief Writes vector data supported by gl2ps
 * @param fileName Output file name
 * @param format Output format ("EPS", "PS", "PDF", "SVG", or "PGF")
 * @param text Text handling mode
 * @param sortmode Sort mode for polygon ordering
 * @return True on success
 * @deprecated Use Qwt3DPlot::save or Qwt3DIO::save instead.
 * @details If zlib has been configured, format types will be extended by "EPS_GZ" and "PS_GZ".
 *          Beware: BSPSORT turns out to behave very slowly and memory consuming, especially in cases
 *          where many polygons appear. It is still more exact than SIMPLESORT.
 */
namespace
{
bool isVectorFormat(const QString& format)
{
	static const char* const formats[] = { "EPS", "EPS_GZ", "PS", "PS_GZ", "PDF", "SVG", "PGF" };

	for (const char* candidate : formats) {
		if (format.compare(QLatin1String(candidate), Qt::CaseInsensitive) == 0)
			return true;
	}

	return false;
}
}  // namespace

bool Qwt3DPlot::saveVector(QString const& fileName, QString const& format, Qwt3DVectorWriter::TEXTMODE text, Qwt3DVectorWriter::SORTMODE sortmode)
{
	if (isVectorFormat(format)) {
		Qwt3DVectorWriter* gl2ps = static_cast< Qwt3DVectorWriter* >(Qwt3DIO::outputHandler(format));
		if (gl2ps) {
			gl2ps->setSortMode(sortmode);
			gl2ps->setTextMode(text);
		}
		return Qwt3DIO::save(this, fileName, format);
	}
	return false;
}
/**
 * @brief Saves the framebuffer to an image file
 * @param fileName Output file name
 * @param format Image file format supported by Qt
 * @return True on success
 * @deprecated Use Qwt3DPlot::save or Qwt3DIO::save instead.
 */
bool Qwt3DPlot::savePixmap(QString const& fileName, QString const& format)
{
	if (isVectorFormat(format)) {
		qWarning("Qwt3DPlot::savePixmap: '%s' is a vector format - use saveVector()", qPrintable(format));
		return false;
	}

	return Qwt3DIO::save(this, fileName, format);
}

/**
 * @brief Saves content in one of the registered output formats
 * @param fileName Output file name
 * @param format Output format string
 * @return True on success
 * @details To modify the behaviour for more complex output handling use Qwt3DIO::outputHandler.
 */
bool Qwt3DPlot::save(QString const& fileName, QString const& format)
{
	return Qwt3DIO::save(this, fileName, format);
}

/*** End of inlined file: qwt3d_io.cpp ***/


/*** Start of inlined file: qwt3d_scale.cpp ***/
/****************************
 *
 * Qwt3DScale::PrivateData
 *
 ****************************/

class Qwt3DScale::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DScale)
public:
	explicit PrivateData(Qwt3DScale* p);

	friend class Qwt3DAxis;

	std::vector< double > m_majors, m_minors;
	double m_start, m_stop;
	int m_majorIntervals, m_minorIntervals;
	double m_mstart, m_mstop;
};

Qwt3DScale::PrivateData::PrivateData(Qwt3DScale* p)
	: q_ptr(p), m_start(0.), m_stop(0.), m_majorIntervals(0), m_minorIntervals(0), m_mstart(0.), m_mstop(0.)
{
}

/****************************
 *
 * Qwt3DScale
 *
 ****************************/

Qwt3DScale::Qwt3DScale() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DScale::~Qwt3DScale() = default;

void Qwt3DScale::destroy() const
{
	delete this;
}

/**
 * @brief Copies Qwt3DScale base state from another Qwt3DScale
 * @param other Source Qwt3DScale to copy from
 * @details Used by derived class clone() implementations to copy
 *          the Qwt3DScale base data without requiring a copy constructor.
 */
void Qwt3DScale::copyFrom(const Qwt3DScale& other)
{
	QWT_D(d);
	const auto* od      = other.d_func();
	d->m_majors         = od->m_majors;
	d->m_minors         = od->m_minors;
	d->m_start          = od->m_start;
	d->m_stop           = od->m_stop;
	d->m_majorIntervals = od->m_majorIntervals;
	d->m_minorIntervals = od->m_minorIntervals;
	d->m_mstart         = od->m_mstart;
	d->m_mstop          = od->m_mstop;
}

/**
 * @brief Maps the double value at tic-position idx to a final representation
 * @param idx The current major tic index
 * @return The QString representation for the value corresponding to a valid index, an empty QString else.
 * @details The default return value is simply the tic values QString representation.
 *          Overwrite this function, if you plan to transform the value in some way.
 *          See e.g. Qwt3DLogScale::ticLabel.
 */
QString Qwt3DScale::ticLabel(unsigned int idx) const
{
	QWT_DC(d);
	if (idx < d->m_majors.size()) {
		return QString::number(d->m_majors[ idx ]);
	}
	return QString("");
}

/**
 * @brief Sets start and stop value for the scale
 * @param start Scale start value
 * @param stop Scale stop value
 */
void Qwt3DScale::setLimits(double start, double stop)
{
	QWT_D(d);
	if (start < stop) {
		d->m_start = start;
		d->m_stop  = stop;
		return;
	}
	d->m_start = stop;
	d->m_stop  = start;
}

/**
 * @brief Sets number of major intervals
 * @param val Number of major intervals
 */
void Qwt3DScale::setMajors(int val)
{
	QWT_D(d);
	d->m_majorIntervals = val;
}

/**
 * @brief Sets number of minor intervals per major interval
 * @param val Number of minor intervals
 */
void Qwt3DScale::setMinors(int val)
{
	QWT_D(d);
	d->m_minorIntervals = val;
}

/**
 * @brief Sets value of first and last major tic
 * @param start First major tic value
 * @param stop Last major tic value
 */
void Qwt3DScale::setMajorLimits(double start, double stop)
{
	QWT_D(d);
	if (start < stop) {
		d->m_mstart = start;
		d->m_mstop  = stop;
		return;
	}
	d->m_mstart = stop;
	d->m_mstop  = start;
}

/**
 * @brief Returns major intervals
 * @return Number of major intervals
 */
int Qwt3DScale::majors() const
{
	QWT_DC(d);
	return d->m_majorIntervals;
}

/**
 * @brief Returns minor intervals
 * @return Number of minor intervals
 */
int Qwt3DScale::minors() const
{
	QWT_DC(d);
	return d->m_minorIntervals;
}

/**
 * @brief Returns const reference to major tic positions
 * @return Const reference to the vector of major tic positions
 */
const std::vector< double >& Qwt3DScale::majorTicks() const
{
	QWT_DC(d);
	return d->m_majors;
}

/**
 * @brief Returns const reference to minor tic positions
 * @return Const reference to the vector of minor tic positions
 */
const std::vector< double >& Qwt3DScale::minorTicks() const
{
	QWT_DC(d);
	return d->m_minors;
}

/**
 * @brief Autoscales the axis
 * @param[out] a First major tic after applying autoscaling
 * @param[out] b Last major tic after applying autoscaling
 * @param start Scale begin
 * @param stop Scale end
 * @param ivals Requested number of major intervals
 * @return Number of major intervals after autoscaling
 * @details The default implementation sets a=start, b=stop and returns ivals.
 */
int Qwt3DScale::autoscale(double& a, double& b, double start, double stop, int ivals)
{
	a = start;
	b = stop;
	return ivals;
}

/****************************
 *
 * Qwt3DLinearScale::PrivateData
 *
 ****************************/

class Qwt3DLinearScale::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DLinearScale)
public:
	explicit PrivateData(Qwt3DLinearScale* p);

	Qwt3DLinearAutoScaler m_autoscaler;
};

Qwt3DLinearScale::PrivateData::PrivateData(Qwt3DLinearScale* p) : q_ptr(p)
{
}

/****************************
 *
 * Qwt3DLinearScale
 *
 ****************************/

Qwt3DLinearScale::Qwt3DLinearScale() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DLinearScale::~Qwt3DLinearScale() = default;

/**
 * @brief Applies Qwt3DLinearAutoScaler::execute() for autoscaling
 * @param[out] a First major tic after autoscaling
 * @param[out] b Last major tic after autoscaling
 * @param start Scale begin
 * @param stop Scale end
 * @param ivals Requested number of major intervals
 * @return Number of major intervals after autoscaling
 */
int Qwt3DLinearScale::autoscale(double& a, double& b, double start, double stop, int ivals)
{
	QWT_D(d);
	return d->m_autoscaler.execute(a, b, start, stop, ivals);
}

/**
 * @brief Returns a new heap based object utilized from Qwt3DClonePtr
 * @return A new Qwt3DLinearScale copy
 */
Qwt3DScale* Qwt3DLinearScale::clone() const
{
	auto* copy = new Qwt3DLinearScale();
	copy->copyFrom(*this);
	QWT_DC(d);
	auto* copyD = copy->d_func();
	copyD->m_autoscaler.copyStateFrom(d->m_autoscaler);
	return copy;
}

/**
 * @brief Copies the linear autoscaler state from another Qwt3DLinearScale
 * @param other Source scale to copy from
 * @details Qwt3DLinearScale is a friend of Qwt3DLinearAutoScaler, so this
 *          protected member gives derived scales (e.g. Qwt3DTextScale) access
 *          to the autoscaler state copy inside their clone() overrides.
 */
void Qwt3DLinearScale::copyLinearScaleState(const Qwt3DLinearScale& other)
{
	QWT_D(d);
	const auto* od = other.d_func();
	d->m_autoscaler.copyStateFrom(od->m_autoscaler);
}

/**
 * @brief Creates the major and minor vector for the scale
 */
void Qwt3DLinearScale::calculate()
{
	// Access Qwt3DScale base data through Qwt3DScale::d_func()
	auto* sd = Qwt3DScale::d_func();

	sd->m_majors.clear();
	sd->m_minors.clear();

	double interval = sd->m_mstop - sd->m_mstart;

	double runningval;
	int i = 0;

	// majors

	// first tic
	sd->m_majors.push_back(sd->m_mstart);

	// remaining tics
	for (i = 1; i <= sd->m_majorIntervals; ++i) {
		double t   = double(i) / sd->m_majorIntervals;
		runningval = sd->m_mstart + t * interval;
		if (runningval > sd->m_stop)
			break;
		if (isPracticallyZero(sd->m_mstart, -t * interval))  // prevent rounding errors near 0
			runningval = 0.0;
		sd->m_majors.push_back(runningval);
	}
	sd->m_majorIntervals = static_cast< int >(sd->m_majors.size());
	if (sd->m_majorIntervals)
		--sd->m_majorIntervals;

	// minors

	if (!sd->m_majorIntervals || !sd->m_minorIntervals)  // no valid interval
	{
		sd->m_minorIntervals = 0;
		return;
	}

	// sd->m_start      sd->m_mstart
	//  |_____________|_____ _ _ _

	double step = (sd->m_majors[ 1 ] - sd->m_majors[ 0 ]) / sd->m_minorIntervals;
	if (isPracticallyZero(step))
		return;

	runningval = sd->m_mstart - step;
	while (runningval > sd->m_start) {
		sd->m_minors.push_back(runningval);
		runningval -= step;
	}

	//       sd->m_mstart            sd->m_mstop
	//  ________|_____ _ _ _ _ _ ___|__________

	for (i = 0; i != sd->m_majorIntervals; ++i) {
		runningval = sd->m_majors[ i ] + step;
		for (int j = 0; j != sd->m_minorIntervals; ++j) {
			sd->m_minors.push_back(runningval);
			runningval += step;
		}
	}

	//    sd->m_mstop       sd->m_stop
	// _ _ _|_____________|

	runningval = sd->m_mstop + step;
	while (runningval < sd->m_stop) {
		sd->m_minors.push_back(runningval);
		runningval += step;
	}
}

/****************************
 *
 * Qwt3DLogScale
 *
 ****************************/

void Qwt3DLogScale::setupCounter(double& k, int& step)
{
	auto* sd = Qwt3DScale::d_func();
	switch (sd->m_minorIntervals) {
	case 9:
		k    = 9;
		step = 1;
		break;
	case 5:
		k    = 8;
		step = 2;
		break;
	case 3:
		k    = 5;
		step = 3;
		break;
	case 2:
		k    = 5;
		step = 5;
		break;
	default:
		k    = 9;
		step = 1;
	}
}

/**
 * @brief Creates major and minor vectors for the logarithmic scale
 * @warning If the interval is too small, the scale becomes empty or will contain
 *          only a single major tic. There is no automatism (also not planned for now)
 *          for an 'intelligent' guess, what to do. Better switch manually to linear
 *          scales in such cases.
 */
void Qwt3DLogScale::calculate()
{
	auto* sd = Qwt3DScale::d_func();

	sd->m_majors.clear();
	sd->m_minors.clear();

	if (sd->m_start < DBL_MIN_10_EXP)
		sd->m_start = DBL_MIN_10_EXP;
	if (sd->m_stop > DBL_MAX_10_EXP)
		sd->m_stop = DBL_MAX_10_EXP;

	double interval = sd->m_stop - sd->m_start;
	if (interval <= 0)
		return;

	double runningval = floor(sd->m_start);
	while (runningval <= sd->m_stop) {
		if (runningval >= sd->m_start)
			sd->m_majors.push_back(runningval);
		++runningval;
	}
	sd->m_majorIntervals = static_cast< int >(sd->m_majors.size());
	if (sd->m_majorIntervals)
		--sd->m_majorIntervals;

	if (sd->m_majors.size() < 1)  // not even a single major tic
	{
		return;
	}

	// minors

	// sd->m_start      sd->m_mstart
	//  |_____________|_____ _ _ _

	double k;
	int step;
	setupCounter(k, step);
	runningval = log10(k) + (sd->m_majors[ 0 ] - 1);
	while (runningval > sd->m_start && k > 1) {
		sd->m_minors.push_back(runningval);
		k -= step;
		runningval = log10(k) + (sd->m_majors[ 0 ] - 1);
	}

	//       sd->m_mstart            sd->m_mstop
	//  ________|_____ _ _ _ _ _ ___|__________

	for (int i = 0; i != sd->m_majorIntervals; ++i) {
		setupCounter(k, step);
		runningval = log10(k) + (sd->m_majors[ i ]);
		while (k > 1) {
			sd->m_minors.push_back(runningval);
			k -= step;
			runningval = log10(k) + (sd->m_majors[ i ]);
		}
	}

	//    sd->m_mstop       sd->m_stop
	// _ _ _|_____________|

	setupCounter(k, step);
	runningval = log10(k) + (sd->m_majors.back());
	do {
		k -= step;
		runningval = log10(k) + (sd->m_majors.back());
	} while (runningval >= sd->m_stop);
	while (k > 1) {
		sd->m_minors.push_back(runningval);
		k -= step;
		runningval = log10(k) + (sd->m_majors.back());
	}
}

/**
 * @brief Sets the minor intervals for the logarithmic scale
 * @param val Number of minor intervals (only 9, 5, 3, or 2 are accepted)
 * @details They will produce mantissa sets of {2,3,4,5,6,7,8,9}, {2,4,6,8}, {2,5} or {5} respectively.
 */
void Qwt3DLogScale::setMinors(int val)
{
	auto* sd = Qwt3DScale::d_func();
	if ((val == 2) || (val == 3) || (val == 5) || (val == 9))
		sd->m_minorIntervals = val;
}

/**
 * @brief Default constructor - sets 9 minor intervals
 */
Qwt3DLogScale::Qwt3DLogScale()
{
	auto* sd             = Qwt3DScale::d_func();
	sd->m_minorIntervals = 9;
}

Qwt3DLogScale::~Qwt3DLogScale() = default;

/**
 * @brief Returns a new heap based object utilized from Qwt3DClonePtr
 * @return A new Qwt3DLogScale copy
 */
Qwt3DScale* Qwt3DLogScale::clone() const
{
	auto* copy = new Qwt3DLogScale();
	copy->copyFrom(*this);
	return copy;
}

/**
 * @brief Returns a power of 10 associated to the major value at index idx
 * @param idx The current major tic index
 * @return The QString representation of 10^value for valid index, empty QString else
 */
QString Qwt3DLogScale::ticLabel(unsigned int idx) const
{
	QWT_DC(d);
	if (idx < d->m_majors.size()) {
		double val = d->m_majors[ idx ];
		return QString::number(pow(double(10), val));
	}
	return QString("");
}

/****************************
 *
 * Qwt3DTextScale
 *
 ****************************/

Qwt3DTextScale::Qwt3DTextScale()
	: Qwt3DLinearScale()
{
}

/**
 * @brief Sets the label list used for the major tics
 * @param labels Labels indexed by major tic index
 * @details Indices beyond the list size fall back to the numeric label.
 */
void Qwt3DTextScale::setLabels(const QVector<QString>& labels)
{
	m_labels = labels;
}

/**
 * @brief Returns the label list
 * @return The labels set with setLabels()
 */
QVector<QString> Qwt3DTextScale::labels() const
{
	return m_labels;
}

/**
 * @brief Returns the custom label of the major tic at index idx
 * @param idx The current major tic index
 * @return The user supplied string for a valid index, the numeric label else
 * @details Falls back to Qwt3DLinearScale::ticLabel() (the plain tic value)
 *          when idx is out of range, so a short label list never produces
 *          empty axis annotations.
 */
QString Qwt3DTextScale::ticLabel(unsigned int idx) const
{
	if (idx < static_cast< unsigned int >(m_labels.size()))
		return m_labels[ static_cast< int >(idx) ];

	return Qwt3DLinearScale::ticLabel(idx);
}

/**
 * @brief Returns a new heap based object utilized from Qwt3DClonePtr
 * @return A new Qwt3DTextScale copy
 * @details Qwt3DAxis::setScale() stores the object in a Qwt3DClonePtr whose
 *          assignment calls clone(). A derived scale without a clone()
 *          override would be sliced to the base class right there, silently
 *          dropping the custom ticLabel(). This override copies the base
 *          state (copyFrom) plus the label list.
 */
Qwt3DScale* Qwt3DTextScale::clone() const
{
	auto* copy = new Qwt3DTextScale();
	copy->copyFrom(*this);
	copy->copyLinearScaleState(*this);
	copy->m_labels = m_labels;
	return copy;
}

/*** End of inlined file: qwt3d_scale.cpp ***/


/*** Start of inlined file: qwt3d_gridmapping.cpp ***/
class Qwt3DGridMapping::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DGridMapping)

public:
	PrivateData(Qwt3DGridMapping* q)
		: q_ptr(q), m_umesh(0), m_vmesh(0), m_minu(0.0), m_maxu(0.0), m_minv(0.0), m_maxv(0.0)
	{
	}

	ParallelEpiped m_range;
	unsigned int m_umesh;
	unsigned int m_vmesh;
	double m_minu;
	double m_maxu;
	double m_minv;
	double m_maxv;
};

/**
 * @brief Default constructor
 * @details Initializes with zero mesh dimensions, zero domain,
 *          and unrestricted z range.
 */
Qwt3DGridMapping::Qwt3DGridMapping() : QWT_PIMPL_CONSTRUCT
{
	setMesh(0, 0);
	setDomain(0, 0, 0, 0);
	restrictRange(ParallelEpiped(Triple(-DBL_MAX, -DBL_MAX, -DBL_MAX), Triple(DBL_MAX, DBL_MAX, DBL_MAX)));
}

Qwt3DGridMapping::~Qwt3DGridMapping() = default;

/**
 * @brief Sets the number of mesh columns and rows
 * @param columns Number of columns (u direction)
 * @param rows Number of rows (v direction)
 */
void Qwt3DGridMapping::setMesh(unsigned int columns, unsigned int rows)
{
	QWT_D(d);
	d->m_umesh = columns;
	d->m_vmesh = rows;
}

/**
 * @brief Sets the domain (parameter range) for the u and v directions
 * @param minu Minimum u value
 * @param maxu Maximum u value
 * @param minv Minimum v value
 * @param maxv Maximum v value
 */
void Qwt3DGridMapping::setDomain(double minu, double maxu, double minv, double maxv)
{
	QWT_D(d);
	d->m_minu = minu;
	d->m_maxu = maxu;
	d->m_minv = minv;
	d->m_maxv = maxv;
}

/**
 * @brief Restricts the data range to a parallelepiped
 * @param p The parallelepiped defining the restricted range
 */
void Qwt3DGridMapping::restrictRange(ParallelEpiped const& p)
{
	QWT_D(d);
	d->m_range = p;
}

ParallelEpiped& Qwt3DGridMapping::range()
{
	QWT_D(d);
	return d->m_range;
}

const ParallelEpiped& Qwt3DGridMapping::range() const
{
	QWT_DC(d);
	return d->m_range;
}

unsigned int Qwt3DGridMapping::meshU() const
{
	QWT_DC(d);
	return d->m_umesh;
}

unsigned int Qwt3DGridMapping::meshV() const
{
	QWT_DC(d);
	return d->m_vmesh;
}

double Qwt3DGridMapping::minU() const
{
	QWT_DC(d);
	return d->m_minu;
}

double Qwt3DGridMapping::maxU() const
{
	QWT_DC(d);
	return d->m_maxu;
}

double Qwt3DGridMapping::minV() const
{
	QWT_DC(d);
	return d->m_minv;
}

double Qwt3DGridMapping::maxV() const
{
	QWT_DC(d);
	return d->m_maxv;
}

/*** End of inlined file: qwt3d_gridmapping.cpp ***/


/*** Start of inlined file: qwt3d_parametricsurface.cpp ***/
#include <vector>

class Qwt3DParametricSurface::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DParametricSurface)

public:
	PrivateData(Qwt3DParametricSurface* q) : q_ptr(q), m_uperiodic(false), m_vperiodic(false)
	{
	}

	bool m_uperiodic;
	bool m_vperiodic;
};

Qwt3DParametricSurface::Qwt3DParametricSurface() : Qwt3DGridMapping(), QWT_PIMPL_CONSTRUCT
{
}

Qwt3DParametricSurface::~Qwt3DParametricSurface() = default;

void Qwt3DParametricSurface::setPeriodic(bool u, bool v)
{
	QWT_D(d);
	d->m_uperiodic = u;
	d->m_vperiodic = v;
}

/**
 * @brief Evaluates the parametric surface over the mesh grid and returns the result
 * @return Qwt3DParametricData containing the xyz triple matrix and periodicity flags
 * @details Allocates a triple matrix indexed as vertices[row][column]
 *          (row = v direction, column = u direction), evaluates operator()(u, v)
 *          over the mesh grid, clips values to the range bounds, and returns the result.
 *          The caller is responsible for feeding this to
 *          Qwt3DSurface::loadFromData(). Returns an empty result
 *          (columns=0) if the mesh is too small.
 */
Qwt3DParametricData Qwt3DParametricSurface::create()
{
	const unsigned int um = meshU();
	const unsigned int vm = meshV();

	Qwt3DParametricData result;
	result.columns = um;
	result.rows = vm;

	QWT_D(d);
	result.uperiodic = d->m_uperiodic;
	result.vperiodic = d->m_vperiodic;

	if (um <= 2 || vm <= 2) {
		result.columns = 0;
		result.rows = 0;
		return result;
	}

	result.vertices.resize(vm);
	for (unsigned int j = 0; j < vm; ++j)
		result.vertices[j].resize(um);

	const double du = (maxU() - minU()) / (um - 1);
	const double dv = (maxV() - minV()) / (vm - 1);

	// vertices[row][column]: row = v direction (y), column = u direction (x)
	for (unsigned int j = 0; j < vm; ++j) {
		for (unsigned int i = 0; i < um; ++i) {
			Triple val = operator()(minU() + i * du, minV() + j * dv);

			if (val.x > range().maxVertex.x)
				val.x = range().maxVertex.x;
			if (val.y > range().maxVertex.y)
				val.y = range().maxVertex.y;
			if (val.z > range().maxVertex.z)
				val.z = range().maxVertex.z;
			if (val.x < range().minVertex.x)
				val.x = range().minVertex.x;
			if (val.y < range().minVertex.y)
				val.y = range().minVertex.y;
			if (val.z < range().minVertex.z)
				val.z = range().minVertex.z;

			result.vertices[j][i] = val;
		}
	}

	return result;
}

/*** End of inlined file: qwt3d_parametricsurface.cpp ***/


/*** Start of inlined file: qwt3d_function.cpp ***/
#include <vector>

/**
 * @brief Default constructor
 */
Qwt3DFunction::Qwt3DFunction() : Qwt3DGridMapping()
{
}

/**
 * @brief Sets minimum z value for the function
 * @param val Minimum z value
 */
void Qwt3DFunction::setMinZ(double val)
{
	range().minVertex.z = val;
}

/**
 * @brief Sets maximum z value for the function
 * @param val Maximum z value
 */
void Qwt3DFunction::setMaxZ(double val)
{
	range().maxVertex.z = val;
}

/**
 * @brief Evaluates the function over the mesh grid and returns the result
 * @return Qwt3DFunctionData containing the z-value matrix and domain bounds
 * @details Allocates a z-value matrix indexed as z[row][column] (row = y,
 *          column = x), evaluates operator() over the mesh grid, clips values
 *          to the min/max z range, and returns the result. The caller is
 *          responsible for feeding this to Qwt3DSurface::loadFromData().
 *          Returns an empty result (columns=0) if the mesh is too small.
 */
Qwt3DFunctionData Qwt3DFunction::create()
{
	const unsigned int um = meshU();
	const unsigned int vm = meshV();

	Qwt3DFunctionData result;
	result.columns = um;
	result.rows = vm;
	result.minx = minU();
	result.maxx = maxU();
	result.miny = minV();
	result.maxy = maxV();

	if (um <= 2 || vm <= 2) {
		result.columns = 0;
		result.rows = 0;
		return result;
	}

	result.z.resize(vm);
	for (unsigned int j = 0; j < vm; ++j)
		result.z[j].resize(um);

	const double dx = (maxU() - minU()) / (um - 1);
	const double dy = (maxV() - minV()) / (vm - 1);

	for (unsigned int j = 0; j < vm; ++j) {
		for (unsigned int i = 0; i < um; ++i) {
			double val = operator()(minU() + i * dx, minV() + j * dy);

			if (val > range().maxVertex.z)
				val = range().maxVertex.z;
			else if (val < range().minVertex.z)
				val = range().minVertex.z;

			result.z[j][i] = val;
		}
	}

	return result;
}

/*** End of inlined file: qwt3d_function.cpp ***/


/*** Start of inlined file: qwt3d_plotitem.cpp ***/
class Qwt3DPlotItem::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DPlotItem)

public:
	explicit PrivateData(Qwt3DPlotItem* p);

	Qwt3DPlot* m_plot = nullptr;
	double m_z = 0.0;
	QString m_title;
	bool m_visible = true;
};

Qwt3DPlotItem::PrivateData::PrivateData(Qwt3DPlotItem* p)
	: q_ptr(p)
{
}

/**
 * @brief Default constructor
 * @details Constructs a Qwt3DPlotItem with default settings.
 */
Qwt3DPlotItem::Qwt3DPlotItem()
	: QWT_PIMPL_CONSTRUCT
{
}

/**
 * @brief Destructor
 * @details Destroys the Qwt3DPlotItem and detaches it from any plot.
 */
Qwt3DPlotItem::~Qwt3DPlotItem()
{
	detach();
}

/**
 * @brief Attach the item to a plot
 * @param[in] plot Plot widget to attach to
 * @details This method attaches a Qwt3DPlotItem to the Qwt3DPlot argument.
 *          It will first detach the Qwt3DPlotItem from any plot from a previous
 *          call to attach (if necessary). If a nullptr argument is passed,
 *          it will detach from any Qwt3DPlot it was attached to.
 */
void Qwt3DPlotItem::attach(Qwt3DPlot* plot)
{
	QWT_D(d);

	if (plot == d->m_plot)
		return;

	if (d->m_plot)
		d->m_plot->detach(this);

	d->m_plot = plot;

	if (d->m_plot)
		d->m_plot->attach(this);
}

/**
 * @brief Detach the item from the plot
 * @details This method detaches a Qwt3DPlotItem from any Qwt3DPlot it has been
 *          associated with. detach() is equivalent to calling attach(nullptr).
 */
void Qwt3DPlotItem::detach()
{
	QWT_D(d);

	if (!d->m_plot)
		return;

	d->m_plot->detach(this);
	d->m_plot = nullptr;
}

/**
 * @brief Get the plot the item is attached to
 * @return Attached plot, or nullptr if not attached
 */
Qwt3DPlot* Qwt3DPlotItem::plot() const
{
	QWT_DC(d);
	return d->m_plot;
}

/**
 * @brief Set the item title
 * @param[in] title Title text
 * @sa title()
 */
void Qwt3DPlotItem::setTitle(const QString& title)
{
	QWT_D(d);

	if (d->m_title != title) {
		d->m_title = title;
		itemChanged();
	}
}

/**
 * @brief Get the title of the item
 * @return Title of the item
 * @sa setTitle()
 */
QString Qwt3DPlotItem::title() const
{
	QWT_DC(d);
	return d->m_title;
}

/**
 * @brief Set the z-order value
 * @param[in] z Z-value for the item
 * @details Plot items are drawn in increasing z-order.
 * @sa z()
 */
void Qwt3DPlotItem::setZ(double z)
{
	QWT_D(d);

	if (d->m_z != z) {
		d->m_z = z;
		itemChanged();
	}
}

/**
 * @brief Get the z-order value
 * @return Z-value of the item
 * @details Plot items are drawn in increasing z-order.
 * @sa setZ()
 */
double Qwt3DPlotItem::z() const
{
	QWT_DC(d);
	return d->m_z;
}

/**
 * @brief Set item visibility
 * @param[in] on Show if true, otherwise hide
 * @sa isVisible()
 */
void Qwt3DPlotItem::setVisible(bool on)
{
	QWT_D(d);

	if (d->m_visible != on) {
		d->m_visible = on;
		itemChanged();
	}
}

/**
 * @brief Check if the item is visible
 * @return true if visible, false otherwise
 * @sa setVisible()
 */
bool Qwt3DPlotItem::isVisible() const
{
	QWT_DC(d);
	return d->m_visible;
}

/**
 * @brief Notify the plot that the item has changed
 * @details Triggers a plot update so the item is redrawn.
 */
void Qwt3DPlotItem::itemChanged()
{
	QWT_D(d);
	if (d->m_plot)
		d->m_plot->itemChanged(this);
}

void Qwt3DPlotItem::populateLegendColors(ColorVector&) const
{
}

/**
 * @brief 运行时类型信息
 * @return 返回 Rtti_Plot3DItem (= 0)，子类应 override 此方法返回各自的 RTTI 值
 * @details 用于运行时类型识别，支持安全向下转型、设置面板工厂路由和序列化分发。
 *          设计与 2D QwtPlotItem::rtti() 完全对齐。
 * @sa Rtti3DValues, QwtPlotItem::rtti()
 */
int Qwt3DPlotItem::rtti() const
{
	return Rtti_Plot3DItem;
}

/*** End of inlined file: qwt3d_plotitem.cpp ***/


/*** Start of inlined file: qwt3d_render_context.cpp ***/
/**
 * @brief Projects a world-space point to screen pixel coordinates
 * @param world World-space Triple
 * @return Screen-space QPointF (pixel coordinates)
 * @details Uses the CPU-side modelView and projection matrices to transform
 *          world coordinates to normalized device coordinates, then maps
 *          to viewport pixels.
 */
QPointF Qwt3DRenderContext::worldToScreen(const Triple& world) const
{
	QVector4D worldVec(static_cast< float >(world.x),
						static_cast< float >(world.y),
						static_cast< float >(world.z), 1.0f);
	QVector4D clipVec = projection.map(modelView.map(worldVec));

	if (clipVec.w() == 0.0f)
		return QPointF(0, 0);

	const float ndcX = clipVec.x() / clipVec.w();
	const float ndcY = clipVec.y() / clipVec.w();

	const float screenX = (ndcX + 1.0f) * 0.5f * viewport.width();
	const float screenY = (1.0f - (ndcY + 1.0f) * 0.5f) * viewport.height();

	return QPointF(screenX, screenY);
}

/**
 * @brief Unprojects screen pixel coordinates to a world-space point
 * @param screen Screen-space point (pixel coordinates)
 * @return World-space Triple
 * @details Uses the inverse of the CPU-side modelView and projection matrices
 *          to unproject screen coordinates. The z-component is determined
 *          by the near plane (z=0 in NDC).
 */
Triple Qwt3DRenderContext::screenToWorld(const QPointF& screen) const
{
	if (viewport.width() <= 0 || viewport.height() <= 0)
		return Triple(0, 0, 0);

	const float ndcX = 2.0f * static_cast< float >(screen.x()) / viewport.width() - 1.0f;
	const float ndcY = 1.0f - 2.0f * static_cast< float >(screen.y()) / viewport.height();

	QVector3D clipVec(ndcX, ndcY, 0.0f);

	QMatrix4x4 invMVP = (projection * modelView).inverted();
	QVector3D worldVec = invMVP.map(clipVec);

	return Triple(worldVec.x(), worldVec.y(), worldVec.z());
}

/**
 * @brief Converts a relative viewport position to world coordinates
 * @param rel Relative position in viewport coordinates [0..1]
 * @return Corresponding world coordinates
 * @details Scales the relative position by the viewport dimensions to obtain
 *          screen pixel coordinates, then unprojects to world space.
 */
Triple Qwt3DRenderContext::relativePosition(Triple rel) const
{
	if (viewport.width() <= 0 || viewport.height() <= 0)
		return Triple(0, 0, 0);

	QPointF screen(rel.x * viewport.width(), rel.y * viewport.height());
	return screenToWorld(screen);
}

/*** End of inlined file: qwt3d_render_context.cpp ***/


/*** Start of inlined file: qwt3d_surface.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif


/*** Start of inlined file: qwt3d_surface_p.h ***/
#ifndef QWT3D_SURFACE_P_H
#define QWT3D_SURFACE_P_H

#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLShaderProgram>
#include <QVector3D>
#include <QVector4D>
#include <QMatrix3x3>

#include <list>
#include <cfloat>

/**
 * @brief Vertex structure for VBO upload
 * @details Each vertex has position (3 floats), normal (3 floats), and color (4 floats).
 *          Total stride = 40 bytes, matching the shader attribute layout:
 *          location 0 = position, location 1 = normal, location 2 = color.
 */
struct SurfaceVertex
{
	QVector3D position;
	QVector3D normal;
	QVector4D color;
};

class Qwt3DSurface::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DSurface)

public:
	explicit PrivateData(Qwt3DSurface* q);
	~PrivateData();

	// Data storage
	Qwt3DGridData* m_actualDataG;
	Qwt3DCellData* m_actualDataC;

	// Normals display
	bool m_dataNormals;
	double m_normalLength;
	int m_normalQuality;

	// Resolution (index buffer stepping)
	int m_resolution;

	// Floor projection style
	FLOORSTYLE m_floorStyle;

	// Plot style and color
	PLOTSTYLE m_plotStyle;
	SHADINGSTYLE m_shading;
	Qwt3DColor* m_dataColor;
	RGBA m_meshColor;
	double m_meshLineWidth;
	int m_isolines;
	bool m_smoothDataMesh;
	double m_polygonOffset;

	// Enrichments
	std::list<Qwt3DEnrichment*> m_enrichmentList;

	// GL resources (created lazily in draw())
	bool m_vboDirty;
	bool m_shaderInitialized;
	QOpenGLBuffer m_vertexBuffer;
	QOpenGLBuffer m_indexBuffer;
	QOpenGLVertexArrayObject m_vao;
	QOpenGLShaderProgram m_shader;

	// Index counts (tri indices first, then line indices in the same EBO)
	int m_triIndexCount;
	int m_lineIndexCount;
	int m_vertexCount;

	// Cached hull
	ParallelEpiped m_hull;
};

inline Qwt3DSurface::PrivateData::PrivateData(Qwt3DSurface* q)
	: q_ptr(q)
	, m_actualDataG(nullptr)
	, m_actualDataC(nullptr)
	, m_dataNormals(false)
	, m_normalLength(0.02)
	, m_normalQuality(3)
	, m_resolution(1)
	, m_floorStyle(NOFLOOR)
	, m_plotStyle(FILLEDMESH)
	, m_shading(GOURAUD)
	, m_dataColor(nullptr)
	, m_meshColor(RGBA(0.0, 0.0, 0.0, 1.0))
	, m_meshLineWidth(1.0)
	, m_isolines(0)
	, m_smoothDataMesh(false)
	, m_polygonOffset(0.5)
	, m_vboDirty(true)
	, m_shaderInitialized(false)
	, m_triIndexCount(0)
	, m_lineIndexCount(0)
	, m_vertexCount(0)
	, m_hull(Triple(0, 0, 0), Triple(0, 0, 0))
{
	m_actualDataG = new Qwt3DGridData();
	m_actualDataC = new Qwt3DCellData();

	// QOpenGLBuffer with default target GL_ARRAY_BUFFER
	m_indexBuffer = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
}

inline Qwt3DSurface::PrivateData::~PrivateData()
{
	// Destroy GL resources (safe to call even without current context)
	m_vertexBuffer.destroy();
	m_indexBuffer.destroy();
	m_vao.destroy();

	// Clean up data
	delete m_actualDataG;
	delete m_actualDataC;

	// Clean up color functor
	if (m_dataColor) {
		m_dataColor->destroy();
	}

	// Clean up enrichments
	for (auto* e : m_enrichmentList)
		delete e;
	m_enrichmentList.clear();
}

#endif // QWT3D_SURFACE_P_H

/*** End of inlined file: qwt3d_surface_p.h ***/

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QMatrix3x3>

#include <cfloat>
#include <cmath>
#include <algorithm>

// ---------------------------------------------------------------------------
// Anonymous namespace: data loading helpers (ported from old gridplot/meshplot)
// ---------------------------------------------------------------------------

namespace
{

/// Reads Triple grid data into Qwt3DGridData and computes hull
/// data[row][column]: row is the y direction, column the x direction
void readInGridTriples(Qwt3DGridData& gdata, Triple** data,
					   unsigned int columns, unsigned int rows)
{
	gdata.setSize(columns, rows);

	ParallelEpiped range(Triple(DBL_MAX, DBL_MAX, DBL_MAX),
						 Triple(-DBL_MAX, -DBL_MAX, -DBL_MAX));

	for (unsigned j = 0; j != rows; ++j) {
		for (unsigned i = 0; i != columns; ++i) {
			gdata.vertices[j][i][0] = data[j][i].x;
			gdata.vertices[j][i][1] = data[j][i].y;
			gdata.vertices[j][i][2] = data[j][i].z;

			if (data[j][i].x > range.maxVertex.x)
				range.maxVertex.x = data[j][i].x;
			if (data[j][i].y > range.maxVertex.y)
				range.maxVertex.y = data[j][i].y;
			if (data[j][i].z > range.maxVertex.z)
				range.maxVertex.z = data[j][i].z;
			if (data[j][i].x < range.minVertex.x)
				range.minVertex.x = data[j][i].x;
			if (data[j][i].y < range.minVertex.y)
				range.minVertex.y = data[j][i].y;
			if (data[j][i].z < range.minVertex.z)
				range.minVertex.z = data[j][i].z;
		}
	}
	gdata.setHull(range);
}

/// Reads z-value matrix into Qwt3DGridData with explicit x/y domain
/// data[row][column]: row is the y direction, column the x direction
void readInGridZ(Qwt3DGridData& gdata, double** data,
				 unsigned int columns, unsigned int rows,
				 double minx, double maxx, double miny, double maxy)
{
	gdata.setPeriodic(false, false);
	gdata.setSize(columns, rows);

	double dx = (maxx - minx) / (gdata.columns() - 1);
	double dy = (maxy - miny) / (gdata.rows() - 1);

	double tmin = DBL_MAX;
	double tmax = -DBL_MAX;

	for (unsigned j = 0; j != rows; ++j) {
		for (unsigned i = 0; i != columns; ++i) {
			gdata.vertices[j][i][0] = minx + i * dx;
			gdata.vertices[j][i][1] = miny + j * dy;
			gdata.vertices[j][i][2] = data[j][i];

			if (data[j][i] > tmax)
				tmax = data[j][i];
			if (data[j][i] < tmin)
				tmin = data[j][i];
		}
	}

	ParallelEpiped hull(Triple(gdata.vertices[0][0][0],
							   gdata.vertices[0][0][1], tmin),
						Triple(gdata.vertices[gdata.rows() - 1][gdata.columns() - 1][0],
							   gdata.vertices[gdata.rows() - 1][gdata.columns() - 1][1],
							   tmax));
	gdata.setHull(hull);
}

/// Calculates per-vertex normals for grid data using 4-neighbor cross products
void calcNormalsGrid(Qwt3DGridData& gdata)
{
	unsigned int rows = gdata.rows();
	unsigned int columns = gdata.columns();

	Triple u, v, n;

	// j indexes the row (y direction), i the column (x direction)
	for (unsigned j = 0; j != rows; ++j) {
		for (unsigned i = 0; i != columns; ++i) {
			n = Triple(0, 0, 0);

			if (i < columns - 1 && j < rows - 1) {
				u = Triple(gdata.vertices[j][i + 1][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j][i + 1][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j][i + 1][2] - gdata.vertices[j][i][2]);
				v = Triple(gdata.vertices[j + 1][i][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j + 1][i][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j + 1][i][2] - gdata.vertices[j][i][2]);
				n += normalizedcross(u, v);
			}

			if (i > 0 && j < rows - 1) {
				u = Triple(gdata.vertices[j + 1][i][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j + 1][i][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j + 1][i][2] - gdata.vertices[j][i][2]);
				v = Triple(gdata.vertices[j][i - 1][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j][i - 1][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j][i - 1][2] - gdata.vertices[j][i][2]);
				n += normalizedcross(u, v);
			}

			if (i > 0 && j > 0) {
				u = Triple(gdata.vertices[j][i - 1][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j][i - 1][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j][i - 1][2] - gdata.vertices[j][i][2]);
				v = Triple(gdata.vertices[j - 1][i][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j - 1][i][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j - 1][i][2] - gdata.vertices[j][i][2]);
				n += normalizedcross(u, v);
			}

			if (i < columns - 1 && j > 0) {
				u = Triple(gdata.vertices[j - 1][i][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j - 1][i][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j - 1][i][2] - gdata.vertices[j][i][2]);
				v = Triple(gdata.vertices[j][i + 1][0] - gdata.vertices[j][i][0],
						   gdata.vertices[j][i + 1][1] - gdata.vertices[j][i][1],
						   gdata.vertices[j][i + 1][2] - gdata.vertices[j][i][2]);
				n += normalizedcross(u, v);
			}
			n.normalize();

			gdata.normals[j][i][0] = n.x;
			gdata.normals[j][i][1] = n.y;
			gdata.normals[j][i][2] = n.z;
		}
	}
}

/// Sews (averages) normals at periodic boundaries
void sewPeriodicGrid(Qwt3DGridData& gdata)
{
	Triple n;

	unsigned int columns = gdata.columns();
	unsigned int rows = gdata.rows();

	if (gdata.uperiodic()) {
		for (unsigned i = 0; i != columns; ++i) {
			n = Triple(gdata.normals[0][i][0] + gdata.normals[rows - 1][i][0],
					   gdata.normals[0][i][1] + gdata.normals[rows - 1][i][1],
					   gdata.normals[0][i][2] + gdata.normals[rows - 1][i][2]);
			n.normalize();
			gdata.normals[0][i][0] = gdata.normals[rows - 1][i][0] = n.x;
			gdata.normals[0][i][1] = gdata.normals[rows - 1][i][1] = n.y;
			gdata.normals[0][i][2] = gdata.normals[rows - 1][i][2] = n.z;
		}
	}
	if (gdata.vperiodic()) {
		for (unsigned j = 0; j != rows; ++j) {
			n = Triple(gdata.normals[j][0][0] + gdata.normals[j][columns - 1][0],
					   gdata.normals[j][0][1] + gdata.normals[j][columns - 1][1],
					   gdata.normals[j][0][2] + gdata.normals[j][columns - 1][2]);
			n.normalize();
			gdata.normals[j][0][0] = gdata.normals[j][columns - 1][0] = n.x;
			gdata.normals[j][0][1] = gdata.normals[j][columns - 1][1] = n.y;
			gdata.normals[j][0][2] = gdata.normals[j][columns - 1][2] = n.z;
		}
	}
}

/// Calculates per-vertex normals for cell data
void calcNormalsCell(Qwt3DCellData& cdata)
{
	cdata.normals = TripleField(cdata.nodes.size());

	Triple n, u, v;
	for (unsigned i = 0; i < cdata.cells.size(); ++i) {
		if (cdata.cells[i].size() < 3)
			n = Triple(0, 0, 0);
		else {
			for (size_t j = 0; j < cdata.cells[i].size(); ++j) {
				size_t jj = (j + 1) % cdata.cells[i].size();
				size_t pjj = (j) ? j - 1 : cdata.cells[i].size() - 1;
				u = cdata.nodes[cdata.cells[i][jj]] - cdata.nodes[cdata.cells[i][j]];
				v = cdata.nodes[cdata.cells[i][pjj]] - cdata.nodes[cdata.cells[i][j]];
				n = normalizedcross(u, v);
				cdata.normals[cdata.cells[i][j]] += n;
			}
		}
	}
	for (unsigned i = 0; i != cdata.normals.size(); ++i) {
		cdata.normals[i].normalize();
	}

	// Compute hull
	ParallelEpiped hull(Triple(DBL_MAX, DBL_MAX, DBL_MAX),
						Triple(-DBL_MAX, -DBL_MAX, -DBL_MAX));
	for (unsigned i = 0; i != cdata.nodes.size(); ++i) {
		if (cdata.nodes[i].x < hull.minVertex.x)
			hull.minVertex.x = cdata.nodes[i].x;
		if (cdata.nodes[i].y < hull.minVertex.y)
			hull.minVertex.y = cdata.nodes[i].y;
		if (cdata.nodes[i].z < hull.minVertex.z)
			hull.minVertex.z = cdata.nodes[i].z;
		if (cdata.nodes[i].x > hull.maxVertex.x)
			hull.maxVertex.x = cdata.nodes[i].x;
		if (cdata.nodes[i].y > hull.maxVertex.y)
			hull.maxVertex.y = cdata.nodes[i].y;
		if (cdata.nodes[i].z > hull.maxVertex.z)
			hull.maxVertex.z = cdata.nodes[i].z;
	}
	cdata.setHull(hull);
}

} // anonymous namespace

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

/**
 * @brief Constructs an empty Qwt3DSurface item
 * @details Initializes data storage (empty grid and cell data) and GL resource
 *          placeholders. VBO/VAO/shader are created lazily in draw().
 */
Qwt3DSurface::Qwt3DSurface()
	: Qwt3DPlotItem()
	, QWT_PIMPL_CONSTRUCT
{
}

/**
 * @brief Destructor
 * @details GL resources (VBO, EBO, VAO) are cleaned up in PrivateData destructor.
 *          Data pointers and color functor are also deleted there.
 */
Qwt3DSurface::~Qwt3DSurface() = default;

// ---------------------------------------------------------------------------
// Data loading
// ---------------------------------------------------------------------------

/**
 * @brief Load grid data from Triple array
 * @param data 2D array of Triple values [row][column] (row = y direction, column = x direction)
 * @param columns Number of columns in the grid (x direction)
 * @param rows Number of rows in the grid (y direction)
 * @param uperiodic Whether the u-direction is periodic
 * @param vperiodic Whether the v-direction is periodic
 * @details Reads vertex positions, computes normals, and marks the VBO for rebuild.
 */
void Qwt3DSurface::loadFromData(Triple** data, unsigned int columns, unsigned int rows,
								bool uperiodic, bool vperiodic)
{
	QWT_D(d);

	d->m_actualDataC->clear();
	readInGridTriples(*d->m_actualDataG, data, columns, rows);
	calcNormalsGrid(*d->m_actualDataG);
	d->m_actualDataG->setPeriodic(uperiodic, vperiodic);
	sewPeriodicGrid(*d->m_actualDataG);

	d->m_vboDirty = true;
	itemChanged();
}

/**
 * @brief Load grid data from z-value matrix
 * @param data 2D array of z-values [row][column] (row = y direction, column = x direction)
 * @param columns Number of columns in the grid (x direction)
 * @param rows Number of rows in the grid (y direction)
 * @param minx Minimum x coordinate
 * @param maxx Maximum x coordinate
 * @param miny Minimum y coordinate
 * @param maxy Maximum y coordinate
 * @details Generates x/y coordinates from the domain, reads z-values,
 *          computes normals, and marks the VBO for rebuild.
 */
void Qwt3DSurface::loadFromData(double** data, unsigned int columns, unsigned int rows,
								double minx, double maxx, double miny, double maxy)
{
	QWT_D(d);

	d->m_actualDataC->clear();
	d->m_actualDataG->setPeriodic(false, false);
	d->m_actualDataG->setSize(columns, rows);
	readInGridZ(*d->m_actualDataG, data, columns, rows, minx, maxx, miny, maxy);
	calcNormalsGrid(*d->m_actualDataG);

	d->m_vboDirty = true;
	itemChanged();
}

/**
 * @brief Load grid data from a Qwt3DFunctionData result
 * @param data Result of Qwt3DFunction::create() containing z-values and domain
 * @details Converts the vector-based data to the internal grid format and
 *          delegates to the pointer-based overload. Memory-safe: the vector
 *          data is read-only; a temporary pointer array is created for the
 *          legacy API.
 */
void Qwt3DSurface::loadFromData(const Qwt3DFunctionData& data)
{
	if (data.columns == 0 || data.rows == 0)
		return;

	// Build a temporary pointer array from the vector-of-vectors (z[row][column])
	std::vector<double*> ptrs(data.rows);
	for (unsigned int j = 0; j < data.rows; ++j)
		ptrs[j] = const_cast<double*>(data.z[j].data());

	loadFromData(ptrs.data(), data.columns, data.rows,
				 data.minx, data.maxx, data.miny, data.maxy);
}

/**
 * @brief Load grid data from a Qwt3DParametricData result
 * @param data Result of Qwt3DParametricSurface::create() containing xyz triples
 * @details Converts the vector-based data to the internal grid format and
 *          delegates to the pointer-based overload. Memory-safe: the vector
 *          data is read-only; a temporary pointer array is created for the
 *          legacy API.
 */
void Qwt3DSurface::loadFromData(const Qwt3DParametricData& data)
{
	if (data.columns == 0 || data.rows == 0)
		return;

	// Build a temporary pointer array from the vector-of-vectors (vertices[row][column])
	std::vector<Triple*> ptrs(data.rows);
	for (unsigned int j = 0; j < data.rows; ++j)
		ptrs[j] = const_cast<Triple*>(data.vertices[j].data());

	loadFromData(ptrs.data(), data.columns, data.rows,
				 data.uperiodic, data.vperiodic);
}

/**
 * @brief Load cell (polygon) data from node coordinates and cell indices
 * @param nodes Vector of 3D node coordinates
 * @param poly Vector of cells (each cell is a vector of node indices)
 * @details Stores node positions and cell topology, computes per-vertex normals
 *          and bounding hull, and marks the VBO for rebuild.
 */
void Qwt3DSurface::loadFromData(TripleField const& nodes, CellField const& poly)
{
	QWT_D(d);

	d->m_actualDataG->clear();
	d->m_actualDataC->nodes = nodes;
	d->m_actualDataC->cells = poly;
	calcNormalsCell(*d->m_actualDataC);

	d->m_vboDirty = true;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Resolution, floor style, normals
// ---------------------------------------------------------------------------

/**
 * @brief Returns the current data resolution
 * @return Resolution value (1 = full data, higher = coarser)
 */
int Qwt3DSurface::resolution() const
{
	QWT_DC(d);
	return d->m_resolution;
}

/**
 * @brief Sets the data resolution
 * @param res Resolution value (1 = full data, higher = coarser)
 * @details Resolution controls the index buffer stepping: higher values skip
 *          vertices, reducing the rendered detail. Note that the decimation is
 *          applied while rebuilding the geometry: the vertex array does not
 *          depend on the resolution, but the VBO/EBO are re-uploaded on the
 *          next draw (40-80 ms for a 1024x1024 grid, see
 *          docs/zh/tech-report/3d-surface-pipeline.md) - it is a setting for
 *          static views, not a per-frame LOD switch. A value of 1 renders all
 *          data.
 */
void Qwt3DSurface::setResolution(int res)
{
	QWT_D(d);
	if (res < 1 || d->m_resolution == res)
		return;

	d->m_resolution = res;
	d->m_vboDirty = true;
	itemChanged();
}

/**
 * @brief Returns the floor projection style
 */
FLOORSTYLE Qwt3DSurface::floorStyle() const
{
	QWT_DC(d);
	return d->m_floorStyle;
}

/**
 * @brief Sets the floor projection style
 * @param style Floor projection style
 * @details TODO: Floor projection rendering will be implemented as a
 *          separate Qwt3DFloorProjection item in a future plan.
 */
void Qwt3DSurface::setFloorStyle(FLOORSTYLE style)
{
	QWT_D(d);
	d->m_floorStyle = style;
	itemChanged();
}

/**
 * @brief Returns true if normal vectors are drawn
 */
bool Qwt3DSurface::normals() const
{
	QWT_DC(d);
	return d->m_dataNormals;
}

/**
 * @brief Show or hide normal vectors at each vertex
 */
void Qwt3DSurface::showNormals(bool b)
{
	QWT_D(d);
	d->m_dataNormals = b;
	itemChanged();
}

/**
 * @brief Returns the relative length of drawn normals (0..1)
 */
double Qwt3DSurface::normalLength() const
{
	QWT_DC(d);
	return d->m_normalLength;
}

/**
 * @brief Sets the relative length of drawn normals
 * @param val Relative length (0..1, relative to hull diagonal)
 */
void Qwt3DSurface::setNormalLength(double val)
{
	QWT_D(d);
	if (val < 0 || val > 1)
		return;
	d->m_normalLength = val;
	itemChanged();
}

/**
 * @brief Returns the quality of normal arrow rendering
 */
int Qwt3DSurface::normalQuality() const
{
	QWT_DC(d);
	return d->m_normalQuality;
}

/**
 * @brief Sets the quality of normal arrow rendering
 * @param val Quality value (minimum 3)
 */
void Qwt3DSurface::setNormalQuality(int val)
{
	QWT_D(d);
	if (val < 3)
		return;
	d->m_normalQuality = val;
	itemChanged();
}

/**
 * @brief Returns the number of mesh cells in the original data
 * @return For grid data: (columns, rows). For cell data: (cells, 0).
 */
std::pair<int, int> Qwt3DSurface::facets() const
{
	QWT_DC(d);
	if (d->m_actualDataG && !d->m_actualDataG->empty())
		return std::pair<int, int>(d->m_actualDataG->columns(),
								   d->m_actualDataG->rows());
	if (d->m_actualDataC && !d->m_actualDataC->empty())
		return std::pair<int, int>(
			static_cast<int>(d->m_actualDataC->cells.size()), 0);
	return std::pair<int, int>(0, 0);
}

/**
 * @brief Recalculates surface normals from current data
 * @details For grid data, recalculates normals using 4-neighbor cross products.
 *          For cell data, recalculates normals from cell topology.
 *          Marks the VBO for rebuild.
 */
void Qwt3DSurface::updateNormals()
{
	QWT_D(d);
	if (d->m_actualDataG && !d->m_actualDataG->empty()) {
		calcNormalsGrid(*d->m_actualDataG);
		if (d->m_actualDataG->uperiodic() || d->m_actualDataG->vperiodic())
			sewPeriodicGrid(*d->m_actualDataG);
	} else if (d->m_actualDataC && !d->m_actualDataC->empty()) {
		calcNormalsCell(*d->m_actualDataC);
	}
	d->m_vboDirty = true;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Style and color
// ---------------------------------------------------------------------------

/**
 * @brief Returns the current plotting style
 */
PLOTSTYLE Qwt3DSurface::plotStyle() const
{
	QWT_DC(d);
	return d->m_plotStyle;
}

/**
 * @brief Sets the plotting style
 * @param style One of NOPLOT, WIREFRAME, HIDDENLINE, FILLED, FILLEDMESH, QWT3D_POINTS
 */
void Qwt3DSurface::setPlotStyle(PLOTSTYLE style)
{
	QWT_D(d);
	d->m_plotStyle = style;
	itemChanged();
}

/**
 * @brief Sets the data color functor
 * @param color Pointer to a Qwt3DColor subclass (item takes ownership)
 * @details The color functor is called per-vertex during VBO build to compute
 *          vertex colors. If nullptr, a default Qwt3DStandardColor is created
 *          lazily when the item is attached to a plot.
 */
void Qwt3DSurface::setDataColor(Qwt3DColor* color)
{
	QWT_D(d);
	if (d->m_dataColor)
		d->m_dataColor->destroy();
	d->m_dataColor = color;
	d->m_vboDirty = true;
	itemChanged();
}

/**
 * @brief Returns the data color functor
 */
const Qwt3DColor* Qwt3DSurface::dataColor() const
{
	QWT_DC(d);
	return d->m_dataColor;
}

/**
 * @brief Marks per-vertex colors as stale
 * @details Per-vertex colors are baked into the VBO during buildVBO(). Mutating
 *          the color functor in place (e.g. setColorMap, setAlpha) does not
 *          automatically trigger a rebuild. Call this method afterwards so that
 *          draw() re-runs the color functor and re-uploads the vertex buffer.
 */
void Qwt3DSurface::invalidateColors()
{
	QWT_D(d);
	d->m_vboDirty = true;
	itemChanged();
}

/**
 * @brief Pushes the plot's union z-range into the color functor
 * @details Reads Qwt3DPlot::hull() (the union of all attached items' hulls) and
 *          feeds its z-range to the color functor via setActiveRange(). This is
 *          plain data input — it does not trigger a rebuild; callers are expected
 *          to have m_vboDirty set (buildVBO) or to call invalidateColors() as
 *          needed. No-op if no color functor is set or no plot is attached.
 */
void Qwt3DSurface::pushColorRange() const
{
	QWT_DC(d);
	if (!d->m_dataColor || !plot())
		return;
	const ParallelEpiped h = plot()->hull();
	d->m_dataColor->setActiveRange(h.minVertex.z, h.maxVertex.z);
}

void Qwt3DSurface::populateLegendColors(ColorVector& colors) const
{
	QWT_DC(d);
	if (d->m_dataColor) {
		pushColorRange();
		d->m_dataColor->createVector(colors);
	}
}

/**
 * @brief Returns the mesh line color
 */
RGBA Qwt3DSurface::meshColor() const
{
	QWT_DC(d);
	return d->m_meshColor;
}

/**
 * @brief Sets the mesh line color
 */
void Qwt3DSurface::setMeshColor(RGBA color)
{
	QWT_D(d);
	d->m_meshColor = color;
	itemChanged();
}

/**
 * @brief Returns the mesh line width
 */
double Qwt3DSurface::meshLineWidth() const
{
	QWT_DC(d);
	return d->m_meshLineWidth;
}

/**
 * @brief Sets the mesh line width
 */
void Qwt3DSurface::setMeshLineWidth(double width)
{
	QWT_D(d);
	d->m_meshLineWidth = width;
	itemChanged();
}

/**
 * @brief Returns the number of isolines
 */
int Qwt3DSurface::isolines() const
{
	QWT_DC(d);
	return d->m_isolines;
}

/**
 * @brief Sets the number of isolines
 */
void Qwt3DSurface::setIsolines(int n)
{
	QWT_D(d);
	d->m_isolines = n;
	itemChanged();
}

/**
 * @brief Returns true if smooth mesh lines are enabled
 */
bool Qwt3DSurface::smoothMesh() const
{
	QWT_DC(d);
	return d->m_smoothDataMesh;
}

/**
 * @brief Enables or disables smooth mesh lines
 */
void Qwt3DSurface::setSmoothMesh(bool smooth)
{
	QWT_D(d);
	d->m_smoothDataMesh = smooth;
	itemChanged();
}

/**
 * @brief Returns the polygon offset for filled rendering
 */
double Qwt3DSurface::polygonOffset() const
{
	QWT_DC(d);
	return d->m_polygonOffset;
}

/**
 * @brief Sets the polygon offset for filled rendering
 */
void Qwt3DSurface::setPolygonOffset(double offset)
{
	QWT_D(d);
	d->m_polygonOffset = offset;
	itemChanged();
}

/**
 * @brief Returns the shading style
 */
SHADINGSTYLE Qwt3DSurface::shading() const
{
	QWT_DC(d);
	return d->m_shading;
}

/**
 * @brief Sets the shading style
 * @param style One of GOURAUD, FLAT, or SMOOTH
 * @details The shading style controls per-fragment lighting interpolation.
 *          Currently stored for shader uniform use; full implementation
 *          requires shader-level branching.
 */
void Qwt3DSurface::setShading(SHADINGSTYLE style)
{
	QWT_D(d);
	d->m_shading = style;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Enrichments
// ---------------------------------------------------------------------------

/**
 * @brief Adds an enrichment to the surface
 * @param enrichment The enrichment to add (will be cloned)
 * @return Pointer to the cloned enrichment, or nullptr if type is not VERTEXENRICHMENT
 * @details The enrichment is cloned and assigned to the current plot.
 *          TODO: Enrichment rendering with VBO will be implemented in a future plan.
 */
Qwt3DEnrichment* Qwt3DSurface::addEnrichment(Qwt3DEnrichment const& enrichment)
{
	QWT_D(d);
	if (enrichment.type() != Qwt3DEnrichment::VERTEXENRICHMENT)
		return nullptr;

	Qwt3DEnrichment* en = enrichment.clone();
	d->m_enrichmentList.push_back(en);
	return en;
}

/**
 * @brief Removes an enrichment from the surface
 * @param enrichment Pointer to the enrichment to remove
 * @return true if the enrichment was found and removed
 */
bool Qwt3DSurface::degrade(Qwt3DEnrichment* enrichment)
{
	QWT_D(d);
	auto it = std::find(d->m_enrichmentList.begin(), d->m_enrichmentList.end(),
						enrichment);
	if (it != d->m_enrichmentList.end()) {
		delete *it;
		d->m_enrichmentList.erase(it);
		return true;
	}
	return false;
}

// ---------------------------------------------------------------------------
// Protected data access
// ---------------------------------------------------------------------------

/**
 * @brief Returns the grid data pointer
 * @return Pointer to Qwt3DGridData, or nullptr if current data is cell-based
 */
Qwt3DGridData* Qwt3DSurface::gridData() const
{
	QWT_DC(d);
	return d->m_actualDataG;
}

/**
 * @brief Returns the cell data pointer
 * @return Pointer to Qwt3DCellData, or nullptr if current data is grid-based
 */
Qwt3DCellData* Qwt3DSurface::cellData() const
{
	QWT_DC(d);
	return d->m_actualDataC;
}

/**
 * @brief Returns true if the current data is grid-based
 */
bool Qwt3DSurface::isGridData() const
{
	QWT_DC(d);
	return d->m_actualDataG && !d->m_actualDataG->empty();
}

// ---------------------------------------------------------------------------
// Qwt3DPlotItem interface
// ---------------------------------------------------------------------------

/**
 * @brief Returns the bounding hull of the surface in 3D space
 * @return ParallelEpiped bounding the surface data, or a degenerate box if no data
 */
ParallelEpiped Qwt3DSurface::hull() const
{
	QWT_DC(d);
	if (d->m_actualDataG && !d->m_actualDataG->empty())
		return d->m_actualDataG->hull();
	if (d->m_actualDataC && !d->m_actualDataC->empty())
		return d->m_actualDataC->hull();
	return ParallelEpiped(Triple(0, 0, 0), Triple(0, 0, 0));
}

// ---------------------------------------------------------------------------
// GL rendering
// ---------------------------------------------------------------------------

/**
 * @brief Builds the VBO, EBO, and VAO from current data
 * @details Called lazily from draw() when m_vboDirty is set. This method:
 *          1. Gathers vertices (position + normal + color) into a flat array
 *          2. Generates triangle indices for filled rendering
 *          3. Generates line indices for wireframe/mesh rendering
 *          4. Creates and uploads VBO with vertex data
 *          5. Creates and uploads EBO with combined tri+line indices
 *          6. Configures VAO vertex attribute pointers
 *
 * For grid data: vertex index = row * columns + column (row-major, row = y)
 * For cell data: vertex index = node index in TripleField
 *
 * Resolution > 1 skips vertices in index generation (VBO stays full).
 */
bool Qwt3DSurface::buildGeometry(QVector< SurfaceVertex >& vertices,
								QVector< unsigned int >& triIndices,
								QVector< unsigned int >& lineIndices)
{
	QWT_D(d);

	// Ensure we have a data color functor
	if (!d->m_dataColor) {
		if (plot()) {
			d->m_dataColor = new Qwt3DStandardColor();
		} else {
			// No plot attached yet — cannot create default color
			return false;
		}
	}

	// Push the plot's union z-range into the color functor before querying it
	pushColorRange();

	if (d->m_actualDataG && !d->m_actualDataG->empty()) {
		// --- Grid data ---
		int cols = d->m_actualDataG->columns();
		int rows = d->m_actualDataG->rows();
		int step = d->m_resolution;

		// Build vertex array (row-major: one block of columns per row)
		for (int j = 0; j < rows; ++j) {
			for (int i = 0; i < cols; ++i) {
				SurfaceVertex v;
				v.position = QVector3D(
					static_cast<float>(d->m_actualDataG->vertices[j][i][0]),
					static_cast<float>(d->m_actualDataG->vertices[j][i][1]),
					static_cast<float>(d->m_actualDataG->vertices[j][i][2]));
				v.normal = QVector3D(
					static_cast<float>(d->m_actualDataG->normals[j][i][0]),
					static_cast<float>(d->m_actualDataG->normals[j][i][1]),
					static_cast<float>(d->m_actualDataG->normals[j][i][2]));
				RGBA col = (*d->m_dataColor)(
					d->m_actualDataG->vertices[j][i][0],
					d->m_actualDataG->vertices[j][i][1],
					d->m_actualDataG->vertices[j][i][2]);
				v.color = QVector4D(static_cast<float>(col.r),
									static_cast<float>(col.g),
									static_cast<float>(col.b),
									static_cast<float>(col.a));
				vertices.append(v);
			}
		}

		// Build triangle indices: each quad -> 2 triangles
		for (int j = 0; j < rows - step; j += step) {
			for (int i = 0; i < cols - step; i += step) {
				unsigned int v0 = static_cast<unsigned int>(j * cols + i);
				unsigned int v1 = static_cast<unsigned int>(j * cols + (i + step));
				unsigned int v2 = static_cast<unsigned int>((j + step) * cols + i);
				unsigned int v3 = static_cast<unsigned int>((j + step) * cols + (i + step));

				// Triangle 1: v0, v1, v2
				triIndices.append(v0);
				triIndices.append(v1);
				triIndices.append(v2);
				// Triangle 2: v1, v3, v2
				triIndices.append(v1);
				triIndices.append(v3);
				triIndices.append(v2);
			}
		}

		// Build line indices: horizontal and vertical edges
		for (int j = 0; j < rows - step; j += step) {
			for (int i = 0; i < cols - step; i += step) {
				unsigned int v0 = static_cast<unsigned int>(j * cols + i);
				unsigned int v1 = static_cast<unsigned int>(j * cols + (i + step));
				unsigned int v2 = static_cast<unsigned int>((j + step) * cols + i);

				// Horizontal edge (along y, next row): v0 -> v2
				lineIndices.append(v0);
				lineIndices.append(v2);
				// Vertical edge (along x, next column): v0 -> v1
				lineIndices.append(v0);
				lineIndices.append(v1);
			}
		}
		// Right boundary (last column)
		for (int j = 0; j < rows - step; j += step) {
			unsigned int v0 = static_cast<unsigned int>(j * cols + (cols - 1));
			unsigned int v1 = static_cast<unsigned int>((j + step) * cols + (cols - 1));
			lineIndices.append(v0);
			lineIndices.append(v1);
		}
		// Top boundary (last row)
		for (int i = 0; i < cols - step; i += step) {
			unsigned int v0 = static_cast<unsigned int>((rows - 1) * cols + i);
			unsigned int v1 = static_cast<unsigned int>((rows - 1) * cols + (i + step));
			lineIndices.append(v0);
			lineIndices.append(v1);
		}

	} else if (d->m_actualDataC && !d->m_actualDataC->empty()) {
		// --- Cell data ---
		int nodeCount = static_cast<int>(d->m_actualDataC->nodes.size());

		// Build vertex array
		for (int i = 0; i < nodeCount; ++i) {
			SurfaceVertex v;
			v.position = QVector3D(
				static_cast<float>(d->m_actualDataC->nodes[i].x),
				static_cast<float>(d->m_actualDataC->nodes[i].y),
				static_cast<float>(d->m_actualDataC->nodes[i].z));
			v.normal = QVector3D(
				static_cast<float>(d->m_actualDataC->normals[i].x),
				static_cast<float>(d->m_actualDataC->normals[i].y),
				static_cast<float>(d->m_actualDataC->normals[i].z));
			RGBA col = (*d->m_dataColor)(
				d->m_actualDataC->nodes[i].x,
				d->m_actualDataC->nodes[i].y,
				d->m_actualDataC->nodes[i].z);
			v.color = QVector4D(static_cast<float>(col.r),
								static_cast<float>(col.g),
								static_cast<float>(col.b),
								static_cast<float>(col.a));
			vertices.append(v);
		}

		// Build triangle indices: fan decomposition per cell
		for (unsigned i = 0; i < d->m_actualDataC->cells.size(); ++i) {
			const Cell& cell = d->m_actualDataC->cells[i];
			if (cell.size() < 3)
				continue;
			for (size_t j = 1; j < cell.size() - 1; ++j) {
				triIndices.append(cell[0]);
				triIndices.append(cell[j]);
				triIndices.append(cell[j + 1]);
			}
		}

		// Build line indices: line loop per cell
		for (unsigned i = 0; i < d->m_actualDataC->cells.size(); ++i) {
			const Cell& cell = d->m_actualDataC->cells[i];
			for (size_t j = 0; j < cell.size(); ++j) {
				lineIndices.append(cell[j]);
				lineIndices.append(cell[(j + 1) % cell.size()]);
			}
		}
	}

	return !vertices.isEmpty();
}

/**
 * @brief Uploads the CPU side geometry into the VBO/EBO and configures the VAO
 * @details See buildGeometry() for the arrays; this is the GL part of the
 *          former buildVBO().
 */
void Qwt3DSurface::buildVBO()
{
	QWT_D(d);

	QVector<SurfaceVertex> vertices;
	QVector<unsigned int> triIndices;
	QVector<unsigned int> lineIndices;

	if (!buildGeometry(vertices, triIndices, lineIndices))
		return;

	d->m_vertexCount = vertices.size();
	d->m_triIndexCount = triIndices.size();
	d->m_lineIndexCount = lineIndices.size();

	// Get OpenGL functions
	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	// Create/bind VAO
	if (!d->m_vao.isCreated())
		d->m_vao.create();
	d->m_vao.bind();

	// Create/bind VBO and upload vertices
	if (!d->m_vertexBuffer.isCreated())
		d->m_vertexBuffer.create();
	d->m_vertexBuffer.bind();
	d->m_vertexBuffer.allocate(vertices.constData(),
							   vertices.size() * sizeof(SurfaceVertex));

	// Configure vertex attributes (layout locations match shader)
	const int stride = sizeof(SurfaceVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));
	f->glEnableVertexAttribArray(2);
	f->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(2 * sizeof(QVector3D)));

	// Create/bind EBO and upload combined indices (tri + line)
	if (!d->m_indexBuffer.isCreated())
		d->m_indexBuffer.create();
	d->m_indexBuffer.bind();

	int totalIndexCount = triIndices.size() + lineIndices.size();
	d->m_indexBuffer.allocate(totalIndexCount * sizeof(unsigned int));
	if (!triIndices.isEmpty())
		d->m_indexBuffer.write(0, triIndices.constData(),
							   triIndices.size() * sizeof(unsigned int));
	if (!lineIndices.isEmpty()) {
		d->m_indexBuffer.write(triIndices.size() * sizeof(unsigned int),
							   lineIndices.constData(),
							   lineIndices.size() * sizeof(unsigned int));
	}

	// Release VAO (saves VBO + EBO bindings)
	d->m_vao.release();
}

/**
 * @brief Emits the surface geometry for the gl2ps vector capture
 * @details Called from draw() while the GL render mode is GL_FEEDBACK.
 *          The shader based path is not usable there: the feedback buffer
 *          records the fixed-function current color, which no shader of this
 *          module writes, so a replayed surface ended up with alpha 0 and was
 *          invisible in every vector export. This function feeds the same
 *          geometry (positions from the grid/cell data, colors from
 *          buildGeometry()) explicitly through the fixed-function pipeline.
 *
 *          The plot style handling mirrors draw(): triangles with the baked
 *          per vertex colors, mesh lines / wireframes with the mesh color,
 *          HIDDENLINE with the background colored fill and POINTS without
 *          indices.
 */
void Qwt3DSurface::drawForVectorExport()
{
	QWT_D(d);

	QVector< SurfaceVertex > vertices;
	QVector< unsigned int > triIndices;
	QVector< unsigned int > lineIndices;
	if (!buildGeometry(vertices, triIndices, lineIndices))
		return;

	// interleaved layout of the export helper: x y z r g b a
	QVector< float > buffer;
	buffer.reserve(7 * vertices.size());
	for (const SurfaceVertex& v : vertices) {
		buffer << v.position.x() << v.position.y() << v.position.z()
			   << v.color.x() << v.color.y() << v.color.z() << v.color.w();
	}

	const int vertexCount = vertices.size();
	const QMatrix4x4 mv = plot()->modelViewMatrix();
	const QMatrix4x4 proj = plot()->projectionMatrix();

	const float meshColor[ 4 ] = { static_cast< float >(d->m_meshColor.r),
								   static_cast< float >(d->m_meshColor.g),
								   static_cast< float >(d->m_meshColor.b),
								   static_cast< float >(d->m_meshColor.a) };

	const RGBA background = plot()->backgroundRGBAColor();
	const float backgroundColor[ 4 ] = { static_cast< float >(background.r),
										 static_cast< float >(background.g),
										 static_cast< float >(background.b),
										 static_cast< float >(background.a) };

	// ("emit" is a Qt keyword macro, hence the name)
	auto emitPrimitive = [ & ](unsigned int mode, const QVector< unsigned int >& indices, const float* overrideColor)
	{
		qwt3dEmitVerticesForVectorExport(mode,
										 buffer.constData(), vertexCount,
										 indices.isEmpty() ? nullptr : indices.constData(), indices.size(),
										 overrideColor,
										 mv.constData(), proj.constData());
	};

	switch (d->m_plotStyle) {
	case FILLED:
		emitPrimitive(GL_TRIANGLES, triIndices, nullptr);
		break;
	case FILLEDMESH:
		emitPrimitive(GL_TRIANGLES, triIndices, nullptr);
		emitPrimitive(GL_LINES, lineIndices, meshColor);
		break;
	case WIREFRAME:
		emitPrimitive(GL_LINES, lineIndices, meshColor);
		break;
	case HIDDENLINE:
		emitPrimitive(GL_TRIANGLES, triIndices, backgroundColor);
		emitPrimitive(GL_LINES, lineIndices, meshColor);
		break;
	case QWT3D_POINTS:
		emitPrimitive(GL_POINTS, QVector< unsigned int >(), nullptr);
		break;
	default:
		break;
	}
}

/**
 * @brief Draws the surface using VBO/VAO and GLSL shaders
 * @details Called by Qwt3DPlot::paintGL() for each visible item.
 *          The GL context is guaranteed to be current.
 *
 * Rendering strategy by plot style:
 * - FILLED: glDrawElements(GL_TRIANGLES) with vertex colors
 * - FILLEDMESH: triangles + lines (two draw calls)
 * - WIREFRAME: glDrawElements(GL_LINES) with mesh color
 * - HIDDENLINE: triangles with background color + lines
 * - QWT3D_POINTS: glDrawArrays(GL_POINTS)
 *
 * While gl2ps captures the scene (GL_FEEDBACK) drawForVectorExport()
 * replaces the shader paths - the feedback buffer cannot see their colors.
 */
void Qwt3DSurface::draw()
{
	QWT_D(d);

	if (!plot() || !plot()->initializedGL())
		return;

	if (d->m_plotStyle == NOPLOT)
		return;

	if (plot()->isVectorExportActive()) {
		drawForVectorExport();
		return;
	}

	// Build VBO if dirty
	if (d->m_vboDirty) {
		buildVBO();
		d->m_vboDirty = false;
	}

	if (d->m_vertexCount == 0)
		return;

	// Initialize shader on first use
	if (!d->m_shaderInitialized) {
		d->m_shader.addShaderFromSourceFile(
			QOpenGLShader::Vertex, ":/shaders/surface.vert");
		d->m_shader.addShaderFromSourceFile(
			QOpenGLShader::Fragment, ":/shaders/surface.frag");
		if (!d->m_shader.link()) {
			return;
		}
		d->m_shaderInitialized = true;
	}

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	// Bind shader and set uniforms
	d->m_shader.bind();

	QMatrix4x4 mv = plot()->modelViewMatrix();
	QMatrix4x4 proj = plot()->projectionMatrix();
	QMatrix3x3 normalMatrix = mv.normalMatrix();

	d->m_shader.setUniformValue("uModelView", mv);
	d->m_shader.setUniformValue("uProjection", proj);
	d->m_shader.setUniformValue("uNormalMatrix", normalMatrix);

	// Lighting uniforms: the light/material parameters are the ones stored in
	// the plot (setLightComponent()/setMaterialComponent()/setShininess(),
	// applied by the theme presets); their defaults reproduce the values that
	// used to be hardcoded here.
	const bool useLighting = plot()->lightingEnabled() && plot()->isLightIlluminated(0);
	d->m_shader.setUniformValue("uUseLighting", useLighting);
	if (useLighting) {
		// the light position follows the stored rotation of light 0, applied
		// in view space (the default rotation leaves it at (0, 0, 10))
		QMatrix4x4 lightTransform;
		lightTransform.rotate(static_cast< float >(plot()->xLightRotation()), 1.0f, 0.0f, 0.0f);
		lightTransform.rotate(static_cast< float >(plot()->yLightRotation()), 0.0f, 1.0f, 0.0f);
		lightTransform.rotate(static_cast< float >(plot()->zLightRotation()), 0.0f, 0.0f, 1.0f);
		// map() replaces operator*(), which is deprecated since Qt 6.1
		const QVector3D lightPos = lightTransform.map(QVector3D(0.0f, 0.0f, 10.0f));
		d->m_shader.setUniformValue("uLightPos", lightPos);

		const RGBA lightAmbient = plot()->lightComponent(GL_AMBIENT);
		const RGBA lightDiffuse = plot()->lightComponent(GL_DIFFUSE);
		const RGBA lightSpecular = plot()->lightComponent(GL_SPECULAR);
		const RGBA materialAmbient = plot()->materialComponent(GL_AMBIENT);
		const RGBA materialDiffuse = plot()->materialComponent(GL_DIFFUSE);
		const RGBA materialSpecular = plot()->materialComponent(GL_SPECULAR);

		d->m_shader.setUniformValue("uLightAmbient", QVector3D(static_cast< float >(lightAmbient.r),
															   static_cast< float >(lightAmbient.g),
															   static_cast< float >(lightAmbient.b)));
		d->m_shader.setUniformValue("uLightDiffuse", QVector3D(static_cast< float >(lightDiffuse.r),
															   static_cast< float >(lightDiffuse.g),
															   static_cast< float >(lightDiffuse.b)));
		d->m_shader.setUniformValue("uLightSpecular", QVector3D(static_cast< float >(lightSpecular.r),
																static_cast< float >(lightSpecular.g),
																static_cast< float >(lightSpecular.b)));
		d->m_shader.setUniformValue("uMaterialAmbient", QVector3D(static_cast< float >(materialAmbient.r),
																  static_cast< float >(materialAmbient.g),
																  static_cast< float >(materialAmbient.b)));
		d->m_shader.setUniformValue("uMaterialDiffuse", QVector3D(static_cast< float >(materialDiffuse.r),
																  static_cast< float >(materialDiffuse.g),
																  static_cast< float >(materialDiffuse.b)));
		d->m_shader.setUniformValue("uMaterialSpecular", QVector3D(static_cast< float >(materialSpecular.r),
																   static_cast< float >(materialSpecular.g),
																   static_cast< float >(materialSpecular.b)));
		d->m_shader.setUniformValue("uShininess", static_cast< float >(plot()->shininess()));
	}

	// Bind VAO (binds VBO + EBO + vertex attribute config)
	d->m_vao.bind();

	// Render based on plot style
	const size_t triOffset = 0;
	const size_t lineOffset = static_cast<size_t>(d->m_triIndexCount) * sizeof(unsigned int);

	switch (d->m_plotStyle) {
	case FILLED:
		d->m_shader.setUniformValue("uUseOverrideColor", false);
		if (d->m_triIndexCount > 0)
			f->glDrawElements(GL_TRIANGLES, d->m_triIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(triOffset));
		break;

	case FILLEDMESH:
		// Pass 1: filled triangles with vertex colors
		d->m_shader.setUniformValue("uUseOverrideColor", false);
		if (d->m_triIndexCount > 0) {
			f->glEnable(GL_POLYGON_OFFSET_FILL);
			f->glPolygonOffset(static_cast<float>(d->m_polygonOffset), 1.0f);
			f->glDrawElements(GL_TRIANGLES, d->m_triIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(triOffset));
		}
		// Pass 2: mesh lines with mesh color
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(d->m_meshColor.r),
											  static_cast<float>(d->m_meshColor.g),
											  static_cast<float>(d->m_meshColor.b),
											  static_cast<float>(d->m_meshColor.a)));
		if (d->m_lineIndexCount > 0) {
			f->glDrawElements(GL_LINES, d->m_lineIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(lineOffset));
		}
		break;

	case WIREFRAME:
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(d->m_meshColor.r),
											  static_cast<float>(d->m_meshColor.g),
											  static_cast<float>(d->m_meshColor.b),
											  static_cast<float>(d->m_meshColor.a)));
		if (d->m_lineIndexCount > 0) {
			f->glDrawElements(GL_LINES, d->m_lineIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(lineOffset));
		}
		break;

	case HIDDENLINE: {
		// Pass 1: filled triangles with background color (hidden surface removal)
		RGBA bg = plot()->backgroundRGBAColor();
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(bg.r),
											  static_cast<float>(bg.g),
											  static_cast<float>(bg.b),
											  static_cast<float>(bg.a)));
		if (d->m_triIndexCount > 0) {
			f->glEnable(GL_POLYGON_OFFSET_FILL);
			f->glPolygonOffset(static_cast<float>(d->m_polygonOffset), 1.0f);
			f->glDrawElements(GL_TRIANGLES, d->m_triIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(triOffset));
		}
		// Pass 2: mesh lines
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(d->m_meshColor.r),
											  static_cast<float>(d->m_meshColor.g),
											  static_cast<float>(d->m_meshColor.b),
											  static_cast<float>(d->m_meshColor.a)));
		if (d->m_lineIndexCount > 0) {
			f->glDrawElements(GL_LINES, d->m_lineIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(lineOffset));
		}
		break;
	}

	case QWT3D_POINTS:
		d->m_shader.setUniformValue("uUseOverrideColor", false);
		f->glDrawArrays(GL_POINTS, 0, d->m_vertexCount);
		break;

	default:
		break;
	}

	d->m_vao.release();
	d->m_shader.release();

	// TODO: Enrichment rendering (normals, crosshairs, etc.) will be
	// reimplemented with VBO-based drawing in a future plan.
	// The old enrichment code used legacy GL (glBegin/glEnd) which is
	// forbidden in Core Profile.
}

/**
 * @brief 运行时类型信息
 * @return Rtti_Plot3DSurface (= 1001)
 */
int Qwt3DSurface::rtti() const
{
	return Rtti_Plot3DSurface;
}

/*** End of inlined file: qwt3d_surface.cpp ***/


/*** Start of inlined file: qwt3d_bar.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif


/*** Start of inlined file: qwt3d_bar_p.h ***/
#ifndef QWT3D_BAR_P_H
#define QWT3D_BAR_P_H

#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLShaderProgram>
#include <QVector3D>
#include <QVector4D>

#include <vector>
#include <cfloat>

/**
 * @brief Vertex structure for VBO upload
 * @details Each vertex has position (3 floats), normal (3 floats), and color (4 floats).
 *          Total stride = 40 bytes, matching the surface shader attribute layout:
 *          location 0 = position, location 1 = normal, location 2 = color.
 */
struct BarVertex
{
	QVector3D position;
	QVector3D normal;
	QVector4D color;
};

/**
 * @brief Specification of a single bar (axis-aligned cuboid)
 * @details Generated by the setSamples() entry points and consumed by buildVBO()
 *          to emit the 6-face box geometry. center marks the bar footprint center
 *          on the xy-plane; baseZ/topZ span the bar along the z-axis (baseZ <= topZ).
 */
struct Qwt3DBarSpec
{
	Triple center;
	double halfWidth;
	double halfDepth;
	double baseZ;
	double topZ;
	double height;  ///< original z value, used to recompute baseZ/topZ when baseline changes
};

class Qwt3DBar::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DBar)

public:
	explicit PrivateData(Qwt3DBar* q);
	~PrivateData();

	// Bar specifications (filled by setSamples)
	std::vector<Qwt3DBarSpec> m_bars;

	// Bar geometry
	double m_barWidth;   // <= 0 means auto (80% of spacing)
	double m_barDepth;   // <= 0 means auto
	double m_baseline;
	double m_spacingX;  ///< cached grid spacing for auto-width recompute
	double m_spacingY;  ///< cached grid spacing for auto-depth recompute

	// Plot style and color
	Qwt3DBar::BarStyle m_barStyle;
	Qwt3DColor* m_dataColor;
	RGBA m_meshColor;
	double m_meshLineWidth;
	double m_polygonOffset;

	// GL resources (created lazily in draw())
	bool m_vboDirty;
	bool m_shaderInitialized;
	QOpenGLBuffer m_vertexBuffer;
	QOpenGLBuffer m_indexBuffer;
	QOpenGLVertexArrayObject m_vao;
	QOpenGLShaderProgram m_shader;

	// Index counts (tri indices first, then line indices in the same EBO)
	int m_triIndexCount;
	int m_lineIndexCount;
	int m_vertexCount;

	// Cached hull
	ParallelEpiped m_hull;

	// 2D grid metadata (set by setSamples(double**, ...) and setSamples(const Qwt3DFunctionData&))
	bool m_isGridData = false;
	int m_gridColumns = 0;
	int m_gridRows = 0;
	double m_gridMinX = 0.0;
	double m_gridMaxX = 0.0;
	double m_gridMinY = 0.0;
	double m_gridMaxY = 0.0;
	std::vector<std::vector<double>> m_gridZ;  ///< 原始 z 矩阵的拷贝，避免依赖 m_bars 排列顺序
};

inline Qwt3DBar::PrivateData::PrivateData(Qwt3DBar* q)
	: q_ptr(q)
	, m_barWidth(0.0)
	, m_barDepth(0.0)
	, m_baseline(0.0)
	, m_spacingX(0.0)
	, m_spacingY(0.0)
	, m_barStyle(Qwt3DBar::FilledMesh)
	, m_dataColor(nullptr)
	, m_meshColor(RGBA(0.0, 0.0, 0.0, 1.0))
	, m_meshLineWidth(1.0)
	, m_polygonOffset(0.5)
	, m_vboDirty(true)
	, m_shaderInitialized(false)
	, m_triIndexCount(0)
	, m_lineIndexCount(0)
	, m_vertexCount(0)
	, m_hull(Triple(0, 0, 0), Triple(0, 0, 0))
{
	// QOpenGLBuffer with IndexBuffer target
	m_indexBuffer = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
}

inline Qwt3DBar::PrivateData::~PrivateData()
{
	// Destroy GL resources (safe to call even without current context)
	m_vertexBuffer.destroy();
	m_indexBuffer.destroy();
	m_vao.destroy();

	// Clean up color functor
	if (m_dataColor)
		m_dataColor->destroy();
}

#endif // QWT3D_BAR_P_H

/*** End of inlined file: qwt3d_bar_p.h ***/

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QMatrix3x3>

#include <cfloat>
#include <cmath>
#include <algorithm>
#include <vector>

/**
 * @brief 运行时类型信息
 * @return Rtti_Plot3DBar (= 1002)
 */
int Qwt3DBar::rtti() const
{
	return Rtti_Plot3DBar;
}

// ---------------------------------------------------------------------------
// Anonymous namespace: bar box geometry helpers
// ---------------------------------------------------------------------------

namespace
{
/// Number of faces, vertices and indices per bar
constexpr int kFacesPerBar = 6;
constexpr int kVertsPerFace = 4;
constexpr int kTrisPerFace = 6;   // 2 triangles = 6 indices
constexpr int kLinesPerFace = 8;  // 4 perimeter edges = 8 indices

/// Eight corners of an axis-aligned box, labeled by (x,y,z) bit flags
struct BoxCorners
{
	QVector3D c[8];
};

/// Builds the eight corners of a bar from its specification
BoxCorners barCorners(const Qwt3DBarSpec& s)
{
	const float hw = static_cast<float>(s.halfWidth);
	const float hd = static_cast<float>(s.halfDepth);
	const float cx = static_cast<float>(s.center.x);
	const float cy = static_cast<float>(s.center.y);
	const float z0 = static_cast<float>(s.baseZ);
	const float z1 = static_cast<float>(s.topZ);

	BoxCorners b;
	b.c[0] = QVector3D(cx - hw, cy - hd, z0); // (x0,y0,z0)
	b.c[1] = QVector3D(cx + hw, cy - hd, z0); // (x1,y0,z0)
	b.c[2] = QVector3D(cx + hw, cy + hd, z0); // (x1,y1,z0)
	b.c[3] = QVector3D(cx - hw, cy + hd, z0); // (x0,y1,z0)
	b.c[4] = QVector3D(cx - hw, cy - hd, z1); // (x0,y0,z1)
	b.c[5] = QVector3D(cx + hw, cy - hd, z1); // (x1,y0,z1)
	b.c[6] = QVector3D(cx + hw, cy + hd, z1); // (x1,y1,z1)
	b.c[7] = QVector3D(cx - hw, cy + hd, z1); // (x0,y1,z1)
	return b;
}

/// One face: four corner indices in perimeter order plus the outward normal
struct FaceDef
{
	int corners[kVertsPerFace];
	QVector3D normal;
};

/// The six box faces (perimeter order, outward normals)
const FaceDef& faceDef(int i)
{
	static const FaceDef faces[kFacesPerBar] = {
		{ { 0, 3, 2, 1 }, QVector3D(0, 0, -1) }, // bottom (-Z)
		{ { 4, 5, 6, 7 }, QVector3D(0, 0, 1) },   // top    (+Z)
		{ { 0, 4, 7, 3 }, QVector3D(-1, 0, 0) }, // -X
		{ { 1, 2, 6, 5 }, QVector3D(1, 0, 0) },  // +X
		{ { 0, 1, 5, 4 }, QVector3D(0, -1, 0) }, // -Y
		{ { 3, 7, 6, 2 }, QVector3D(0, 1, 0) }   // +Y
	};
	return faces[i];
}

/// Appends one bar (6 faces, 24 vertices) to the vertex/index vectors
void appendBar(QVector<BarVertex>& vertices,
			   QVector<unsigned int>& triIndices,
			   QVector<unsigned int>& lineIndices,
			   const Qwt3DBarSpec& s, const QVector4D& color)
{
	const BoxCorners box = barCorners(s);
	const unsigned int base = static_cast<unsigned int>(vertices.size());

	for (int f = 0; f < kFacesPerBar; ++f) {
		const FaceDef& fd = faceDef(f);
		const unsigned int fb = base + static_cast<unsigned int>(f * kVertsPerFace);

		for (int v = 0; v < kVertsPerFace; ++v) {
			BarVertex vtx;
			vtx.position = box.c[fd.corners[v]];
			vtx.normal = fd.normal;
			vtx.color = color;
			vertices.append(vtx);
		}
		// Two triangles tiling the quad: (0,1,2) + (0,2,3)
		triIndices.append(fb + 0);
		triIndices.append(fb + 1);
		triIndices.append(fb + 2);
		triIndices.append(fb + 0);
		triIndices.append(fb + 2);
		triIndices.append(fb + 3);
		// Four perimeter edges
		for (int v = 0; v < kVertsPerFace; ++v) {
			lineIndices.append(fb + static_cast<unsigned int>(v));
			lineIndices.append(fb + static_cast<unsigned int>((v + 1) % kVertsPerFace));
		}
	}
}

/// Computes the minimum positive spacing of a sorted-unique coordinate set
double minPositiveSpacing(const std::vector<double>& coords)
{
	if (coords.size() < 2)
		return 0.0;
	std::vector<double> s(coords);
	std::sort(s.begin(), s.end());
	s.erase(std::unique(s.begin(), s.end(), [](double a, double b) { return std::abs(a - b) < 1e-12; }),
			s.end());
	double minDiff = DBL_MAX;
	for (size_t i = 1; i < s.size(); ++i) {
		const double d = s[i] - s[i - 1];
		if (d > 1e-12 && d < minDiff)
			minDiff = d;
	}
	return minDiff == DBL_MAX ? 0.0 : minDiff;
}

/// Resolves the (halfWidth, halfDepth) pair from explicit settings or auto spacing
std::pair<double, double> resolveDims(double barW, double barD,
									  double spacingX, double spacingY)
{
	double hw = (barW > 0.0) ? barW * 0.5 : (spacingX > 0.0 ? 0.4 * spacingX : 0.5);
	double hd = (barD > 0.0) ? barD * 0.5 : (spacingY > 0.0 ? 0.4 * spacingY : hw);
	return { hw, hd };
}

/// Recomputes the cached hull from the current bar specifications
ParallelEpiped computeHull(const std::vector<Qwt3DBarSpec>& bars)
{
	if (bars.empty())
		return ParallelEpiped(Triple(0, 0, 0), Triple(0, 0, 0));

	ParallelEpiped h(Triple(DBL_MAX, DBL_MAX, DBL_MAX),
					 Triple(-DBL_MAX, -DBL_MAX, -DBL_MAX));
	for (const auto& s : bars) {
		h.minVertex.x = std::min(h.minVertex.x, s.center.x - s.halfWidth);
		h.minVertex.y = std::min(h.minVertex.y, s.center.y - s.halfDepth);
		h.minVertex.z = std::min(h.minVertex.z, s.baseZ);
		h.maxVertex.x = std::max(h.maxVertex.x, s.center.x + s.halfWidth);
		h.maxVertex.y = std::max(h.maxVertex.y, s.center.y + s.halfDepth);
		h.maxVertex.z = std::max(h.maxVertex.z, s.topZ);
	}
	return h;
}
} // namespace

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

Qwt3DBar::Qwt3DBar()
	: Qwt3DPlotItem()
	, QWT_PIMPL_CONSTRUCT
{
}

Qwt3DBar::~Qwt3DBar() = default;

// ---------------------------------------------------------------------------
// Data loading
// ---------------------------------------------------------------------------

void Qwt3DBar::setSamples(const QVector<QwtPoint3D>& samples)
{
	QWT_D(d);
	d->m_bars.clear();
	d->m_isGridData = false;

	std::vector<double> xs, ys;
	xs.reserve(samples.size());
	ys.reserve(samples.size());
	for (const auto& p : samples) {
		xs.push_back(p.x());
		ys.push_back(p.y());
	}

	const double spx = minPositiveSpacing(xs);
	const double spy = minPositiveSpacing(ys);
	d->m_spacingX = spx;
	d->m_spacingY = spy;
	auto dims = resolveDims(d->m_barWidth, d->m_barDepth, spx, spy);

	for (const auto& p : samples) {
		Qwt3DBarSpec s;
		s.center = Triple(p.x(), p.y(), 0.0);
		s.halfWidth = dims.first;
		s.halfDepth = dims.second;
		s.height = p.z();
		const double topZ = d->m_baseline + p.z();
		s.baseZ = std::min(d->m_baseline, topZ);
		s.topZ = std::max(d->m_baseline, topZ);
		d->m_bars.push_back(s);
	}

	d->m_hull = computeHull(d->m_bars);
	d->m_vboDirty = true;
	itemChanged();
}

void Qwt3DBar::setSamples(const QVector<double>& x, const QVector<double>& heights)
{
	const int n = std::min(x.size(), heights.size());
	QVector<QwtPoint3D> samples;
	samples.reserve(n);
	for (int i = 0; i < n; ++i)
		samples.append(QwtPoint3D(x[i], 0.0, heights[i]));
	setSamples(samples);
}

void Qwt3DBar::setSamples(double** z, int columns, int rows,
						  double minX, double maxX, double minY, double maxY)
{
	QWT_D(d);
	d->m_bars.clear();

	const double dx = (columns > 1) ? (maxX - minX) / (columns - 1) : 1.0;
	const double dy = (rows > 1) ? (maxY - minY) / (rows - 1) : 1.0;
	d->m_spacingX = dx;
	d->m_spacingY = dy;
	auto dims = resolveDims(d->m_barWidth, d->m_barDepth, dx, dy);

	// z[row][column]: row is the y direction, column the x direction
	for (int j = 0; j < rows; ++j) {
		for (int i = 0; i < columns; ++i) {
			Qwt3DBarSpec s;
			s.center = Triple(minX + i * dx, minY + j * dy, 0.0);
			s.halfWidth = dims.first;
			s.halfDepth = dims.second;
			s.height = z[j][i];
			const double topZ = d->m_baseline + z[j][i];
			s.baseZ = std::min(d->m_baseline, topZ);
			s.topZ = std::max(d->m_baseline, topZ);
			d->m_bars.push_back(s);
		}
	}

	d->m_hull = computeHull(d->m_bars);
	d->m_vboDirty = true;

	// Record 2D grid metadata for serialization
	d->m_isGridData = true;
	d->m_gridColumns = columns;
	d->m_gridRows = rows;
	d->m_gridMinX = minX;
	d->m_gridMaxX = maxX;
	d->m_gridMinY = minY;
	d->m_gridMaxY = maxY;
	d->m_gridZ.resize(static_cast<size_t>(rows));
	for (int j = 0; j < rows; ++j) {
		d->m_gridZ[static_cast<size_t>(j)].resize(static_cast<size_t>(columns));
		for (int i = 0; i < columns; ++i) {
			d->m_gridZ[static_cast<size_t>(j)][static_cast<size_t>(i)] = z[j][i];
		}
	}

	itemChanged();
}

void Qwt3DBar::setSamples(const Qwt3DFunctionData& data)
{
	QWT_D(d);

	if (data.columns == 0 || data.rows == 0)
		return;
	if (data.z.size() < data.rows)
		return;

	// Record 2D grid metadata for serialization before delegating to the pointer-array overload
	d->m_isGridData = true;
	d->m_gridColumns = static_cast<int>(data.columns);
	d->m_gridRows = static_cast<int>(data.rows);
	d->m_gridMinX = data.minx;
	d->m_gridMaxX = data.maxx;
	d->m_gridMinY = data.miny;
	d->m_gridMaxY = data.maxy;
	d->m_gridZ = data.z;

	// Build a temporary pointer array from the vector-of-vectors (z[row][column])
	std::vector<double*> ptrs(data.rows);
	for (unsigned int j = 0; j < data.rows; ++j)
		ptrs[j] = const_cast<double*>(data.z[j].data());

	setSamples(ptrs.data(), static_cast<int>(data.columns), static_cast<int>(data.rows),
			   data.minx, data.maxx, data.miny, data.maxy);
}

// ---------------------------------------------------------------------------
// Bar footprint, baseline, style and color
// ---------------------------------------------------------------------------

double Qwt3DBar::barWidth() const
{
	QWT_DC(d);
	return d->m_barWidth;
}

void Qwt3DBar::setBarWidth(double w)
{
	QWT_D(d);
	if (d->m_barWidth == w)
		return;
	d->m_barWidth = w;
	recomputeBarSpecs();
	d->m_vboDirty = true;
	itemChanged();
}

double Qwt3DBar::barDepth() const
{
	QWT_DC(d);
	return d->m_barDepth;
}

void Qwt3DBar::setBarDepth(double dpt)
{
	QWT_D(d);
	if (d->m_barDepth == dpt)
		return;
	d->m_barDepth = dpt;
	recomputeBarSpecs();
	d->m_vboDirty = true;
	itemChanged();
}

double Qwt3DBar::baseline() const
{
	QWT_DC(d);
	return d->m_baseline;
}

void Qwt3DBar::setBaseline(double z)
{
	QWT_D(d);
	if (d->m_baseline == z)
		return;
	d->m_baseline = z;
	recomputeBarSpecs();
	d->m_vboDirty = true;
	itemChanged();
}

Qwt3DBar::BarStyle Qwt3DBar::barStyle() const
{
	QWT_DC(d);
	return d->m_barStyle;
}

void Qwt3DBar::setBarStyle(BarStyle style)
{
	QWT_D(d);
	if (d->m_barStyle == style)
		return;
	d->m_barStyle = style;
	itemChanged();
}

void Qwt3DBar::setDataColor(Qwt3DColor* color)
{
	QWT_D(d);
	if (d->m_dataColor)
		d->m_dataColor->destroy();
	d->m_dataColor = color;
	d->m_vboDirty = true;
	itemChanged();
}

const Qwt3DColor* Qwt3DBar::dataColor() const
{
	QWT_DC(d);
	return d->m_dataColor;
}

void Qwt3DBar::invalidateColors()
{
	QWT_D(d);
	d->m_vboDirty = true;
	itemChanged();
}

RGBA Qwt3DBar::meshColor() const
{
	QWT_DC(d);
	return d->m_meshColor;
}

void Qwt3DBar::setMeshColor(RGBA color)
{
	QWT_D(d);
	d->m_meshColor = color;
	itemChanged();
}

double Qwt3DBar::meshLineWidth() const
{
	QWT_DC(d);
	return d->m_meshLineWidth;
}

void Qwt3DBar::setMeshLineWidth(double width)
{
	QWT_D(d);
	d->m_meshLineWidth = width;
	itemChanged();
}

void Qwt3DBar::pushColorRange() const
{
	QWT_DC(d);
	if (!d->m_dataColor || !plot())
		return;
	const ParallelEpiped h = plot()->hull();
	d->m_dataColor->setActiveRange(h.minVertex.z, h.maxVertex.z);
}

void Qwt3DBar::populateLegendColors(ColorVector& colors) const
{
	QWT_DC(d);
	if (d->m_dataColor) {
		pushColorRange();
		d->m_dataColor->createVector(colors);
	}
}

// ---------------------------------------------------------------------------
// Qwt3DPlotItem interface
// ---------------------------------------------------------------------------

ParallelEpiped Qwt3DBar::hull() const
{
	QWT_DC(d);
	return d->m_hull;
}

// ---------------------------------------------------------------------------
// GL rendering
// ---------------------------------------------------------------------------

void Qwt3DBar::recomputeBarSpecs()
{
	QWT_D(d);
	auto dims = resolveDims(d->m_barWidth, d->m_barDepth, d->m_spacingX, d->m_spacingY);
	for (auto& s : d->m_bars) {
		s.halfWidth = dims.first;
		s.halfDepth = dims.second;
		const double topZ = d->m_baseline + s.height;
		s.baseZ = std::min(d->m_baseline, topZ);
		s.topZ = std::max(d->m_baseline, topZ);
	}
	d->m_hull = computeHull(d->m_bars);
}

void Qwt3DBar::buildVBO()
{
	QWT_D(d);

	QVector<BarVertex> vertices;
	QVector<unsigned int> triIndices;
	QVector<unsigned int> lineIndices;

	// Ensure we have a data color functor
	if (!d->m_dataColor) {
		if (plot()) {
			d->m_dataColor = new Qwt3DStandardColor();
		} else {
			return;
		}
	}

	// Push the plot's union z-range into the color functor before querying it
	pushColorRange();

	for (const auto& s : d->m_bars) {
		RGBA col = (*d->m_dataColor)(s.center.x, s.center.y, s.topZ);
		const QVector4D color(static_cast<float>(col.r),
							  static_cast<float>(col.g),
							  static_cast<float>(col.b),
							  static_cast<float>(col.a));
		appendBar(vertices, triIndices, lineIndices, s, color);
	}

	d->m_vertexCount = vertices.size();
	d->m_triIndexCount = triIndices.size();
	d->m_lineIndexCount = lineIndices.size();

	if (vertices.isEmpty())
		return;

	// Get OpenGL functions
	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	// Create/bind VAO
	if (!d->m_vao.isCreated())
		d->m_vao.create();
	d->m_vao.bind();

	// Create/bind VBO and upload vertices
	if (!d->m_vertexBuffer.isCreated())
		d->m_vertexBuffer.create();
	d->m_vertexBuffer.bind();
	d->m_vertexBuffer.allocate(vertices.constData(),
							   vertices.size() * sizeof(BarVertex));

	// Configure vertex attributes (layout locations match the surface shader)
	const int stride = sizeof(BarVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));
	f->glEnableVertexAttribArray(2);
	f->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(2 * sizeof(QVector3D)));

	// Create/bind EBO and upload combined indices (tri + line)
	if (!d->m_indexBuffer.isCreated())
		d->m_indexBuffer.create();
	d->m_indexBuffer.bind();

	const int totalIndexCount = triIndices.size() + lineIndices.size();
	d->m_indexBuffer.allocate(totalIndexCount * sizeof(unsigned int));
	if (!triIndices.isEmpty())
		d->m_indexBuffer.write(0, triIndices.constData(),
							   triIndices.size() * sizeof(unsigned int));
	if (!lineIndices.isEmpty()) {
		d->m_indexBuffer.write(triIndices.size() * sizeof(unsigned int),
							   lineIndices.constData(),
							   lineIndices.size() * sizeof(unsigned int));
	}

	d->m_vao.release();
}

void Qwt3DBar::draw()
{
	QWT_D(d);

	if (!plot() || !plot()->initializedGL())
		return;

	// Build VBO if dirty
	if (d->m_vboDirty) {
		buildVBO();
		d->m_vboDirty = false;
	}

	if (d->m_vertexCount == 0)
		return;

	// Initialize shader on first use (reuses the lit surface shader)
	if (!d->m_shaderInitialized) {
		d->m_shader.addShaderFromSourceFile(
			QOpenGLShader::Vertex, ":/shaders/surface.vert");
		d->m_shader.addShaderFromSourceFile(
			QOpenGLShader::Fragment, ":/shaders/surface.frag");
		if (!d->m_shader.link())
			return;
		d->m_shaderInitialized = true;
	}

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	// Bind shader and set uniforms
	d->m_shader.bind();

	const QMatrix4x4 mv = plot()->modelViewMatrix();
	const QMatrix4x4 proj = plot()->projectionMatrix();
	const QMatrix3x3 normalMatrix = mv.normalMatrix();

	d->m_shader.setUniformValue("uModelView", mv);
	d->m_shader.setUniformValue("uProjection", proj);
	d->m_shader.setUniformValue("uNormalMatrix", normalMatrix);

	const bool useLighting = plot()->lightingEnabled();
	d->m_shader.setUniformValue("uUseLighting", useLighting);
	if (useLighting) {
		d->m_shader.setUniformValue("uLightPos", QVector3D(0.0f, 0.0f, 10.0f));
		d->m_shader.setUniformValue("uLightColor", QVector3D(1.0f, 1.0f, 1.0f));
		d->m_shader.setUniformValue("uShininess", 32.0f);
	}

	// Bind VAO (binds VBO + EBO + vertex attribute config)
	d->m_vao.bind();

	const size_t triOffset = 0;
	const size_t lineOffset = static_cast<size_t>(d->m_triIndexCount) * sizeof(unsigned int);

	switch (d->m_barStyle) {
	case Filled:
		d->m_shader.setUniformValue("uUseOverrideColor", false);
		if (d->m_triIndexCount > 0)
			f->glDrawElements(GL_TRIANGLES, d->m_triIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(triOffset));
		break;

	case FilledMesh:
		// Pass 1: filled bars with vertex colors
		d->m_shader.setUniformValue("uUseOverrideColor", false);
		if (d->m_triIndexCount > 0) {
			f->glEnable(GL_POLYGON_OFFSET_FILL);
			f->glPolygonOffset(static_cast<float>(d->m_polygonOffset), 1.0f);
			f->glDrawElements(GL_TRIANGLES, d->m_triIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(triOffset));
		}
		// Pass 2: edge lines with mesh color
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(d->m_meshColor.r),
											  static_cast<float>(d->m_meshColor.g),
											  static_cast<float>(d->m_meshColor.b),
											  static_cast<float>(d->m_meshColor.a)));
		if (d->m_lineIndexCount > 0) {
			f->glLineWidth(static_cast<float>(d->m_meshLineWidth));
			f->glDrawElements(GL_LINES, d->m_lineIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(lineOffset));
		}
		break;

	case Wireframe:
		d->m_shader.setUniformValue("uUseOverrideColor", true);
		d->m_shader.setUniformValue("uOverrideColor",
									QVector4D(static_cast<float>(d->m_meshColor.r),
											  static_cast<float>(d->m_meshColor.g),
											  static_cast<float>(d->m_meshColor.b),
											  static_cast<float>(d->m_meshColor.a)));
		if (d->m_lineIndexCount > 0) {
			f->glLineWidth(static_cast<float>(d->m_meshLineWidth));
			f->glDrawElements(GL_LINES, d->m_lineIndexCount,
							  GL_UNSIGNED_INT, reinterpret_cast<void*>(lineOffset));
		}
		break;
	}

	d->m_vao.release();
	d->m_shader.release();
}

// ---------------------------------------------------------------------------
// Data accessors for serialization
// ---------------------------------------------------------------------------

/**
 * @brief Returns 1D bar samples (empty if 2D grid data was loaded)
 * @details Reconstructs QVector<QwtPoint3D> from internal bar specs.
 */
QVector<QwtPoint3D> Qwt3DBar::samples() const
{
	QWT_DC(d);
	QVector<QwtPoint3D> result;
	result.reserve(static_cast<int>(d->m_bars.size()));
	for (const auto& bar : d->m_bars) {
		result.append(QwtPoint3D(bar.center.x, bar.center.y, bar.height));
	}
	return result;
}

bool Qwt3DBar::isGridData() const { QWT_DC(d); return d->m_isGridData; }
int Qwt3DBar::gridColumns() const { QWT_DC(d); return d->m_gridColumns; }
int Qwt3DBar::gridRows() const { QWT_DC(d); return d->m_gridRows; }
double Qwt3DBar::gridMinX() const { QWT_DC(d); return d->m_gridMinX; }
double Qwt3DBar::gridMaxX() const { QWT_DC(d); return d->m_gridMaxX; }
double Qwt3DBar::gridMinY() const { QWT_DC(d); return d->m_gridMinY; }
double Qwt3DBar::gridMaxY() const { QWT_DC(d); return d->m_gridMaxY; }
std::vector<std::vector<double>> Qwt3DBar::gridZValues() const { QWT_DC(d); return d->m_gridZ; }

/*** End of inlined file: qwt3d_bar.cpp ***/


/*** Start of inlined file: qwt3d_line3d.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4305)
#pragma warning(disable : 4786)
#endif


/*** Start of inlined file: qwt3d_line3d_p.h ***/
#ifndef QWT3D_LINE3D_P_H
#define QWT3D_LINE3D_P_H

#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLShaderProgram>
#include <QVector3D>
#include <QVector4D>

#include <cfloat>

/**
 * @brief Vertex for the Tube style (position + normal + color, 40 bytes)
 * @details Matches the surface shader attribute layout: location 0 = position,
 *          location 1 = normal, location 2 = color.
 */
struct LineTubeVertex
{
	QVector3D position;
	QVector3D normal;
	QVector4D color;
};

/**
 * @brief Vertex for the Lines/Dots styles (position + color, 28 bytes)
 * @details Matches the line/point shader attribute layout: location 0 =
 *          position, location 1 = color.
 */
struct LinePointVertex
{
	QVector3D position;
	QVector4D color;
};

class Qwt3DLine::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DLine)

public:
	explicit PrivateData(Qwt3DLine* q);
	~PrivateData();

	// Data
	QwtSeriesData<QwtPoint3D>* m_series;

	// Style
	Qwt3DLine::LineStyle m_style;
	double m_lineWidth;
	double m_tubeRadius;  // <= 0 means auto
	int m_tubeSegments;
	double m_pointSize;
	bool m_pointVisible;
	Qwt3DLine::PointShape m_pointShape;

	// Color
	RGBA m_solidColor;
	Qwt3DColor* m_dataColor;

	// GL resources (created lazily in draw())
	bool m_vboDirty;
	bool m_pointsDirty;
	bool m_tubeShaderInitialized;
	QOpenGLBuffer m_vertexBuffer;       // tube vertices (Tube style)
	QOpenGLBuffer m_indexBuffer;        // tube side indices (Tube style)
	QOpenGLVertexArrayObject m_vao;     // tube VAO (Tube style)
	QOpenGLShaderProgram m_tubeShader;  // Tube style reuses the surface shader

	// Separate points VBO/VAO for the Dots style and the point-marker overlay
	QOpenGLBuffer m_pointsBuffer;
	QOpenGLVertexArrayObject m_pointsVAO;

	// Shape marker VBO/VAO/EBO (used when m_pointShape != Dot)
	QOpenGLBuffer m_markerVertexBuffer;
	QOpenGLBuffer m_markerIndexBuffer;
	QOpenGLVertexArrayObject m_markerVAO;
	bool m_markersDirty;
	int m_markerIndexCount;

	// Counts
	int m_vertexCount;     // ring vertices (Tube) or polyline vertices (Lines/Dots)
	int m_indexCount;      // tube side indices (Tube style only)
	int m_pointCount;      // number of polyline sample points

	// Cached hull
	ParallelEpiped m_hull;
};

inline Qwt3DLine::PrivateData::PrivateData(Qwt3DLine* q)
	: q_ptr(q)
	, m_series(new QwtPoint3DSeriesData())
	, m_style(Qwt3DLine::Lines)
	, m_lineWidth(1.0)
	, m_tubeRadius(-1.0)
	, m_tubeSegments(8)
	, m_pointSize(8.0)
	, m_pointVisible(false)
	, m_pointShape(Qwt3DLine::Dot)
	, m_solidColor(RGBA(0.9, 0.9, 0.9, 1.0))
	, m_dataColor(nullptr)
	, m_vboDirty(true)
	, m_pointsDirty(true)
	, m_tubeShaderInitialized(false)
	, m_markersDirty(true)
	, m_markerIndexCount(0)
	, m_vertexCount(0)
	, m_indexCount(0)
	, m_pointCount(0)
	, m_hull(Triple(0, 0, 0), Triple(0, 0, 0))
{
	m_indexBuffer = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
	m_markerIndexBuffer = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
}

inline Qwt3DLine::PrivateData::~PrivateData()
{
	m_vertexBuffer.destroy();
	m_indexBuffer.destroy();
	m_vao.destroy();
	m_pointsBuffer.destroy();
	m_pointsVAO.destroy();
	m_markerVertexBuffer.destroy();
	m_markerIndexBuffer.destroy();
	m_markerVAO.destroy();

	if (m_series)
		delete m_series;
	if (m_dataColor)
		m_dataColor->destroy();
}

#endif // QWT3D_LINE3D_P_H

/*** End of inlined file: qwt3d_line3d_p.h ***/

#include <QOpenGLContext>
#include <QOpenGLFunctions>
#include <QMatrix3x3>

#include <cfloat>
#include <cmath>
#include <algorithm>

// ---------------------------------------------------------------------------
// Anonymous namespace: tube geometry and hull helpers
// ---------------------------------------------------------------------------

namespace
{
/// Clamps a float to [lo, hi]
float clampf(float v, float lo, float hi)
{
	return v < lo ? lo : (v > hi ? hi : v);
}

/// Builds tube (swept circle) geometry from a polyline using parallel-transport
/// framing. Emits ring vertices (position + outward radial normal + color) and
/// side indices connecting adjacent rings.
void buildTubeGeometry(const QVector<QVector3D>& pts,
					   const QVector<QVector4D>& colors,
					   float radius, int segments,
					   QVector<LineTubeVertex>& vertices,
					   QVector<unsigned int>& indices)
{
	const int N = pts.size();
	if (N < 2 || segments < 3 || radius <= 0.0f)
		return;

	// 1. Tangents (central differences, single-sided at the ends)
	QVector<QVector3D> T(N);
	for (int i = 0; i < N; ++i) {
		QVector3D t;
		if (i == 0)
			t = pts[1] - pts[0];
		else if (i == N - 1)
			t = pts[N - 1] - pts[N - 2];
		else
			t = pts[i + 1] - pts[i - 1];
		const float len = t.length();
		if (len < 1e-6f) {
			// Duplicate point: carry a neighbor tangent to keep a frame
			t = (i > 0) ? T[i - 1] : QVector3D(1.0f, 0.0f, 0.0f);
		} else {
			t /= len;
		}
		T[i] = t;
	}

	// 2. Frames via parallel transport (robust on straight segments, unlike Frenet)
	QVector<QVector3D> Nrm(N), Bnm(N);
	{
		const QVector3D up = (std::abs(T[0].x()) < 0.9f)
			? QVector3D(1.0f, 0.0f, 0.0f)
			: QVector3D(0.0f, 1.0f, 0.0f);
		QVector3D n0 = up - T[0] * QVector3D::dotProduct(up, T[0]);
		const float nl = n0.length();
		Nrm[0] = (nl > 1e-6f) ? n0 / nl : QVector3D(0.0f, 1.0f, 0.0f);
		Bnm[0] = QVector3D::crossProduct(T[0], Nrm[0]).normalized();
	}
	for (int i = 1; i < N; ++i) {
		QVector3D axis = QVector3D::crossProduct(T[i - 1], T[i]);
		const float cosA = clampf(QVector3D::dotProduct(T[i - 1], T[i]), -1.0f, 1.0f);
		QVector3D n;
		if (axis.lengthSquared() < 1e-12f) {
			// Parallel tangents: no rotation needed
			n = Nrm[i - 1];
		} else {
			axis.normalize();
			const float sinA = std::sqrt(std::max(0.0f, 1.0f - cosA * cosA));
			const QVector3D v = Nrm[i - 1];
			// Rodrigues rotation around axis by angle = acos(cosA)
			n = v * cosA
				+ QVector3D::crossProduct(axis, v) * sinA
				+ axis * (QVector3D::dotProduct(axis, v) * (1.0f - cosA));
		}
		// Re-orthogonalize against the new tangent, then compute binormal
		n = n - T[i] * QVector3D::dotProduct(n, T[i]);
		const float nl = n.length();
		Nrm[i] = (nl > 1e-6f) ? n / nl : Nrm[i - 1];
		Bnm[i] = QVector3D::crossProduct(T[i], Nrm[i]).normalized();
	}

	// 3. Ring vertices (one ring per polyline point)
	vertices.reserve(N * segments);
	for (int i = 0; i < N; ++i) {
		const QVector4D& col = colors.value(i, QVector4D(1.0f, 1.0f, 1.0f, 1.0f));
		for (int k = 0; k < segments; ++k) {
			const float ang = float(2.0 * Qwt3D_PI * k / segments);
			const float ca = std::cos(ang);
			const float sa = std::sin(ang);
			const QVector3D radial = Nrm[i] * ca + Bnm[i] * sa;  // outward normal
			LineTubeVertex v;
			v.position = pts[i] + radial * radius;
			v.normal = radial;
			v.color = col;
			vertices.append(v);
		}
	}

	// 4. Side indices: each ring pair -> a quad strip of 'segments' quads
	indices.reserve((N - 1) * segments * 6);
	for (int i = 0; i < N - 1; ++i) {
		for (int k = 0; k < segments; ++k) {
			const int k1 = (k + 1) % segments;
			const unsigned int a = static_cast<unsigned int>(i * segments + k);
			const unsigned int b = static_cast<unsigned int>(i * segments + k1);
			const unsigned int c = static_cast<unsigned int>((i + 1) * segments + k);
			const unsigned int dd = static_cast<unsigned int>((i + 1) * segments + k1);
			// Quad (a, b, dd, c) split into two triangles
			indices.append(a);
			indices.append(b);
			indices.append(c);
			indices.append(b);
			indices.append(dd);
			indices.append(c);
		}
	}
}

/// Computes the bounding hull of a 3D point series
ParallelEpiped computeHullFromSeries(const QwtSeriesData<QwtPoint3D>* s)
{
	const size_t n = s ? s->size() : 0;
	if (n == 0)
		return ParallelEpiped(Triple(0, 0, 0), Triple(0, 0, 0));

	double minx = DBL_MAX, miny = DBL_MAX, minz = DBL_MAX;
	double maxx = -DBL_MAX, maxy = -DBL_MAX, maxz = -DBL_MAX;
	for (size_t i = 0; i < n; ++i) {
		const QwtPoint3D p = s->sample(i);
		minx = std::min(minx, p.x()); maxx = std::max(maxx, p.x());
		miny = std::min(miny, p.y()); maxy = std::max(maxy, p.y());
		minz = std::min(minz, p.z()); maxz = std::max(maxz, p.z());
	}
	return ParallelEpiped(Triple(minx, miny, minz), Triple(maxx, maxy, maxz));
}

// ---------------------------------------------------------------------------
// Shape template generators — unit-sized shapes centered at origin (±0.5)
// Produce LineTubeVertex (position + normal + dummy color) and triangle indices.
// The marker builder scales and translates these to each sample point.
// ---------------------------------------------------------------------------

/// Generates a unit cube (6 faces, per-face normals)
void buildCubeShape(QVector<LineTubeVertex>& vertices, QVector<unsigned int>& indices)
{
	struct Face { QVector3D normal; QVector3D c[4]; };
	static const Face faces[6] = {
		{ QVector3D(0, 0, 1), { { -0.5f, -0.5f, 0.5f }, { 0.5f, -0.5f, 0.5f }, { 0.5f, 0.5f, 0.5f }, { -0.5f, 0.5f, 0.5f } } },
		{ QVector3D(0, 0, -1), { { 0.5f, -0.5f, -0.5f }, { -0.5f, -0.5f, -0.5f }, { -0.5f, 0.5f, -0.5f }, { 0.5f, 0.5f, -0.5f } } },
		{ QVector3D(1, 0, 0), { { 0.5f, -0.5f, 0.5f }, { 0.5f, -0.5f, -0.5f }, { 0.5f, 0.5f, -0.5f }, { 0.5f, 0.5f, 0.5f } } },
		{ QVector3D(-1, 0, 0), { { -0.5f, -0.5f, -0.5f }, { -0.5f, -0.5f, 0.5f }, { -0.5f, 0.5f, 0.5f }, { -0.5f, 0.5f, -0.5f } } },
		{ QVector3D(0, 1, 0), { { -0.5f, 0.5f, 0.5f }, { 0.5f, 0.5f, 0.5f }, { 0.5f, 0.5f, -0.5f }, { -0.5f, 0.5f, -0.5f } } },
		{ QVector3D(0, -1, 0), { { -0.5f, -0.5f, -0.5f }, { 0.5f, -0.5f, -0.5f }, { 0.5f, -0.5f, 0.5f }, { -0.5f, -0.5f, 0.5f } } },
	};
	for (int f = 0; f < 6; ++f) {
		unsigned int base = static_cast<unsigned int>(vertices.size());
		for (int v = 0; v < 4; ++v) {
			LineTubeVertex vtx;
			vtx.position = faces[f].c[v];
			vtx.normal = faces[f].normal;
			vtx.color = QVector4D(1, 1, 1, 1);
			vertices.append(vtx);
		}
		indices.append(base + 0);
		indices.append(base + 1);
		indices.append(base + 2);
		indices.append(base + 0);
		indices.append(base + 2);
		indices.append(base + 3);
	}
}

/// Generates a regular tetrahedron (4 faces)
void buildTetrahedronShape(QVector<LineTubeVertex>& vertices, QVector<unsigned int>& indices)
{
	static const QVector3D v[4] = {
		QVector3D(0.5f, 0.5f, 0.5f),
		QVector3D(0.5f, -0.5f, -0.5f),
		QVector3D(-0.5f, 0.5f, -0.5f),
		QVector3D(-0.5f, -0.5f, 0.5f)
	};
	static const int faces[4][3] = { { 0, 1, 2 }, { 0, 3, 1 }, { 0, 2, 3 }, { 1, 3, 2 } };
	for (int f = 0; f < 4; ++f) {
		const QVector3D& a = v[faces[f][0]];
		const QVector3D& b = v[faces[f][1]];
		const QVector3D& c = v[faces[f][2]];
		QVector3D n = QVector3D::crossProduct(b - a, c - a).normalized();
		if (QVector3D::dotProduct(n, (a + b + c) / 3.0f) < 0.0f)
			n = -n;
		unsigned int base = static_cast<unsigned int>(vertices.size());
		for (int i = 0; i < 3; ++i) {
			LineTubeVertex vtx;
			vtx.position = v[faces[f][i]];
			vtx.normal = n;
			vtx.color = QVector4D(1, 1, 1, 1);
			vertices.append(vtx);
		}
		indices.append(base + 0);
		indices.append(base + 1);
		indices.append(base + 2);
	}
}

/// Generates a regular octahedron (8 faces)
void buildOctahedronShape(QVector<LineTubeVertex>& vertices, QVector<unsigned int>& indices)
{
	static const QVector3D v[6] = {
		QVector3D(0.5f, 0, 0), QVector3D(-0.5f, 0, 0),
		QVector3D(0, 0.5f, 0), QVector3D(0, -0.5f, 0),
		QVector3D(0, 0, 0.5f), QVector3D(0, 0, -0.5f)
	};
	static const int faces[8][3] = {
		{ 0, 2, 4 }, { 2, 1, 4 }, { 1, 3, 4 }, { 3, 0, 4 },
		{ 2, 0, 5 }, { 1, 2, 5 }, { 3, 1, 5 }, { 0, 3, 5 }
	};
	for (int f = 0; f < 8; ++f) {
		const QVector3D& a = v[faces[f][0]];
		const QVector3D& b = v[faces[f][1]];
		const QVector3D& c = v[faces[f][2]];
		QVector3D n = QVector3D::crossProduct(b - a, c - a).normalized();
		if (QVector3D::dotProduct(n, (a + b + c) / 3.0f) < 0.0f)
			n = -n;
		unsigned int base = static_cast<unsigned int>(vertices.size());
		for (int i = 0; i < 3; ++i) {
			LineTubeVertex vtx;
			vtx.position = v[faces[f][i]];
			vtx.normal = n;
			vtx.color = QVector4D(1, 1, 1, 1);
			vertices.append(vtx);
		}
		indices.append(base + 0);
		indices.append(base + 1);
		indices.append(base + 2);
	}
}

/// Generates a UV sphere (8 lat × 12 lon segments)
void buildSphereShape(QVector<LineTubeVertex>& vertices, QVector<unsigned int>& indices)
{
	const int latSegs = 8;
	const int lonSegs = 12;
	const float r = 0.5f;

	for (int lat = 0; lat <= latSegs; ++lat) {
		const float theta = float(Qwt3D_PI * lat / latSegs);
		const float st = std::sin(theta), ct = std::cos(theta);
		for (int lon = 0; lon <= lonSegs; ++lon) {
			const float phi = float(2.0 * Qwt3D_PI * lon / lonSegs);
			const float sp = std::sin(phi), cp = std::cos(phi);
			LineTubeVertex vtx;
			vtx.position = QVector3D(r * cp * st, r * sp * st, r * ct);
			vtx.normal = vtx.position.normalized();
			vtx.color = QVector4D(1, 1, 1, 1);
			vertices.append(vtx);
		}
	}
	for (int lat = 0; lat < latSegs; ++lat) {
		for (int lon = 0; lon < lonSegs; ++lon) {
			const unsigned int a = static_cast<unsigned int>(lat * (lonSegs + 1) + lon);
			const unsigned int b = a + 1;
			const unsigned int c = a + static_cast<unsigned int>(lonSegs + 1);
			const unsigned int dd = c + 1;
			indices.append(a);
			indices.append(c);
			indices.append(b);
			indices.append(b);
			indices.append(c);
			indices.append(dd);
		}
	}
}
} // namespace

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

Qwt3DLine::Qwt3DLine()
	: Qwt3DPlotItem()
	, QWT_PIMPL_CONSTRUCT
{
}

Qwt3DLine::~Qwt3DLine() = default;

// ---------------------------------------------------------------------------
// Data loading
// ---------------------------------------------------------------------------

void Qwt3DLine::setSamples(const QVector<QwtPoint3D>& samples)
{
	setSamples(new QwtPoint3DSeriesData(samples));
}

void Qwt3DLine::setSamples(const QVector<double>& x, const QVector<double>& y,
						   const QVector<double>& z)
{
	const int n = std::min({ x.size(), y.size(), z.size() });
	QVector<QwtPoint3D> samples;
	samples.reserve(n);
	for (int i = 0; i < n; ++i)
		samples.append(QwtPoint3D(x[i], y[i], z[i]));
	setSamples(samples);
}

void Qwt3DLine::setSamples(const QwtPoint3D* samples, size_t count)
{
	QVector<QwtPoint3D> v;
	v.reserve(int(count));
	for (size_t i = 0; i < count; ++i)
		v.append(samples[i]);
	setSamples(v);
}

void Qwt3DLine::setSamples(QwtSeriesData<QwtPoint3D>* data)
{
	QWT_D(d);
	if (d->m_series)
		delete d->m_series;
	d->m_series = data ? data : new QwtPoint3DSeriesData();

	d->m_hull = computeHullFromSeries(d->m_series);
	d->m_vboDirty = true;
	d->m_pointsDirty = true;
	d->m_markersDirty = true;
	itemChanged();
}

const QwtSeriesData<QwtPoint3D>* Qwt3DLine::data() const
{
	QWT_DC(d);
	return d->m_series;
}

size_t Qwt3DLine::dataSize() const
{
	QWT_DC(d);
	return d->m_series ? d->m_series->size() : 0;
}

// ---------------------------------------------------------------------------
// Style and geometry
// ---------------------------------------------------------------------------

Qwt3DLine::LineStyle Qwt3DLine::lineStyle() const
{
	QWT_DC(d);
	return d->m_style;
}

void Qwt3DLine::setLineStyle(LineStyle style)
{
	QWT_D(d);
	if (d->m_style == style)
		return;
	d->m_style = style;
	d->m_vboDirty = true;  // vertex layout differs between Tube and Lines/Dots
	itemChanged();
}

double Qwt3DLine::lineWidth() const
{
	QWT_DC(d);
	return d->m_lineWidth;
}

void Qwt3DLine::setLineWidth(double width)
{
	QWT_D(d);
	d->m_lineWidth = width;
	itemChanged();
}

double Qwt3DLine::tubeRadius() const
{
	QWT_DC(d);
	return d->m_tubeRadius;
}

void Qwt3DLine::setTubeRadius(double radius)
{
	QWT_D(d);
	if (d->m_tubeRadius == radius)
		return;
	d->m_tubeRadius = radius;
	d->m_vboDirty = true;
	itemChanged();
}

int Qwt3DLine::tubeSegments() const
{
	QWT_DC(d);
	return d->m_tubeSegments;
}

void Qwt3DLine::setTubeSegments(int segments)
{
	QWT_D(d);
	if (segments < 3)
		segments = 3;
	if (d->m_tubeSegments == segments)
		return;
	d->m_tubeSegments = segments;
	d->m_vboDirty = true;
	itemChanged();
}

double Qwt3DLine::pointSize() const
{
	QWT_DC(d);
	return d->m_pointSize;
}

void Qwt3DLine::setPointSize(double size)
{
	QWT_D(d);
	d->m_pointSize = size;
	d->m_markersDirty = true;  // solid-shape geometry depends on size
	itemChanged();
}

bool Qwt3DLine::pointVisible() const
{
	QWT_DC(d);
	return d->m_pointVisible;
}

void Qwt3DLine::setPointVisible(bool on)
{
	QWT_D(d);
	if (d->m_pointVisible == on)
		return;
	d->m_pointVisible = on;
	itemChanged();
}

Qwt3DLine::PointShape Qwt3DLine::pointShape() const
{
	QWT_DC(d);
	return d->m_pointShape;
}

void Qwt3DLine::setPointShape(PointShape shape)
{
	QWT_D(d);
	if (d->m_pointShape == shape)
		return;
	d->m_pointShape = shape;
	d->m_markersDirty = true;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Color
// ---------------------------------------------------------------------------

void Qwt3DLine::setColor(RGBA color)
{
	QWT_D(d);
	d->m_solidColor = color;
	d->m_vboDirty = true;
	d->m_pointsDirty = true;
	d->m_markersDirty = true;
	itemChanged();
}

/**
 * @brief 返回实心线颜色
 * @return RGBA 颜色值
 */
RGBA Qwt3DLine::color() const
{
	QWT_DC(d);
	return d->m_solidColor;
}

void Qwt3DLine::setDataColor(Qwt3DColor* color)
{
	QWT_D(d);
	if (d->m_dataColor)
		d->m_dataColor->destroy();
	d->m_dataColor = color;
	d->m_vboDirty = true;
	d->m_pointsDirty = true;
	d->m_markersDirty = true;
	itemChanged();
}

const Qwt3DColor* Qwt3DLine::dataColor() const
{
	QWT_DC(d);
	return d->m_dataColor;
}

void Qwt3DLine::invalidateColors()
{
	QWT_D(d);
	d->m_vboDirty = true;
	d->m_pointsDirty = true;
	d->m_markersDirty = true;
	itemChanged();
}

void Qwt3DLine::pushColorRange() const
{
	QWT_DC(d);
	if (!d->m_dataColor || !plot())
		return;
	const ParallelEpiped h = plot()->hull();
	d->m_dataColor->setActiveRange(h.minVertex.z, h.maxVertex.z);
}

void Qwt3DLine::populateLegendColors(ColorVector& colors) const
{
	QWT_DC(d);
	if (d->m_dataColor) {
		pushColorRange();
		d->m_dataColor->createVector(colors);
	} else {
		colors.push_back(d->m_solidColor);
	}
}

// ---------------------------------------------------------------------------
// Qwt3DPlotItem interface
// ---------------------------------------------------------------------------

ParallelEpiped Qwt3DLine::hull() const
{
	QWT_DC(d);
	return d->m_hull;
}

// ---------------------------------------------------------------------------
// GL rendering
// ---------------------------------------------------------------------------

void Qwt3DLine::buildVBO()
{
	QWT_D(d);
	d->m_vertexCount = 0;
	d->m_indexCount = 0;

	// The Lines/Dots styles render from the separate points VBO
	if (d->m_style != Tube)
		return;

	const int N = static_cast<int>(d->m_series ? d->m_series->size() : 0);
	if (N < 2)
		return;

	// Ensure a color functor exists (solid color is handled by falling back
	// to a default standard color when attached to a plot)
	if (!d->m_dataColor) {
		if (plot())
			d->m_dataColor = new Qwt3DStandardColor();
		else
			return;
	}
	pushColorRange();

	// Resolve radius (auto = 0.5% of hull diagonal)
	double radius = d->m_tubeRadius;
	if (radius <= 0.0) {
		const Triple dt = d->m_hull.maxVertex - d->m_hull.minVertex;
		const double diag = std::sqrt(dt.x * dt.x + dt.y * dt.y + dt.z * dt.z);
		radius = 0.005 * diag;
		if (radius <= 0.0)
			radius = 0.01;
	}
	const int segs = std::max(3, d->m_tubeSegments);

	// Gather points + per-sample colors
	QVector<QVector3D> pts(N);
	QVector<QVector4D> cols(N);
	for (int i = 0; i < N; ++i) {
		const QwtPoint3D p = d->m_series->sample(i);
		pts[i] = QVector3D(static_cast<float>(p.x()),
						   static_cast<float>(p.y()),
						   static_cast<float>(p.z()));
		RGBA c = (*d->m_dataColor)(p.x(), p.y(), p.z());
		cols[i] = QVector4D(static_cast<float>(c.r),
							static_cast<float>(c.g),
							static_cast<float>(c.b),
							static_cast<float>(c.a));
	}

	QVector<LineTubeVertex> vertices;
	QVector<unsigned int> indices;
	buildTubeGeometry(pts, cols, static_cast<float>(radius), segs, vertices, indices);

	d->m_vertexCount = vertices.size();
	d->m_indexCount = indices.size();
	if (vertices.isEmpty())
		return;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_vao.isCreated())
		d->m_vao.create();
	d->m_vao.bind();

	// VBO (position + normal + color, 40-byte stride matching the surface shader)
	if (!d->m_vertexBuffer.isCreated())
		d->m_vertexBuffer.create();
	d->m_vertexBuffer.bind();
	d->m_vertexBuffer.allocate(vertices.constData(),
							   vertices.size() * sizeof(LineTubeVertex));

	const int stride = sizeof(LineTubeVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));
	f->glEnableVertexAttribArray(2);
	f->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(2 * sizeof(QVector3D)));

	// EBO (side indices)
	if (!d->m_indexBuffer.isCreated())
		d->m_indexBuffer.create();
	d->m_indexBuffer.bind();
	d->m_indexBuffer.allocate(indices.constData(),
							   indices.size() * sizeof(unsigned int));

	d->m_vao.release();
}

void Qwt3DLine::buildPointsVBO()
{
	QWT_D(d);
	d->m_pointCount = 0;

	const int N = static_cast<int>(d->m_series ? d->m_series->size() : 0);
	if (N <= 0)
		return;

	// Lazily create a default color functor so colormap coloring works out of the box
	if (!d->m_dataColor) {
		if (plot())
			d->m_dataColor = new Qwt3DStandardColor();
		else
			return;
	}
	pushColorRange();

	QVector<LinePointVertex> vertices(N);
	for (int i = 0; i < N; ++i) {
		const QwtPoint3D p = d->m_series->sample(i);
		const RGBA c = (*d->m_dataColor)(p.x(), p.y(), p.z());
		vertices[i].position = QVector3D(static_cast<float>(p.x()),
										  static_cast<float>(p.y()),
										  static_cast<float>(p.z()));
		vertices[i].color = QVector4D(static_cast<float>(c.r),
									 static_cast<float>(c.g),
									 static_cast<float>(c.b),
									 static_cast<float>(c.a));
	}
	d->m_pointCount = N;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_pointsVAO.isCreated())
		d->m_pointsVAO.create();
	d->m_pointsVAO.bind();

	// VBO (position + color, 28-byte stride matching the line/point shaders)
	if (!d->m_pointsBuffer.isCreated())
		d->m_pointsBuffer.create();
	d->m_pointsBuffer.bind();
	d->m_pointsBuffer.allocate(vertices.constData(), N * sizeof(LinePointVertex));

	const int stride = sizeof(LinePointVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));

	d->m_pointsVAO.release();
}

void Qwt3DLine::buildMarkersVBO()
{
	QWT_D(d);
	d->m_markerIndexCount = 0;

	if (d->m_pointShape == Dot)
		return;  // Dot uses GL_POINTS from the points VBO, no shape geometry needed

	const int N = static_cast<int>(d->m_series ? d->m_series->size() : 0);
	if (N <= 0)
		return;

	// Ensure a color functor exists
	if (!d->m_dataColor) {
		if (plot())
			d->m_dataColor = new Qwt3DStandardColor();
		else
			return;
	}
	pushColorRange();

	// Generate the unit-sized shape template
	QVector<LineTubeVertex> shapeVerts;
	QVector<unsigned int> shapeIdx;
	switch (d->m_pointShape) {
		case Cube: buildCubeShape(shapeVerts, shapeIdx); break;
		case Tetrahedron: buildTetrahedronShape(shapeVerts, shapeIdx); break;
		case Octahedron: buildOctahedronShape(shapeVerts, shapeIdx); break;
		case Sphere: buildSphereShape(shapeVerts, shapeIdx); break;
		default: return;
	}
	if (shapeVerts.isEmpty() || shapeIdx.isEmpty())
		return;

	// Per-axis scale: marker occupies the same visual fraction of each axis,
	// so it looks 3D even when data ranges differ greatly (e.g. helix z >> x/y).
	// baseScale × axisRange gives world-space extent; the plot's per-axis
	// normalization then maps it to the same fraction of each axis in the view.
	const Triple dt = d->m_hull.maxVertex - d->m_hull.minVertex;
	const double baseScale = d->m_pointSize * 0.002;
	const float sx = static_cast<float>(baseScale * (dt.x > 1e-6 ? dt.x : 1.0));
	const float sy = static_cast<float>(baseScale * (dt.y > 1e-6 ? dt.y : 1.0));
	const float sz = static_cast<float>(baseScale * (dt.z > 1e-6 ? dt.z : 1.0));
	// Inverse scale for correct normals under non-uniform scaling (S^-T = diag(1/s))
	const float invSx = sx > 1e-6f ? 1.0f / sx : 1.0f;
	const float invSy = sy > 1e-6f ? 1.0f / sy : 1.0f;
	const float invSz = sz > 1e-6f ? 1.0f / sz : 1.0f;

	// Build per-point geometry: translate + non-uniform scale the template
	const int sv = shapeVerts.size();
	const int si = shapeIdx.size();
	QVector<LineTubeVertex> vertices;
	QVector<unsigned int> indices;
	vertices.reserve(N * sv);
	indices.reserve(N * si);

	for (int i = 0; i < N; ++i) {
		const QwtPoint3D p = d->m_series->sample(i);
		const QVector3D center(static_cast<float>(p.x()),
							   static_cast<float>(p.y()),
							   static_cast<float>(p.z()));
		const RGBA c = (*d->m_dataColor)(p.x(), p.y(), p.z());
		const QVector4D col(static_cast<float>(c.r),
							static_cast<float>(c.g),
							static_cast<float>(c.b),
							static_cast<float>(c.a));
		const unsigned int base = static_cast<unsigned int>(vertices.size());
		for (int v = 0; v < sv; ++v) {
			LineTubeVertex vtx;
			const QVector3D& sp = shapeVerts[v].position;
			vtx.position = center + QVector3D(sp.x() * sx, sp.y() * sy, sp.z() * sz);
			// Adjust normals for non-uniform scaling: n' = normalize(n / s)
			const QVector3D& sn = shapeVerts[v].normal;
			vtx.normal = QVector3D(sn.x() * invSx, sn.y() * invSy, sn.z() * invSz).normalized();
			vtx.color = col;
			vertices.append(vtx);
		}
		for (int k = 0; k < si; ++k)
			indices.append(base + shapeIdx[k]);
	}

	d->m_markerIndexCount = indices.size();
	if (vertices.isEmpty())
		return;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_markerVAO.isCreated())
		d->m_markerVAO.create();
	d->m_markerVAO.bind();

	if (!d->m_markerVertexBuffer.isCreated())
		d->m_markerVertexBuffer.create();
	d->m_markerVertexBuffer.bind();
	d->m_markerVertexBuffer.allocate(vertices.constData(),
									 vertices.size() * sizeof(LineTubeVertex));

	const int stride = sizeof(LineTubeVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));
	f->glEnableVertexAttribArray(2);
	f->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(2 * sizeof(QVector3D)));

	if (!d->m_markerIndexBuffer.isCreated())
		d->m_markerIndexBuffer.create();
	d->m_markerIndexBuffer.bind();
	d->m_markerIndexBuffer.allocate(indices.constData(),
									 indices.size() * sizeof(unsigned int));

	d->m_markerVAO.release();
}

void Qwt3DLine::draw()
{
	QWT_D(d);

	if (!plot() || !plot()->initializedGL())
		return;

	const int N = static_cast<int>(d->m_series ? d->m_series->size() : 0);
	if (N == 0)
		return;

	if (d->m_vboDirty) {
		buildVBO();
		d->m_vboDirty = false;
	}
	if (d->m_pointsDirty) {
		buildPointsVBO();
		d->m_pointsDirty = false;
	}
	if (d->m_markersDirty) {
		buildMarkersVBO();
		d->m_markersDirty = false;
	}

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	const QMatrix4x4 mv = plot()->modelViewMatrix();
	const QMatrix4x4 proj = plot()->projectionMatrix();

	// Draws markers — GL_POINTS for Dot, solid geometry for other shapes
	auto drawMarkers = [&]() {
		if (d->m_pointShape == Dot) {
			if (d->m_pointCount <= 0)
				return;
			QOpenGLShaderProgram* sh = plot()->pointShader();
			if (!sh)
				return;
			f->glEnable(GL_PROGRAM_POINT_SIZE);
			sh->bind();
			sh->setUniformValue("uModelView", mv);
			sh->setUniformValue("uProjection", proj);
			sh->setUniformValue("uPointSize", static_cast<float>(d->m_pointSize));
			d->m_pointsVAO.bind();
			f->glDrawArrays(GL_POINTS, 0, d->m_pointCount);
			d->m_pointsVAO.release();
			sh->release();
			f->glDisable(GL_PROGRAM_POINT_SIZE);
		} else {
			if (d->m_markerIndexCount <= 0)
				return;
			if (!d->m_tubeShaderInitialized) {
				d->m_tubeShader.addShaderFromSourceFile(
					QOpenGLShader::Vertex, ":/shaders/surface.vert");
				d->m_tubeShader.addShaderFromSourceFile(
					QOpenGLShader::Fragment, ":/shaders/surface.frag");
				if (!d->m_tubeShader.link())
					return;
				d->m_tubeShaderInitialized = true;
			}
			d->m_tubeShader.bind();
			d->m_tubeShader.setUniformValue("uModelView", mv);
			d->m_tubeShader.setUniformValue("uProjection", proj);
			d->m_tubeShader.setUniformValue("uNormalMatrix", mv.normalMatrix());
			const bool useLighting = plot()->lightingEnabled();
			d->m_tubeShader.setUniformValue("uUseLighting", useLighting);
			if (useLighting) {
				d->m_tubeShader.setUniformValue("uLightPos", QVector3D(0.0f, 0.0f, 10.0f));
				d->m_tubeShader.setUniformValue("uLightColor", QVector3D(1.0f, 1.0f, 1.0f));
				d->m_tubeShader.setUniformValue("uShininess", 32.0f);
			}
			d->m_tubeShader.setUniformValue("uUseOverrideColor", false);
			d->m_markerVAO.bind();
			f->glDrawElements(GL_TRIANGLES, d->m_markerIndexCount,
							  GL_UNSIGNED_INT, nullptr);
			d->m_markerVAO.release();
			d->m_tubeShader.release();
		}
	};

	switch (d->m_style) {
	case Tube: {
		if (d->m_vertexCount == 0 || d->m_indexCount == 0)
			break;  // not enough points for a tube

		if (!d->m_tubeShaderInitialized) {
			d->m_tubeShader.addShaderFromSourceFile(
				QOpenGLShader::Vertex, ":/shaders/surface.vert");
			d->m_tubeShader.addShaderFromSourceFile(
				QOpenGLShader::Fragment, ":/shaders/surface.frag");
			if (!d->m_tubeShader.link())
				break;
			d->m_tubeShaderInitialized = true;
		}

		d->m_tubeShader.bind();
		d->m_tubeShader.setUniformValue("uModelView", mv);
		d->m_tubeShader.setUniformValue("uProjection", proj);
		d->m_tubeShader.setUniformValue("uNormalMatrix", mv.normalMatrix());

		const bool useLighting = plot()->lightingEnabled();
		d->m_tubeShader.setUniformValue("uUseLighting", useLighting);
		if (useLighting) {
			d->m_tubeShader.setUniformValue("uLightPos", QVector3D(0.0f, 0.0f, 10.0f));
			d->m_tubeShader.setUniformValue("uLightColor", QVector3D(1.0f, 1.0f, 1.0f));
			d->m_tubeShader.setUniformValue("uShininess", 32.0f);
		}
		d->m_tubeShader.setUniformValue("uUseOverrideColor", false);

		d->m_vao.bind();
		f->glDrawElements(GL_TRIANGLES, d->m_indexCount, GL_UNSIGNED_INT, nullptr);
		d->m_vao.release();
		d->m_tubeShader.release();
		break;
	}

	case Lines: {
		if (d->m_pointCount < 2)
			break;
		QOpenGLShaderProgram* sh = plot()->lineShader();
		if (!sh)
			break;
		sh->bind();
		sh->setUniformValue("uModelView", mv);
		sh->setUniformValue("uProjection", proj);
		f->glLineWidth(static_cast<float>(d->m_lineWidth));
		d->m_pointsVAO.bind();
		f->glDrawArrays(GL_LINE_STRIP, 0, d->m_pointCount);
		d->m_pointsVAO.release();
		sh->release();
		break;
	}

	case Dots:
		drawMarkers();
		break;
	}

	// Optional point-marker overlay on top of the Lines/Tube styles
	if (d->m_pointVisible && d->m_style != Dots)
		drawMarkers();
}

/**
 * @brief 运行时类型信息
 * @return Rtti_Plot3DLine (= 1003)
 */
int Qwt3DLine::rtti() const
{
	return Rtti_Plot3DLine;
}

/*** End of inlined file: qwt3d_line3d.cpp ***/


/*** Start of inlined file: qwt3d_waterfall.cpp ***/

/*** Start of inlined file: qwt3d_waterfall_p.h ***/
#ifndef QWT3D_WATERFALL_P_H
#define QWT3D_WATERFALL_P_H

#include <QOpenGLBuffer>
#include <QOpenGLVertexArrayObject>
#include <QOpenGLShaderProgram>
#include <QVector3D>
#include <QVector4D>

#include <vector>

#include <cfloat>

/**
 * @brief Vertex for the Ribbon/RibbonMesh/Wireframe styles (position + color, 28 bytes)
 * @details Matches the polygon/line shader attribute layout: location 0 =
 *          position, location 1 = color.
 */
struct WaterfallVertex
{
	QVector3D position;
	QVector4D color;
};

/**
 * @brief Vertex for the Tube style (position + normal + color, 40 bytes)
 * @details Matches the surface shader attribute layout: location 0 = position,
 *          location 1 = normal, location 2 = color.
 */
struct WaterfallTubeVertex
{
	QVector3D position;
	QVector3D normal;
	QVector4D color;
};

class Qwt3DWaterfall::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DWaterfall)

public:
	explicit PrivateData(Qwt3DWaterfall* q);
	~PrivateData();

	// Data / sliding window
	//
	// Traces are stored at the front indices [0, m_count), ordered oldest to
	// newest. When the window is full a push rotates all slots down by one
	// (O(capacity) cheap QVector moves, no deep copy) and writes the new trace
	// into the last slot. The depth y of a trace is its slot index (possibly
	// mirrored by the depth order), so the hull y-range only grows; the
	// amplitude lives on z (3D module convention: value axis up).
	std::vector< QVector<double> > m_traces;
	int m_capacity;
	int m_count;
	int m_samplesPerTrace;
	QVector<double> m_bins;

	// Cached amplitude range over the stored traces
	double m_dataMin;
	double m_dataMax;

	Qwt3DWaterfall::DepthOrder m_depthOrder;

	// Style
	Qwt3DWaterfall::PlotStyle m_style;
	Qwt3DWaterfall::ColorMode m_colorMode;
	double m_opacity;
	bool m_fixedBaseline;
	double m_baseline;
	RGBA m_solidColor;
	RGBA m_outlineColor;
	double m_outlineWidth;

	// Fixed color range (ByAmplitude mode)
	bool m_fixedColorRange;
	double m_colorRangeMin;
	double m_colorRangeMax;

	// Color functor (owned)
	Qwt3DColor* m_dataColor;

	// GL resources (created lazily in draw())
	bool m_ribbonDirty;
	bool m_outlineDirty;
	bool m_tubeDirty;
	bool m_tubeShaderInitialized;
	QOpenGLBuffer m_ribbonBuffer;
	QOpenGLVertexArrayObject m_ribbonVAO;
	int m_ribbonVertexCount;   // total vertices, 2 * bins per slot
	QOpenGLBuffer m_outlineBuffer;
	QOpenGLVertexArrayObject m_outlineVAO;
	int m_outlineVertexCount;  // total vertices, bins per slot
	QOpenGLBuffer m_tubeVertexBuffer;
	QOpenGLBuffer m_tubeIndexBuffer;
	QOpenGLVertexArrayObject m_tubeVAO;
	QOpenGLShaderProgram m_tubeShader;  // Tube style reuses the surface shader
	int m_tubeIndexCount;

	// Cached hull
	ParallelEpiped m_hull;

	// Recomputes m_dataMin/m_dataMax and m_hull from the stored traces
	void recalculateRanges();
};

inline Qwt3DWaterfall::PrivateData::PrivateData(Qwt3DWaterfall* q)
	: q_ptr(q)
	, m_capacity(64)
	, m_count(0)
	, m_samplesPerTrace(0)
	, m_dataMin(0.0)
	, m_dataMax(0.0)
	, m_depthOrder(Qwt3DWaterfall::NewestInFront)
	, m_style(Qwt3DWaterfall::Ribbon)
	, m_colorMode(Qwt3DWaterfall::ByDepth)
	, m_opacity(1.0)
	, m_fixedBaseline(false)
	, m_baseline(0.0)
	, m_solidColor(RGBA(0.65, 0.65, 0.75, 1.0))
	, m_outlineColor(RGBA(0.15, 0.15, 0.15, 1.0))
	, m_outlineWidth(1.0)
	, m_fixedColorRange(false)
	, m_colorRangeMin(0.0)
	, m_colorRangeMax(1.0)
	, m_dataColor(nullptr)
	, m_ribbonDirty(true)
	, m_outlineDirty(true)
	, m_tubeDirty(true)
	, m_tubeShaderInitialized(false)
	, m_ribbonVertexCount(0)
	, m_outlineVertexCount(0)
	, m_tubeIndexCount(0)
	, m_hull(Triple(0, 0, 0), Triple(0, 0, 0))
{
	m_traces.resize(m_capacity);
	m_tubeIndexBuffer = QOpenGLBuffer(QOpenGLBuffer::IndexBuffer);
}

inline Qwt3DWaterfall::PrivateData::~PrivateData()
{
	m_ribbonBuffer.destroy();
	m_ribbonVAO.destroy();
	m_outlineBuffer.destroy();
	m_outlineVAO.destroy();
	m_tubeVertexBuffer.destroy();
	m_tubeIndexBuffer.destroy();
	m_tubeVAO.destroy();

	if (m_dataColor)
		m_dataColor->destroy();
}

#endif // QWT3D_WATERFALL_P_H

/*** End of inlined file: qwt3d_waterfall_p.h ***/

#include <QOpenGLContext>
#include <QOpenGLFunctions>

#include <cfloat>
#include <cmath>
#include <algorithm>

// ---------------------------------------------------------------------------
// Anonymous namespace: tube geometry helper
// ---------------------------------------------------------------------------

namespace
{

/// Clamps a float to [lo, hi]
float clampFloat(float v, float lo, float hi)
{
	return v < lo ? lo : (v > hi ? hi : v);
}

/**
 * Builds tube (swept circle) geometry from one polyline using parallel-transport
 * framing (same algorithm as Qwt3DLine). Appends ring vertices and side indices
 * to the given containers so several traces can share one VBO/EBO.
 */
void appendTubeGeometry(const QVector<QVector3D>& pts,
						const QVector<QVector4D>& colors,
						const QVector3D& radius, int segments,
						QVector<WaterfallTubeVertex>& vertices,
						QVector<unsigned int>& indices)
{
	const int N = pts.size();
	if (N < 2 || segments < 3 || radius.x() <= 0.0f || radius.y() <= 0.0f || radius.z() <= 0.0f)
		return;

	// 1. Tangents (central differences, single-sided at the ends)
	QVector<QVector3D> T(N);
	for (int i = 0; i < N; ++i) {
		QVector3D t;
		if (i == 0)
			t = pts[1] - pts[0];
		else if (i == N - 1)
			t = pts[N - 1] - pts[N - 2];
		else
			t = pts[i + 1] - pts[i - 1];
		const float len = t.length();
		if (len < 1e-6f) {
			// Duplicate point: carry a neighbor tangent to keep a frame
			t = (i > 0) ? T[i - 1] : QVector3D(1.0f, 0.0f, 0.0f);
		} else {
			t /= len;
		}
		T[i] = t;
	}

	// 2. Frames via parallel transport (robust on straight segments, unlike Frenet)
	QVector<QVector3D> Nrm(N), Bnm(N);
	{
		const QVector3D up = (std::abs(T[0].x()) < 0.9f)
			? QVector3D(1.0f, 0.0f, 0.0f)
			: QVector3D(0.0f, 1.0f, 0.0f);
		QVector3D n0 = up - T[0] * QVector3D::dotProduct(up, T[0]);
		const float nl = n0.length();
		Nrm[0] = (nl > 1e-6f) ? n0 / nl : QVector3D(0.0f, 1.0f, 0.0f);
		Bnm[0] = QVector3D::crossProduct(T[0], Nrm[0]).normalized();
	}
	for (int i = 1; i < N; ++i) {
		QVector3D axis = QVector3D::crossProduct(T[i - 1], T[i]);
		const float cosA = clampFloat(QVector3D::dotProduct(T[i - 1], T[i]), -1.0f, 1.0f);
		QVector3D n;
		if (axis.lengthSquared() < 1e-12f) {
			// Parallel tangents: no rotation needed
			n = Nrm[i - 1];
		} else {
			axis.normalize();
			const float sinA = std::sqrt(std::max(0.0f, 1.0f - cosA * cosA));
			const QVector3D v = Nrm[i - 1];
			// Rodrigues rotation around axis by angle = acos(cosA)
			n = v * cosA
				+ QVector3D::crossProduct(axis, v) * sinA
				+ axis * (QVector3D::dotProduct(axis, v) * (1.0f - cosA));
		}
		// Re-orthogonalize against the new tangent, then compute binormal
		n = n - T[i] * QVector3D::dotProduct(n, T[i]);
		const float nl = n.length();
		Nrm[i] = (nl > 1e-6f) ? n / nl : Nrm[i - 1];
		Bnm[i] = QVector3D::crossProduct(T[i], Nrm[i]).normalized();
	}

	// 3. Ring vertices (one ring per polyline point)
	const unsigned int base = static_cast< unsigned int >(vertices.size());
	for (int i = 0; i < N; ++i) {
		const QVector4D& col = colors.value(i, QVector4D(1.0f, 1.0f, 1.0f, 1.0f));
		for (int k = 0; k < segments; ++k) {
			const float ang = float(2.0 * Qwt3D_PI * k / segments);
			const float ca = std::cos(ang);
			const float sa = std::sin(ang);
			const QVector3D radial = Nrm[i] * ca + Bnm[i] * sa;  // outward normal
			WaterfallTubeVertex v;
			// Component-wise radius: the cross section is an ellipse in data
			// space that projects to a circle under the plot's per-axis
			// normalization (an isotropic data-space radius would fuse
			// neighboring traces and stretch into slabs under anisotropic
			// view scales).
			v.position = pts[i] + QVector3D(radial.x() * radius.x(),
											radial.y() * radius.y(),
											radial.z() * radius.z());
			// Inverse-scale rule for normals under non-uniform scaling
			v.normal = QVector3D(radial.x() / radius.x(),
								 radial.y() / radius.y(),
								 radial.z() / radius.z()).normalized();
			v.color = col;
			vertices.append(v);
		}
	}

	// 4. Side indices: each ring pair -> a quad strip of 'segments' quads
	for (int i = 0; i < N - 1; ++i) {
		for (int k = 0; k < segments; ++k) {
			const int k1 = (k + 1) % segments;
			const unsigned int a = base + static_cast< unsigned int >(i * segments + k);
			const unsigned int b = base + static_cast< unsigned int >(i * segments + k1);
			const unsigned int c = base + static_cast< unsigned int >((i + 1) * segments + k);
			const unsigned int dd = base + static_cast< unsigned int >((i + 1) * segments + k1);
			indices.append(a);
			indices.append(b);
			indices.append(c);
			indices.append(b);
			indices.append(dd);
			indices.append(c);
		}
	}
}

} // namespace

// ---------------------------------------------------------------------------
// PrivateData helpers
// ---------------------------------------------------------------------------

/**
 * @brief Recomputes the amplitude range and the hull from the stored traces
 * @details Pure CPU, no GL dependency - safe for Qwt3DPlot::itemChanged()
 *          hull unions and for unit tests.
 *          Hull: x from the bin values (or 0..M-1), y = [0, count-1] (depth),
 *          z = [min(dataMin, baseline), dataMax] (amplitude).
 */
void Qwt3DWaterfall::PrivateData::recalculateRanges()
{
	m_dataMin = 0.0;
	m_dataMax = 0.0;

	const int M = m_samplesPerTrace;
	if (m_count > 0 && M > 0) {
		double minV = DBL_MAX;
		double maxV = -DBL_MAX;
		for (int i = 0; i < m_count; ++i) {
			const QVector<double>& trace = m_traces[ i ];
			for (int j = 0; j < M; ++j) {
				minV = std::min(minV, trace[ j ]);
				maxV = std::max(maxV, trace[ j ]);
			}
		}
		m_dataMin = minV;
		m_dataMax = maxV;
	}

	// x range from the bin values (empty bins mean 0..M-1)
	double minX = 0.0, maxX = (M > 0) ? M - 1.0 : 0.0;
	if (!m_bins.isEmpty() && M > 0) {
		minX = DBL_MAX;
		maxX = -DBL_MAX;
		for (int j = 0; j < M; ++j) {
			const double x = m_bins.value(j, double(j));
			minX = std::min(minX, x);
			maxX = std::max(maxX, x);
		}
	}

	// y range: the depth axis, slot indices grow monotonically until the
	// window is full
	const double maxY = (m_count > 0) ? m_count - 1.0 : 0.0;

	// z range: the amplitude axis; the ribbon may extend down to a fixed
	// baseline (3D module convention: the value axis is z, like
	// Qwt3DSurface's z = f(x, y))
	const double effBaseline = m_fixedBaseline ? m_baseline : m_dataMin;
	const double minZ = std::min(m_dataMin, effBaseline);
	const double maxZ = m_dataMax;

	m_hull = ParallelEpiped(Triple(minX, 0.0, minZ), Triple(maxX, maxY, maxZ));
}

// ---------------------------------------------------------------------------
// Constructor / Destructor
// ---------------------------------------------------------------------------

Qwt3DWaterfall::Qwt3DWaterfall()
	: Qwt3DPlotItem()
	, QWT_PIMPL_CONSTRUCT
{
}

Qwt3DWaterfall::~Qwt3DWaterfall() = default;

// ---------------------------------------------------------------------------
// Data / sliding window
// ---------------------------------------------------------------------------

/**
 * @brief Returns the sliding window size
 * @return Number of trace slots (>= 1)
 */
int Qwt3DWaterfall::traceCapacity() const
{
	QWT_DC(d);
	return d->m_capacity;
}

/**
 * @brief Sets the sliding window size
 * @param count New window size (clamped to >= 1)
 * @details When shrinking, the oldest traces are dropped so the newest
 *          min(traceCount, count) traces survive. The stored traces keep
 *          their relative order.
 */
void Qwt3DWaterfall::setTraceCapacity(int count)
{
	QWT_D(d);
	if (count < 1)
		count = 1;
	if (count == d->m_capacity)
		return;

	const int keep = std::min(d->m_count, count);
	std::vector< QVector<double> > traces(static_cast< size_t >(count));
	for (int i = 0; i < keep; ++i)
		traces[ static_cast< size_t >(i) ] = std::move(d->m_traces[ static_cast< size_t >(d->m_count - keep + i) ]);

	d->m_traces = std::move(traces);
	d->m_capacity = count;
	d->m_count = keep;

	d->recalculateRanges();
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns how many traces are currently stored
 * @return Trace count, <= traceCapacity()
 */
int Qwt3DWaterfall::traceCount() const
{
	QWT_DC(d);
	return d->m_count;
}

/**
 * @brief Returns the bin count of the stored traces
 * @return Number of samples per trace, 0 before the first pushTrace()
 */
int Qwt3DWaterfall::samplesPerTrace() const
{
	QWT_DC(d);
	return d->m_samplesPerTrace;
}

/**
 * @brief Appends one trace as the newest window entry
 * @param values Sample values of the trace
 * @param count Number of samples in values
 * @details The first push fixes samplesPerTrace(); later traces are fitted
 *          into the established bin count (longer ones truncated, shorter
 *          ones zero-padded) so the window width (and the hull x-range)
 *          never jitters. When the window is full the oldest trace is
 *          dropped; the surviving slots are rotated by cheap QVector moves,
 *          never deep copies.
 */
void Qwt3DWaterfall::pushTrace(const double* values, int count)
{
	QWT_D(d);
	if (!values || count <= 0)
		return;

	if (d->m_count == 0)
		d->m_samplesPerTrace = count;

	// Fit the incoming frame into the established bin count: truncate longer
	// frames, zero-pad shorter ones, so every slot has the full bin width.
	const int M = d->m_samplesPerTrace;
	const int n = std::min(count, M);
	QVector<double> trace(M, 0.0);
	std::copy(values, values + n, trace.begin());

	if (d->m_count == d->m_capacity) {
		// Window full: drop the oldest slot by rotating the QVector handles
		std::rotate(d->m_traces.begin(), d->m_traces.begin() + 1, d->m_traces.begin() + d->m_count);
		d->m_traces[ static_cast< size_t >(d->m_capacity - 1) ] = std::move(trace);
	} else {
		d->m_traces[ static_cast< size_t >(d->m_count) ] = std::move(trace);
		++d->m_count;
	}

	d->recalculateRanges();
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Appends one trace as the newest window entry
 * @param values Sample values of the trace
 * @sa pushTrace(const double*, int)
 */
void Qwt3DWaterfall::pushTrace(const QVector<double>& values)
{
	pushTrace(values.constData(), values.size());
}

/**
 * @brief Clears all traces
 * @details The capacity, bin values, styles and colors are kept. The bin
 *          count is re-established by the next pushTrace().
 */
void Qwt3DWaterfall::clear()
{
	QWT_D(d);
	d->m_count = 0;
	d->m_samplesPerTrace = 0;
	d->recalculateRanges();
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Sets the x value of every bin
 * @param x Bin positions; an empty vector means 0..samplesPerTrace-1
 */
void Qwt3DWaterfall::setBinValues(const QVector<double>& x)
{
	QWT_D(d);
	d->m_bins = x;
	d->recalculateRanges();
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns the current bin values
 * @return Bin positions, empty when the bins default to 0..M-1
 */
QVector<double> Qwt3DWaterfall::binValues() const
{
	QWT_DC(d);
	return d->m_bins;
}

/**
 * @brief Returns the depth direction of the sliding window
 * @return NewestInFront (newest trace at the largest z) or NewestBehind
 */
Qwt3DWaterfall::DepthOrder Qwt3DWaterfall::depthOrder() const
{
	QWT_DC(d);
	return d->m_depthOrder;
}

/**
 * @brief Sets the depth direction of the sliding window
 * @param order NewestInFront or NewestBehind
 * @details The newest trace either sits at the largest z (the window moves
 *          away from the viewer) or at z == 0 (the window moves towards the
 *          viewer). Either way the hull z-range stays [0, count-1].
 */
void Qwt3DWaterfall::setDepthOrder(DepthOrder order)
{
	QWT_D(d);
	if (d->m_depthOrder == order)
		return;
	d->m_depthOrder = order;
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Style
// ---------------------------------------------------------------------------

/**
 * @brief Returns the geometry style
 * @return Ribbon, RibbonMesh, Wireframe or Tube
 */
Qwt3DWaterfall::PlotStyle Qwt3DWaterfall::plotStyle() const
{
	QWT_DC(d);
	return d->m_style;
}

/**
 * @brief Sets the geometry style
 * @param style The new geometry style
 * @details RibbonMesh draws its outline after the fill, regardless of the
 *          item's z value, so the outline is never hidden by its own curtain.
 */
void Qwt3DWaterfall::setPlotStyle(PlotStyle style)
{
	QWT_D(d);
	if (d->m_style == style)
		return;
	d->m_style = style;
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns the color mode
 * @return ByDepth, ByAmplitude or Solid
 */
Qwt3DWaterfall::ColorMode Qwt3DWaterfall::colorMode() const
{
	QWT_DC(d);
	return d->m_colorMode;
}

/**
 * @brief Sets the color mode
 * @param mode The new color mode
 * @details ByAmplitude retargets a Qwt3DColorMapColor data functor to the z
 *          coordinate (via setSourceAxis(ColorFromZ)), ByDepth retargets it
 *          to y (the depth axis). A functor of a different type is left
 *          untouched; its owner decides how to interpret the (x, y, z)
 *          argument.
 */
void Qwt3DWaterfall::setColorMode(ColorMode mode)
{
	QWT_D(d);
	if (d->m_colorMode == mode)
		return;
	d->m_colorMode = mode;

	if (auto* cmap = dynamic_cast< Qwt3DColorMapColor* >(d->m_dataColor))
		cmap->setSourceAxis(mode == ByAmplitude ? ColorFromZ : ColorFromY);

	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Sets the solid color
 * @param color Color used by the Solid mode
 */
void Qwt3DWaterfall::setColor(RGBA color)
{
	QWT_D(d);
	d->m_solidColor = color;
	d->m_ribbonDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns the solid color
 * @return Color used by the Solid mode
 */
RGBA Qwt3DWaterfall::color() const
{
	QWT_DC(d);
	return d->m_solidColor;
}

/**
 * @brief Sets the data color functor
 * @param color The new functor (the item takes ownership)
 * @details A Qwt3DColorMapColor functor is retargeted to the source axis
 *          matching the current color mode (y for ByAmplitude, z otherwise).
 */
void Qwt3DWaterfall::setDataColor(Qwt3DColor* color)
{
	QWT_D(d);
	if (d->m_dataColor)
		d->m_dataColor->destroy();
	d->m_dataColor = color;

	if (auto* cmap = dynamic_cast< Qwt3DColorMapColor* >(d->m_dataColor))
		cmap->setSourceAxis(d->m_colorMode == ByAmplitude ? ColorFromZ : ColorFromY);

	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns the data color functor
 * @return The functor set with setDataColor(), nullptr if none was set
 */
const Qwt3DColor* Qwt3DWaterfall::dataColor() const
{
	QWT_DC(d);
	return d->m_dataColor;
}

/**
 * @brief Marks the baked per-vertex colors as stale
 * @details Colors are baked into the VBO at build time, so an in-place
 *          mutation of the data color functor needs this call (or any other
 *          setter) to take effect on the next draw.
 */
void Qwt3DWaterfall::invalidateColors()
{
	QWT_D(d);
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Fixes the color range
 * @param min Lower bound of the colormap input range
 * @param max Upper bound of the colormap input range
 * @details A fixed range disables the automatic (per-frame) range derivation,
 *          which is essential for stable amplitude colors in a live waterfall.
 */
void Qwt3DWaterfall::setColorRange(double min, double max)
{
	QWT_D(d);
	d->m_fixedColorRange = true;
	d->m_colorRangeMin = std::min(min, max);
	d->m_colorRangeMax = std::max(min, max);
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns to the automatic color range
 */
void Qwt3DWaterfall::resetColorRange()
{
	QWT_D(d);
	if (!d->m_fixedColorRange)
		return;
	d->m_fixedColorRange = false;
	d->m_ribbonDirty = true;
	d->m_outlineDirty = true;
	d->m_tubeDirty = true;
	itemChanged();
}

/**
 * @brief Returns true when a fixed color range is active
 * @return true after setColorRange(), false after resetColorRange()
 */
bool Qwt3DWaterfall::hasFixedColorRange() const
{
	QWT_DC(d);
	return d->m_fixedColorRange;
}

/**
 * @brief Returns the ribbon baseline
 * @return The fixed baseline, or the current amplitude minimum when unset
 */
double Qwt3DWaterfall::baseline() const
{
	QWT_DC(d);
	return d->m_fixedBaseline ? d->m_baseline : d->m_dataMin;
}

/**
 * @brief Sets the ribbon baseline
 * @param value The baseline y value
 */
void Qwt3DWaterfall::setBaseline(double value)
{
	QWT_D(d);
	if (d->m_fixedBaseline && d->m_baseline == value)
		return;
	d->m_fixedBaseline = true;
	d->m_baseline = value;
	d->recalculateRanges();
	d->m_ribbonDirty = true;
	itemChanged();
}

/**
 * @brief Lets the baseline follow the amplitude minimum again
 */
void Qwt3DWaterfall::resetBaseline()
{
	QWT_D(d);
	if (!d->m_fixedBaseline)
		return;
	d->m_fixedBaseline = false;
	d->recalculateRanges();
	d->m_ribbonDirty = true;
	itemChanged();
}

/**
 * @brief Returns the ribbon alpha
 * @return Alpha in [0, 1] (default 1)
 */
double Qwt3DWaterfall::opacity() const
{
	QWT_DC(d);
	return d->m_opacity;
}

/**
 * @brief Sets the ribbon alpha
 * @param alpha Alpha in [0, 1]; values outside are clamped
 * @details Alpha < 1 enables blended drawing. The slots are drawn from the
 *          oldest to the newest trace, which is the recommended front-to-back
 *          order for the default camera; view nearly parallel to the curtains
 *          can still produce interpenetration artifacts (see the docs).
 */
void Qwt3DWaterfall::setOpacity(double alpha)
{
	QWT_D(d);
	alpha = std::min(1.0, std::max(0.0, alpha));
	if (d->m_opacity == alpha)
		return;
	d->m_opacity = alpha;
	d->m_ribbonDirty = true;
	itemChanged();
}

/**
 * @brief Returns the outline color
 * @return Color of the RibbonMesh / Wireframe outline
 */
RGBA Qwt3DWaterfall::outlineColor() const
{
	QWT_DC(d);
	return d->m_outlineColor;
}

/**
 * @brief Sets the outline color
 * @param color Color of the RibbonMesh / Wireframe outline
 */
void Qwt3DWaterfall::setOutlineColor(RGBA color)
{
	QWT_D(d);
	d->m_outlineColor = color;
	d->m_outlineDirty = true;
	itemChanged();
}

/**
 * @brief Returns the outline line width
 * @return Line width in pixels (Lines-based styles only)
 */
double Qwt3DWaterfall::outlineWidth() const
{
	QWT_DC(d);
	return d->m_outlineWidth;
}

/**
 * @brief Sets the outline line width
 * @param width Line width in pixels (> 1 is not guaranteed in Core profile)
 */
void Qwt3DWaterfall::setOutlineWidth(double width)
{
	QWT_D(d);
	d->m_outlineWidth = width;
	itemChanged();
}

// ---------------------------------------------------------------------------
// Color range push / functor handling
// ---------------------------------------------------------------------------

/**
 * @brief Pushes the active color range into the data color functor
 * @details ByDepth pushes [0, traceCapacity()-1] so the colormap spans the
 *          whole window. ByAmplitude pushes the fixed range when active, the
 *          current amplitude range else. The functor stays a silent value
 *          object; the item drives it (same pattern as Qwt3DLine).
 */
void Qwt3DWaterfall::pushColorRange() const
{
	QWT_DC(d);
	if (!d->m_dataColor)
		return;

	double lo = 0.0, hi = 1.0;
	switch (d->m_colorMode) {
	case ByDepth:
		lo = 0.0;
		hi = (d->m_capacity > 1) ? d->m_capacity - 1.0 : 1.0;
		break;
	case ByAmplitude:
	case Solid:
		if (d->m_fixedColorRange) {
			lo = d->m_colorRangeMin;
			hi = d->m_colorRangeMax;
		} else {
			lo = d->m_dataMin;
			hi = d->m_dataMax;
		}
		break;
	}

	if (hi <= lo)
		hi = lo + 1.0;  // degenerate range guard for flat/empty data

	d->m_dataColor->setActiveRange(lo, hi);
}

/**
 * @brief Creates the default data color functor when none was set
 * @details ByAmplitude defaults to a Qwt3DColorMapColor reading the z
 *          coordinate (the amplitude axis), ByDepth to one reading y (the
 *          depth axis), so setColorMode(ByAmplitude) colors by amplitude with
 *          zero custom code. Solid needs no functor.
 */
void Qwt3DWaterfall::ensureDataColor()
{
	QWT_D(d);
	if (d->m_dataColor || d->m_colorMode == Solid)
		return;

	auto* cmap = new Qwt3DColorMapColor(QString("viridis"));
	// Amplitude lives on z (module convention), depth on y
	cmap->setSourceAxis(d->m_colorMode == ByAmplitude ? ColorFromZ : ColorFromY);
	d->m_dataColor = cmap;
}

// ---------------------------------------------------------------------------
// Qwt3DPlotItem interface
// ---------------------------------------------------------------------------

/**
 * @brief Returns the bounding hull of the waterfall
 * @return x from the bin values, y = [0, traceCount()-1] (depth),
 *         z = [min(amplitude, baseline), amplitude max]; degenerate to
 *         (0,0,0)-(0,0,0) when empty
 */
ParallelEpiped Qwt3DWaterfall::hull() const
{
	QWT_DC(d);
	return d->m_hull;
}

/**
 * @brief Populates the legend colors
 * @param[out] colors Legend color vector to fill
 * @details One waterfall is one item and contributes one legend gradient:
 *          the data color functor vector (with the active range pushed), or
 *          the solid color in Solid mode / before a functor exists.
 */
void Qwt3DWaterfall::populateLegendColors(ColorVector& colors) const
{
	QWT_DC(d);
	if (d->m_colorMode != Solid && d->m_dataColor) {
		pushColorRange();
		d->m_dataColor->createVector(colors);
	} else {
		colors.push_back(d->m_solidColor);
	}
}

// ---------------------------------------------------------------------------
// GL rendering
// ---------------------------------------------------------------------------

/**
 * @brief Builds the ribbon fill VBO
 * @details One GL_TRIANGLE_STRIP per trace slot: for every bin a baseline and
 *          a curve vertex, both colored with the curve value's color so each
 *          curtain column reads as one amplitude band. Slots are stored
 *          oldest first and drawn in that order (stable painter's order for
 *          the blending case).
 *
 * Upload budget: capacity * bins * 28 bytes per rebuild (every pushTrace
 * rebuilds the whole window because all slots shift). At the target workload
 * (<= 128 traces * 512 bins) this stays well below the measured budget.
 * Optimization channel (NOT implemented, measure first): when
 * capacity > 128 and bins > 1024 become a bottleneck, switch to one draw call
 * per slot with the row z provided by a private shader uniform, then only
 * glBufferSubData the newest row each frame.
 */
void Qwt3DWaterfall::buildVBO()
{
	QWT_D(d);
	d->m_ribbonVertexCount = 0;

	if (d->m_style != Ribbon && d->m_style != RibbonMesh)
		return;

	const int M = d->m_samplesPerTrace;
	if (d->m_count <= 0 || M <= 0)
		return;

	ensureDataColor();
	if (d->m_colorMode != Solid)
		pushColorRange();

	const double baseZ = d->m_fixedBaseline ? d->m_baseline : d->m_dataMin;
	const bool useFunctor = (d->m_colorMode != Solid) && d->m_dataColor;

	QVector<WaterfallVertex> vertices;
	vertices.reserve(d->m_count * 2 * M);
	for (int i = 0; i < d->m_count; ++i) {
		const float z = static_cast< float >(
			d->m_depthOrder == NewestInFront ? i : d->m_count - 1 - i);
		const QVector<double>& trace = d->m_traces[ i ];
		for (int j = 0; j < M; ++j) {
			const double x = d->m_bins.value(j, double(j));
			const double v = trace[ j ];

			QVector4D col(1.0f, 1.0f, 1.0f, 1.0f);
			if (useFunctor) {
				const RGBA c = (*d->m_dataColor)(x, z, v);
				col = QVector4D(static_cast< float >(c.r),
								static_cast< float >(c.g),
								static_cast< float >(c.b),
								static_cast< float >(c.a * d->m_opacity));
			} else {
				col = QVector4D(static_cast< float >(d->m_solidColor.r),
								static_cast< float >(d->m_solidColor.g),
								static_cast< float >(d->m_solidColor.b),
								static_cast< float >(d->m_solidColor.a * d->m_opacity));
			}

			WaterfallVertex bv;
			bv.position = QVector3D(static_cast< float >(x), z, static_cast< float >(baseZ));
			bv.color = col;
			vertices.append(bv);

			WaterfallVertex tv;
			tv.position = QVector3D(static_cast< float >(x), z, static_cast< float >(v));
			tv.color = col;
			vertices.append(tv);
		}
	}

	d->m_ribbonVertexCount = static_cast< int >(vertices.size());
	if (vertices.isEmpty())
		return;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_ribbonVAO.isCreated())
		d->m_ribbonVAO.create();
	d->m_ribbonVAO.bind();

	// VBO (position + color, 28-byte stride matching the polygon shader)
	if (!d->m_ribbonBuffer.isCreated())
		d->m_ribbonBuffer.create();
	d->m_ribbonBuffer.bind();
	d->m_ribbonBuffer.allocate(vertices.constData(),
							   static_cast< int >(vertices.size() * sizeof(WaterfallVertex)));

	const int stride = sizeof(WaterfallVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));

	d->m_ribbonVAO.release();
}

/**
 * @brief Builds the outline VBO
 * @details One GL_LINE_STRIP per trace slot along the curve. Used by the
 *          RibbonMesh (fill + outline) and Wireframe (outline only) styles.
 */
void Qwt3DWaterfall::buildOutlineVBO()
{
	QWT_D(d);
	d->m_outlineVertexCount = 0;

	if (d->m_style != RibbonMesh && d->m_style != Wireframe)
		return;

	const int M = d->m_samplesPerTrace;
	if (d->m_count <= 0 || M <= 0)
		return;

	const QVector4D col(static_cast< float >(d->m_outlineColor.r),
						static_cast< float >(d->m_outlineColor.g),
						static_cast< float >(d->m_outlineColor.b),
						static_cast< float >(d->m_outlineColor.a));

	QVector<WaterfallVertex> vertices;
	vertices.reserve(d->m_count * M);
	for (int i = 0; i < d->m_count; ++i) {
		const float z = static_cast< float >(
			d->m_depthOrder == NewestInFront ? i : d->m_count - 1 - i);
		const QVector<double>& trace = d->m_traces[ i ];
		for (int j = 0; j < M; ++j) {
			const double x = d->m_bins.value(j, double(j));
			WaterfallVertex v;
			v.position = QVector3D(static_cast< float >(x), z,
								   static_cast< float >(trace[ j ]));
			v.color = col;
			vertices.append(v);
		}
	}

	d->m_outlineVertexCount = static_cast< int >(vertices.size());
	if (vertices.isEmpty())
		return;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_outlineVAO.isCreated())
		d->m_outlineVAO.create();
	d->m_outlineVAO.bind();

	// VBO (position + color, 28-byte stride matching the line shader)
	if (!d->m_outlineBuffer.isCreated())
		d->m_outlineBuffer.create();
	d->m_outlineBuffer.bind();
	d->m_outlineBuffer.allocate(vertices.constData(),
								static_cast< int >(vertices.size() * sizeof(WaterfallVertex)));

	const int stride = sizeof(WaterfallVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));

	d->m_outlineVAO.release();
}

/**
 * @brief Builds the tube VBO/EBO
 * @details Each trace is swept with a view-circular cross-section
 *          (parallel-transport framing, per-axis radius = 0.5% of the hull
 *          extents, 6 ring segments), rendered with the surface shader (lit).
 *          Dense traces are decimated to at most 129 ring stations to bound
 *          the vertex/index count. Colors follow the color mode at the curve
 *          sample points.
 */
void Qwt3DWaterfall::buildTubeVBO()
{
	QWT_D(d);
	d->m_tubeIndexCount = 0;

	if (d->m_style != Tube)
		return;

	const int M = d->m_samplesPerTrace;
	if (d->m_count <= 0 || M < 2)
		return;

	ensureDataColor();
	if (d->m_colorMode != Solid)
		pushColorRange();

	// Per-axis radius: a common fraction c of each hull extent, so the cross
	// section reads as a circle under the plot's per-axis normalization. c is
	// capped so the depth radius stays below half a slot (the trace spacing
	// is one slot): without the cap, dense windows fuse into a single blob.
	const Triple dt = d->m_hull.maxVertex - d->m_hull.minVertex;
	const double c = qMin(0.005, 0.4 / qMax(1.0, double(d->m_count - 1)));
	const QVector3D radius(static_cast< float >(c * (dt.x > 1e-9 ? dt.x : 1.0)),
						   static_cast< float >(c * (dt.y > 1e-9 ? dt.y : 1.0)),
						   static_cast< float >(c * (dt.z > 1e-9 ? dt.z : 1.0)));
	const int segments = 6;

	// Ring stations per trace: decimate dense traces (tubes smooth out the
	// difference) so the vertex/index count - the Tube style's real cost -
	// stays bounded. The last bin is always kept.
	const int binStride = qMax(1, M / 128);

	const bool useFunctor = (d->m_colorMode != Solid) && d->m_dataColor;
	QVector<WaterfallTubeVertex> vertices;
	QVector<unsigned int> indices;
	for (int i = 0; i < d->m_count; ++i) {
		const float z = static_cast< float >(
			d->m_depthOrder == NewestInFront ? i : d->m_count - 1 - i);
		const QVector<double>& trace = d->m_traces[ i ];

		QVector<QVector3D> pts;
		QVector<QVector4D> cols;
		for (int j = 0; j < M; j += binStride) {
			const double x = d->m_bins.value(j, double(j));
			const double v = trace[ j ];
			pts.append(QVector3D(static_cast< float >(x), z, static_cast< float >(v)));
			RGBA c = d->m_solidColor;
			if (useFunctor)
				c = (*d->m_dataColor)(x, z, v);
			cols.append(QVector4D(static_cast< float >(c.r),
								  static_cast< float >(c.g),
								  static_cast< float >(c.b),
								  static_cast< float >(c.a)));
		}
		if ((M - 1) % binStride != 0) {
			const double x = d->m_bins.value(M - 1, double(M - 1));
			const double v = trace[ M - 1 ];
			pts.append(QVector3D(static_cast< float >(x), z, static_cast< float >(v)));
			RGBA c = d->m_solidColor;
			if (useFunctor)
				c = (*d->m_dataColor)(x, z, v);
			cols.append(QVector4D(static_cast< float >(c.r),
								  static_cast< float >(c.g),
								  static_cast< float >(c.b),
								  static_cast< float >(c.a)));
		}
		appendTubeGeometry(pts, cols, radius, segments, vertices, indices);
	}

	d->m_tubeIndexCount = static_cast< int >(indices.size());
	if (vertices.isEmpty() || indices.isEmpty())
		return;

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	if (!d->m_tubeVAO.isCreated())
		d->m_tubeVAO.create();
	d->m_tubeVAO.bind();

	// VBO (position + normal + color, 40-byte stride matching the surface shader)
	if (!d->m_tubeVertexBuffer.isCreated())
		d->m_tubeVertexBuffer.create();
	d->m_tubeVertexBuffer.bind();
	d->m_tubeVertexBuffer.allocate(vertices.constData(),
								   static_cast< int >(vertices.size() * sizeof(WaterfallTubeVertex)));

	const int stride = sizeof(WaterfallTubeVertex);
	f->glEnableVertexAttribArray(0);
	f->glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, nullptr);
	f->glEnableVertexAttribArray(1);
	f->glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(sizeof(QVector3D)));
	f->glEnableVertexAttribArray(2);
	f->glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, stride,
							 reinterpret_cast<void*>(2 * sizeof(QVector3D)));

	// EBO (side indices)
	if (!d->m_tubeIndexBuffer.isCreated())
		d->m_tubeIndexBuffer.create();
	d->m_tubeIndexBuffer.bind();
	d->m_tubeIndexBuffer.allocate(indices.constData(),
								  static_cast< int >(indices.size() * sizeof(unsigned int)));

	d->m_tubeVAO.release();
}

void Qwt3DWaterfall::draw()
{
	QWT_D(d);

	if (!plot() || !plot()->initializedGL())
		return;

	const int M = d->m_samplesPerTrace;
	if (d->m_count <= 0 || M <= 0)
		return;

	if (d->m_ribbonDirty) {
		buildVBO();
		d->m_ribbonDirty = false;
	}
	if (d->m_outlineDirty) {
		buildOutlineVBO();
		d->m_outlineDirty = false;
	}
	if (d->m_tubeDirty) {
		buildTubeVBO();
		d->m_tubeDirty = false;
	}

	QOpenGLFunctions* f = QOpenGLContext::currentContext()->functions();
	if (!f)
		return;

	const QMatrix4x4 mv = plot()->modelViewMatrix();
	const QMatrix4x4 proj = plot()->projectionMatrix();

	const bool hasFill = (d->m_style == Ribbon || d->m_style == RibbonMesh);
	const bool hasOutline = (d->m_style == RibbonMesh || d->m_style == Wireframe);
	const bool blending = hasFill && d->m_opacity < 1.0;

	// 1. Ribbon fill (oldest slot first: stable painter's order when blending)
	if (hasFill && d->m_ribbonVertexCount > 0) {
		QOpenGLShaderProgram* sh = plot()->polygonShader();
		if (sh) {
			if (blending) {
				f->glEnable(GL_BLEND);
				f->glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			}
			sh->bind();
			sh->setUniformValue("uModelView", mv);
			sh->setUniformValue("uProjection", proj);
			d->m_ribbonVAO.bind();
			const int perSlot = 2 * M;
			for (int i = 0; i < d->m_count; ++i)
				f->glDrawArrays(GL_TRIANGLE_STRIP, i * perSlot, perSlot);
			d->m_ribbonVAO.release();
			sh->release();
			if (blending)
				f->glDisable(GL_BLEND);
		}
	}

	// 2. Tube (lit, opaque)
	if (d->m_style == Tube && d->m_tubeIndexCount > 0) {
		if (!d->m_tubeShaderInitialized) {
			d->m_tubeShader.addShaderFromSourceFile(
				QOpenGLShader::Vertex, ":/shaders/surface.vert");
			d->m_tubeShader.addShaderFromSourceFile(
				QOpenGLShader::Fragment, ":/shaders/surface.frag");
			if (!d->m_tubeShader.link())
				return;
			d->m_tubeShaderInitialized = true;
		}
		d->m_tubeShader.bind();
		d->m_tubeShader.setUniformValue("uModelView", mv);
		d->m_tubeShader.setUniformValue("uProjection", proj);
		d->m_tubeShader.setUniformValue("uNormalMatrix", mv.normalMatrix());
		const bool useLighting = plot()->lightingEnabled();
		d->m_tubeShader.setUniformValue("uUseLighting", useLighting);
		if (useLighting) {
			d->m_tubeShader.setUniformValue("uLightPos", QVector3D(0.0f, 0.0f, 10.0f));
			d->m_tubeShader.setUniformValue("uLightColor", QVector3D(1.0f, 1.0f, 1.0f));
			d->m_tubeShader.setUniformValue("uShininess", 32.0f);
		}
		d->m_tubeShader.setUniformValue("uUseOverrideColor", false);
		d->m_tubeVAO.bind();
		f->glDrawElements(GL_TRIANGLES, d->m_tubeIndexCount, GL_UNSIGNED_INT, nullptr);
		d->m_tubeVAO.release();
		d->m_tubeShader.release();
	}

	// 3. Outline on top (fixed order, independent of the item z value)
	if (hasOutline && d->m_outlineVertexCount > 0) {
		QOpenGLShaderProgram* sh = plot()->lineShader();
		if (sh) {
			sh->bind();
			sh->setUniformValue("uModelView", mv);
			sh->setUniformValue("uProjection", proj);
			f->glLineWidth(static_cast< float >(d->m_outlineWidth));
			d->m_outlineVAO.bind();
			for (int i = 0; i < d->m_count; ++i)
				f->glDrawArrays(GL_LINE_STRIP, i * M, M);
			d->m_outlineVAO.release();
			sh->release();
		}
	}
}

/**
 * @brief Runtime type information
 * @return Rtti_Plot3DWaterfall (= 1004)
 */
int Qwt3DWaterfall::rtti() const
{
	return Rtti_Plot3DWaterfall;
}

/*** End of inlined file: qwt3d_waterfall.cpp ***/


/*** Start of inlined file: qwt3d_serialize.cpp ***/
#include <QDataStream>
#include <vector>

// ============================================================
// Triple 序列化
// ============================================================

/**
 * @brief 序列化 Triple 到数据流
 * @param[out] out 数据流
 * @param[in] t Triple 值
 * @details 直接写入 x / y / z 三个 double 值，无魔数校验（简单值类型）。
 */
QDataStream& operator<<(QDataStream& out, const Triple& t)
{
	out << t.x << t.y << t.z;
	return out;
}

/**
 * @brief 从数据流反序列化 Triple
 * @param[in] in 数据流
 * @param[out] t Triple 值
 */
QDataStream& operator>>(QDataStream& in, Triple& t)
{
	in >> t.x >> t.y >> t.z;
	return in;
}

// ============================================================
// RGBA 序列化
// ============================================================

/**
 * @brief 序列化 RGBA 到数据流
 * @param[out] out 数据流
 * @param[in] c RGBA 值
 * @details 直接写入 r / g / b / a 四个 double 值。
 */
QDataStream& operator<<(QDataStream& out, const RGBA& c)
{
	out << c.r << c.g << c.b << c.a;
	return out;
}

/**
 * @brief 从数据流反序列化 RGBA
 * @param[in] in 数据流
 * @param[out] c RGBA 值
 */
QDataStream& operator>>(QDataStream& in, RGBA& c)
{
	in >> c.r >> c.g >> c.b >> c.a;
	return in;
}

// ============================================================
// ParallelEpiped 序列化
// ============================================================

/**
 * @brief 序列化 ParallelEpiped 到数据流
 * @param[out] out 数据流
 * @param[in] p ParallelEpiped 值
 * @details 通过 Triple 的 operator<< 序列化 minVertex 和 maxVertex。
 */
QDataStream& operator<<(QDataStream& out, const ParallelEpiped& p)
{
	out << p.minVertex << p.maxVertex;
	return out;
}

/**
 * @brief 从数据流反序列化 ParallelEpiped
 * @param[in] in 数据流
 * @param[out] p ParallelEpiped 值
 */
QDataStream& operator>>(QDataStream& in, ParallelEpiped& p)
{
	in >> p.minVertex >> p.maxVertex;
	return in;
}

// ============================================================
// Qwt3DFunctionData 序列化
// ============================================================

/**
 * @brief 序列化 Qwt3DFunctionData 到数据流
 * @param[out] out 数据流
 * @param[in] d 函数数据
 * @details 格式：version(quint32) + magic(quint32) + columns(uint) + rows(uint)
 *          + minx(double) + maxx(double) + miny(double) + maxy(double)
 *          + magic2(quint32) + z_vector_size(quint32) + z_data(double*) + magic3(quint32)
 *          z 矩阵（z[row][column]）以嵌套 vector 结构写入：先写外层大小（rows），
 *          再逐行写入列数（rowSize）+ 该行的 double 值。
 */
QDataStream& operator<<(QDataStream& out, const Qwt3DFunctionData& d)
{
	out << static_cast<quint32>(qwt3d_serialize_version) << qwt3d_magic_mark;
	out << static_cast<quint32>(d.columns) << static_cast<quint32>(d.rows);
	out << d.minx << d.maxx << d.miny << d.maxy;
	out << qwt3d_magic_mark2;

	// 写入 z 矩阵数据
	quint32 totalSize = static_cast<quint32>(d.z.size());
	out << totalSize;
	for (const auto& row : d.z) {
		quint32 rowSize = static_cast<quint32>(row.size());
		out << rowSize;
		for (double val : row) {
			out << val;
		}
	}
	out << qwt3d_magic_mark3;
	return out;
}

/**
 * @brief 从数据流反序列化 Qwt3DFunctionData
 * @param[in] in 数据流
 * @param[out] d 函数数据
 * @details 读取格式见 operator<< 的注释。遇到魔数不匹配时设置 ReadCorruptData 状态。
 */
QDataStream& operator>>(QDataStream& in, Qwt3DFunctionData& d)
{
	quint32 version;
	quint32 magic;
	in >> version >> magic;
	if (qwt3d_magic_mark != magic || version != qwt3d_serialize_version) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}

	quint32 columns;
	quint32 rows;
	in >> columns >> rows;
	d.columns = columns;
	d.rows = rows;
	in >> d.minx >> d.maxx >> d.miny >> d.maxy;

	quint32 magic2;
	in >> magic2;
	if (qwt3d_magic_mark2 != magic2) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}

	quint32 totalSize;
	in >> totalSize;
	d.z.clear();
	d.z.resize(totalSize);
	for (auto& row : d.z) {
		quint32 rowSize;
		in >> rowSize;
		row.resize(rowSize);
		for (auto& val : row) {
			in >> val;
		}
	}

	quint32 magic3;
	in >> magic3;
	if (qwt3d_magic_mark3 != magic3) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}
	return in;
}

// ============================================================
// Qwt3DParametricData 序列化
// ============================================================

/**
 * @brief 序列化 Qwt3DParametricData 到数据流
 * @param[out] out 数据流
 * @param[in] d 参数曲面数据
 * @details 格式：version(quint32) + magic(quint32) + columns(uint) + rows(uint)
 *          + uperiodic(bool) + vperiodic(bool) + magic2(quint32)
 *          + vertices_vector_size(quint32) + vertices_data(Triple*) + magic3(quint32)
 *          vertices 矩阵（vertices[row][column]）以嵌套 vector 结构写入：先写外层大小（rows），
 *          再逐行写入列数（rowSize）+ 该行的 Triple 值（通过 Triple operator<<）。
 */
QDataStream& operator<<(QDataStream& out, const Qwt3DParametricData& d)
{
	out << static_cast<quint32>(qwt3d_serialize_version) << qwt3d_magic_mark;
	out << static_cast<quint32>(d.columns) << static_cast<quint32>(d.rows);
	out << d.uperiodic << d.vperiodic;
	out << qwt3d_magic_mark2;

	// 写入 vertices 矩阵数据
	quint32 totalSize = static_cast<quint32>(d.vertices.size());
	out << totalSize;
	for (const auto& row : d.vertices) {
		quint32 rowSize = static_cast<quint32>(row.size());
		out << rowSize;
		for (const Triple& t : row) {
			out << t;
		}
	}
	out << qwt3d_magic_mark3;
	return out;
}

/**
 * @brief 从数据流反序列化 Qwt3DParametricData
 * @param[in] in 数据流
 * @param[out] d 参数曲面数据
 */
QDataStream& operator>>(QDataStream& in, Qwt3DParametricData& d)
{
	quint32 version;
	quint32 magic;
	in >> version >> magic;
	if (qwt3d_magic_mark != magic || version != qwt3d_serialize_version) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}

	quint32 columns;
	quint32 rows;
	in >> columns >> rows;
	d.columns = columns;
	d.rows = rows;
	in >> d.uperiodic >> d.vperiodic;

	quint32 magic2;
	in >> magic2;
	if (qwt3d_magic_mark2 != magic2) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}

	quint32 totalSize;
	in >> totalSize;
	d.vertices.clear();
	d.vertices.resize(totalSize);
	for (auto& row : d.vertices) {
		quint32 rowSize;
		in >> rowSize;
		row.resize(rowSize);
		for (auto& t : row) {
			in >> t;
		}
	}

	quint32 magic3;
	in >> magic3;
	if (qwt3d_magic_mark3 != magic3) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}
	return in;
}

// ============================================================
// Qwt3DTheme 序列化
// ============================================================

/**
 * @brief 序列化 Qwt3DTheme 到数据流
 * @param[out] out 数据流
 * @param[in] theme 主题对象
 * @details 序列化全部 21 个属性。格式：
 *          version(quint32) + magic(quint32)
 *          + backgroundColor(RGBA)
 *          + meshColor(RGBA) + meshLineWidth(double) + smoothMesh(bool)
 *          + dataColorPreset(QString)
 *          + axesColor(RGBA) + numberColor(RGBA) + labelColor(RGBA)
 *          + gridLinesColor(RGBA) + interiorGridLinesColor(RGBA)
 *          + interiorGridMajorWidth(double) + interiorGridMinorWidth(double)
 *          + titleColor(RGBA) + titleFontFamily(QString) + titleFontSize(int) + titleFontBold(bool)
 *          + lightingPreset(int) + shading(int) + plotStyle(int)
 *          + shininess(double) + specularIntensity(double)
 *          + magic2(quint32)
 *          枚举类型（LightingPreset / SHADINGSTYLE / PLOTSTYLE）以 int 序列化。
 */
QDataStream& operator<<(QDataStream& out, const Qwt3DTheme& theme)
{
	out << static_cast<quint32>(qwt3d_serialize_version) << qwt3d_magic_mark;

	// Background
	out << theme.backgroundColor();

	// Mesh
	out << theme.meshColor() << theme.meshLineWidth() << theme.smoothMesh();

	// Data Color
	out << theme.dataColorPreset();

	// Coordinate System
	out << theme.axesColor() << theme.numberColor() << theme.labelColor()
		<< theme.gridLinesColor() << theme.interiorGridLinesColor()
		<< theme.interiorGridMajorWidth() << theme.interiorGridMinorWidth();

	// Title
	out << theme.titleColor() << theme.titleFontFamily()
		<< static_cast<qint32>(theme.titleFontSize()) << theme.titleFontBold();

	// Lighting
	out << static_cast<qint32>(theme.lightingPreset());

	// Shading
	out << static_cast<qint32>(theme.shading());

	// Plot Style
	out << static_cast<qint32>(theme.plotStyle());

	// Material
	out << theme.shininess() << theme.specularIntensity();

	out << qwt3d_magic_mark2;
	return out;
}

/**
 * @brief 从数据流反序列化 Qwt3DTheme
 * @param[in] in 数据流
 * @param[out] theme 主题对象
 * @details 读取格式见 operator<< 的注释。枚举值通过临时 qint32 读取后 static_cast 转换。
 *          魔数不匹配时设置 QDataStream::ReadCorruptData 状态。
 */
QDataStream& operator>>(QDataStream& in, Qwt3DTheme& theme)
{
	quint32 version;
	quint32 magic;
	in >> version >> magic;
	if (qwt3d_magic_mark != magic || version != qwt3d_serialize_version) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}

	RGBA rgba;
	double dval;
	bool bval;
	QString sval;
	qint32 ival;

	// Background
	in >> rgba;
	theme.setBackgroundColor(rgba);

	// Mesh
	in >> rgba;
	theme.setMeshColor(rgba);
	in >> dval;
	theme.setMeshLineWidth(dval);
	in >> bval;
	theme.setSmoothMesh(bval);

	// Data Color
	in >> sval;
	theme.setDataColorPreset(sval);

	// Coordinate System
	in >> rgba;
	theme.setAxesColor(rgba);
	in >> rgba;
	theme.setNumberColor(rgba);
	in >> rgba;
	theme.setLabelColor(rgba);
	in >> rgba;
	theme.setGridLinesColor(rgba);
	in >> rgba;
	theme.setInteriorGridLinesColor(rgba);
	in >> dval;
	theme.setInteriorGridMajorWidth(dval);
	in >> dval;
	theme.setInteriorGridMinorWidth(dval);

	// Title
	in >> rgba;
	theme.setTitleColor(rgba);
	in >> sval;
	theme.setTitleFontFamily(sval);
	in >> ival;
	theme.setTitleFontSize(ival);
	in >> bval;
	theme.setTitleFontBold(bval);

	// Lighting
	in >> ival;
	theme.setLightingPreset(static_cast<Qwt3DTheme::LightingPreset>(ival));

	// Shading
	in >> ival;
	theme.setShading(static_cast<SHADINGSTYLE>(ival));

	// Plot Style
	in >> ival;
	theme.setPlotStyle(static_cast<PLOTSTYLE>(ival));

	// Material
	in >> dval;
	theme.setShininess(dval);
	in >> dval;
	theme.setSpecularIntensity(dval);

	quint32 magic2;
	in >> magic2;
	if (qwt3d_magic_mark2 != magic2) {
		in.setStatus(QDataStream::ReadCorruptData);
		return in;
	}
	return in;
}

/*** End of inlined file: qwt3d_serialize.cpp ***/


/*** Start of inlined file: qwt3d_io_gl2ps.cpp ***/
#if defined(_MSC_VER) /* MSVC Compiler */
#pragma warning(disable : 4786)
#endif

#include <ctime>

#include <QOpenGLContext>
#include <QOpenGLFunctions>

// GL types are provided by gl2ps.h which includes <GL/gl.h>

class Qwt3DVectorWriter::PrivateData
{
	QWT_DECLARE_PUBLIC(Qwt3DVectorWriter)

public:
	PrivateData(Qwt3DVectorWriter* q)
		: q_ptr(q)
		, m_gl2psFormat(GL2PS_EPS)
		, m_formatError(false)
#ifdef GL2PS_HAVE_ZLIB
		, m_compressed(true)
#else
		, m_compressed(false)
#endif
		, m_sortMode(Qwt3DVectorWriter::SIMPLESORT)
		, m_landscape(Qwt3DVectorWriter::AUTO)
		, m_textMode(Qwt3DVectorWriter::PIXEL)
	{
	}

	GLint m_gl2psFormat;
	bool m_formatError;
	bool m_compressed;
	Qwt3DVectorWriter::SORTMODE m_sortMode;
	Qwt3DVectorWriter::LANDSCAPEMODE m_landscape;
	Qwt3DVectorWriter::TEXTMODE m_textMode;
	QString m_texFname;
};

Qwt3DVectorWriter::Qwt3DVectorWriter() : QWT_PIMPL_CONSTRUCT
{
}

Qwt3DVectorWriter::~Qwt3DVectorWriter() = default;

Qwt3DIO::Functor* Qwt3DVectorWriter::clone() const
{
	auto* copy = new Qwt3DVectorWriter();
	QWT_DC(d);
	auto* copyD          = copy->d_func();
	copyD->m_gl2psFormat = d->m_gl2psFormat;
	copyD->m_formatError = d->m_formatError;
	copyD->m_compressed  = d->m_compressed;
	copyD->m_sortMode    = d->m_sortMode;
	copyD->m_landscape   = d->m_landscape;
	copyD->m_textMode    = d->m_textMode;
	copyD->m_texFname    = d->m_texFname;
	return copy;
}

void Qwt3DVectorWriter::setLandscape(LANDSCAPEMODE val)
{
	QWT_D(d);
	d->m_landscape = val;
}

Qwt3DVectorWriter::LANDSCAPEMODE Qwt3DVectorWriter::landscape() const
{
	QWT_DC(d);
	return d->m_landscape;
}

void Qwt3DVectorWriter::setSortMode(SORTMODE val)
{
	QWT_D(d);
	d->m_sortMode = val;
}

Qwt3DVectorWriter::SORTMODE Qwt3DVectorWriter::sortMode() const
{
	QWT_DC(d);
	return d->m_sortMode;
}

void Qwt3DVectorWriter::setTextMode(TEXTMODE val, QString fname)
{
	QWT_D(d);
	d->m_textMode = val;
	d->m_texFname = (fname.isEmpty()) ? QString("") : fname;
}

Qwt3DVectorWriter::TEXTMODE Qwt3DVectorWriter::textMode() const
{
	QWT_DC(d);
	return d->m_textMode;
}

#ifdef GL2PS_HAVE_ZLIB
void Qwt3DVectorWriter::setCompressed(bool val)
{
	QWT_D(d);
	d->m_compressed = val;
}
#else
void Qwt3DVectorWriter::setCompressed(bool)
{
	QWT_D(d);
	d->m_compressed = false;
}
#endif

bool Qwt3DVectorWriter::compressed() const
{
	QWT_DC(d);
	return d->m_compressed;
}

bool Qwt3DVectorWriter::setFormat(QString const& format)
{
	QWT_D(d);
	if (format == QString("EPS")) {
		d->m_gl2psFormat = GL2PS_EPS;
	} else if (format == QString("PS")) {
		d->m_gl2psFormat = GL2PS_PS;
	} else if (format == QString("PDF")) {
		d->m_gl2psFormat = GL2PS_PDF;
	} else if (format == QString("SVG")) {
		d->m_gl2psFormat = GL2PS_SVG;
	} else if (format == QString("PGF")) {
		d->m_gl2psFormat = GL2PS_PGF;
	}
#ifdef GL2PS_HAVE_ZLIB
	else if (format == QString("EPS_GZ")) {
		d->m_gl2psFormat = GL2PS_EPS;
	} else if (format == QString("PS_GZ")) {
		d->m_gl2psFormat = GL2PS_PS;
	}
#endif
	else {
		d->m_formatError = true;
		return false;
	}
	d->m_formatError = false;
	return true;
}

/**
 * @brief Performs actual vector output via gl2ps
 * @details gl2ps relies on the Compatibility Profile GL state.
 *          In the modernized renderer, the GL matrix stack is not used,
 *          so gl2ps output may not reflect the correct transformation.
 *          This is a known limitation; full gl2ps modernization requires
 *          generating vector output from VBO vertex data directly.
 */
bool Qwt3DVectorWriter::operator()(Qwt3DPlot* plot, QString const& fname)
{
	QWT_D(d);
	if (d->m_formatError)
		return false;

	plot->makeCurrent();

	GLint bufsize = 0, state = GL2PS_OVERFLOW;
	GLint viewport[ 4 ];

	glGetIntegerv(GL_VIEWPORT, viewport);

	GLint options = GL2PS_SIMPLE_LINE_OFFSET | GL2PS_SILENT | GL2PS_DRAW_BACKGROUND | GL2PS_OCCLUSION_CULL | GL2PS_BEST_ROOT;

	if (d->m_compressed)
		options |= GL2PS_COMPRESS;

	switch (d->m_landscape) {
	case Qwt3DVectorWriter::AUTO:
		if (viewport[ 2 ] - viewport[ 0 ] > viewport[ 3 ] - viewport[ 0 ])
			options |= GL2PS_LANDSCAPE;
		break;
	case Qwt3DVectorWriter::ON:
		options |= GL2PS_LANDSCAPE;
		break;
	default:
		break;
	}

	int sortmode = GL2PS_SIMPLE_SORT;
	switch (d->m_sortMode) {
	case Qwt3DVectorWriter::NOSORT:
		sortmode = GL2PS_NO_SORT;
		break;
	case Qwt3DVectorWriter::SIMPLESORT:
		sortmode = GL2PS_SIMPLE_SORT;
		break;
	case Qwt3DVectorWriter::BSPSORT:
		sortmode = GL2PS_BSP_SORT;
		break;
	default:
		break;
	}

	switch (d->m_textMode) {
	case NATIVE:
		Qwt3DLabel::useDeviceFonts(true);
		break;
	case PIXEL:
		Qwt3DLabel::useDeviceFonts(false);
		break;
	case TEX:
		options |= GL2PS_NO_PIXMAP | GL2PS_NO_TEXT;
		break;
	default:
		break;
	}

	QString version = QString::number(QWT_VERSION_MAJ) + "." + QString::number(QWT_VERSION_MIN) + "."
					  + QString::number(QWT_VERSION_PAT);

	QString producer = QString("QwtPlot3D ") + version + " (beta)";

	FILE* fp = fopen(QWT3DLOCAL8BIT(fname), "wb");
	if (!fp) {
		Qwt3DLabel::useDeviceFonts(false);
		return false;
	}
	while (state == GL2PS_OVERFLOW) {
		bufsize += 2 * 1024 * 1024;
		gl2psBeginPage("---",
					   QWT3DLOCAL8BIT(producer),
					   viewport,
					   d->m_gl2psFormat,
					   sortmode,
					   options,
					   GL_RGBA,
					   0,
					   nullptr,
					   0,
					   0,
					   0,
					   bufsize,
					   fp,
					   QWT3DLOCAL8BIT(fname));

		plot->grabFramebuffer();
		state = gl2psEndPage();
	}
	fclose(fp);

	if (d->m_textMode == TEX) {
		QString fn = (d->m_texFname.isEmpty()) ? fname + ".tex" : d->m_texFname;

		fp = fopen(QWT3DLOCAL8BIT(fn), "wb");
		if (!fp) {
			Qwt3DLabel::useDeviceFonts(false);
			return false;
		}
		Qwt3DLabel::useDeviceFonts(true);
		options &= ~GL2PS_NO_PIXMAP & ~GL2PS_NO_TEXT;
		state = GL2PS_OVERFLOW;
		while (state == GL2PS_OVERFLOW) {
			bufsize += 2 * 1024 * 1024;
			gl2psBeginPage("---",
						   QWT3DLOCAL8BIT(producer),
						   viewport,
						   GL2PS_TEX,
						   sortmode,
						   options,
						   GL_RGBA,
						   0,
						   nullptr,
						   0,
						   0,
						   0,
						   bufsize,
						   fp,
						   QWT3DLOCAL8BIT(fn));

			plot->update();
			state = gl2psEndPage();
		}
		fclose(fp);
	}

	Qwt3DLabel::useDeviceFonts(false);

	return true;
}

/**
 * @brief Emits interleaved vertices as an immediate mode primitive for the vector export
 * @details See the declaration in the header for the motivation. The vertices
 *          are transformed by the same matrices the shaders use, but on the
 *          CPU, and submitted through the fixed-function pipeline - whose
 *          matrices stay at their defaults, so glVertex4f() receives clip
 *          coordinates and the feedback buffer records exactly the window
 *          coordinates the shader based pass would have produced.
 *
 *          GL_CULL_FACE and GL_LIGHTING are disabled for the capture (the
 *          feedback replay must see every triangle, and the per vertex color
 *          is the final one) and restored afterwards.
 */
void qwt3dEmitVerticesForVectorExport(unsigned int mode,
									  const float* vertices,
									  int vertexCount,
									  const unsigned int* indices,
									  int indexCount,
									  const float* overrideColor,
									  const float* modelView,
									  const float* projection)
{
	if (!vertices || vertexCount <= 0)
		return;

	// projection * modelView in column major layout
	float mvp[ 16 ];
	for (int col = 0; col < 4; ++col) {
		for (int row = 0; row < 4; ++row) {
			float sum = 0.0f;
			for (int k = 0; k < 4; ++k)
				sum += projection[ k * 4 + row ] * modelView[ col * 4 + k ];
			mvp[ col * 4 + row ] = sum;
		}
	}

	// the fixed-function pipeline must be active (the shader path never
	// publishes its colors to the feedback buffer). <GL/gl.h> as pulled in by
	// gl2ps.h only declares GL 1.1, so the wrapper is used for the two
	// non-1.1 entry points.
	if (QOpenGLContext* context = QOpenGLContext::currentContext()) {
		QOpenGLFunctions* f = context->functions();
		f->glUseProgram(0);
		for (unsigned int i = 0; i < 3; ++i)
			f->glDisableVertexAttribArray(i);
	}

	const GLboolean cullFace = glIsEnabled(GL_CULL_FACE);
	const GLboolean lighting = glIsEnabled(GL_LIGHTING);
	if (cullFace)
		glDisable(GL_CULL_FACE);
	if (lighting)
		glDisable(GL_LIGHTING);

	const int count = (indices && indexCount > 0) ? indexCount : vertexCount;

	glBegin(mode);
	for (int i = 0; i < count; ++i) {
		int vi = indices ? static_cast< int >(indices[ i ]) : i;
		if (vi < 0 || vi >= vertexCount)
			continue;

		const float* v = vertices + 7 * vi;
		const float x = v[ 0 ], y = v[ 1 ], z = v[ 2 ];

		const float cx = mvp[ 0 ] * x + mvp[ 4 ] * y + mvp[ 8 ] * z + mvp[ 12 ];
		const float cy = mvp[ 1 ] * x + mvp[ 5 ] * y + mvp[ 9 ] * z + mvp[ 13 ];
		const float cz = mvp[ 2 ] * x + mvp[ 6 ] * y + mvp[ 10 ] * z + mvp[ 14 ];
		const float cw = mvp[ 3 ] * x + mvp[ 7 ] * y + mvp[ 11 ] * z + mvp[ 15 ];

		if (overrideColor)
			glColor4f(overrideColor[ 0 ], overrideColor[ 1 ], overrideColor[ 2 ], overrideColor[ 3 ]);
		else
			glColor4f(v[ 3 ], v[ 4 ], v[ 5 ], v[ 6 ]);

		glVertex4f(cx, cy, cz, cw);
	}
	glEnd();

	if (cullFace)
		glEnable(GL_CULL_FACE);
	if (lighting)
		glEnable(GL_LIGHTING);
}

// Device helper functions for gl2ps vector export.
// These functions bridge between the modern shader-based renderer and
// the legacy gl2ps library which requires Compatibility Profile GL calls.

int setDeviceLineWidth(float val)
{
	if (val < 0)
		val = 0;

	GLint ret = gl2psLineWidth(val);

	// TODO: glLineWidth is not guaranteed > 1.0 in Core Profile (Plan B)
	glLineWidth(val);
	return ret;
}

int setDevicePointSize(float val)
{
	if (val < 0)
		val = 0;

	GLint ret = gl2psPointSize(val);

	glPointSize(val);
	return ret;
}

int drawDevicePixels(int width, int height, unsigned int format, unsigned int type, const void* pixels)
{
	// Legacy glDrawPixels for gl2ps capture
	glDrawPixels(width, height, format, type, pixels);

	if (format != GL_RGBA || type != GL_UNSIGNED_BYTE)
		return GL2PS_ERROR;

	GLfloat* convertedpixel = static_cast< GLfloat* >(malloc(3 * width * height * sizeof(GLfloat)));
	if (!convertedpixel)
		return GL2PS_ERROR;

	const GLubyte* px = reinterpret_cast< const GLubyte* >(pixels);
	for (int i = 0; i != 3 * width * height; i += 3) {
		int pxi                 = (4 * i) / 3;
		convertedpixel[ i ]     = px[ pxi ] / float(255);
		convertedpixel[ i + 1 ] = px[ pxi + 1 ] / float(255);
		convertedpixel[ i + 2 ] = px[ pxi + 2 ] / float(255);
	}
	GLint ret = gl2psDrawPixels(width, height, 0, 0, GL_RGB, GL_FLOAT, convertedpixel);
	free(convertedpixel);
	return ret;
}

int drawDeviceText(const char* str, const char* fontname, int fontsize, Triple pos, RGBA /*rgba*/, ANCHOR align, double gap)
{
	// Use the world position directly for gl2ps text output.
	// The pixel-space gap/anchor adjustment is simplified since the
	// GL matrix stack is no longer used for view transformation.
	GLdouble fcol[ 4 ];
	glGetDoublev(GL_CURRENT_COLOR, fcol);

	GLint ret = GL2PS_SUCCESS;

	GLint a = GL2PS_TEXT_BL;
	switch (align) {
	case Center:
		a = GL2PS_TEXT_C;
		break;
	case CenterLeft:
		a = GL2PS_TEXT_CL;
		break;
	case CenterRight:
		a = GL2PS_TEXT_CR;
		break;
	case BottomCenter:
		a = GL2PS_TEXT_B;
		break;
	case BottomLeft:
		a = GL2PS_TEXT_BL;
		break;
	case BottomRight:
		a = GL2PS_TEXT_BR;
		break;
	case TopCenter:
		a = GL2PS_TEXT_T;
		break;
	case TopLeft:
		a = GL2PS_TEXT_TL;
		break;
	case TopRight:
		a = GL2PS_TEXT_TR;
		break;
	default:
		break;
	}

	(void)gap;

	glRasterPos3d(pos.x, pos.y, pos.z);
	ret = gl2psTextOpt(str, fontname, static_cast< int >(fontsize), a, 0);
	glColor4dv(fcol);
	return ret;
}

void setDevicePolygonOffset(float factor, float units)
{
	glPolygonOffset(factor, units);
	gl2psEnable(GL2PS_POLYGON_OFFSET_FILL);
}

/*** End of inlined file: qwt3d_io_gl2ps.cpp ***/


/*** Start of inlined file: qwt3d_colormap_color.cpp ***/
#include <qcolor.h>
#include <qstring.h>

Qwt3DColorMapColor::Qwt3DColorMapColor(const QString& presetName, unsigned size)
	: m_colorMap(QwtColorMapPreset::create(presetName).release())
	, m_manualMin(0.0)
	, m_manualMax(1.0)
	, m_useManualInterval(false)
	, m_alpha(1.0)
	, m_presetName(presetName)
	, m_source(ColorFromZ)
{
	rebuildColorVector(size);
}

Qwt3DColorMapColor::Qwt3DColorMapColor(::QwtColorMap* colorMap, unsigned size)
	: m_colorMap(colorMap), m_manualMin(0.0), m_manualMax(1.0), m_useManualInterval(false), m_alpha(1.0)
	, m_source(ColorFromZ)
{
	rebuildColorVector(size);
}

Qwt3DColorMapColor::~Qwt3DColorMapColor()
{
	delete m_colorMap;
}

RGBA Qwt3DColorMapColor::operator()(double x, double y, double z) const
{
	double zMin, zMax;
	if (m_useManualInterval) {
		zMin = m_manualMin;
		zMax = m_manualMax;
	} else {
		zMin = activeZMin();
		zMax = activeZMax();
	}

	// The selected source coordinate feeds the colormap; the active range
	// always applies to that same coordinate.
	const double v = (m_source == ColorFromX) ? x : (m_source == ColorFromY) ? y : z;

	const QRgb rgb = m_colorMap->rgb(zMin, zMax, v);
	RGBA rgba;
	rgba.r = qRed(rgb) / 255.0;
	rgba.g = qGreen(rgb) / 255.0;
	rgba.b = qBlue(rgb) / 255.0;
	rgba.a = qAlpha(rgb) / 255.0 * m_alpha;
	return rgba;
}

ColorVector& Qwt3DColorMapColor::createVector(ColorVector& vec)
{
	rebuildColorVector(static_cast< unsigned >(m_colors.size()));
	vec = m_colors;
	return vec;
}

void Qwt3DColorMapColor::setColorMap(::QwtColorMap* map)
{
	m_presetName.clear();
	if (map != m_colorMap) {
		delete m_colorMap;
		m_colorMap = map;
	}
	rebuildColorVector(static_cast< unsigned >(m_colors.size()));
}

const ::QwtColorMap* Qwt3DColorMapColor::colorMap() const
{
	return m_colorMap;
}

void Qwt3DColorMapColor::setInterval(double min, double max)
{
	m_manualMin         = min;
	m_manualMax         = max;
	m_useManualInterval = true;
	rebuildColorVector(static_cast< unsigned >(m_colors.size()));
}

void Qwt3DColorMapColor::reset(unsigned size)
{
	rebuildColorVector(size);
}

void Qwt3DColorMapColor::setAlpha(double a)
{
	if (a < 0.0 || a > 1.0)
		return;
	m_alpha = a;
	rebuildColorVector(static_cast< unsigned >(m_colors.size()));
}

/**
 * @brief Selects which coordinate of the (x, y, z) functor argument feeds the colormap
 * @param source The source coordinate (ColorFromX, ColorFromY or ColorFromZ)
 * @details The default ColorFromZ preserves the historical behavior. The active
 *          range pushed by the owning item via setActiveRange() applies to the
 *          selected coordinate. The legend color vector is unaffected: it always
 *          shows the colormap over the active range.
 */
void Qwt3DColorMapColor::setSourceAxis(Qwt3DColorSource source)
{
	m_source = source;
}

/**
 * @brief Returns the source coordinate selection
 * @return The current Qwt3DColorSource (default ColorFromZ)
 */
Qwt3DColorSource Qwt3DColorMapColor::sourceAxis() const
{
	return m_source;
}

void Qwt3DColorMapColor::rebuildColorVector(unsigned size)
{
	m_colors.resize(size);

	double zMin, zMax;
	if (m_useManualInterval) {
		zMin = m_manualMin;
		zMax = m_manualMax;
	} else {
		zMin = activeZMin();
		zMax = activeZMax();
	}

	if (!m_colorMap)
		return;

	for (unsigned i = 0; i < size; ++i) {
		const double t = (size > 1) ? static_cast< double >(i) / (size - 1) : 0.0;
		const double z = zMin + t * (zMax - zMin);
		const QRgb rgb = m_colorMap->rgb(zMin, zMax, z);

		RGBA& rgba = m_colors[ i ];
		rgba.r     = qRed(rgb) / 255.0;
		rgba.g     = qGreen(rgb) / 255.0;
		rgba.b     = qBlue(rgb) / 255.0;
		rgba.a     = qAlpha(rgb) / 255.0 * m_alpha;
	}
}

/**
 * @brief 返回构造时传入的 preset 名称
 * @return preset 名称，如果通过 QwtColorMap* 构造则返回空字符串
 */
QString Qwt3DColorMapColor::presetName() const
{
	return m_presetName;
}

/**
 * @brief 返回颜色向量中的颜色数量
 * @return 颜色数量
 */
unsigned Qwt3DColorMapColor::colorCount() const
{
	return static_cast< unsigned >(m_colors.size());
}

/**
 * @brief 返回 alpha 值
 * @return alpha 值（0.0 ~ 1.0），默认 1.0
 */
double Qwt3DColorMapColor::alpha() const
{
	return m_alpha;
}

/**
 * @brief 返回是否使用了手动区间
 * @return true 如果通过 setInterval() 设置了手动区间
 */
bool Qwt3DColorMapColor::useManualInterval() const
{
	return m_useManualInterval;
}

/**
 * @brief 返回手动区间的最小值
 * @return 手动最小值（仅当 useManualInterval() 为 true 时有意义）
 */
double Qwt3DColorMapColor::manualMin() const
{
	return m_manualMin;
}

/**
 * @brief 返回手动区间的最大值
 * @return 手动最大值（仅当 useManualInterval() 为 true 时有意义）
 */
double Qwt3DColorMapColor::manualMax() const
{
	return m_manualMax;
}

/*** End of inlined file: qwt3d_colormap_color.cpp ***/


/*** Start of inlined file: qwt3d_theme.cpp ***/
#include <qfont.h>

// GL constants for material/light properties (used in setMaterialComponent/setLightComponent)
#ifndef GL_AMBIENT
#define GL_AMBIENT 0x1200
#endif
#ifndef GL_DIFFUSE
#define GL_DIFFUSE 0x1201
#endif
#ifndef GL_SPECULAR
#define GL_SPECULAR 0x1202
#endif

Qwt3DTheme::Qwt3DTheme()
	: m_backgroundColor(1.0, 1.0, 1.0, 1.0)
	, m_meshColor(0.0, 0.0, 0.0, 1.0)
	, m_meshLineWidth(1.0)
	, m_smoothMesh(false)
	, m_dataColorPreset("viridis")
	, m_axesColor(0.0, 0.0, 0.0, 1.0)
	, m_numberColor(0.0, 0.0, 0.0, 1.0)
	, m_labelColor(0.0, 0.0, 0.0, 1.0)
	, m_gridLinesColor(0.2, 0.2, 0.2, 1.0)
	, m_interiorGridLinesColor(0.6, 0.6, 0.6, 0.5)
	, m_interiorGridMajorWidth(0.5)
	, m_interiorGridMinorWidth(0.3)
	, m_titleColor(0.0, 0.0, 0.0, 1.0)
	, m_titleFontFamily("Courier")
	, m_titleFontSize(16)
	, m_titleFontBold(true)
	, m_lightingPreset(NoLighting)
	, m_shading(GOURAUD)
	, m_plotStyle(FILLEDMESH)
	, m_shininess(5.0)
	, m_specularIntensity(0.3)
{
}

Qwt3DTheme::Qwt3DTheme(Preset preset) : Qwt3DTheme()
{
	*this = create(preset);
}

Qwt3DTheme::~Qwt3DTheme() = default;

Qwt3DTheme::Qwt3DTheme(const Qwt3DTheme&)            = default;
Qwt3DTheme& Qwt3DTheme::operator=(const Qwt3DTheme&) = default;

Qwt3DTheme Qwt3DTheme::create(Preset preset)
{
	Qwt3DTheme theme;

	switch (preset) {
	case Default:
		theme.m_dataColorPreset = "viridis";
		break;

	case Dark:
		theme.m_backgroundColor   = RGBA(0.15, 0.15, 0.15, 1.0);
		theme.m_meshColor         = RGBA(0.5, 0.5, 0.5, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_smoothMesh        = true;
		theme.m_dataColorPreset   = "viridis";
		theme.m_axesColor         = RGBA(0.8, 0.8, 0.8, 1.0);
		theme.m_numberColor       = RGBA(0.8, 0.8, 0.8, 1.0);
		theme.m_labelColor        = RGBA(0.9, 0.9, 0.9, 1.0);
		theme.m_gridLinesColor    = RGBA(0.35, 0.35, 0.35, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.25, 0.25, 0.25, 0.5);
		theme.m_titleColor        = RGBA(0.95, 0.95, 0.95, 1.0);
		theme.m_lightingPreset    = Soft;
		theme.m_shininess         = 5.0;
		theme.m_specularIntensity = 0.1;
		break;

	case Scientific:
		theme.m_dataColorPreset   = "jet";
		theme.m_meshLineWidth     = 0.8;
		theme.m_titleFontFamily   = "Helvetica";
		theme.m_titleFontSize     = 14;
		theme.m_lightingPreset    = Studio;
		theme.m_shininess         = 10.0;
		theme.m_specularIntensity = 0.3;
		break;

	case Warm:
		theme.m_backgroundColor   = RGBA(0.98, 0.95, 0.90, 1.0);
		theme.m_meshColor         = RGBA(0.3, 0.15, 0.0, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_dataColorPreset   = "hot";
		theme.m_axesColor         = RGBA(0.3, 0.15, 0.0, 1.0);
		theme.m_numberColor       = RGBA(0.3, 0.15, 0.0, 1.0);
		theme.m_labelColor        = RGBA(0.3, 0.15, 0.0, 1.0);
		theme.m_gridLinesColor    = RGBA(0.7, 0.55, 0.4, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.8, 0.65, 0.5, 0.5);
		theme.m_titleColor        = RGBA(0.3, 0.15, 0.0, 1.0);
		theme.m_lightingPreset    = FlatLight;
		theme.m_shininess         = 3.0;
		theme.m_specularIntensity = 0.1;
		break;

	case Cool:
		theme.m_backgroundColor   = RGBA(0.93, 0.96, 1.0, 1.0);
		theme.m_meshColor         = RGBA(0.0, 0.15, 0.35, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_dataColorPreset   = "cool";
		theme.m_axesColor         = RGBA(0.0, 0.15, 0.35, 1.0);
		theme.m_numberColor       = RGBA(0.0, 0.15, 0.35, 1.0);
		theme.m_labelColor        = RGBA(0.0, 0.15, 0.35, 1.0);
		theme.m_gridLinesColor    = RGBA(0.5, 0.6, 0.75, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.6, 0.7, 0.85, 0.5);
		theme.m_titleColor        = RGBA(0.0, 0.15, 0.35, 1.0);
		theme.m_lightingPreset    = FlatLight;
		theme.m_shininess         = 3.0;
		theme.m_specularIntensity = 0.1;
		break;

	case Matplotlib:
		theme.m_meshColor         = RGBA(0.2, 0.2, 0.2, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_dataColorPreset   = "viridis";
		theme.m_axesColor         = RGBA(0.2, 0.2, 0.2, 1.0);
		theme.m_numberColor       = RGBA(0.2, 0.2, 0.2, 1.0);
		theme.m_labelColor        = RGBA(0.2, 0.2, 0.2, 1.0);
		theme.m_gridLinesColor    = RGBA(0.75, 0.75, 0.75, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.85, 0.85, 0.85, 0.4);
		theme.m_titleColor        = RGBA(0.2, 0.2, 0.2, 1.0);
		theme.m_titleFontFamily   = "sans-serif";
		theme.m_titleFontSize     = 14;
		theme.m_lightingPreset    = Soft;
		theme.m_shininess         = 5.0;
		theme.m_specularIntensity = 0.2;
		break;

	case EarthTones:
		theme.m_backgroundColor   = RGBA(0.96, 0.94, 0.88, 1.0);
		theme.m_meshColor         = RGBA(0.35, 0.25, 0.15, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_dataColorPreset   = "autumn";
		theme.m_axesColor         = RGBA(0.35, 0.25, 0.15, 1.0);
		theme.m_numberColor       = RGBA(0.35, 0.25, 0.15, 1.0);
		theme.m_labelColor        = RGBA(0.35, 0.25, 0.15, 1.0);
		theme.m_gridLinesColor    = RGBA(0.65, 0.55, 0.45, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.75, 0.65, 0.55, 0.5);
		theme.m_titleColor        = RGBA(0.35, 0.25, 0.15, 1.0);
		theme.m_lightingPreset    = Outdoor;
		theme.m_shininess         = 5.0;
		theme.m_specularIntensity = 0.2;
		break;

	case Ocean:
		theme.m_backgroundColor   = RGBA(0.90, 0.95, 1.0, 1.0);
		theme.m_meshColor         = RGBA(0.0, 0.1, 0.3, 1.0);
		theme.m_meshLineWidth     = 0.5;
		theme.m_dataColorPreset   = "winter";
		theme.m_axesColor         = RGBA(0.0, 0.1, 0.3, 1.0);
		theme.m_numberColor       = RGBA(0.0, 0.1, 0.3, 1.0);
		theme.m_labelColor        = RGBA(0.0, 0.1, 0.3, 1.0);
		theme.m_gridLinesColor    = RGBA(0.5, 0.65, 0.8, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.6, 0.75, 0.9, 0.5);
		theme.m_titleColor        = RGBA(0.0, 0.1, 0.3, 1.0);
		theme.m_lightingPreset    = FlatLight;
		theme.m_shininess         = 3.0;
		theme.m_specularIntensity = 0.1;
		break;

	case HighContrast:
		theme.m_backgroundColor = RGBA(0.0, 0.0, 0.0, 1.0);
		theme.m_meshColor       = RGBA(1.0, 1.0, 1.0, 1.0);
		theme.m_dataColorPreset = "gray";
		theme.m_axesColor       = RGBA(1.0, 1.0, 1.0, 1.0);
		theme.m_numberColor     = RGBA(1.0, 1.0, 1.0, 1.0);
		theme.m_labelColor      = RGBA(1.0, 1.0, 1.0, 1.0);
		theme.m_gridLinesColor  = RGBA(0.5, 0.5, 0.5, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.3, 0.3, 0.3, 0.5);
		theme.m_titleColor      = RGBA(1.0, 1.0, 1.0, 1.0);
		break;

	case Presentation:
		theme.m_meshLineWidth     = 1.5;
		theme.m_dataColorPreset   = "plasma";
		theme.m_gridLinesColor    = RGBA(0.6, 0.6, 0.6, 1.0);
		theme.m_interiorGridLinesColor = RGBA(0.7, 0.7, 0.7, 0.4);
		theme.m_titleFontFamily   = "Arial";
		theme.m_titleFontSize     = 20;
		theme.m_lightingPreset    = Studio;
		theme.m_shininess         = 10.0;
		theme.m_specularIntensity = 0.4;
		break;
	}
	return theme;
}

Qwt3DTheme Qwt3DTheme::create(const QString& name)
{
	const QString lower = name.toLower();
	if (lower == "default")
		return create(Default);
	if (lower == "dark")
		return create(Dark);
	if (lower == "scientific")
		return create(Scientific);
	if (lower == "warm")
		return create(Warm);
	if (lower == "cool")
		return create(Cool);
	if (lower == "matplotlib")
		return create(Matplotlib);
	if (lower == "earthtones" || lower == "earth")
		return create(EarthTones);
	if (lower == "ocean")
		return create(Ocean);
	if (lower == "highcontrast" || lower == "contrast")
		return create(HighContrast);
	if (lower == "presentation")
		return create(Presentation);
	return create(Default);
}

QStringList Qwt3DTheme::availablePresets()
{
	return { "Default",    "Dark",       "Scientific", "Warm",         "Cool",
			 "Matplotlib", "EarthTones", "Ocean",      "HighContrast", "Presentation" };
}

// Getters/Setters
RGBA Qwt3DTheme::backgroundColor() const
{
	return m_backgroundColor;
}
void Qwt3DTheme::setBackgroundColor(RGBA c)
{
	m_backgroundColor = c;
}

RGBA Qwt3DTheme::meshColor() const
{
	return m_meshColor;
}
void Qwt3DTheme::setMeshColor(RGBA c)
{
	m_meshColor = c;
}

double Qwt3DTheme::meshLineWidth() const
{
	return m_meshLineWidth;
}
void Qwt3DTheme::setMeshLineWidth(double w)
{
	m_meshLineWidth = w;
}

bool Qwt3DTheme::smoothMesh() const
{
	return m_smoothMesh;
}
void Qwt3DTheme::setSmoothMesh(bool v)
{
	m_smoothMesh = v;
}

QString Qwt3DTheme::dataColorPreset() const
{
	return m_dataColorPreset;
}
void Qwt3DTheme::setDataColorPreset(const QString& name)
{
	m_dataColorPreset = name;
}

QwtColorMap* Qwt3DTheme::createColorMap() const
{
	return QwtColorMapPreset::create(m_dataColorPreset).release();
}

RGBA Qwt3DTheme::axesColor() const
{
	return m_axesColor;
}
void Qwt3DTheme::setAxesColor(RGBA c)
{
	m_axesColor = c;
}

RGBA Qwt3DTheme::numberColor() const
{
	return m_numberColor;
}
void Qwt3DTheme::setNumberColor(RGBA c)
{
	m_numberColor = c;
}

RGBA Qwt3DTheme::labelColor() const
{
	return m_labelColor;
}
void Qwt3DTheme::setLabelColor(RGBA c)
{
	m_labelColor = c;
}

RGBA Qwt3DTheme::gridLinesColor() const
{
	return m_gridLinesColor;
}
void Qwt3DTheme::setGridLinesColor(RGBA c)
{
	m_gridLinesColor = c;
}

RGBA Qwt3DTheme::interiorGridLinesColor() const
{
	return m_interiorGridLinesColor;
}
void Qwt3DTheme::setInteriorGridLinesColor(RGBA c)
{
	m_interiorGridLinesColor = c;
}

double Qwt3DTheme::interiorGridMajorWidth() const
{
	return m_interiorGridMajorWidth;
}
void Qwt3DTheme::setInteriorGridMajorWidth(double w)
{
	m_interiorGridMajorWidth = w;
}

double Qwt3DTheme::interiorGridMinorWidth() const
{
	return m_interiorGridMinorWidth;
}
void Qwt3DTheme::setInteriorGridMinorWidth(double w)
{
	m_interiorGridMinorWidth = w;
}

RGBA Qwt3DTheme::titleColor() const
{
	return m_titleColor;
}
void Qwt3DTheme::setTitleColor(RGBA c)
{
	m_titleColor = c;
}

QString Qwt3DTheme::titleFontFamily() const
{
	return m_titleFontFamily;
}
void Qwt3DTheme::setTitleFontFamily(const QString& f)
{
	m_titleFontFamily = f;
}

int Qwt3DTheme::titleFontSize() const
{
	return m_titleFontSize;
}
void Qwt3DTheme::setTitleFontSize(int s)
{
	m_titleFontSize = s;
}

bool Qwt3DTheme::titleFontBold() const
{
	return m_titleFontBold;
}
void Qwt3DTheme::setTitleFontBold(bool b)
{
	m_titleFontBold = b;
}

Qwt3DTheme::LightingPreset Qwt3DTheme::lightingPreset() const
{
	return m_lightingPreset;
}
void Qwt3DTheme::setLightingPreset(LightingPreset p)
{
	m_lightingPreset = p;
}

SHADINGSTYLE Qwt3DTheme::shading() const
{
	return m_shading;
}
void Qwt3DTheme::setShading(SHADINGSTYLE s)
{
	m_shading = s;
}

PLOTSTYLE Qwt3DTheme::plotStyle() const
{
	return m_plotStyle;
}
void Qwt3DTheme::setPlotStyle(PLOTSTYLE s)
{
	m_plotStyle = s;
}

double Qwt3DTheme::shininess() const
{
	return m_shininess;
}
void Qwt3DTheme::setShininess(double v)
{
	m_shininess = v;
}

double Qwt3DTheme::specularIntensity() const
{
	return m_specularIntensity;
}
void Qwt3DTheme::setSpecularIntensity(double v)
{
	m_specularIntensity = v;
}

void Qwt3DTheme::apply(Qwt3DPlot* plot) const
{
	if (!plot)
		return;

	plot->setBackgroundColor(m_backgroundColor);

	// Mesh color, line width, smooth mesh, data color, plot style, shading
	// are now item-level properties — they will be set on Qwt3DSurface items
	// in future versions. For now, only plot-level properties are applied.

	Qwt3DCoordinateSystem* coords = plot->coordinates();
	if (coords) {
		coords->setAxesColor(m_axesColor);
		coords->setNumberColor(m_numberColor);
		coords->setLabelColor(m_labelColor);
		coords->setGridLinesColor(m_gridLinesColor);
		coords->setInteriorGridLinesColor(m_interiorGridLinesColor);
		coords->setInteriorGridLinesWidth(m_interiorGridMajorWidth, m_interiorGridMinorWidth);
	}

	plot->setTitleColor(m_titleColor);
	plot->setTitleFont(m_titleFontFamily, m_titleFontSize, m_titleFontBold ? QFont::Bold : QFont::Normal);

	switch (m_lightingPreset) {
	case NoLighting:
		plot->disableLighting();
		break;
	case FlatLight:
		plot->enableLighting();
		plot->setLightComponent(GL_AMBIENT, 0.6, 0.6, 0.6);
		plot->setLightComponent(GL_DIFFUSE, 0.4, 0.4, 0.4);
		plot->setLightComponent(GL_SPECULAR, 0.0, 0.0, 0.0);
		break;
	case Studio:
		plot->enableLighting();
		plot->setLightComponent(GL_AMBIENT, 0.2, 0.2, 0.2);
		plot->setLightComponent(GL_DIFFUSE, 0.8, 0.8, 0.8);
		plot->setLightComponent(GL_SPECULAR, m_specularIntensity, m_specularIntensity, m_specularIntensity);
		plot->setLightRotation(45.0, 0.0, 0.0, 0);
		break;
	case Outdoor:
		plot->enableLighting();
		plot->setLightComponent(GL_AMBIENT, 0.3, 0.3, 0.35);
		plot->setLightComponent(GL_DIFFUSE, 1.0, 0.95, 0.8);
		plot->setLightComponent(GL_SPECULAR, m_specularIntensity, m_specularIntensity, m_specularIntensity);
		plot->setLightRotation(90.0, 0.0, 0.0, 0);
		break;
	case Soft:
		plot->enableLighting();
		plot->setLightComponent(GL_AMBIENT, 0.5, 0.5, 0.5);
		plot->setLightComponent(GL_DIFFUSE, 0.5, 0.5, 0.5);
		plot->setLightComponent(GL_SPECULAR, m_specularIntensity, m_specularIntensity, m_specularIntensity);
		break;
	}

	// Shading, plot style, shininess, material components are stored on CPU
	// for future shader uniform upload
	plot->setShininess(m_shininess);
	plot->setMaterialComponent(GL_SPECULAR, m_specularIntensity, m_specularIntensity, m_specularIntensity);
	plot->setMaterialComponent(GL_DIFFUSE, 1.0, 1.0, 1.0);

	// Apply item-level properties to each attached item
	for (auto* item : plot->itemList())
		applyToItem(item);

	plot->update();
}

/**
 * @brief Applies item-level visual properties to a single plot item
 * @param item The target item
 * @details Dispatches by concrete item type. Qwt3DSurface receives mesh color,
 *          line width, smooth mesh, data color (from preset), plot style, and
 *          shading. Qwt3DBar receives mesh color/line width, bar style (mapped
 *          from the theme's plot style), and the data color functor. Qwt3DLine
 *          receives the solid color and the data color functor. Qwt3DWaterfall
 *          receives the outline color/width and the data color functor.
 */
void Qwt3DTheme::applyToItem(Qwt3DPlotItem* item) const
{
	if (auto* surface = dynamic_cast<Qwt3DSurface*>(item)) {
		surface->setMeshColor(m_meshColor);
		surface->setMeshLineWidth(m_meshLineWidth);
		surface->setSmoothMesh(m_smoothMesh);
		surface->setPlotStyle(m_plotStyle);
		surface->setShading(m_shading);

		auto* colorMap = new Qwt3DColorMapColor(m_dataColorPreset);
		surface->setDataColor(colorMap);
		return;
	}

	if (auto* bar = dynamic_cast<Qwt3DBar*>(item)) {
		bar->setMeshColor(m_meshColor);
		bar->setMeshLineWidth(m_meshLineWidth);
		// Map the theme's PLOTSTYLE onto the closest bar style
		switch (m_plotStyle) {
		case WIREFRAME:
			bar->setBarStyle(Qwt3DBar::Wireframe);
			break;
		case FILLED:
			bar->setBarStyle(Qwt3DBar::Filled);
			break;
		default: // FILLEDMESH, HIDDENLINE, etc.
			bar->setBarStyle(Qwt3DBar::FilledMesh);
			break;
		}
		auto* colorMap = new Qwt3DColorMapColor(m_dataColorPreset);
		bar->setDataColor(colorMap);
		return;
	}

	if (auto* line = dynamic_cast<Qwt3DLine*>(item)) {
		line->setColor(m_meshColor);
		auto* colorMap = new Qwt3DColorMapColor(m_dataColorPreset);
		line->setDataColor(colorMap);
		return;
	}

	if (auto* waterfall = dynamic_cast<Qwt3DWaterfall*>(item)) {
		waterfall->setOutlineColor(m_meshColor);
		waterfall->setOutlineWidth(m_meshLineWidth);
		auto* colorMap = new Qwt3DColorMapColor(m_dataColorPreset);
		waterfall->setDataColor(colorMap);
		return;
	}
}

/*** End of inlined file: qwt3d_theme.cpp ***/

#ifdef _MSC_VER
#pragma warning (pop)
#pragma pop_macro ("_CRT_SECURE_NO_WARNINGS")
#endif
