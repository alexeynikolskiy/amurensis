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

typedef unsigned short irichar;
typedef int IriResult;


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

#define IRI_BREAK()  ;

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
// FRONTEND
///////////////////////////////////

IriResult IriFrontend_Setup();
