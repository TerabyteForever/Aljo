/*
	This file will be having the indicators necessary to calculate
	the other indicators.

	Copyright (c) 2026 - Terabyte Forever
*/
#include "Indicators.h"

Indicators::Indicators(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray){
	this->_dataArray = dataArray;
	this->_per = per;
	this->_outputArray = outputArray;
}

void ChandeMomentumOsc::operator()(){
	if(!_dataArray || !_outputArray){return;}
	const uint16_t first = _dataArray->iFirstValid;
	const uint16_t last = _dataArray->iLastValid;
	if(first > last || _per > last - first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
	
	for(uint16_t i = first; i <= last; i++){
		if(i <= first + _per){
			_outputArray->pfValue[i] = 0.0f;
			continue;
		}
		float diff = 0, su = 0, sd= 0;
		for(int j = i - _per + 1; j <= i; j++){
			diff = _dataArray->pfValue[j] - _dataArray->pfValue[j-1];
			if(diff > 0){su+=diff;}
			else if(diff <= 0){sd+=-diff;}
		}
		float total = su + sd;
		_outputArray->pfValue[i] = (total > 0.0f) ? ((su - sd) / total) : 0.0f; // division by zero protection.
	}
	_outputArray->iFirstValid = first + _per;
	_outputArray->iLastValid = last;
}
