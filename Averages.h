/*
	This file will be having the moving averages necessary to calculate the 
	other indicators.

	2026 - Terabyte Forever
*/
#include <cstdint>
#include "MSXStruc.h"

class Averages{
public:
	Averages();
	Averages(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray);
	virtual void operator()() = 0;
	virtual ~Averages(){}
protected:
	const MSXDataInfoRec* _dataArray;
	MSXDataInfoRec* _outputArray;
	uint16_t _per;
	unsigned int _first, _last;
};

class SimpleMovingAverage : public Averages{
public:
	SimpleMovingAverage(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Averages(per, dataArray, outputArray){}
	virtual void operator()() override;
};
class ExponentialMovingAverage : public Averages{
public:
	ExponentialMovingAverage(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Averages(per, dataArray, outputArray){}
	virtual void operator()() override;
};
class VariableMovingAverage : public Averages{
public:
	VariableMovingAverage(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Averages(per, dataArray, outputArray){}
	virtual void operator()() override;
};
class WeightedMovingAverage : public Averages{
public:
	WeightedMovingAverage(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Averages(per, dataArray, outputArray){}
	virtual void operator()() override;
};
class TriangularMovingAverage : public Averages{
public:
	TriangularMovingAverage(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Averages(per, dataArray, outputArray){}
	virtual void operator()() override;
};