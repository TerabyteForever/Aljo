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
		for(uint16_t j = i - _per + 1; j <= i; j++){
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
	_outputArray->pfValue[first + _per - 1] = 1;
	for(uint16_t i = first + _per; i <= last; i++){
		_outputArray->pfValue[i] = (_dataArray->pfValue[i] * mult) + (_outputArray->pfValue[i-1] * (1-mult));
	}
	_outputArray->iFirstValid = first + _per;
	_outputArray->iLastValid = last;
}

void VariableMovingAverage::operator()(){
	if(!_dataArray || !_outputArray){return;}
	const uint16_t first = _dataArray->iFirstValid;
	const uint16_t last = _dataArray->iLastValid;
	if(first > last || _per > last - first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
	float* cmo = new float[last+1];
	float sc = 2.0f/(_per + 1);
	for(uint16_t i = MAX(first + _per + 1,9); i <= last; i++){
		float su = 0, sd= 0;
		for(int j = i - 8; j <= i; j++){ // constant 9 period cmo calculated here, since the C++ version used here is ancient, i couldn't even use vector. thus, i had to bury this here...
			float diff = _dataArray->pfValue[j] - _dataArray->pfValue[j-1];
			if(diff > 0){su+=diff;}
			else if(diff <= 0){sd+=-diff;}
		}
		cmo[i] = (su-sd)/(su+sd);
		float alpha = sc * fabsf(cmo[i]);
		_outputArray->pfValue[i] = (alpha * _dataArray->pfValue[i]) + ((1-alpha)*_outputArray->pfValue[i-1]);
	}
	delete[] cmo;
	_outputArray->iFirstValid = first + _per + 1;
	_outputArray->iLastValid = last;
}