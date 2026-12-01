#ifndef TEX_LOG_PRINTING_H
#define TEX_LOG_PRINTING_H

#include "Common.h"
#include ".\Tree\TreeCommon.h"
#include ".\Tree\TreeTextFormat.h"

const char* const LOG_FILE_NAME    = ".\\Dump\\LogFile.html";
const int         STR_FOR_LOG_SIZE = 1000                   ;

void printTreeInTexFormat     (FILE* const out_file_p, const node_t* const root_p);
void printSubtreeInTexFormat  (FILE* const out_file_p, const node_t* const root_p);
void printOpSubtreeInTexFormat(FILE* const out_file_p, const node_t* const root_p);

void getParenthesis(const char* * const l_l_par_p,
                    const char* * const l_r_par_p,
                    const char* * const r_l_par_p,
                    const char* * const r_r_par_p,
                    const node_t* const root_p);

void printPreambleOfTex          (FILE* const out_file_p);
void printStrInTex               (FILE* const out_file_p, const char* const str);
void printEndOfTexCloseAndCompile(FILE* const out_file_p);

FILE* printInLog(const char* const str);

#endif
