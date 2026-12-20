#pragma once

// BasicMath.h: interface for the CBasicMath class.
//
//////////////////////////////////////////////////////////////////////


#include "fit/Vector.h"
#include <SpectralEvaluation/Fit/FitException.h>


using namespace MathFit;

class CBasicMath
{
public:
    void Div(double* fFirst, int iSize, double fConst);
    void Sub(double* fFirst, int iSize, double fConst);
    void Add(double* fFirst, int iSize, double fConst);
    void Div(double* fFirst, double* fSec, int iSize, double fFactor = 0.0);
    void Sub(double* fFirst, double* fSec, int iSize, double fFactor = 0.0);
    void Add(double* fFirst, double* fSec, int iSize, double fFactor = 0.0);
    void Zero(double* fData, int iSize, double fZeroLimit);
    double* Log(double* fData, int iSize);
    double* HighPassBinomial(double* fData, int iSize, int iNIterations);
    double* LowPassBinomial(double* fData, int iSize, int iNIterations);

    // Delog, Mul and ShiftAndSqueeze are not called by MobileDOAS itself. SpectralEvaluation has its
    // own class CBasicMath with the same name, whose BasicMath.cpp is not part of DMSpec.vcxproj, so the
    // SpectralEvaluation sources compiled into MobileDOAS call these implementations instead.
    double* Delog(double* fData, int iSize);
    void Mul(double* fFirst, int iSize, double fConst);
    bool ShiftAndSqueeze(CVector& vXData, CVector& vYData, double fOrigin, double fShift, double fSqueeze);

    CBasicMath();
    virtual ~CBasicMath();
};
