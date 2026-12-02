#ifndef MAIN_H
#define MAIN_H

#include "Common.h"

#include ".\Tree\TreeCommon.h"
#include ".\Tree\Tree.h"
#include ".\Tree\TreeTextFormat.h"
#include ".\Tree\Visualization.h"

#include "Differentiator.h"
#include "Simplifier.h"
#include "Calculator.h"

return_codes processCMDArgs     (const int argc, char* const * argv, node_t* * const root_p_p, calc_context_t * const calc_context);
return_codes getDerAndMakeReport(const node_t* const root_p, const calc_context_t calc_context);

#endif
