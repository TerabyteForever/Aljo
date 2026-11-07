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

#define N_FUNCS 4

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
	case 2: // OTTSup
		strcpy(def->szFunctionName,"OTTSup");
		strcpy(def->szFunctionDescription, "OTT Support Line");
		def->iNArguments = 2;
		break;
	case 3: // STrend
		strcpy(def->szFunctionName,"STrend");
		strcpy(def->szFunctionDescription, "SuperTrend");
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
		case 2: // OTTSup
		switch(n_arg){
			case 0:
				def->iArgType = MSXDataArray;
				strcpy(def->szArgName, "DataArray");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Period");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
		case 3: // STrend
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
				strcpy(def->szArgName, "Multiplier");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
	}

	return ret;
}
// These are the calculation types for the OTT. 
// Matriks supports OTT, MOST, and OTTSup (which is essentially the VIDYA inside the OTT). OTTSup is covered discretely on its own function.
enum OTTCalcType
{
	OTTIndicator,
	MOSTIndicator
};
void CalculateOTT(const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray, unsigned int period, float percentage, OTTCalcType type){
	unsigned int last = dataArray->iLastValid;
	unsigned int first = dataArray->iFirstValid;
	MSXDataInfoRec vidya_list;
	vidya_list.pfValue = new float[last+1];
	vidya_list.iFirstValid = first;
	vidya_list.iLastValid = last;
	VariableMovingAverage vidya(
		static_cast<uint16_t>(period),
		dataArray,
		&vidya_list
	);
	vidya();
	for(unsigned int i = first+10; i <= last; i++){
		if((vidya_list.pfValue[i]*(1-(percentage/1000))) > outputArray->pfValue[i-1]){
			outputArray->pfValue[i] = vidya_list.pfValue[i]*(1.0f-(percentage/1000));
		}
		else if((vidya_list.pfValue[i]*(1+(percentage/1000))) < outputArray->pfValue[i-1]){
			outputArray->pfValue[i] = vidya_list.pfValue[i]*(1.0f+(percentage/1000));
		}
		else{
			outputArray->pfValue[i] = outputArray->pfValue[i-1];
		}
		outputArray->pfValue[i] = (type==MOSTIndicator)?(((int)(outputArray->pfValue[i]/0.025f+0.50f))*0.025f):(outputArray->pfValue[i]);
	}
	delete[] vidya_list.pfValue;
	outputArray->iFirstValid = first + 10;
	outputArray->iLastValid = last;
	return;
}

BOOL __stdcall OTT(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psArrayArgs || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
	CalculateOTT(a_psArrayArgs->psDataInfoRecs[0],a_psResult->psResultArray,a_psNumericArgs->fNumerics[0], a_psNumericArgs->fNumerics[1], OTTIndicator);
	return MSX_SUCCESS;
}

BOOL __stdcall MOST(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psArrayArgs || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
	CalculateOTT(a_psArrayArgs->psDataInfoRecs[0],a_psResult->psResultArray,a_psNumericArgs->fNumerics[0], a_psNumericArgs->fNumerics[1], MOSTIndicator);
	return MSX_SUCCESS;
}

BOOL __stdcall OTTSup(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psArrayArgs || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
		VariableMovingAverage vidya(
		a_psNumericArgs->fNumerics[0],
		a_psArrayArgs->psDataInfoRecs[0],
		a_psResult->psResultArray
	);
		vidya();
	return MSX_SUCCESS;
}

BOOL __stdcall STrend(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psArrayArgs || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
	const unsigned int per = a_psNumericArgs->fNumerics[0];
	const unsigned int coeff = a_psNumericArgs->fNumerics[1];
	unsigned int first = MAX(a_psBasic->sHigh.iFirstValid, MAX(a_psBasic->sLow.iFirstValid, MAX(a_psBasic->sClose.iFirstValid, a_psArrayArgs->psDataInfoRecs[0]->iFirstValid+1)));
	unsigned int last = MIN(a_psBasic->sHigh.iLastValid, MIN(a_psBasic->sLow.iLastValid, MIN(a_psBasic->sClose.iLastValid, a_psArrayArgs->psDataInfoRecs[0]->iLastValid)));
	MSXDataInfoRec atr;
	atr.pfValue = new float[last+1];
	atr.iFirstValid = first + per;
	atr.iLastValid = last;
	AverageTrueRange atr_(per,a_psBasic,&atr);
	atr_();
	float top, bot = 0.0f;
	for (unsigned int i = 0; i < first; i++) {
		a_psResult->psResultArray->pfValue[i] = a_psBasic->sClose.pfValue[i];
	}
	for(unsigned int i = first; i <= last; i++){
		float btop = a_psArrayArgs->psDataInfoRecs[0]->pfValue[i] + (coeff * atr.pfValue[i]);
		float bbot = a_psArrayArgs->psDataInfoRecs[0]->pfValue[i] - (coeff * atr.pfValue[i]);
		if((btop < top) || (a_psBasic->sClose.pfValue[i-1] > top)){top = btop;}
		if((bbot > bot) || (a_psBasic->sClose.pfValue[i-1] < bot)){bot = bbot;}
		a_psResult->psResultArray->pfValue[i] = (a_psBasic->sClose.pfValue[i] > a_psResult->psResultArray->pfValue[i-1])?(bot):(((a_psBasic->sClose.pfValue[i] < a_psResult->psResultArray->pfValue[i-1])?(top):(a_psResult->psResultArray->pfValue[i-1])));
	}

	delete[] atr.pfValue;
	return MSX_SUCCESS;
}


