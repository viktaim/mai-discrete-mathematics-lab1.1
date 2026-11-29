#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "func.h"

const char OPERATORS[9][3] = {"!", "&", "|", "^", "=", "#", "/", ")", "("};

bool findElem(char elem){
    for (size_t i = 0; i < (sizeof(OPERATORS)) / sizeof(OPERATORS[0]); i++){
        if (OPERATORS[i][0] == elem){
            return true;
        }
    }
    return false;
}

int tokenizer(const char formula[], char tokens[]){
    int count = 0;
    for (int elem = 0; formula[elem] != '\0'; elem++){
        if (findElem(formula[elem])){
            tokens[count] = formula[elem]; 
            count ++;
        }
        else if (formula[elem] == '-'){
            if (formula[elem-1] == '<'){
                tokens[count] = '<';
                count ++;
            }
            else {
                tokens[count] = '>';
                count ++;
            }
        }
        else if (formula[elem] == '1' || formula[elem] == '0'){
            tokens[count] = formula[elem];
            count ++; 
        }
        else if (isalpha(formula[elem]) != 0){
            tokens[count] = tolower(formula[elem]);
            count ++;
        }
    }
    return count;
}