#include "StdAfx.h"
#include "evaluationresult.h"
#include "../Common.h"

using namespace Evaluation;

CEvaluationResult::CEvaluationResult(void)
{
    this->m_chiSquare = 0.0f;
    this->m_delta = 0.0f;
    this->m_speciesNum = 0;
    this->m_stepNum = 0;
    memset(m_polynomial, 0, 5 * sizeof(double));
    m_evaluationStatus = 0;
}

CEvaluationResult::CEvaluationResult(const CEvaluationResult& b)
{
    int nRef = (int)b.m_ref.size();
    this->m_ref.resize(nRef);
    for (long i = 0; i < nRef; ++i)
    {
        mobiledoas::ReferenceFitResult ref;
        ref.m_column = b.m_ref[i].m_column;
        ref.m_columnError = b.m_ref[i].m_columnError;
        ref.m_shift = b.m_ref[i].m_shift;
        ref.m_shiftError = b.m_ref[i].m_shiftError;
        ref.m_squeeze = b.m_ref[i].m_squeeze;
        ref.m_squeezeError = b.m_ref[i].m_squeezeError;
        ref.m_specieName = b.m_ref[i].m_specieName;
        this->m_ref[i] = ref;
    }
    memcpy(this->m_polynomial, b.m_polynomial, 5 * sizeof(double));

    this->m_chiSquare = b.m_chiSquare;
    this->m_delta = b.m_delta;
    this->m_stepNum = b.m_stepNum;
    this->m_evaluationStatus = b.m_evaluationStatus;
    this->m_speciesNum = b.m_speciesNum;
}

CEvaluationResult::~CEvaluationResult(void)
{
    static int called = 0;
    ++called;
}

// makes this a copy of 'b'
CEvaluationResult& CEvaluationResult::operator=(const CEvaluationResult& b)
{

    int nRef = (int)b.m_ref.size();
    this->m_ref.resize(nRef);
    for (long i = 0; i < nRef; ++i)
    {
        mobiledoas::ReferenceFitResult ref;
        ref.m_column = b.m_ref[i].m_column;
        ref.m_columnError = b.m_ref[i].m_columnError;
        ref.m_shift = b.m_ref[i].m_shift;
        ref.m_shiftError = b.m_ref[i].m_shiftError;
        ref.m_squeeze = b.m_ref[i].m_squeeze;
        ref.m_squeezeError = b.m_ref[i].m_squeezeError;
        ref.m_specieName = b.m_ref[i].m_specieName;
        this->m_ref[i] = ref;
    }
    memcpy(this->m_polynomial, b.m_polynomial, 5 * sizeof(double));

    this->m_chiSquare = b.m_chiSquare;
    this->m_delta = b.m_delta;
    this->m_stepNum = b.m_stepNum;

    m_evaluationStatus = b.m_evaluationStatus;
    m_speciesNum = b.m_speciesNum;

    return *this;
}
