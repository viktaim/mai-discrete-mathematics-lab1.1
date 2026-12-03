#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include "func.h"
#include "operations.h"

const char OPERATORS[] = { // операторы в порядке возрастания приоритета
    '=', '>', '<', '|', '^', '&', '!'
};

int exponentiation(int num1, int num2){
    //возведение в степень

    if (num2 == 0){
        return 1;
    }

    int count = 1;
    for (int i = 0; i < num2; i++){
        count = count * num1; 
    }

    return count; 
}

int getPriority(char op) {
    // поиск индекса оператора

    for (int i = 0; i < sizeof(OPERATORS); i++) {
        if (OPERATORS[i] == op) {
            return i;
        }
    }
    return -1;
}

int removeDuplicates(char array[], int count, char result[]) {
    // удаление одинаковых элементов
 
    int indxRes = 0;
    int flag = 0;
    
    for (int elem = 0; elem < count; elem++){
        if (count == 0){
            result[indxRes] = array[elem];
            indxRes++;
        }
        else{
            flag = 0;
            for (int i = 0; i < indxRes; i++){
                if (array[elem] == result[i]){
                    flag = 1;
                    break; 
                }
            }

            if (flag == 0){
                result[indxRes] = array[elem];
                indxRes++; 
            }
        }
    }

    return indxRes; 

}

bool findElem(char elem) {
    // есть ли элемент в списке (есть ли операнд в константе с ними)

    for (size_t i = 0; i < sizeof(OPERATORS) / sizeof(OPERATORS[0]); i++) {
        if (OPERATORS[i] == elem) {
            return true;
        }
    }
    return false;
}

void convertToBinary(int number, char result[]){
    int index = 0;

    if (number == 0){
        result[index] = '0';
        index++;
    }

    while (number > 0){
        result[index] = number % 2 + '0';
        number /= 2;
        index++;
    }

    result[index] = '\0';

    for (int i = 0; i < index / 2; i++){
        char temp = result[i];
        result[i] = result[index - 1 - i];
        result[index - 1 - i] = temp;
    }
}


int tokenizer(const char formula[], char tokens[]) {
    // разбиваем формулу на токены

    int count = 0;

    for (int elem = 0; formula[elem] != '\0'; elem++) {
        if (findElem(formula[elem]) ||
            formula[elem] == '(' || formula[elem] == ')') {

            tokens[count] = formula[elem];
            count++;
        }
        else if (formula[elem] == '1' || formula[elem] == '0') {
            tokens[count] = formula[elem];
            count++;
        }
        else if (isalpha((unsigned char)formula[elem])) {
            tokens[count] = tolower((unsigned char)formula[elem]);
            count++;
        }
    }

    return count;
}

int conversionToReversePolishNotation(char initial[], int count, char result[]){
    // переводит в обратную польскую запись

    int index = 0;
    int indexStack = 0;
    char stack[count];
    int flagOperator = 0;

    for (int token = 0; token < count; token++){
        if (isalpha((unsigned char)initial[token]) || initial[token] == '0' || initial[token] == '1'){
            result[index] = initial[token];
            index++;
        }
        else if (initial[token] == '('){
            stack[indexStack] = '(';
            indexStack++;
        }
        else if (initial[token] == ')'){
            while (indexStack > 0 && stack[indexStack - 1] != '('){
                indexStack--;
                result[index] = stack[indexStack];
                index++;
            }

            if (indexStack > 0){
                indexStack--;
            }
        }
        else if (findElem(initial[token])){
            if (indexStack == 0 || stack[indexStack - 1] == '('){
                stack[indexStack] = initial[token];
                indexStack++;
            }
            else if (getPriority(stack[indexStack - 1]) < getPriority(initial[token])){
                stack[indexStack] = initial[token];
                indexStack++;
            }
            else{
                flagOperator = 0;

                while (flagOperator == 0){
                    if (indexStack == 0 || stack[indexStack - 1] == '(' ||
                        getPriority(stack[indexStack - 1]) < getPriority(initial[token])){
                        stack[indexStack] = initial[token];
                        indexStack++;
                        flagOperator = 1;
                    }
                    else{
                        indexStack--;
                        result[index] = stack[indexStack];
                        index++;
                    }
                }
            }
        }
    }

    while (indexStack > 0){
        indexStack--;
        result[index] = stack[indexStack];
        index++;
    }

    result[index] = '\0';

    return index;
}

int findVariableIndex(char variable, char variables[], int count){
    //ищет индекс переменной в массиве со значениями 

    for (int i = 0; i < count; i++){
        if (variables[i] == variable){
            return i;
        }
    }

    return -1;
}

int calculateFormula(char formula[], char variables[], char values[], int count){
    // вычисляет формулу по ОПЗ

    char stack[strlen(formula) + 1];
    int indexStack = 0;

    for (int elem = 0; elem < strlen(formula); elem++){

        if (isalpha((unsigned char)formula[elem])){
            int index = findVariableIndex(formula[elem], variables, count);

            stack[indexStack] = values[index];
            indexStack++;
        }

        else if (formula[elem] == '0' || formula[elem] == '1'){
            stack[indexStack] = formula[elem] - '0';
            indexStack++;
        }

        else if (formula[elem] == '!'){
            int a = stack[--indexStack];

            stack[indexStack] = inversion(a);
            indexStack++;
        }

        else {
            int b = stack[--indexStack];
            int a = stack[--indexStack];

            int result = 0;

            switch (formula[elem]){
                case '|':
                    result = disjunction(a, b);
                    break;

                case '&':
                    result = conjunction(a, b);
                    break;

                case '^':
                    result = XOR(a, b);
                    break;

                case '=':
                    result = equivalence(a, b);
                    break;

                case '>':
                    result = implication(a, b);
                    break;

                case '<':
                    result = coimplication(a, b);
                    break;

                case '/':
                    result = peirces_arrow(a, b);
                    break;

                case '#':
                    result = sheffer_stroke(a, b);
                    break;
            }

            stack[indexStack] = result;
            indexStack++;
        }
    }

    return stack[0];
}

void printTruthTable(int count, char formula[], char variables[]){

    for (int elem = 0; elem < count; elem++){
    printf("%c ", variables[elem]);
    }
    printf(" F\n");

    // выводит таблицу истинности итоговую 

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

        for (int elem = 0; elem < count; elem++){
            printf("%d ", values[elem]);
        }

        printf(" %d\n", result);
    }
}

void printFictitiousVariables(int count, char formula[], char variables[]){
    // поиск фиктивных переменных

    int N = exponentiation(2, count);
    char values[count];
    char binary[count + 1];

    int fictitious = 0;

    for (int variable = 0; variable < count; variable++){

        int isFictitious = 1;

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

            int result0 = calculateFormula(formula, variables, values, count);

            values[variable] = 1 - values[variable];

            int result1 = calculateFormula(formula, variables, values, count);

            values[variable] = 1 - values[variable];

            if (result0 != result1){
                isFictitious = 0;
                break;
            }
        }

        if (isFictitious == 1){
            printf("%c ", variables[variable]);
            fictitious++;
        }
    }

    if (fictitious == 0){
        printf("Фиктивных переменных нет.");
    }

    printf("\n");
}