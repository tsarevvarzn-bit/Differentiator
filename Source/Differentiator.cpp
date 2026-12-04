#include "..\Headers\Differentiator.h"

#define _NUM(x) createConstNode(x, NULL, NULL)
#define _ADD(x,y) createOpNode(ADD, x, y)
#define _SUB(x,y) createOpNode(SUB, x, y)
#define _MUL(x,y) createOpNode(MUL, x, y)
#define _DIV(x,y) createOpNode(DIV, x, y)
#define _POW(x,y) createOpNode(POW, x, y)

#define _CL createCopy(func_root_p->left_p)
#define _CR createCopy(func_root_p->right_p)

#define _DL differentiateSubtree(func_root_p->left_p)
#define _DR differentiateSubtree(func_root_p->right_p)

#define _SIN(x) createOpNode(SIN, x, NULL)
#define _COS(x) createOpNode(COS, x, NULL)
#define _LN(x)  createOpNode(LN , x, NULL)
#define _EXP(x) createOpNode(EXP, x, NULL)

#define _CH(x) createOpNode(COSH, x, NULL)
#define _SH(x) createOpNode(SINH, x, NULL)


node_t* copyAndDifferentiateTree(const node_t* const func_root_p){

    assert(func_root_p);

    ON_LOG(printInLog("<h1>Start differentiation of tree, tree in input:</h1>");)
    ON_LOG(visualizeTree(func_root_p);)

    node_t* diff_tree = differentiateSubtree(func_root_p);

    ON_LOG(printInLog("<h1>End differentiation of tree, tree in output:</h1>");)
    ON_LOG(visualizeTree(diff_tree);)

    return diff_tree;
}

node_t* differentiateSubtree(const node_t* const func_root_p){

    if(func_root_p == NULL){

        return NULL;
    }

    if(func_root_p->full_value.node_type == CONST_NODE ||
    (func_root_p->full_value.node_type == VARIABLE_NODE && func_root_p->full_value.value.var_code != X_VAR)){

        return _NUM(0);

    }else if(func_root_p->full_value.node_type == VARIABLE_NODE){

        return _NUM(1);

    }else{

        switch(func_root_p->full_value.value.operation_code){

            case ADD:   return _ADD(_DL, _DR);
            case SUB:   return _SUB(_DL, _DR);
            case MUL:   return _ADD(_MUL(_CL, _DR), _MUL(_DL, _CR));
            case DIV:   return _DIV(_SUB(_MUL(_DL, _CR), _MUL(_CL, _DR)), _MUL(_CR, _CR));

            case SIN:   return _MUL(_COS(_CL), _DL);
            case COS:   return _MUL(_SUB(_NUM(0), _SIN(_CL)), _DL);
            case TG :   return _MUL(_DIV(_NUM(1),  _POW(_COS(_CL), _NUM(2))), _DL);
            case CTG:   return _MUL(_DIV(_NUM(-1), _POW(_SIN(_CL), _NUM(2))), _DL);

            case ARC_SIN:   return _MUL(_DIV(_NUM(1), _POW(_SUB(_NUM(1), _POW(_CL, _NUM(2))),_NUM(0.5))), _DL);
            case ARC_COS:   return _MUL(_DIV(_NUM(-1), _POW(_SUB(_NUM(1), _POW(_CL, _NUM(2))),_NUM(0.5))), _DL);
            case ARC_TG :   return _MUL(_DIV(_NUM(1), _ADD(_NUM(1), _POW(_CL, _NUM(2)))), _DL);
            case ARC_CTG:   return _MUL(_DIV(_NUM(-1), _ADD(_NUM(1), _POW(_CL, _NUM(2)))), _DL);

            case SINH:  return _MUL(_CH(_CL), _DL);
            case COSH:  return _MUL(_SH(_CL), _DL);
            case TANH:  return _MUL(_DIV(_NUM(1), _POW(_CH(_CL), _NUM(2))), _DL);
            case CTANH: return _MUL(_DIV(_NUM(-1), _POW(_SH(_CL), _NUM(2))), _DL);

            case POW   :    return diffPow(func_root_p);
            case LN    :    return _MUL(_POW(_CL, _NUM(-1)), _DL);
            case LOGTHM:    return _MUL(_DIV(_NUM(1), _MUL(_CL, _LN(_CL))), _DL);
            case EXP   :    return _MUL(_EXP(_CL), _DL);

            default:

                printf(RED_COLOR "ERROR: incorrect operation code for differentiation: %d\n" DEFAULT_COLOR, func_root_p->full_value.value.operation_code);
                return NULL;
        }
    }
}

node_t* diffPow(const node_t* const func_root_p){

    node_t* right_part = _ADD(_MUL(_DIV(_CR, _CL), _DL), _MUL(_LN(_CL), _DR));
    return _MUL(_POW(_CL, _CR), right_part);
}

#undef _NUM
#undef _ADD
#undef _SUB
#undef _MUL
#undef _DIV
#undef _POW

#undef _CL
#undef _CR

#undef _DL
#undef _DR

#undef _SIN
#undef _COS
#undef _LN
#undef _EXP

#undef _CH
#undef _SH
