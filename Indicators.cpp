/*
	This file will be having the indicators necessary to calculate
	the other indicators.

	Copyright (c) 2026 - Terabyte Forever
*/
#include "Indicators.h"
#include "Averages.h"
#include <cmath>

Indicators<MSXDataInfoRec>::Indicators(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray){
	if(!_dataArray || !_outputArray) return;
	this->_dataArray = dataArray;
	this->_per = per;
	this->_outputArray = outputArray;
	this->_first = _dataArray->iFirstValid;
	this->_last = _dataArray->iLastValid;
	if(_first > _last || _per > _last - _first){
		_outputArray->iFirstValid = -1;
        _outputArray->iLastValid = -1;
	}
}
Indicators<MSXDataRec>::Indicators(const uint16_t per, const MSXDataRec* dataArray, MSXDataInfoRec* outputArray){
	this->_dataArray = dataArray;
	this->_per = per;
	this->_outputArray = outputArray;
	this->_first = MAX(_dataArray->sHigh.iFirstValid, MAX(_dataArray->sLow.iFirstValid, _dataArray->sClose.iFirstValid));
	this->_last = MIN(_dataArray->sHigh.iLastValid, MIN(_dataArray->sLow.iLastValid, _dataArray->sClose.iLastValid));
}

void ChandeMomentumOsc::operator()(){
	for(uint16_t i = _first; i <= _last; i++){
		if(i <= _first + _per){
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
	_outputArray->iFirstValid = _first + _per;
	_outputArray->iLastValid = _last;
}

void AverageTrueRange::operator()(){
	const unsigned int per = (_per < 1) ? 1 : _per;
	unsigned int start = _first + per;

	if(start > _last || per > _last - _first){
		_outputArray->iFirstValid = -1;
		_outputArray->iLastValid = -1;
		return;
	}
	for(unsigned int i = _first; i < start; i++){
		_outputArray->pfValue[i] = 0.0f;
	}
	float sum_tr = 0.0f;
	for(unsigned int i = _first + 1; i <= start; i++){
		sum_tr += MAX(_dataArray->sHigh.pfValue[i], _dataArray->sClose.pfValue[i-1]) - MIN(_dataArray->sLow.pfValue[i], _dataArray->sClose.pfValue[i-1]);
	}
	_outputArray->pfValue[start] = sum_tr / per;
	for(unsigned int i = start + 1; i <= _last; i++){
		float tr = MAX(_dataArray->sHigh.pfValue[i], _dataArray->sClose.pfValue[i-1]) - MIN(_dataArray->sLow.pfValue[i], _dataArray->sClose.pfValue[i-1]);
		_outputArray->pfValue[i] = ((_outputArray->pfValue[i-1] * (per - 1)) + tr) / per;
	}

	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = _last;
}

void MoneyFlowIndex::operator()(){
	const unsigned int per = (_per < 1) ? 1 : _per;
	int baseFirst = MAX(_first, _dataArray->sVol.iFirstValid);
	int last = MIN(_last, _dataArray->sVol.iLastValid);

	int start = baseFirst + per;

	if(start > last || per > last - baseFirst){
		_outputArray->iFirstValid = -1;
		_outputArray->iLastValid = -1;
		return;
	}

	for(int i = baseFirst; i < start; i++){
		_outputArray->pfValue[i] = 50.0f; 
	}

	for(int i = start; i <= last; i++){
		float pf = 0.0f;
		float nf = 0.0f;
		for(int j = i - per + 1; j <= i; j++){
			float hlc3 = (_dataArray->sHigh.pfValue[j] + _dataArray->sLow.pfValue[j] + _dataArray->sClose.pfValue[j]) / 3.0f;
			float hlc3_prev = (_dataArray->sHigh.pfValue[j-1] + _dataArray->sLow.pfValue[j-1] + _dataArray->sClose.pfValue[j-1]) / 3.0f;
			float rawMoneyFlow = hlc3 * _dataArray->sVol.pfValue[j];

			if(hlc3 > hlc3_prev){
				pf += rawMoneyFlow;
			} else if(hlc3 < hlc3_prev){
				nf += rawMoneyFlow;
			}
		}

		float totalFlow = pf + nf;
		if(totalFlow > 0.0f){
			_outputArray->pfValue[i] = 100.0f * (pf / totalFlow);
		} else {
			_outputArray->pfValue[i] = 50.0f;
		}
	}

	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = last;
}

void RelativeStrengthIndex::operator()(){
	const unsigned int per = (_per < 1) ? 1 : _per;
	unsigned int first = _dataArray->sClose.iFirstValid;
	unsigned int end = _dataArray->sClose.iLastValid;
	unsigned int start = first + per;

	if(start > end || per > (end - first)){
		_outputArray->iFirstValid = -1;
		_outputArray->iLastValid = -1;
		return;
	}

	for(unsigned int i = first; i < start; i++){
		_outputArray->pfValue[i] = 50.0f;
	}

	float sumGain = 0.0f;
	float sumLoss = 0.0f;
	for(unsigned int i = first + 1; i <= start; i++){
		float diff = _dataArray->sClose.pfValue[i] - _dataArray->sClose.pfValue[i-1];
		if(diff > 0.0f){
			sumGain += diff;
		} else if(diff < 0.0f){
			sumLoss += -diff;
		}
	}

	float avgGain = sumGain / per;
	float avgLoss = sumLoss / per;

	float total = avgGain + avgLoss;
	_outputArray->pfValue[start] = (total > 0.0f) ? (100.0f * (avgGain / total)) : 50.0f;

	for(unsigned int i = start + 1; i <= end; i++){
		float diff = _dataArray->sClose.pfValue[i] - _dataArray->sClose.pfValue[i-1];
		float gain = (diff > 0.0f) ? diff : 0.0f;
		float loss = (diff < 0.0f) ? -diff : 0.0f;

		avgGain = ((avgGain * (per - 1)) + gain) / per;
		avgLoss = ((avgLoss * (per - 1)) + loss) / per;

		total = avgGain + avgLoss;
		_outputArray->pfValue[i] = (total > 0.0f) ? (100.0f * (avgGain / total)) : 50.0f;
	}

	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = end;
}

void HighestHighValue::operator()(){
	const unsigned int per = (_per < 1) ? 1 : _per;
	unsigned int first = _dataArray->iFirstValid;
	unsigned int end = _dataArray->iLastValid;
	unsigned int start = first + per;

	for(int i = per; i <= end; i++){
		float highest = _dataArray->pfValue[i];
		for(int j = i - per; j <= i; j++){
			highest = (_dataArray->pfValue[j] > highest)?(_dataArray->pfValue[j]):highest;
		}
		_outputArray->pfValue[i] = highest;
	}
	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = end;
}

void LowestLowValue::operator()(){
	const unsigned int per = (_per < 1) ? 1 : _per;
	unsigned int first = _dataArray->iFirstValid;
	unsigned int end = _dataArray->iLastValid;
	unsigned int start = first + per;

	for(int i = per; i <= end; i++){
		float lowest = _dataArray->pfValue[i];
		for(int j = i - per; j <= i; j++){
			lowest = (_dataArray->pfValue[j] < lowest)?(_dataArray->pfValue[j]):lowest;
		}
		_outputArray->pfValue[i] = lowest;
	}
	_outputArray->iFirstValid = start;
	_outputArray->iLastValid = end;
}

void StochKIndicator::operator()(){
	MSXDataInfoRec hhv_buf;
	hhv_buf.pfValue = new float[_last + 1];
	hhv_buf.iFirstValid = _first;
	hhv_buf.iLastValid = _last;

	MSXDataInfoRec llv_buf;
	llv_buf.pfValue = new float[_last + 1];
	llv_buf.iFirstValid = _first;
	llv_buf.iLastValid = _last;

	HighestHighValue hhv(_per, &_dataArray->sHigh, &hhv_buf);
	LowestLowValue   llv(_per, &_dataArray->sLow, &llv_buf);
	hhv();
	llv();
	for(unsigned int i = _first; i < _first; i++){
		_outputArray->pfValue[i] = 50.0f;
	}
	for(unsigned int i = _first; i <= _last; i++){
		float denom = hhv_buf.pfValue[i] - llv_buf.pfValue[i];
		if(denom > 0.0f){
			_outputArray->pfValue[i] = 100.0f * ((_dataArray->sClose.pfValue[i] - llv_buf.pfValue[i]) / denom);
		} else {
			_outputArray->pfValue[i] = 50.0f;
		}
	}

	delete[] hhv_buf.pfValue;
	delete[] llv_buf.pfValue;

	_outputArray->iFirstValid = _first;
	_outputArray->iLastValid = _last;
}