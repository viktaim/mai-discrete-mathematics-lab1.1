
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bases.h"

// 1 — {&, |, !} — конъюнкция, дизъюнкция, инверсия
// 2 — {/} — стрелка Пирса
// 3 — {#} — штрих Шеффера
// 4 — {^, &, 1} — полином Жегалкина


// Отрицание в выбранном базисе

void makeNot(char first[], int basis, char result[]){

    if (basis == 1){
        snprintf(result, MAX_EXPRESSION, "!%s", first);
    }

    else if (basis == 2){
        snprintf(result, MAX_EXPRESSION, "(%s/%s)", first, first);
    }

    else if (basis == 3){
        snprintf(result, MAX_EXPRESSION, "(%s#%s)", first, first);
    }
}


// Конъюнкция в выбранном базисе

void makeAnd(char first[], char second[], int basis, char result[]){

    if (basis == 1){
        snprintf(result, MAX_EXPRESSION, "(%s&%s)", first, second);
    }

    else if (basis == 2){
        snprintf(result, MAX_EXPRESSION,
                 "((%s/%s)/(%s/%s))",
                 first, first, second, second);
    }

    else if (basis == 3){
        snprintf(result, MAX_EXPRESSION,
                 "((%s#%s)#(%s#%s))",
                 first, second, first, second);
    }
}


// Дизъюнкция в выбранном базисе

void makeOr(char first[], char second[], int basis, char result[]){

    if (basis == 1){
        snprintf(result, MAX_EXPRESSION, "(%s|%s)", first, second);
    }

    else if (basis == 2){
        snprintf(result, MAX_EXPRESSION,
                 "((%s/%s)/(%s/%s))",
                 first, second, first, second);
    }

    else if (basis == 3){
        snprintf(result, MAX_EXPRESSION,
                 "((%s#%s)#(%s#%s))",
                 first, first, second, second);
    }
}


// Преобразование одного оператора в выбранный базис

void convertOperator(char first[], char second[],
                     char operation, int basis, char result[]){

    result[0] = '\0';

    char notFirst[MAX_EXPRESSION];
    char notSecond[MAX_EXPRESSION];

    char temp1[MAX_EXPRESSION];
    char temp2[MAX_EXPRESSION];

    // Базисы 1, 2 и 3

    if (basis >= 1 && basis <= 3){

        if (operation == '!'){
            makeNot(first, basis, result);
        }

        else if (operation == '&'){
            makeAnd(first, second, basis, result);
        }

        else if (operation == '|'){
            makeOr(first, second, basis, result);
        }

        else if (operation == '^'){

            makeNot(first, basis, notFirst);
            makeNot(second, basis, notSecond);

            makeAnd(first, notSecond, basis, temp1);
            makeAnd(notFirst, second, basis, temp2);

            makeOr(temp1, temp2, basis, result);
        }

        else if (operation == '='){

            makeNot(first, basis, notFirst);
            makeNot(second, basis, notSecond);

            makeAnd(first, second, basis, temp1);
            makeAnd(notFirst, notSecond, basis, temp2);

            makeOr(temp1, temp2, basis, result);
        }

        else if (operation == '>'){

            makeNot(first, basis, notFirst);
            makeOr(notFirst, second, basis, result);
        }

        else if (operation == '<'){

            makeNot(second, basis, notSecond);
            makeAnd(first, notSecond, basis, result);
        }

        else if (operation == '/'){

            makeOr(first, second, basis, temp1);
            makeNot(temp1, basis, result);
        }

        else if (operation == '#'){

            makeAnd(first, second, basis, temp1);
            makeNot(temp1, basis, result);
        }
    }

    // Базис 4 — полином Жегалкина

    else if (basis == 4){

        if (operation == '&'){
            snprintf(result, MAX_EXPRESSION, "(%s&%s)", first, second);
        }

        else if (operation == '|'){
            snprintf(result, MAX_EXPRESSION,
                     "(%s^%s^(%s&%s))",
                     first, second, first, second);
        }

        else if (operation == '!'){
            snprintf(result, MAX_EXPRESSION, "(%s^1)", first);
        }

        else if (operation == '^'){
            snprintf(result, MAX_EXPRESSION, "(%s^%s)", first, second);
        }

        else if (operation == '='){
            snprintf(result, MAX_EXPRESSION, "(%s^%s^1)", first, second);
        }

        else if (operation == '>'){
            snprintf(result, MAX_EXPRESSION,
                     "(1^%s^(%s&%s))",
                     first, first, second);
        }

        else if (operation == '<'){
            snprintf(result, MAX_EXPRESSION,
                     "(%s^(%s&%s))",
                     first, first, second);
        }

        else if (operation == '/'){
            snprintf(result, MAX_EXPRESSION,
                     "(1^%s^%s^(%s&%s))",
                     first, second, first, second);
        }

        else if (operation == '#'){
            snprintf(result, MAX_EXPRESSION,
                     "(1^(%s&%s))",
                     first, second);
        }
    }
}


// Преобразование всей формулы в выбранный базис

int convertFormulaToBasis(char formula[], int count,
                          int basis, char result[]){

    if (count <= 0 || basis < 1 || basis > 4){
        return 0;
    }

    char (*stack)[MAX_EXPRESSION] =
        malloc((size_t)count * sizeof *stack);

    if (stack == NULL){
        return 0;
    }

    char first[MAX_EXPRESSION];
    char second[MAX_EXPRESSION];
    char temp[MAX_EXPRESSION];

    int indexStack = 0;

    for (int i = 0; i < count; i++){

        // Если встретили оператор

        if (strchr("=><|^&!/#", formula[i]) != NULL){

            // Если это инверсия

            if (formula[i] == '!'){

                if (indexStack < 1){
                    free(stack);
                    return 0;
                }

                strcpy(first, stack[indexStack - 1]);
                indexStack--;

                convertOperator(first, "", formula[i], basis, temp);
            }

            // Если это бинарная операция

            else{

                if (indexStack < 2){
                    free(stack);
                    return 0;
                }

                strcpy(second, stack[indexStack - 1]);
                indexStack--;

                strcpy(first, stack[indexStack - 1]);
                indexStack--;

                convertOperator(first, second, formula[i], basis, temp);
            }

            // Кладём полученное выражение обратно в стек

            if (temp[0] == '\0'){
                free(stack);
                return 0;
            }

            strcpy(stack[indexStack], temp);
            indexStack++;
        }

        // Если встретили переменную или константу

        else{

            if (indexStack >= count){
                free(stack);
                return 0;
            }

            stack[indexStack][0] = formula[i];
            stack[indexStack][1] = '\0';

            indexStack++;
        }
    }

    // В стеке должно остаться ровно одно выражение

    if (indexStack != 1){
        free(stack);
        return 0;
    }

    strcpy(result, stack[0]);

    free(stack);

    return 1;
}
