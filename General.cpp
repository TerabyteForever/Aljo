/*
	This file will be exporting the general DLL stuff
	to the MSX DLL that we are going to be building.
*/
#include "MSXStruc.h"
#include "Averages.h"
#include "Indicators.h"
#include "Helpers.h"
#include "ExpCalculator.h"
#include <cstring>

#define DLL_EXPORT extern "C" __declspec(dllexport)
#define DLL_EXPOSED_FUNCTION(RT) DLL_EXPORT RT __stdcall

#define N_FUNCS 12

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
	case 4: // AlfaT
		strcpy(def->szFunctionName,"AlfaT");
		strcpy(def->szFunctionDescription, "AlphaTrend indicator by Kivanc Ozbilgic");
		def->iNArguments = 2;
		break;
	case 5: // STOSK
		strcpy(def->szFunctionName,"STOSK");
		strcpy(def->szFunctionDescription, "Stochastic Oscillator %K");
		def->iNArguments = 4;
		break;
	case 6: // STOSD
		strcpy(def->szFunctionName,"STOSD");
		strcpy(def->szFunctionDescription, "Stochastic Oscillator %D");
		def->iNArguments = 4;
		break;
	case 7: // KAI
		strcpy(def->szFunctionName,"KAI");
		strcpy(def->szFunctionDescription, "Kairi Indicator");
		def->iNArguments = 2;
		break;
	case 8: // TILL
		strcpy(def->szFunctionName, "TILL");
		strcpy(def->szFunctionDescription, "Tillson T3 Moving Average by Tim Tillson");
		def->iNArguments = 3; 
		break;
	case 9: // ENVTOP
		strcpy(def->szFunctionName, "ENVTOP");
		strcpy(def->szFunctionDescription, "Envelope Top Band");
		def->iNArguments = 4; 
		break;
	case 10: // ENVBOT
		strcpy(def->szFunctionName, "ENVBOT");
		strcpy(def->szFunctionDescription, "Envelope Bottom Band");
		def->iNArguments = 4; 
		break;
	case 11: // VADE
		strcpy(def->szFunctionName, "VADE");
		strcpy(def->szFunctionDescription, "Marks the VIOP option expiration days.");
		def->iNArguments = 0;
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
		case 4: // AlfaT
		switch(n_arg){
			case 0:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Period");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Multiplier");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
		case 5: // STOSK
		switch(n_arg){
			case 0:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Slow Period");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%K");
				break;
			case 2:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%D");
				break;
			case 3:
				def->iArgType = MSXCustom;
				def->iNCustomStrings = 10; // number of custom strings (number of total supported average types / 2)
				strcpy (def->szArgName, "Method");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
		case 6: // STOSD
		switch(n_arg){
			case 0:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "Slow Period");
				break;
			case 1:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%K");
				break;
			case 2:
				def->iArgType = MSXNumeric;
				strcpy(def->szArgName, "%D");
				break;
			case 3:
				def->iArgType = MSXCustom;
				def->iNCustomStrings = 10; // number of custom strings (number of total supported average types / 2)
				strcpy (def->szArgName, "Method");
				break;
			default:
				ret = MSX_ERROR;
				break;
		}
		break;
		case 7: // KAI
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
		case 8: // TILL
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
					strcpy(def->szArgName, "Volume Factor");
					break;
				default:
					ret = MSX_ERROR;
					break;
			}
			break;
		case 9: // ENVTOP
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
					def->iArgType = MSXCustom;
					def->iNCustomStrings = 10;
					strcpy(def->szArgName, "MA Method");
					break;
				case 3:
					def->iArgType = MSXNumeric;
					strcpy(def->szArgName, "Shift");
					break;
				default:
					ret = MSX_ERROR;
					break;
			}
			break;
		case 10: // ENVBOT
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
					def->iArgType = MSXCustom;
					def->iNCustomStrings = 10;
					strcpy(def->szArgName, "MA Method");
					break;
				case 3:
					def->iArgType = MSXNumeric;
					strcpy(def->szArgName, "Shift");
					break;
				default:
					ret = MSX_ERROR;
					break;
			}
			break;
		case 11: // VADE
			switch(n_arg){
			default:
				ret = MSX_ERROR;
				break;
			}
			break;
	}

	return ret;
}

// This is to be called by Metastock in order to provide the given numbered function(s) with given 
// custom string arguments. Mostly used when MA type is necessary.
DLL_EXPOSED_FUNCTION(BOOL) MSXNthCustomString (int function_number, int argument_number,
                                   int string_number, MSXFuncCustomString *custom_string)
{
	BOOL ret = MSX_SUCCESS;
	custom_string->szString[0] = '\0';
	custom_string->iID = -1;

	typedef struct {
	   char *szString;
	   int  iID;
	} LocalStringElement;
  
	LocalStringElement mov_strings[] = {
	  {"Simple",      0}, {"S", 0},
	  {"Triangular",  1}, {"TRI", 1},
	  {"Weighted",    2}, {"W", 2},
	  {"Exponential", 3}, {"E", 3},
	  {"Variable", 4}, {"VAR",4}
	};
  switch (function_number) {
  case 5:
  case 6:
    switch (argument_number) {
    case 3:
      if(string_number >= 0 && string_number < sizeof(mov_strings)/sizeof(LocalStringElement)) {
        strncpy (custom_string->szString, mov_strings[string_number].szString,
                 sizeof(custom_string->szString)-1);
        custom_string->iID = mov_strings[string_number].iID;
      }
      break;
    default:
      ret = MSX_ERROR;
      break;
    }
    break;
  case 9:
  case 10:
    switch (argument_number) {
    case 2:
      if(string_number >= 0 && string_number < sizeof(mov_strings)/sizeof(LocalStringElement)) {
        strncpy (custom_string->szString, mov_strings[string_number].szString,
                 sizeof(custom_string->szString)-1);
        custom_string->iID = mov_strings[string_number].iID;
      }
      break;
    default:
      ret = MSX_ERROR;
      break;
    }
    break;
  default:
    ret = MSX_ERROR;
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
	outputArray->iFirstValid = -1;
	outputArray->iLastValid = -1;

	const int per = (period < 1) ? 1 : static_cast<int>(period);
	const int dataFirst = dataArray->iFirstValid;
	const int last = dataArray->iLastValid;
	if(dataFirst < 0 || last < dataFirst + per + 10) return; 

	MSXDataInfoRec vidya_list;
	vidya_list.pfValue = new float[last+1];
	vidya_list.iFirstValid = dataFirst;
	vidya_list.iLastValid = last;
	VariableMovingAverage vidya(
		static_cast<uint16_t>(per),
		dataArray,
		&vidya_list
	);
	vidya();

	const int first = vidya_list.iFirstValid; 
	const float down = 1.0f - (percentage/1000);
	const float up = 1.0f + (percentage/1000);
	for(int i = first; i <= last; i++){
		const float lower = vidya_list.pfValue[i]*down;
		const float upper = vidya_list.pfValue[i]*up;
		float value;
		if(i == first){value = lower;} 
		else if(lower > outputArray->pfValue[i-1]){value = lower;}
		else if(upper < outputArray->pfValue[i-1]){value = upper;}
		else{value = outputArray->pfValue[i-1];}
		outputArray->pfValue[i] = (type==MOSTIndicator)?(((int)(value/0.025f+0.50f))*0.025f):value;
	}
	delete[] vidya_list.pfValue;
	outputArray->iFirstValid = first;
	outputArray->iLastValid = last;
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
	int period = a_psNumericArgs->fNumerics[0];
	const int per = (period < 1) ? 1 : static_cast<int>(period);
	const int dataFirst = a_psArrayArgs->psDataInfoRecs[0]->iFirstValid;
	const int last = a_psArrayArgs->psDataInfoRecs[0]->iLastValid;
	if(dataFirst < 0 || last < dataFirst + per + 10) return MSX_ERROR; 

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
	float top = 0.0f, bot = 0.0f;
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

BOOL __stdcall AlfaT(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psArrayArgs || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
	const unsigned int per = a_psNumericArgs->fNumerics[0];
	const unsigned int coeff = a_psNumericArgs->fNumerics[1];
	unsigned int first = MAX(a_psBasic->sHigh.iFirstValid, MAX(a_psBasic->sLow.iFirstValid, MAX(a_psBasic->sClose.iFirstValid, a_psBasic->sVol.iFirstValid)));
	unsigned int last = MIN(a_psBasic->sHigh.iLastValid, MIN(a_psBasic->sLow.iLastValid, MIN(a_psBasic->sClose.iLastValid, a_psBasic->sVol.iLastValid)));
	MSXDataInfoRec ind_vlt; // volatility indicator data array
	ind_vlt.pfValue = new float[last+1];
	ind_vlt.iFirstValid = first + per;
	ind_vlt.iLastValid = last;
	if(a_psBasic->sVol.iFirstValid >= 0 && a_psBasic->sVol.iLastValid-a_psBasic->sVol.iFirstValid > per){
		MoneyFlowIndex mfi(per,a_psBasic,&ind_vlt);
		mfi();
	}
	else{
		RelativeStrengthIndex rsi(per,a_psBasic,&ind_vlt);
		rsi();
	}
	MSXDataInfoRec atr;
	atr.pfValue = new float[last+1];
	atr.iFirstValid = first + per;
	atr.iLastValid = last;
	AverageTrueRange atr_(per,a_psBasic,&atr);
	atr_();
	a_psResult->psResultArray->pfValue[first] = a_psBasic->sClose.pfValue[first];
	for(int i = first+1; i <= last; i++){
		float upT = a_psBasic->sLow.pfValue[i] - (atr.pfValue[i] * coeff);
		float downT = a_psBasic->sHigh.pfValue[i] + (atr.pfValue[i] * coeff);
		if(ind_vlt.pfValue[i] >= 50){
			if(upT < a_psResult->psResultArray->pfValue[i-1]){
				a_psResult->psResultArray->pfValue[i] = a_psResult->psResultArray->pfValue[i-1];
			}
			else{
				a_psResult->psResultArray->pfValue[i] = upT;			
			}
		}
		else{
			if(downT > a_psResult->psResultArray->pfValue[i-1]){
				a_psResult->psResultArray->pfValue[i] = a_psResult->psResultArray->pfValue[i-1];
			}
			else{
				a_psResult->psResultArray->pfValue[i] = downT;
			}
		}
	}
	delete[] ind_vlt.pfValue;
	delete[] atr.pfValue;
	return MSX_SUCCESS;
}

BOOL __stdcall STOSK(const MSXDataRec *a_psBasic, 
                     const MSXDataInfoRecArgsArray *a_psArrayArgs,
                     const MSXNumericArgsArray *a_psNumericArgs, 
                     const MSXStringArgsArray *a_psStringArgs, 
                     const MSXCustomArgsArray *a_psCustomArgs,  
                     MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psResult || !a_psCustomArgs) return MSX_ERROR;
	unsigned int first = MAX(a_psBasic->sHigh.iFirstValid, MAX(a_psBasic->sLow.iFirstValid, MAX(a_psBasic->sClose.iFirstValid, a_psBasic->sVol.iFirstValid)));
	unsigned int last = MIN(a_psBasic->sHigh.iLastValid, MIN(a_psBasic->sLow.iLastValid, MIN(a_psBasic->sClose.iLastValid, a_psBasic->sVol.iLastValid)));
	int ma_method = a_psCustomArgs->iCustomIDs[0];
	const unsigned int slow_per = a_psNumericArgs->fNumerics[0];
	const unsigned int k_per = a_psNumericArgs->fNumerics[1];
	const unsigned int d_per = a_psNumericArgs->fNumerics[2];

	MSXDataInfoRec stosk_buf;
	stosk_buf.pfValue = new float[last+1];
	stosk_buf.iFirstValid = first;
	stosk_buf.iLastValid = last;
	StochKIndicator stochk(k_per,a_psBasic,&stosk_buf);
	stochk();
	switch(ma_method){
		case 0: { // Simple
			SimpleMovingAverage mov(slow_per, &stosk_buf, a_psResult->psResultArray);
			mov();
			break;
		}
		case 1: { // Triangular
			TriangularMovingAverage mov(slow_per, &stosk_buf, a_psResult->psResultArray);
			mov();
			break;
		}
		case 2: { // Weighted
			WeightedMovingAverage mov(slow_per, &stosk_buf, a_psResult->psResultArray);
			mov();
			break;
		}
		case 3: { // Exponential
			ExponentialMovingAverage mov(slow_per, &stosk_buf, a_psResult->psResultArray);
			mov();
			break;
		}
		case 4: { // Variable
			VariableMovingAverage mov(slow_per, &stosk_buf, a_psResult->psResultArray);
			mov();
			break;
		}
		default: {
			strncpy(a_psResult->szExtendedError, "Undefined method argument", sizeof(a_psResult->szExtendedError)-1);
			delete[] stosk_buf.pfValue;
			return MSX_ERROR;
		}
	}
	delete[] stosk_buf.pfValue;
	return MSX_SUCCESS;
}

BOOL __stdcall STOSD(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psResult || !a_psCustomArgs) return MSX_ERROR;
	unsigned int first = MAX(a_psBasic->sHigh.iFirstValid, MAX(a_psBasic->sLow.iFirstValid, MAX(a_psBasic->sClose.iFirstValid, a_psBasic->sVol.iFirstValid)));
	unsigned int last = MIN(a_psBasic->sHigh.iLastValid, MIN(a_psBasic->sLow.iLastValid, MIN(a_psBasic->sClose.iLastValid, a_psBasic->sVol.iLastValid)));
	int ma_method = a_psCustomArgs->iCustomIDs[0];
	const unsigned int slow_per = a_psNumericArgs->fNumerics[0];
	const unsigned int k_per = a_psNumericArgs->fNumerics[1];
	const unsigned int d_per = a_psNumericArgs->fNumerics[2];

	MSXDataInfoRec stosk_buf;
	stosk_buf.pfValue = new float[last+1];
	stosk_buf.iFirstValid = first;
	stosk_buf.iLastValid = last;
	StochKIndicator stochk(k_per,a_psBasic,&stosk_buf);
	stochk();
	MSXDataInfoRec mov_buf;
	mov_buf.pfValue = new float[last+1];
	mov_buf.iFirstValid = first + d_per;
	mov_buf.iLastValid = last;
	switch(ma_method){
		case 0: { // Simple
			SimpleMovingAverage mov(slow_per, &stosk_buf, &mov_buf);
			mov();
			break;
		}
		case 1: { // Triangular
			TriangularMovingAverage mov(slow_per, &stosk_buf, &mov_buf);
			mov();
			break;
		}
		case 2: { // Weighted
			WeightedMovingAverage mov(slow_per, &stosk_buf, &mov_buf);
			mov();
			break;
		}
		case 3: { // Exponential
			ExponentialMovingAverage mov(slow_per, &stosk_buf, &mov_buf);
			mov();
			break;
		}
		case 4: { // Variable
			VariableMovingAverage mov(slow_per, &stosk_buf, &mov_buf);
			mov();
			break;
		}
		default: {
			strncpy(a_psResult->szExtendedError, "Undefined method argument", sizeof(a_psResult->szExtendedError)-1);
			delete[] stosk_buf.pfValue;
			delete[] mov_buf.pfValue;
			return MSX_ERROR;
		}
	}
	ExponentialMovingAverage mov_ema(d_per, &mov_buf, a_psResult->psResultArray);
	mov_ema();
	delete[] stosk_buf.pfValue;
	delete[] mov_buf.pfValue;
	return MSX_SUCCESS;
}

BOOL __stdcall KAI(const MSXDataRec *a_psBasic, 
					            const MSXDataInfoRecArgsArray *a_psArrayArgs,
					            const MSXNumericArgsArray *a_psNumericArgs, 
					            const MSXStringArgsArray *a_psStringArgs, 
					            const MSXCustomArgsArray *a_psCustomArgs,  
								MSXResultRec *a_psResult)
{
	unsigned int per = a_psNumericArgs->fNumerics[0];
	unsigned int first = a_psArrayArgs->psDataInfoRecs[0]->iFirstValid + per;
	unsigned int last = a_psArrayArgs->psDataInfoRecs[0]->iLastValid;
	MSXDataInfoRec mov_buf;
	mov_buf.pfValue = new float[last+1];
	mov_buf.iFirstValid = first;
	mov_buf.iLastValid = last;
	SimpleMovingAverage sma(per,a_psArrayArgs->psDataInfoRecs[0],&mov_buf);
	sma();
	for(int i = first; i <= last; i++){
		a_psResult->psResultArray->pfValue[i] = 100.0f*((a_psArrayArgs->psDataInfoRecs[0]->pfValue[i] - mov_buf.pfValue[i])/mov_buf.pfValue[i]);
	}
	return MSX_SUCCESS;
}

BOOL __stdcall TILL(const MSXDataRec *a_psBasic, 
                         const MSXDataInfoRecArgsArray *a_psArrayArgs,
                         const MSXNumericArgsArray *a_psNumericArgs, 
                         const MSXStringArgsArray *a_psStringArgs, 
                         const MSXCustomArgsArray *a_psCustomArgs,  
                         MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psNumericArgs || !a_psResult) return MSX_ERROR;
	const unsigned int first = MAX(a_psBasic->sHigh.iFirstValid, 
	                           MAX(a_psBasic->sLow.iFirstValid, a_psBasic->sClose.iFirstValid));
	const unsigned int last = MIN(a_psBasic->sHigh.iLastValid, 
	                          MIN(a_psBasic->sLow.iLastValid, a_psBasic->sClose.iLastValid));
	if (first > last) {
		a_psResult->psResultArray->iFirstValid = -1;
		a_psResult->psResultArray->iLastValid = -1;
		return MSX_SUCCESS;
	}
	TillsonT3 t3(a_psNumericArgs->fNumerics[0], a_psArrayArgs->psDataInfoRecs[0], a_psResult->psResultArray, a_psNumericArgs->fNumerics[1]);
	t3();
	return MSX_SUCCESS;
}

BOOL __stdcall ENVTOP(const MSXDataRec *a_psBasic, 
                         const MSXDataInfoRecArgsArray *a_psArrayArgs,
                         const MSXNumericArgsArray *a_psNumericArgs, 
                         const MSXStringArgsArray *a_psStringArgs, 
                         const MSXCustomArgsArray *a_psCustomArgs,  
                         MSXResultRec *a_psResult)
{
	unsigned int per = a_psNumericArgs->fNumerics[0];
	float percent = a_psNumericArgs->fNumerics[1];
	unsigned int first = a_psArrayArgs->psDataInfoRecs[0]->iFirstValid + per + 10;
	unsigned int last = a_psArrayArgs->psDataInfoRecs[0]->iLastValid;
	int ma_method = a_psCustomArgs->iCustomIDs[0];
	MSXDataInfoRec mov_buf;
	mov_buf.pfValue = new float[last+1];
	mov_buf.iFirstValid = first;
	mov_buf.iLastValid = last;
	switch(ma_method){
		case 0: { // Simple
			SimpleMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 1: { // Triangular
			TriangularMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 2: { // Weighted
			WeightedMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 3: { // Exponential
			ExponentialMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 4: { // Variable
			VariableMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		default: {
			strncpy(a_psResult->szExtendedError, "Undefined method argument", sizeof(a_psResult->szExtendedError)-1);
			delete[] mov_buf.pfValue;
			return MSX_ERROR;
		}
	}
	a_psResult->psResultArray->iFirstValid = first;
	a_psResult->psResultArray->iLastValid = last;
	for(int i = first; i <= last; i++){
		a_psResult->psResultArray->pfValue[i] = mov_buf.pfValue[i]*(1+(percent/100.0f));
	}
	delete[] mov_buf.pfValue;
	return MSX_SUCCESS;
}

BOOL __stdcall ENVBOT(const MSXDataRec *a_psBasic, 
                         const MSXDataInfoRecArgsArray *a_psArrayArgs,
                         const MSXNumericArgsArray *a_psNumericArgs, 
                         const MSXStringArgsArray *a_psStringArgs, 
                         const MSXCustomArgsArray *a_psCustomArgs,  
                         MSXResultRec *a_psResult)
{
	unsigned int per = a_psNumericArgs->fNumerics[0];
	float percent = a_psNumericArgs->fNumerics[1];
	unsigned int first = a_psArrayArgs->psDataInfoRecs[0]->iFirstValid + per + 10;
	unsigned int last = a_psArrayArgs->psDataInfoRecs[0]->iLastValid;
	int ma_method = a_psCustomArgs->iCustomIDs[0];
	MSXDataInfoRec mov_buf;
	mov_buf.pfValue = new float[last+1];
	mov_buf.iFirstValid = first;
	mov_buf.iLastValid = last;
	switch(ma_method){
		case 0: { // Simple
			SimpleMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 1: { // Triangular
			TriangularMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 2: { // Weighted
			WeightedMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 3: { // Exponential
			ExponentialMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		case 4: { // Variable
			VariableMovingAverage mov(per, a_psArrayArgs->psDataInfoRecs[0], &mov_buf);
			mov();
			break;
		}
		default: {
			strncpy(a_psResult->szExtendedError, "Undefined method argument", sizeof(a_psResult->szExtendedError)-1);
			delete[] mov_buf.pfValue;
			return MSX_ERROR;
		}
	}
	a_psResult->psResultArray->iFirstValid = first;
	a_psResult->psResultArray->iLastValid = last;
	for(int i = first; i <= last; i++){
		a_psResult->psResultArray->pfValue[i] = mov_buf.pfValue[i]*(1-(percent/100.0f));
	}
	delete[] mov_buf.pfValue;
	return MSX_SUCCESS;
}
BOOL __stdcall VADE(const MSXDataRec *a_psBasic, 
                         const MSXDataInfoRecArgsArray *a_psArrayArgs,
                         const MSXNumericArgsArray *a_psNumericArgs, 
                         const MSXStringArgsArray *a_psStringArgs, 
                         const MSXCustomArgsArray *a_psCustomArgs,  
                         MSXResultRec *a_psResult)
{
	if (!a_psBasic || !a_psResult || !a_psCustomArgs) return MSX_ERROR;
    const int iFirst = a_psBasic->sClose.iFirstValid;
    const int iLast  = a_psBasic->sClose.iLastValid;

    for (int i = iFirst; i <= iLast; ++i)
    {
        MSDateConverter<SYSTEMTIME> day(a_psBasic->psDate[i].lDate);
        const bool bExpires = day.IsValid() && IsExpirationDate(day.Get());
        a_psResult->psResultArray->pfValue[i] = bExpires ? 1.0f : 0.0f;
    }

    a_psResult->psResultArray->iFirstValid = iFirst;
    a_psResult->psResultArray->iLastValid  = iLast;
    return MSX_SUCCESS;
	return MSX_SUCCESS;
}
