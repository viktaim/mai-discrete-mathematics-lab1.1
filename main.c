#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>
#include "func.h"
#include "tests.h"
#include "normal_forms.h"

int main(int argc, char *argv[]){

    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    // запуск тестов
    if (argc == 2 && strcmp(argv[1], "--test") == 0){
        testСonversionToReversePolishNotation();
        testCalculateFormula();
        testPerfectNormalForms();
        testFictitiousVariables();
        return 0;
    }

    // проверяем аргументы командной строки
    if (argc != 2){
        printf("Использование: truth_table.exe <путь к файлу>\n");
        printf("Для запуска тестов: truth_table.exe --test\n");
        return 1;
    }

    // открываем файл с формулой
    FILE *file = fopen(argv[1], "r");

    if (file == NULL){
        printf("Ошибка открытия файла!\n");
        return 1;
    }

    char formula[1024];

    if (fgets(formula, sizeof(formula), file) == NULL){
        printf("Ошибка чтения формулы!\n");
        fclose(file);
        return 1;
    }

    fclose(file);

    formula[strcspn(formula, "\r\n")] = '\0';

    // разбиваем формулу на токены
    char tokens[1024];
    int countTokens = tokenizer(formula, tokens);

    // получаем массив переменных
    char variableBuffer[1024];
    int countVariables = 0;

    for (int i = 0; i < countTokens; i++){
        if (isalpha((unsigned char)tokens[i])){
            variableBuffer[countVariables] = tokens[i];
            countVariables++;
        }
    }

    char variables[1024];
    countVariables = removeDuplicates(
        variableBuffer,
        countVariables,
        variables
    );

    // переводим формулу в ОПЗ
    char reversePolishNotation[1024];

    conversionToReversePolishNotation(
        tokens,
        countTokens,
        reversePolishNotation
    );

    // выводим таблицу истинности
    printTruthTable(
        countVariables,
        reversePolishNotation,
        variables
    );

    printPerfectNormalForms(countVariables, reversePolishNotation, variables);

    printf("Фиктивные переменные: ");
    printFictitiousVariables(countVariables, reversePolishNotation, variables);

    return 0;
}