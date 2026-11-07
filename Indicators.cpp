/*
	This file will be having the indicators necessary to calculate
	the other indicators.

	Copyright (c) 2026 - Terabyte Forever
*/
#include "Indicators.h"
#include "Averages.h"
#include <cmath>

Indicators<MSXDataInfoRec>::Indicators(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray){
	this->_dataArray = dataArray;
	this->_per = per;
	this->_outputArray = outputArray;
}
Indicators<MSXDataRec>::Indicators(const uint16_t per, const MSXDataRec* dataArray, MSXDataInfoRec* outputArray){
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

void AverageTrueRange::operator()(){
	if(!_dataArray || !_outputArray){return;}
	unsigned int first = MAX(_dataArray->sHigh.iFirstValid, MAX(_dataArray->sLow.iFirstValid, _dataArray->sClose.iFirstValid));
	unsigned int end = MIN(_dataArray->sHigh.iLastValid, MIN(_dataArray->sLow.iLastValid, _dataArray->sClose.iLastValid));
	
	const unsigned int per = (_per < 1) ? 1 : _per;
	unsigned int start = first + per;

	if(start > end || per > end - first){
		_outputArray->iFirstValid = -1;
		_outputArray->iLastValid = -1;
		return;
	}
	for(unsigned int i = first; i < start; i++){
		_outputArray->pfValue[i] = 0.0f;
	}
	float sum_tr = 0.0f;
	for(unsigned int i = first + 1; i <= start; i++){
		sum_tr += MAX(_dataArray->sHigh.pfValue[i], _dataArray->sClose.pfValue[i-1]) - MIN(_dataArray->sLow.pfValue[i], _dataArray->sClose.pfValue[i-1]);
	}
	_outputArray->pfValue[start] = sum_tr / per;
	for(unsigned int i = start + 1; i <= end; i++){
		float tr = MAX(_dataArray->sHigh.pfValue[i], _dataArray->sClose.pfValue[i-1]) - MIN(_dataArray->sLow.pfValue[i], _dataArray->sClose.pfValue[i-1]);
		_outputArray->pfValue[i] = ((_outputArray->pfValue[i-1] * (per - 1)) + tr) / per;
	}

	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = end;
}