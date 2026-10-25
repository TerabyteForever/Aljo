/*
	This file will be having the indicators necessary to calculate
	the other indicators.

	Copyright (c) 2026 - Terabyte Forever
*/
#include <cstdint>
#include "MSXStruc.h"

class Indicators{
public:
	Indicators();
	Indicators(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray);
	virtual void operator()() = 0;
	virtual ~Indicators(){}
protected:
	const MSXDataInfoRec* _dataArray;
	MSXDataInfoRec* _outputArray;
	uint16_t _per;
};

class ChandeMomentumOsc : public Indicators{
public:
	ChandeMomentumOsc(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Indicators(per, dataArray, outputArray){}
	virtual void operator()() override;
};