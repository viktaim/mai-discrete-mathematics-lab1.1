#ifndef FUNCS_H
#define FUNCS_H

#include <stdbool.h>

// Работа с операторами
int getPriority(char op);
bool findElem(char elem);

// Работа с переменными
int removeDuplicates(char array[], int count, char result[]);
int findVariables(const char formula[], char variables[]);
int findVariableIndex(char variable, char variables[], int count);

// Обработка формулы
int tokenizer(const char formula[], char tokens[]);
int conversionToReversePolishNotation(char initial[], int count, char result[]);

// Математические операции
int exponentiation(int num1, int num2);
void convertToBinary(int number, char result[]);

// Таблица истинности
void printTruthTable(int count, char formula[], char variables[]);
int calculateFormula(char formula[], char variables[], char values[], int count);

// фиктивная переменная 
void printFictitiousVariables(int count, char formula[], char variables[]);

#endif