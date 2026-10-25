/*
	This file will be exporting the general DLL stuff
	to the MSX DLL that we are going to be building.
*/
#include "MSXStruc.h"
#include "Averages.h"
#include "Indicators.h"
#include <cstring>

#define DLL_EXPORT extern "C" __declspec(dllexport)
#define DLL_EXPOSED_FUNCTION(RT) DLL_EXPORT RT __stdcall

#define N_FUNCS 2

DLL_EXPOSED_FUNCTION(BOOL) MSXInfo(MSXDLLDef* dll_def){
	strncpy(dll_def->szCopyright, "Copyright (c) 2026 - SpaceCraft", sizeof(dll_def->szCopyright)-1);
	dll_def->iNFuncs = N_FUNCS;
	dll_def->iVersion = MSX_VERSION;

	return MSX_SUCCESS;
}

DLL_EXPOSED_FUNCTION(BOOL) MSXNthFunction(int n, MSXFuncDef* def){
	BOOL ret = MSX_SUCCESS;
	switch(n){
	case 0: // OTT
		strcpy(def->szFunctionName,"OTT");
		strcpy(def->szFunctionDescription, "Optimized Trend Tracker by Anil Ozeksi");
		def->iNArguments = 3;
		break;
	case 1: // MOST
		strcpy(def->szFunctionName,"MOST");
		strcpy(def->szFunctionDescription, "Moving Stop Loss by Anil Ozeksi");
		def->iNArguments = 3;
		break;
	default:
		ret = MSX_ERROR; // something bad happened...
		break;
	}
	return ret;
}

DLL_EXPOSED_FUNCTION(BOOL) MSXNthArg(int n_function, int n_arg, 
	MSXFuncArgDef* def)
{
	BOOL ret = MSX_SUCCESS;
	switch(n_function){
		case 0: // OTT
		switch(n_arg){
			case 0:
				def->iArgType = MSXDataArray;
				strcpy(def->szArgName, "DataArray");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Period");
				break;
			case 2:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
		case 1: // MOST
		switch(n_arg){
			case 0:
				def->iArgType = MSXDataArray;
				strcpy(def->szArgName, "DataArray");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Period");
				break;
			case 2:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
	}

	return ret;
}

BOOL __stdcall OTT(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	VariableMovingAverage sma( // testing the sma function for now.
    static_cast<uint16_t>(a_psNumericArgs->fNumerics[0]),
    a_psArrayArgs->psDataInfoRecs[0],
	a_psResult->psResultArray
);
sma();

	return MSX_SUCCESS;
}

BOOL __stdcall MOST(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	ExponentialMovingAverage ema( // testing the sma function for now.
    static_cast<uint16_t>(a_psNumericArgs->fNumerics[0]),
    a_psArrayArgs->psDataInfoRecs[0],
	a_psResult->psResultArray
);
ema();
	return MSX_SUCCESS;
}