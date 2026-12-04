#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <math.h>

#include "Common.h"

const double EXP_CONST = 2.718;

enum operation_codes{

    ADD    ,
    SUB    ,
    MUL    ,
    DIV    ,

    SIN    ,
    COS    ,
    TG     ,
    CTG    ,

    ARC_SIN,
    ARC_COS,
    ARC_TG ,
    ARC_CTG,

    SINH   ,
    COSH   ,
    TANH   ,
    CTANH  ,

    POW    ,
    LN     ,
    LOGTHM ,
    EXP
};

typedef double (*function_t)(double, double);

struct operation_t{

    const char*       txt_form     ;
    unsigned char     num_of_args  ;
    function_t        calc_func_p  ;
    bool              is_tex_pref  ;
    const char*       tex_txt_form ;
    unsigned char     math_priority;

};

double calcAdd(double left_arg, double right_arg);
double calcSub(double left_arg, double right_arg);
double calcMul(double left_arg, double right_arg);
double calcDiv(double left_arg, double right_arg);

double calcSin(double left_arg, double right_arg);
double calcCos(double left_arg, double right_arg);
double calcTg (double left_arg, double right_arg);
double calcCtg(double left_arg, double right_arg);

double calcArcsin(double left_arg, double right_arg);
double calcArccos(double left_arg, double right_arg);
double calcArctg (double left_arg, double right_arg);
double calcArcctg(double left_arg, double right_arg);

double calcSh (double left_arg, double right_arg);
double calcCh (double left_arg, double right_arg);
double calcTh (double left_arg, double right_arg);
double calcCth(double left_arg, double right_arg);

double calcPow(double left_arg, double right_arg);
double calcLn (double left_arg, double right_arg);
double calcLog(double left_arg, double right_arg);
double calcExp(double left_arg, double right_arg);


const operation_t OPERATIONS[] = {

    {.txt_form = "+"     , .num_of_args = 2, .calc_func_p = calcAdd   , .is_tex_pref = false, .tex_txt_form = "+"                      , .math_priority = 2},
    {.txt_form = "-"     , .num_of_args = 2, .calc_func_p = calcSub   , .is_tex_pref = false, .tex_txt_form = "-"                      , .math_priority = 2},
    {.txt_form = "*"     , .num_of_args = 2, .calc_func_p = calcMul   , .is_tex_pref = false, .tex_txt_form = "\\cdot"                 , .math_priority = 1},
    {.txt_form = "/"     , .num_of_args = 2, .calc_func_p = calcDiv   , .is_tex_pref = true , .tex_txt_form = "\\frac"                 , .math_priority = 3},

    {.txt_form = "sin"   , .num_of_args = 1, .calc_func_p = calcSin   , .is_tex_pref = true , .tex_txt_form = "\\sin"                  , .math_priority = 0},
    {.txt_form = "cos"   , .num_of_args = 1, .calc_func_p = calcCos   , .is_tex_pref = true , .tex_txt_form = "\\cos"                  , .math_priority = 0},
    {.txt_form = "tg"    , .num_of_args = 1, .calc_func_p = calcTg    , .is_tex_pref = true , .tex_txt_form = "\\tan"                  , .math_priority = 0},
    {.txt_form = "ctg"   , .num_of_args = 1, .calc_func_p = calcCtg   , .is_tex_pref = true , .tex_txt_form = "\\operatorname{ctg}"    , .math_priority = 0},

    {.txt_form = "arcsin", .num_of_args = 1, .calc_func_p = calcArcsin, .is_tex_pref = true , .tex_txt_form = "\\arcsin"               , .math_priority = 0},
    {.txt_form = "arccos", .num_of_args = 1, .calc_func_p = calcArccos, .is_tex_pref = true , .tex_txt_form = "\\arccos"               , .math_priority = 0},
    {.txt_form = "arctg" , .num_of_args = 1, .calc_func_p = calcArctg , .is_tex_pref = true , .tex_txt_form = "\\arctan"               , .math_priority = 0},
    {.txt_form = "arcctg", .num_of_args = 1, .calc_func_p = calcArcctg, .is_tex_pref = true , .tex_txt_form = "\\operatorname{arcctg}" , .math_priority = 0},

    {.txt_form = "sh"    , .num_of_args = 1, .calc_func_p = calcSh    , .is_tex_pref = true , .tex_txt_form = "\\operatorname{sh}"     , .math_priority = 0},
    {.txt_form = "ch"    , .num_of_args = 1, .calc_func_p = calcCh    , .is_tex_pref = true , .tex_txt_form = "\\operatorname{ch}"     , .math_priority = 0},
    {.txt_form = "th"    , .num_of_args = 1, .calc_func_p = calcTh    , .is_tex_pref = true , .tex_txt_form = "\\operatorname{th}"     , .math_priority = 0},
    {.txt_form = "cth"   , .num_of_args = 1, .calc_func_p = calcCth   , .is_tex_pref = true , .tex_txt_form = "\\operatorname{cth}"    , .math_priority = 0},

    {.txt_form = "^"     , .num_of_args = 2, .calc_func_p = calcPow   , .is_tex_pref = false, .tex_txt_form = "^"                      , .math_priority = 0},
    {.txt_form = "ln"    , .num_of_args = 1, .calc_func_p = calcLn    , .is_tex_pref = true , .tex_txt_form = "\\ln"                   , .math_priority = 0},
    {.txt_form = "log"   , .num_of_args = 2, .calc_func_p = calcLog   , .is_tex_pref = true , .tex_txt_form = "\\log_"                 , .math_priority = 0},
    {.txt_form = "exp"   , .num_of_args = 1, .calc_func_p = calcExp   , .is_tex_pref = true , .tex_txt_form = "\\exp"                  , .math_priority = 0}
};

#endif
