/*
	This file will be having the moving averages necessary to calculate the 
	other indicators.

	2026 - Terabyte Forever
*/
#include "Averages.h"
#include "Indicators.h"
#include <cstring>
#include <cmath>

Averages::Averages(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray){
	if(!_dataArray || !_outputArray){return;}
	this->_dataArray = dataArray;
	this->_per = (per < 1) ? 1 : per;
	this->_outputArray = outputArray;
	this->_first = _dataArray->iFirstValid + _per;
	this->_last = _dataArray->iLastValid;
	if(_first > _last || _per > _last - _first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
		return;
	}
}
void SimpleMovingAverage::operator()(){
	for(uint16_t i = _first; i <= _last; i++){
		float sum = 0;
		for(uint16_t j = i - _per + 1; j <= i; j++){
			sum += _dataArray->pfValue[j];
		}
		_outputArray->pfValue[i] = sum / _per;
	}
	_outputArray->iFirstValid = _first;
	_outputArray->iLastValid = _last;
}

void ExponentialMovingAverage::operator()(){
	float mult = 2.0f / (_per + 1);
	_outputArray->pfValue[_first] = _dataArray->pfValue[_first + _per];
	for(uint16_t i = _first; i <= _last; i++){
		_outputArray->pfValue[i] = (_dataArray->pfValue[i] * mult) + (_outputArray->pfValue[i-1] * (1-mult));
	}
	_outputArray->iFirstValid = _first;
	_outputArray->iLastValid = _last;
}

void VariableMovingAverage::operator()(){
	_outputArray->pfValue[MAX(_first, _first + 10)-1] = _dataArray->pfValue[MAX(_first, _first + 10)-1];
	MSXDataInfoRec cmo;
	cmo.pfValue = new float[_last+1];
	cmo.iFirstValid = _first + 10;
	cmo.iLastValid = _last;
	float sc = 2.0f/(_per + 1);
	ChandeMomentumOsc cmo_ind = ChandeMomentumOsc(9,_dataArray,&cmo);
	cmo_ind();
	for(uint16_t i = MAX(_first, _first + 10); i <= _last; i++){
		float alpha = sc * fabsf(cmo.pfValue[i]);
		_outputArray->pfValue[i] = (alpha * _dataArray->pfValue[i]) + ((1-alpha)*_outputArray->pfValue[i-1]);
	}
	delete[] cmo.pfValue;
	_outputArray->iFirstValid = MAX(_first, _first + 10);
	_outputArray->iLastValid = _last;
}

void TriangularMovingAverage::operator()(){
	if(!_dataArray || !_outputArray) return;
	const uint16_t firstValid = _dataArray->iFirstValid;
	const uint16_t start = firstValid + _per - 1;
	for(uint16_t i = firstValid; i < start; i++){
		_outputArray->pfValue[i] = _dataArray->pfValue[i];
	}
	float weight_sum = 0.0f;
	for(uint16_t k = 1; k <= _per; k++){
		weight_sum += static_cast<float>(MIN(k, _per - k + 1));
	}
	for(uint16_t i = _first - 1; i <= _last; i++){
		float sum = 0.0f;
		for(uint16_t k = 1; k <= _per; k++){
			float w = static_cast<float>(MIN(k, _per - k + 1));
			sum += _dataArray->pfValue[i - _per + k] * w;
		}
		_outputArray->pfValue[i] = sum / weight_sum;
	}
	_outputArray->iFirstValid = _first;
	_outputArray->iLastValid = _last;
}

void WeightedMovingAverage::operator()(){
	const uint16_t start = _first - 1;
	if(start > _last || _per > (_last - _first + 1)){
		_outputArray->iFirstValid = -1;
		_outputArray->iLastValid = -1;
		return;
	}
	for(uint16_t i = _first; i < start; i++){
		_outputArray->pfValue[i] = _dataArray->pfValue[i];
	}
	const float weight_sum = (float)(_per * (_per + 1)) / 2.0f;
	for(uint16_t i = start; i <= _last; i++){
		float sum = 0.0f;
		for(uint16_t k = 1; k <= _per; k++){
			sum += _dataArray->pfValue[i - _per + k] * (float)(k);
		}
		_outputArray->pfValue[i] = sum / weight_sum;
	}
	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = _last;
}