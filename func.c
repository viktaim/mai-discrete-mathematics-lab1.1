#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "func.h"
#include "operations.h"

const char OPERATORS[] = { // операнды в порядке возрастания их приоритета 
    '!', '&', '^', '|', '<', '>', '#', '='
};

int getPriority(char op) { 
    // поиск индекса операнда 

    for (int i = 0; i < sizeof(OPERATORS); i++) {
        if (OPERATORS[i] == op) {
            return i;
        }
    }
    return -1;
}

bool findElem(char elem){
    // есть ли элемент в списке

    for (size_t i = 0; i < (sizeof(OPERATORS)) / sizeof(OPERATORS[0]); i++){
        if (OPERATORS[i] == elem){
            return true;
        }
    }
    return false;
}

int tokenizer(const char formula[], char tokens[]){
    // разбиваем формулу на токены

    int count = 0;
    for (int elem = 0; formula[elem] != '\0'; elem++){
        if (findElem(formula[elem])){
            tokens[count] = formula[elem]; 
            count ++;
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

int converToRPN(const char formula[], char recording[]){
    // переводим запись из инфиксной в постфиксную
    
    for (int token = 0; token < sizeof(formula)/sizeof(formula[0]); token++){
        char stack[sizeof(formula)]; 
        char outputString[sizeof(formula)]; 

        int stackIndx = 0;
        int outStrIndx = 0;
        int flag = 0; // относиться к скобке, 0 - ничего, 1 - открыта скобка 

        if ((formula[token] == '0' || formula[token] == '1') && flag == 0){
            outputString[outStrIndx] = formula[token];
            outStrIndx++;
        }

    }
}