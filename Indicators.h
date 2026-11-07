/*
	This file will be having the indicators necessary to calculate
	the other indicators.

	Copyright (c) 2026 - Terabyte Forever
*/
#include <cstdint>
#include "MSXStruc.h"

#define MAX(x, y) (((x) > (y)) ? (x) : (y))
#define MIN(x, y) (((x) < (y)) ? (x) : (y))

// Common interface for all the indicators.
template <typename DataArrayT>
class Indicators{
	public:
		Indicators();
		Indicators(const uint16_t per, const DataArrayT* dataArray, MSXDataInfoRec* outputArray);
		virtual void operator()() = 0;
		virtual ~Indicators(){}
	protected:
		const DataArrayT* _dataArray;
		MSXDataInfoRec* _outputArray;
		uint16_t _per;
};
// This is a specialization for indicators which take data array parameters.
template <>
class Indicators<MSXDataInfoRec>{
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

// This is a specialization for indicators that don't take any data array parameters.
template <>
class Indicators<MSXDataRec>{
	public:
		Indicators();
		Indicators(const uint16_t per, const MSXDataRec* dataArray, MSXDataInfoRec* outputArray);
		virtual void operator()() = 0;
		virtual ~Indicators(){}
	protected:
		const MSXDataRec* _dataArray;
		MSXDataInfoRec* _outputArray;
		uint16_t _per;
};

class ChandeMomentumOsc : public Indicators<MSXDataInfoRec>{
public:
	ChandeMomentumOsc(const uint16_t per, const MSXDataInfoRec* dataArray, MSXDataInfoRec* outputArray) : Indicators(per, dataArray, outputArray){}
	virtual void operator()() override;
};

class AverageTrueRange : public Indicators<MSXDataRec>{
public:
	AverageTrueRange(const uint16_t per, const MSXDataRec* dataArray, MSXDataInfoRec* outputArray) : Indicators(per, dataArray, outputArray){}
	virtual void operator()() override;
};
