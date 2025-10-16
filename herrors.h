//****************************************************************************//
//Module		   :   herrors.h
//Description	:   These routines provide logging services
//Date         :
//Notes			:
//****************************************************************************//
#ifndef HERRORS_H
#define HERRORS_H


#ifdef __cplusplus 
extern "C" {
#endif

	bool TRACE(const char *szError,...);
	bool InitDebugFile(void);
	void CloseDebugFile(void);

#ifdef __cplusplus
}
#endif

#endif