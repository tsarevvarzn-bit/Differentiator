#include "..\Headers\Main.h"

int main(const int argc, const char* const * argv){

    //TODO log
    //TODO readme

    node_t* root_p = NULL;

    if(argc == 1){

        printf(RED_COLOR "ERROR: incorrect CMD argument, please print the name of file with tree\n" DEFAULT_COLOR);
        return errno;

    }else{

        createTreeFromFile(&root_p, argv[1]);
    }

    FILE* tex_file_p = fopen(TEX_FILE_NAME, "w");

    node_t* simpl_default = copyAndSimplifyTree(root_p);

    node_t* root_diff_p = copyAndDifferentiateTree(simpl_default);

    node_t* root_diff_simpl_p = copyAndSimplifyTree(root_diff_p);

    calc_context_t calc_context = {.x_value = NAN, .y_value = 1};

    node_t* tree_with_context = copyAndInsertValues(root_diff_simpl_p, calc_context);

    node_t* answer = copyAndSimplifyTree(tree_with_context);



    printPreambleOfTex(tex_file_p);

    printStrInTex(tex_file_p, "Прочитаем красотульку из файла Tree3.txt");
    printTreeInTexFormat(tex_file_p, root_p);

    printStrInTex(tex_file_p, "Упростим ее");
    printTreeInTexFormat(tex_file_p, simpl_default);

    printStrInTex(tex_file_p, "Возьмем производную, это вам должны были объяснить в школе");
    printTreeInTexFormat(tex_file_p, root_diff_p);

    printStrInTex(tex_file_p, "Несколько простых преобразований, не буду утруждать себя объяснением");
    printTreeInTexFormat(tex_file_p, root_diff_simpl_p);

    printStrInTex(tex_file_p, "Подставляем числа обязательно, иначе на егэ снимут баллы");
    printTreeInTexFormat(tex_file_p, tree_with_context);

    printStrInTex(tex_file_p, "Вычисления останутся вам в качестве дз, нужно же вам что-то сделать самостоятельно, вот такой ответ должен получиться");
    printTreeInTexFormat(tex_file_p, answer);

    printEndOfTexCloseAndCompile(tex_file_p);

    fclose(printInLog("<h1>Correct end of work of program</h1>"));
}


