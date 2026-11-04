/*
	This file will be having the moving averages necessary to calculate the 
	other indicators.

	2026 - Terabyte Forever
*/
#include "Averages.h"
#include "Indicators.h"
#include <cstring>
#include <cmath>

#define MAX(a,b) (a > b)?(a):(b)
#define MIN(a,b) (a < b)?(a):(b)

Averages::Averages(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray){
	this->_dataArray = dataArray;
	this->_per = per;
	this->_outputArray = outputArray;
}
void SimpleMovingAverage::operator()(){
	if(!_dataArray || !_outputArray){return;}
	const uint16_t first = _dataArray->iFirstValid;
	const uint16_t last = _dataArray->iLastValid;
	if(first > last || _per > last - first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
	for(uint16_t i = first + _per; i <= last; i++){
		float sum = 0;
		for(uint16_t j = i - _per - 1; j <= i; j++){
			sum += _dataArray->pfValue[j];
		}
		_outputArray->pfValue[i] = sum / _per;
	}
	_outputArray->iFirstValid = first + _per;
	_outputArray->iLastValid = last;
}

void ExponentialMovingAverage::operator()(){
	if(!_dataArray || !_outputArray){return;}
	const uint16_t first = _dataArray->iFirstValid;
	const uint16_t last = _dataArray->iLastValid;
	if(first > last || _per > last - first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
	float mult = 2.0f / (_per + 1);
	_outputArray->pfValue[first + _per] = _dataArray->pfValue[first + _per];
	for(uint16_t i = first + _per; i <= last; i++){
		_outputArray->pfValue[i] = (_dataArray->pfValue[i] * mult) + (_outputArray->pfValue[i-1] * (1-mult));
	}
	_outputArray->iFirstValid = first + _per;
	_outputArray->iLastValid = last;
}

void VariableMovingAverage::operator()(){
	if(!_dataArray || !_outputArray){return;}
	int first = _dataArray->iFirstValid;
	int last = _dataArray->iLastValid;
	if(first > last || _per > last - first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
	_outputArray->pfValue[MAX(first + _per, first + 10)-1] = _dataArray->pfValue[MAX(first + _per, first + 10)-1];
	MSXDataInfoRec cmo;
	cmo.pfValue = new float[last+1];
	cmo.iFirstValid = first + 10;
	cmo.iLastValid = last;
	float sc = 2.0f/(_per + 1);
	ChandeMomentumOsc cmo_ind = ChandeMomentumOsc(9,_dataArray,&cmo);
	cmo_ind();
	for(uint16_t i = MAX(first + _per, first + 10); i <= last; i++){
		float alpha = sc * fabsf(cmo.pfValue[i]);
		_outputArray->pfValue[i] = (alpha * _dataArray->pfValue[i]) + ((1-alpha)*_outputArray->pfValue[i-1]);
	}
	delete[] cmo.pfValue;
	_outputArray->iFirstValid = MAX(first + _per, first + 10);
	_outputArray->iLastValid = last;
}