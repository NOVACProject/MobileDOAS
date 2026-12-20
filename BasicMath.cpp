// BasicMath.cpp: implementation of the CBasicMath class.
//
//////////////////////////////////////////////////////////////////////

#undef min
#undef max

#include "stdafx.h"
#include "resource.h"
#include "BasicMath.h"
#include "Fit/CubicSplineFunction.h"
#include <math.h>

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#define new DEBUG_NEW
#endif

using namespace MathFit;

CBasicMath::CBasicMath()
{
}

CBasicMath::~CBasicMath()
{
}

double* CBasicMath::LowPassBinomial(double* fData, int iSize, int iNIterations)
{
    std::vector<double> fBuffer(iSize);
    double* fOut = fData;
    double* fIn = fBuffer.data();
    const int iLast = iSize - 1;
    const int iFirst = 0;

    int j, i;
    for (j = 0; j < iNIterations; j++)
    {
        // now swap buffers
        double* fTemp = fIn;
        fIn = fOut;
        fOut = fTemp;

        for (i = iFirst; i < iSize; i++)
        {
            double lMid, lLeft, lRight;

            lMid = fIn[i];
            if (i == iFirst)
            {
                lLeft = fIn[i];
            }
            else
            {
                lLeft = fIn[i - 1];
            }

            if (i == iLast)
            {
                lRight = fIn[i];
            }
            else
            {
                lRight = fIn[i + 1];
            }
            fOut[i] = 0.5 * lMid + 0.25 * lLeft + 0.25 * lRight;
        }
    }
    if (fOut != fData)
    {
        memcpy(fData, fOut, sizeof(double) * iSize);
    }

    return (fData);
}

double* CBasicMath::HighPassBinomial(double* fData, int iSize, int iNIterations)
{
    std::vector<double> fBuffer(iSize);
    int i;

    // create copy of original data
    memcpy(fBuffer.data(), fData, sizeof(double) * iSize);

    // create low pass filtered data
    LowPassBinomial(fBuffer.data(), iSize, iNIterations);

    // remove low pass part from data
    for (i = 0; i < iSize; i++)
    {
        if (fBuffer[i] != 0.0)
        {
            fData[i] /= fBuffer[i];
        }
        else
        {
            fData[i] = 0;
        }
    }

    return (fData);
}

double* CBasicMath::Log(double* fData, int iSize)
{
    int i;

    for (i = 0; i < iSize; i++)
    {
        fData[i] = fData[i] <= 0 ? 0.0 : log(fData[i]);
    }
    return (fData);
}

void CBasicMath::Zero(double* fData, int iSize, double fZeroLimit)
{
    int i;

    fZeroLimit = fabs(fZeroLimit);
    for (i = 0; i < iSize; i++)
    {
        if (fabs(fData[i]) < fZeroLimit)
        {
            fData[i] = 0;
        }
    }
}

void CBasicMath::Add(double* fFirst, double* fSec, int iSize, double fFactor)
{
    if (fFactor != 0)
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            fFirst[i] += fFactor * fSec[i];
        }
    }
    else
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            fFirst[i] += fSec[i];
        }
    }
}

void CBasicMath::Add(double* fFirst, int iSize, double fConst)
{
    int i;
    for (i = 0; i < iSize; i++)
    {
        fFirst[i] += fConst;
    }
}

void CBasicMath::Sub(double* fFirst, double* fSec, int iSize, double fFactor)
{
    if (fFactor != 0)
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            fFirst[i] -= fFactor * fSec[i];
        }
    }
    else
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            fFirst[i] -= fSec[i];
        }
    }
}

void CBasicMath::Sub(double* fFirst, int iSize, double fConst)
{
    int i;
    for (i = 0; i < iSize; i++)
    {
        fFirst[i] -= fConst;
    }
}

void CBasicMath::Div(double* fFirst, double* fSec, int iSize, double fFactor)
{
    if (fFactor != 0)
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            if (fSec[i] != 0)
            {
                fFirst[i] /= fFactor * fSec[i];
            }
            else
            {
                fFirst[i] = 0;
            }
        }
    }
    else
    {
        int i;
        for (i = 0; i < iSize; i++)
        {
            if (fSec[i] != 0)
            {
                fFirst[i] /= fSec[i];
            }
            else
            {
                fFirst[i] = 0;
            }
        }
    }
}

void CBasicMath::Div(double* fFirst, int iSize, double fConst)
{
    if (fConst == 0)
    {
        return;
    }

    int i;
    for (i = 0; i < iSize; i++)
    {
        fFirst[i] /= fConst;
    }
}

double* CBasicMath::Delog(double* fData, int iSize)
{
    int i;

    for (i = 0; i < iSize; i++)
    {
        fData[i] = exp(fData[i]);
    }
    return (fData);
}

void CBasicMath::Mul(double* fFirst, int iSize, double fConst)
{
    int i;
    for (i = 0; i < iSize; i++)
    {
        fFirst[i] *= fConst;
    }
}

bool CBasicMath::ShiftAndSqueeze(CVector& vXData, CVector& vYData, double fOrigin, double fShift, double fSqueeze)
{
    MATHFIT_ASSERT(vXData.GetSize() == vYData.GetSize());

    bool bResult = false;

    try
    {
        CCubicSplineFunction cbfSpec(vXData, vYData);

        int i;
        for (i = 0; i < vXData.GetSize(); i++)
        {
            const double fXValue = (vXData.GetAt(i) - fOrigin) * fSqueeze + fShift + fOrigin;
            vYData.SetAt(i, cbfSpec.GetValue(fXValue));
        }

        bResult = true;
    }
    catch (CAssertFailedException e)
    {
        e.ReportError();
    }
    catch (CFitException e)
    {
    }

    return bResult;
}
