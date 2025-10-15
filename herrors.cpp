//****************************************************************************//
//Module		   : herrors.h
//Description	: Provide logging facilities
//Date         :
//Notes			:Author-> Sulaiman Abdul-Khabir  (timothylan@hotmail.com)
//****************************************************************************//
#include <stdafx.h>
#include "spedit.h"
#include "herrors.h"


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
int TRACE(char *szError,...)
{
    char                        szBuff[1024];
    va_list                     vl;

    if(g_hDebug == NULL)return 1;
    va_start(vl, szError);
    vsprintf(szBuff, szError, vl);

    //write error to file
    fprintf(g_hDebug,"%s\n",szBuff);

    va_end(vl);
    fflush(g_hDebug);
    return 0;
}
//----------------------------------------------------------------------------//
//Function: InitDebugFile
//
//Purpose: Open logging file
//
//Notes:
//         Must call before using the TRACE() function
//----------------------------------------------------------------------------//
int InitDebugFile(void)
{
	g_hDebug = fopen(DEBUG_FILE_NAME,"wt");
   if(g_hDebug == NULL)printf(DEBUG_FILE_ERROR);
   fprintf(g_hDebug,DEBUG_FILE_INIT,__DATE__,__TIME__);
   return 0;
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


