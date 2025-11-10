//****************************************************************************//
//Module		   : herrors.h
//Description	: Provide logging facilities
//Date         :
//Notes			:Author-> Sulaiman Abdul-Khabir  (timothylan@hotmail.com)
//****************************************************************************//
#include "herrors.h"
#include <stdio.h>
#include <stdarg.h>
#include <Windows.h>

#define DEBUG_FILE_NAME  "spedit_debug.txt"
#define DEBUG_FILE_ERROR "Unable to create a debug file for Spinner Editor"
#define DEBUG_FILE_INIT "----SPIN EDITOR DEBUG FILE-%s %s\n\n\n"
#define DEBUG_FILE_CLOSE "\n\n\n------END OF SPIN EDITOR DEBUG FILE-------\n\n\n"

static FILE *g_hDebug = NULL;

//----------------------------------------------------------------------------//
//Function:   TRACE
//
//Purpose:   Main logging function
//
//Notes:
//
//----------------------------------------------------------------------------//
bool TRACE(const char *szError,...)
{
    char                        szBuff[1024];
    va_list                     vl;

    if(g_hDebug == NULL)return false;
    va_start(vl, szError);
    vsprintf_s(szBuff, szError, vl);

    //write error to file
    fprintf(g_hDebug,"%s\n",szBuff);
    strcat_s(szBuff, "\n");
    OutputDebugStringA(szBuff);

    va_end(vl);
    fflush(g_hDebug);
    return true;
}
//----------------------------------------------------------------------------//
//Function: InitDebugFile
//
//Purpose: Open logging file
//
//Notes:
//         Must call before using the TRACE() function
//----------------------------------------------------------------------------//
bool InitDebugFile(void)
{
   errno_t err = fopen_s(&g_hDebug, DEBUG_FILE_NAME, "wt");
   if (err != 0) {printf(DEBUG_FILE_ERROR); return false;}
   fprintf(g_hDebug, DEBUG_FILE_INIT,__DATE__,__TIME__);
   return true;
}
//----------------------------------------------------------------------------//
//Function:   CloseDebugFile
//
//Purpose:   Flush file stream and close log file.
//
//Notes:
//
//----------------------------------------------------------------------------//
void CloseDebugFile(void)
{
   if(g_hDebug!=NULL){
      fprintf(g_hDebug,DEBUG_FILE_CLOSE);
	   fflush(g_hDebug);
      fclose(g_hDebug);
      g_hDebug = NULL;
   }
}


