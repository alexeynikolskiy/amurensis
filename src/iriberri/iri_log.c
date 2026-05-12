#include <iriberri.h>

typedef struct _IriLogState
{
    int Ready;
    FILE *pLogFile;
    u32 PrintKindMask;
    u32 PrintDisplayMask;
    u32 PrintOutputMask;
    char TextBuffer[IRI_LOG_TEXT_BUFFER_MAX_SIZE];

} IriLogState;

IriLogState g_IriLogState = {0};

void IriLog_Init( )
{
    memset(&g_IriLogState, 0, sizeof(g_IriLogState));

    g_IriLogState.Ready = 1;
    g_IriLogState.pLogFile = NULL;
    g_IriLogState.PrintKindMask = IRI_LOG_KIND_MASK_DEFAULT;
    g_IriLogState.PrintDisplayMask = IRI_LOG_DISPLAY_MASK_DEFAULT;
    g_IriLogState.PrintOutputMask = IRI_LOG_OUTPUT_MASK_DEFAULT;
}

void  IriLog_PutText(const char *p_text)
{
    if (g_IriLogState.PrintOutputMask & IRI_LOG_OUTPUT_STDOUT)
    {
        printf("%s", p_text);
    }
    if ((g_IriLogState.PrintOutputMask & IRI_LOG_OUTPUT_LOG)
     && (g_IriLogState.pLogFile != NULL))
    {
        fprintf(g_IriLogState.pLogFile, "%s", p_text);
    }
    if (g_IriLogState.PrintOutputMask & IRI_LOG_OUTPUT_GAME)
    {
        //TODO: Implement (callback?)
    }
    fflush(stdout);
}

void  IriLog_Print(const char *p_file, int line, enum IRI_LOG_KIND kind, int attr, const char *p_tag, const char *p_format, ...)
{
    va_list ap;
    u64 time_val = 0;
    
    
    if (g_IriLogState.Ready == 0) { IriLog_Init(); }
    if (g_IriLogState.Ready == 0) { return; }
    if ((g_IriLogState.PrintKindMask & kind) == 0) { return; }
    if (p_format == NULL) { return; }
    
    va_start (ap, p_format);
    time_val = __rdtsc();

    //XXX: do it correct
    if (p_format[0] == '\n')
    {
        snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), "\n");
        IriLog_PutText(g_IriLogState.TextBuffer);
        p_format++;
    }

    if (attr & IRI_LOG_ATTRIBUTE_NEW_LINE)
    {
        snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), "\n");
        IriLog_PutText(g_IriLogState.TextBuffer);
    }

    if (g_IriLogState.PrintDisplayMask & IRI_LOG_DISPLAY_TIME)
    {
        snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), "%8lld ", time_val);
        IriLog_PutText(g_IriLogState.TextBuffer);
    }

    if (g_IriLogState.PrintDisplayMask & IRI_LOG_DISPLAY_FILE)
    {
        snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), "%s", p_file);
        IriLog_PutText(g_IriLogState.TextBuffer);
        if (g_IriLogState.PrintDisplayMask & IRI_LOG_DISPLAY_LINE)
        {
            snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), ":%-4d ", line);
            IriLog_PutText(g_IriLogState.TextBuffer);
        }
        else
        {
            snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), " ");
            IriLog_PutText(g_IriLogState.TextBuffer);
        }
    }
    if (g_IriLogState.PrintDisplayMask & IRI_LOG_DISPLAY_KIND)
    {
        switch (kind)
        {
            case IRI_LOG_NONE:    snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), "        "); break;
            case IRI_LOG_INFO:    snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), " [INFO] "); break;
            case IRI_LOG_WARNING: snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), " [WARN] "); break;
            case IRI_LOG_ERROR:   snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), " <!ERR> "); break;
            
        }
        IriLog_PutText(g_IriLogState.TextBuffer);
    }
    if ((g_IriLogState.PrintDisplayMask & IRI_LOG_DISPLAY_TAG) && p_tag)
    {
        snprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), " %4s ", p_tag);
        IriLog_PutText(g_IriLogState.TextBuffer);
    }

    vsnprintf(g_IriLogState.TextBuffer, sizeof(g_IriLogState.TextBuffer), p_format, ap);
    IriLog_PutText(g_IriLogState.TextBuffer);
	va_end (ap);
}