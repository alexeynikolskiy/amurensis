#include <stdio.h>
#include <memory.h>
#include <stdarg.h>

//IRI/Iri/iri
// Global Variables: g_iriGlobalState;
// Types : structs/union  IriTypeName
// Functions: iriDraw_ActionAdd();
// Local Variables: i,j,k, current_state_mode
// Arguments: x, y, z, currentStateMode
// Macros:  IRI_XXX
// Pointers: p_ gp_iriGlobalState

// Type system: u8, u16, u32, u64, i8, i16, i32, i64, usize, isize, irichar, int

// Error handling, error codes
// IriResult - <0 - error, 0 - success, >0 positive result  
// IRI_RETURN(code); 

// Log subsystem
// Trace

// OSAL: OS abstraction layer
// std.h - > type system, set of libc funcs (malloc/free included)
// heap -  > own heap/pool [start....end] [fixed set of objects] IriAlloc()/IriFree()
// asset, user_data - asset://textures/snbsdf.png 
// Time sources
// Threads/Locks

// Profiling subsystem
// Time sources
// Hrdware abstraction
// Memory manager

typedef signed char i8;
typedef signed short i16;
typedef signed int i32;
typedef signed long long i64;

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef int ibool;

typedef unsigned short irichar;

typedef u32 IriColor;
typedef u64 IriTime;
typedef u32 IriResult;


// \n | just print | ansi coloring
//
// IRI_ASSERT -> IRI_ERR \                                   / OS Console/stdout
//               IRI_WRN  + -> IRI_PRINT -> IriLog_Print -> +  Game console           
//               IRI_INF /                                   \ Logs
//
// IRI_RETURN()  -> IriTrace_Record -> IriLog_Print

enum IRI_LOG_KIND
{
    IRI_LOG_NONE = 1,
    IRI_LOG_INFO = 2,
    IRI_LOG_WARNING = 4,
    IRI_LOG_ERROR = 8
};

#define IRI_LOG_ATTRIBUTE_DEFAULT  0
#define IRI_LOG_ATTRIBUTE_NEW_LINE 1

#define IRI_LOG_KIND_MASK_DEFAULT  0xFF

#define IRI_LOG_DISPLAY_TAG      0x01
#define IRI_LOG_DISPLAY_FILE     0x02
#define IRI_LOG_DISPLAY_LINE     0x04
#define IRI_LOG_DISPLAY_TIME     0x08
#define IRI_LOG_DISPLAY_KIND     0x10
#define IRI_LOG_DISPLAY_MASK_DEFAULT  0xFF

#define IRI_LOG_OUTPUT_STDOUT    0x01
#define IRI_LOG_OUTPUT_LOG       0x02
#define IRI_LOG_OUTPUT_GAME      0x04
#define IRI_LOG_OUTPUT_MASK_DEFAULT   0xFF

#define IRI_LOG_TEXT_BUFFER_MAX_SIZE  4096

IriResult IriTrace_Record(const char *p_file, int line, enum IRI_LOG_KIND kind, const char *p_tag, IriResult code, const char *p_format, ...);
void      IriLog_Print(const char *p_file, int line, enum IRI_LOG_KIND kind, int attr, const char *p_tag, const char *p_format, ...);

#ifndef IRI_LOG_TAG
#define IRI_LOG_TAG ""
#endif

#ifdef _WIN32
#include <intrin.h>
#define IRI_BREAK()  __debugbreak();
#else
#include <x86intrin.h>
#define IRI_BREAK()  asm("int $3" ::);
#endif

#ifdef _DEBUG
#define IRI_PRINT_EX(kind, attr, format, ...) IriLog_Print(__FILE__, __LINE__, (kind), (attr), IRI_LOG_TAG, format, ## __VA_ARGS__)
#define IRI_PRINTLN(format, ...)   IRI_PRINT_EX(IRI_LOG_NONE, IRI_LOG_ATTRIBUTE_NEW_LINE, format, ## __VA_ARGS__)
#define IRI_PRINT(format, ...)     IRI_PRINT_EX(IRI_LOG_NONE, IRI_LOG_ATTRIBUTE_DEFAULT, format, ## __VA_ARGS__)
#define IRI_INF(format, ...)       IRI_PRINT_EX(IRI_LOG_INFO, IRI_LOG_ATTRIBUTE_NEW_LINE, format, ## __VA_ARGS__)
#define IRI_WRN(format, ...)       IRI_PRINT_EX(IRI_LOG_WARNING, IRI_LOG_ATTRIBUTE_NEW_LINE, format, ## __VA_ARGS__)
#define IRI_ERR(format, ...)       IRI_PRINT_EX(IRI_LOG_ERROR, IRI_LOG_ATTRIBUTE_NEW_LINE, format, ## __VA_ARGS__)
#define IRI_ASSERT_EX(a, format, ...)   if (!(a)) { IRI_ERR("ASSERT(%s)!: " format, #a, ## __VA_ARGS__); IRI_BREAK(); }
#define IRI_ASSERT(a)                   if (!(a)) { IRI_ERR("ASSERT(%s)!", #a); IRI_BREAK(); }
#else
#define IRI_PRINT_EX(kind, attr, format, ...) {}
#define IRI_PRINTLN(format, ...)   {}
#define IRI_PRINT(format, ...)     {}
#define IRI_INF(format, ...)       {}
#define IRI_WRN(format, ...)       {}
#define IRI_ERR(format, ...)       {}
#define IRI_ASSERT_EX(a, format, ...) {}
#define IRI_ASSERT(a)                 {}
#endif

///////////////////////////////////
// ERRORS
///////////////////////////////////
#define IRI_RESULT_OK            0
#define IRI_RESULT_NOWORK        1
#define IRI_RESULT_NOMEM        -1
#define IRI_RESULT_BADARGS      -2
#define IRI_RESULT_BADSTATE     -3
#define IRI_RESULT_UNSUPPORTED  -4
#define IRI_RESULT_FAIL         -5

#define IRI_RESULT_FAILED(a)  (!!(a & 0x80000000))
#define IRI_RESULT_SUCCESS(a) (!(a & 0x80000000))


#define IRI_FLOAT2INT(a) ((int)(a))

///////////////////////////////////
// STD
///////////////////////////////////
#define IRI_ALLOCATE(s) malloc(s)
#define IRI_FREE(s) free(s)

///////////////////////////////////
// Image
///////////////////////////////////
typedef struct _IriImage
{
    u16 Width;
    u16 Height;
    u32 PixelsBufSize;
    IriColor* pPixelsBuf;
} IriImage;

IriResult IriImage_Create(IriImage* p_image, u16 width, u16 height);
IriResult IriImage_Destroy(IriImage* p_image);
IriResult IriImage_Clear(IriImage* p_image);

///////////////////////////////////
// FRONTEND
///////////////////////////////////
typedef struct _IriFrontendSettings
{
    u16 ScreenWidth;
    u16 ScreenHeight;
    ibool FullScreen;
} IriFrontendSettings;

struct _IriFrontend;

#define IRI_MOUSE_BTN_L 1
#define IRI_MOUSE_BTN_R 2
#define IRI_MOUSE_BTN_M 4
#define IRI_MOUSE_BTN_X 8

typedef struct _IriFrontendEvents
{
    IriResult (*OnSetup)(struct _IriFrontend *p_front, IriFrontendSettings* p_settings);
    IriResult (*OnDestroy)(struct _IriFrontend* p_front);
    IriResult (*OnMouseMove)(struct _IriFrontend* p_front, i32 x, i32 y);
    IriResult (*OnMouseButtonUp)(struct _IriFrontend* p_front, u32 button);
    IriResult (*OnMouseButtonDown)(struct _IriFrontend* p_front, u32 button);
    IriResult (*OnMouseWheel)(struct _IriFrontend* p_front, i32 wheel);
    IriResult (*OnKeyUp)(struct _IriFrontend* p_front, u32 key);
    IriResult (*OnKeyDown)(struct _IriFrontend* p_front, u32 key);
    IriResult (*OnPaint)(struct _IriFrontend* p_front, IriImage *p_frame, IriTime ticks);
} IriFrontendEvents;

typedef struct _IriFrontend
{
    IriFrontendSettings Settings;
    IriFrontendEvents Events;
    int Running;
    void* pSystemHandle;
} IriFrontend;

IriResult IriFrontend_Setup(IriFrontend* p_frontend);
IriResult IriFrontend_Run(IriFrontend* p_frontend);
IriResult IriFrontend_Stop(IriFrontend* p_frontend);
IriResult IriFrontend_Destroy(IriFrontend* p_frontend);

union IriColorEx
{
    u32 Value;
};

IriColor IriColor_Make(u8 r, u8 g, u8 b, u8 a);
#define IRI_COLOR(r, g, b) IriColor_Make(r, g, b)

void IriDraw_Pixel(IriImage* p_image, int x, int y, IriColor color);
void IriDraw_Line(IriImage* p_image, int x0, int y0, int x1, int y1, IriColor color);
void IriDraw_Circle(IriImage* p_image, int cx, int cy, int r, IriColor color);
void IriDraw_Rectangle(IriImage* p_image, int x, int y, int width, int height, IriColor color);
void IriDraw_FillRectangle(IriImage* p_image, int x, int y, int width, int height, unsigned int color);
void IriDraw_HLine(IriImage* p_image, int x0, int x1, int y, IriColor color);
void IriDraw_FillCircle(IriImage* p_image, int cx, int cy, int r, IriColor color);

typedef struct _IriPoint2D
{
    float x;
    float y;
}IriPoint2D;

struct _IriScene;

typedef struct _IriEntity
{
    IriPoint2D Location;
    struct _IriEntity* pParent;
    struct _IriEntity* pChild;
    struct _IriEntity* pNext;
    struct _IriEntity* pPrev;

    int (*OnDrawEntity)(struct _IriEntity *p_this, struct _IriScene* p_scene, IriTime ticks);
    int (*OnAddEntity)(struct _IriEntity* p_this, struct _IriScene* p_scene);
    int (*OnDelEntity)(struct _IriEntity* p_this, struct _IriScene* p_scene);
}IriEntity;


typedef struct _IriScene
{
    IriFrontend* pFront;
    IriImage* pFrame;

    IriPoint2D CurrentLocation;
    IriEntity Root;

}IriScene;
                
void IriEntity_SetLocation(IriEntity* p_entity, float x, float y);
void IriEntity_Draw(IriEntity *p_entity, IriScene* p_scene, IriTime ticks);
void IriEntity_Delete(IriEntity* p_newEntity, IriScene* p_scene);
void IriEntity_AddChild(IriEntity* p_newEntity, IriScene* p_scene, IriEntity* p_parentEntity);
void IriEntity_AddAfter(IriEntity* p_newEntity, IriScene* p_scene, IriEntity* p_prevEntity);

void IriScene_DrawPixel(IriScene* p_scene, int x, int y, IriColor color);
void IriScene_DrawLine(IriScene* p_scene, int x0, int y0, int x1, int y1, IriColor color);
void IriScene_DrawCircle(IriScene* p_scene, int cx, int cy, int r, IriColor color);
void IriScene_DrawSquare(IriScene* p_scene, int x, int y, int width, int height, IriColor color);
void IriScene_DrawFillSquare(IriScene* p_scene, int x, int y, int width, int height, unsigned int color);
void IriScene_DrawHLine(IriScene* p_scene, int x0, int x1, int y, unsigned int color);
void IriScene_DrawFillCircle(IriScene* p_scene, int cx, int cy, int r, IriColor color);

