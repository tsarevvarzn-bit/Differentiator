#include "..\Headers\Main.h"

int main(const int argc, char* const * argv){

    //TODO readme

    node_t* root_p = NULL;
    calc_context_t calc_context = {.x_value = NAN, .y_value = NAN};

    if(processCMDArgs(argc, argv, &root_p, &calc_context) == RET_ERROR){

        printf(RED_COLOR "ERROR: run the program with all the necessary arguments, for example \".Differenciator.exe -f .\\TxtTrees\\Tree1.txt -x NAN -y 3\"\n" DEFAULT_COLOR);
        return errno;
    }

    getDerAndMakeReport(root_p, calc_context);
}

return_codes processCMDArgs(const int argc, char* const * argv, node_t* * const root_p_p, calc_context_t * const calc_context){

    assert(argv);
    assert(root_p_p);
    assert(calc_context);

    int getopt_out = 0;

    char name_of_file[LEN_OF_STR_BUFFER] = "";

    while ((getopt_out = getopt(argc, argv, "f:x:y:")) != -1){

        switch (getopt_out){

            case 'f':

                strncpy(name_of_file, optarg, LEN_OF_STR_BUFFER);
                break;

            case 'x':

                if(sscanf(optarg, "%lg", &(calc_context->x_value)) != 1){

                    printf(RED_COLOR "ERROR: can't parse x vale form str: <%s>\n" DEFAULT_COLOR, optarg);
                    ON_LOG(printInLog("ERROR: can't parse x value form CMD args\n");)
                }
                break;

            case 'y':

                if(sscanf(optarg, "%lg", &(calc_context->y_value)) != 1){

                    printf(RED_COLOR "ERROR: can't parse y vale form str: <%s>\n" DEFAULT_COLOR, optarg);
                    ON_LOG(printInLog("ERROR: can't parse y value form CMD args\n");)
                }
                break;

            default:

                printf(RED_COLOR "ERROR: incorrect getopt_out: %d\n" DEFAULT_COLOR, getopt_out);
                ON_LOG(printInLog("ERROR: incorrect getopt_out:\n");)

                return RET_ERROR;
        }
    }

    if(createTreeFromFile(root_p_p, name_of_file) == RET_ERROR){

        printf(RED_COLOR "ERROR: can't read tree from file\n" DEFAULT_COLOR);
        ON_LOG(printInLog("ERROR: can't read tree from file\n");)
        return RET_ERROR;
    }

    return RET_CORRECT;
}

#define CHECK_ON_NULL(pointer, comment)                                         \
                                                                                \
if(pointer == NULL){                                                            \
                                                                                \
    printf(RED_COLOR "ERROR: NULL output while " comment "\n" DEFAULT_COLOR);   \
    ON_LOG(printInLog("ERROR: NULL output while " comment "\n");)               \
    return RET_ERROR;                                                           \
}

return_codes getDerAndMakeReport(const node_t* const root_p, const calc_context_t calc_context){

    assert(root_p);


    node_t* simple_input        = copyAndSimplifyTree     (root_p);                     CHECK_ON_NULL(simple_input       , "simplify input"   )

    node_t* diff                = copyAndDifferentiateTree(simple_input);               CHECK_ON_NULL(diff               , "diff simple input")

    node_t* simple_diff         = copyAndSimplifyTree     (diff);                       CHECK_ON_NULL(simple_diff        , "simplify diff"    )

    node_t* diff_context        = copyAndInsertValues     (simple_diff, calc_context);  CHECK_ON_NULL(diff_context       , "insert context"   )

    node_t* simple_diff_context = copyAndSimplifyTree     (diff_context);               CHECK_ON_NULL(simple_diff_context, "simplify answer"  )


    FILE* tex_file_p = fopen(TEX_FILE_NAME, "w");

    printPreambleOfTex(tex_file_p);

    printStrInTex(tex_file_p, "Прочитаем красотульку из файла");
    printTreeInTexFormat(tex_file_p, root_p);

    printStrInTex(tex_file_p, "Упростим ее немножко, посчитав константные поддеревья и убрав бесполезные операции");
    printTreeInTexFormat(tex_file_p, simple_input);

    printStrInTex(tex_file_p, "Возьмем производную, это вам должны были объяснить в школе");
    printTreeInTexFormat(tex_file_p, diff);

    printStrInTex(tex_file_p, "Несколько простых преобразований, не буду утруждать себя объяснением");
    printTreeInTexFormat(tex_file_p, simple_diff);

    printStrInTex(tex_file_p, "Подставляем числа обязательно, иначе на егэ снимут баллы");
    printTreeInTexFormat(tex_file_p, diff_context);

    printStrInTex(tex_file_p, "Вычисления останутся вам в качестве дз, нужно же вам что-то сделать самостоятельно, вот такой ответ должен получиться");
    printTreeInTexFormat(tex_file_p, simple_diff_context);

    printEndOfTexCloseAndCompile(tex_file_p);

    ON_LOG(fclose(printInLog("<h1>Correct end of work of program</h1>"));)

    return RET_CORRECT;
}

#undef CHECK_ON_NULL
