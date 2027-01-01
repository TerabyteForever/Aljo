# Aljo
Aljo is a Metastock DLL that allows you to port your systems from Matriks, with no friction. All you have to do is find & replace (`CTRL`+`H` on most text editors including *Notepad*) the name that is not available on Metastock by default.

## Usage example: OTT indicator
Let's say that you have a system that uses the indicator OTT. 

```
OTT(C,2,1.4)
```

Instead of spending time desperately searching for the indicator code and translating indicators to Metastock formula language, you can forward those calls to Aljo, by replacing the function name with `EXTFML()` calls.

![Find and Replace operation, replacing OTT function with Aljo DLL call, using EXTFML Metastock function.](images/image-1.png)
> You can use OTT without desperately searching for the Metastock code online!

The resulting code will be:

```
EXTFML("ALJO.OTT",C,2,1.4)
```
...which forwards the OTT calls to Aljo.

![Output result of the OTT code above](images/graph.jpg)

## Installation
To install Aljo, simply download the DLL from the "Releases" panel on the right. Copy the DLL to Metastock installation path > "External Function DLLs" folder.

## Functions available
- `Aljo.OTT` -> Optimized Trend Tracker by Anil Ozeksi
- `Aljo.MOST` -> Moving Stop Loss by Anil Ozeksi
- `Aljo.OTTSup` -> OTT Support Line
- `Aljo.STrend` -> SuperTrend
- `Aljo.AlfaT` -> AlphaTrend indicator by Kivanc Ozbilgic
- `Aljo.STOSK` -> Stochastic Oscillator %K
- `Aljo.STOSD` -> Stochastic Oscillator %D
- `Aljo.KAI` -> Kairi Indicator
- `Aljo.TILL` -> Tillson T3 Moving Average by Tim Tillson
- `Aljo.ENVTOP` -> Envelope Top Band
- `Aljo.ENVBOT` -> Envelope Bottom Band
- `Aljo.VADE` -> Marks the VIOP option expiration days.

## Building from source
Requirements:
- VS 2010 (or Visual C++ 2010 Express, which you can find on Microsoft website),
- MSX DLL bought from Metastock
- Aljo source code

Open up the project on VS 2010 and build.

> Since VS 2010 wouldn't compile modern C++ code, all modern C++ contributions (except some of the C++11 features supported by VS 2010) will be banished.

## Warning
This software is distributed under terms of the MIT licence. Refer to this link for more information: https://opensource.org/license/mit

Aljo is not associated with Matriks, Equis International, Metastock, nor Thompson Reuters.