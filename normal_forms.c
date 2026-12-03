#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "func.h"
#include "operations.h"


void printPerfectNormalForms(int count, char formula[], char variables[]){
    // вывод СДНФ и СКНФ

    char SDNF[1024] = "";
    char SKNF[1024] = "";

    int indexSDNF = 0;
    int indexSKNF = 0;

    int N = exponentiation(2, count);
    char values[count];
    char binary[count + 1];

    for (int i = 0; i < N; i++){

        convertToBinary(i, binary);

        int binaryLength = strlen(binary);
        int offset = count - binaryLength;

        for (int elem = 0; elem < count; elem++){
            if (elem < offset){
                values[elem] = 0;
            }
            else{
                values[elem] = binary[elem - offset] - '0';
            }
        }

        int result = calculateFormula(formula, variables, values, count);

        if (result == 1){ // результат функции равен 1

            if (indexSDNF != 0){
                SDNF[indexSDNF] = '|';
                indexSDNF++;
            }

            SDNF[indexSDNF] = '(';
            indexSDNF++;

            for (int name = 0; name < count; name++){

                if (values[name] == 0){
                    SDNF[indexSDNF] = '!';
                    indexSDNF++;
                }

                SDNF[indexSDNF] = variables[name];
                indexSDNF++;

                if (name + 1 != count){
                    SDNF[indexSDNF] = '&';
                    indexSDNF++;
                }
            }

            SDNF[indexSDNF] = ')';
            indexSDNF++;
        }

        else{ // результат функции равен 0

            if (indexSKNF != 0){
                SKNF[indexSKNF] = '&';
                indexSKNF++;
            }

            SKNF[indexSKNF] = '(';
            indexSKNF++;

            for (int name = 0; name < count; name++){

                if (values[name] == 1){
                    SKNF[indexSKNF] = '!';
                    indexSKNF++;
                }

                SKNF[indexSKNF] = variables[name];
                indexSKNF++;

                if (name + 1 != count){
                    SKNF[indexSKNF] = '|';
                    indexSKNF++;
                }
            }

            SKNF[indexSKNF] = ')';
            indexSKNF++;
        }
    }

    SDNF[indexSDNF] = '\0';
    SKNF[indexSKNF] = '\0';

    if (indexSDNF == 0){
        printf("СДНФ невозможно построить: функция тождественно равна 0.\n");
    }
    else{
        printf("СДНФ: %s\n", SDNF);
    }

    if (indexSKNF == 0){
        printf("СКНФ невозможно построить: функция тождественно равна 1.\n");
    }
    else{
        printf("СКНФ: %s\n", SKNF);
    }
}
