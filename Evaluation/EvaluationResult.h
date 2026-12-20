#pragma once

#include <vector>
#include <MobileDoasLib/ReferenceFitResult.h>

namespace Evaluation
{

/** <b>CEvaluationResult</b> is a generic class to describe the results after evaluating
      a single spectrum. It contains an array of CReferenceFitResult:s - one for each
      reference spectrum that was included in the fit, and other information about the fit -
      such as Delta, ChiSquare, the number of iterations required and the fitted polynomial. */
class CEvaluationResult
{
public:
    /** Default constructor */
    CEvaluationResult(void);

    /** Copy constructor */
    CEvaluationResult(const CEvaluationResult& b);

    /** Default destructor */
    ~CEvaluationResult(void);

    /** The evaluated result for the reference files */
    std::vector<mobiledoas::ReferenceFitResult> m_ref;

    /** The result for the polynomial. The polynomial is stored so that m_polynomial[i] is
        the i:th order term */
    double m_polynomial[5];

    /** The delta of the fit */
    double m_delta;

    /** The Chi-square of the fit */
    double m_chiSquare;

    /** The number of steps required to make the fitting */
    long m_stepNum;

    /** The number of species that was used in the evaluation */
    unsigned long m_speciesNum;

    /** The status of the evaluation.
        if(m_evaluationStatus & BAD_EVALUATION) then the spectrum is marked as a bad evaluation
        if(m_evaluationStatus & DELETED) then the spectrum is marked as deleted (used in post-flux calculations)
    */
    int m_evaluationStatus;

    // --------------- OPERATORS ---------------------
    CEvaluationResult& operator=(const CEvaluationResult& b);
};
}
