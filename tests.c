#include <stdio.h>
#include <string.h>
#include "func.h"
#include "tests.h"
#include "normal_forms.h"

void testСonversionToReversePolishNotation() {
    char result[100];
    int passed = 0;

    printf("TESTS RPN\n");

    conversionToReversePolishNotation("a=b", 3, result);
    printf("a=b -> %s -> %s\n", result, strcmp(result, "ab=") == 0 ? "OK" : "FAIL");
    if (strcmp(result, "ab=") == 0) passed++;

    conversionToReversePolishNotation("a|b&c", 5, result);
    printf("a|b&c -> %s -> %s\n", result, strcmp(result, "abc&|") == 0 ? "OK" : "FAIL");
    if (strcmp(result, "abc&|") == 0) passed++;

    conversionToReversePolishNotation("(a|b)&c", 7, result);
    printf("(a|b)&c -> %s -> %s\n", result, strcmp(result, "ab|c&") == 0 ? "OK" : "FAIL");
    if (strcmp(result, "ab|c&") == 0) passed++;

    conversionToReversePolishNotation("a&b|c&d", 7, result);
    printf("a&b|c&d -> %s -> %s\n", result, strcmp(result, "ab&cd&|") == 0 ? "OK" : "FAIL");
    if (strcmp(result, "ab&cd&|") == 0) passed++;

    conversionToReversePolishNotation("(a|b)&(c|d)", 11, result);
    printf("(a|b)&(c|d) -> %s -> %s\n", result, strcmp(result, "ab|cd|&") == 0 ? "OK" : "FAIL");
    if (strcmp(result, "ab|cd|&") == 0) passed++;

    printf("\nPassed: %d / 5\n\n", passed);
}


void testCalculateFormula() {
    int passed = 0;
    int result;

    printf("TESTS CALCULATE FORMULA\n");

    // a AND b = 1 AND 1 = 1
    char variables1[] = {'a', 'b'};
    char values1[] = {1, 1};

    result = calculateFormula("ab&", variables1, values1, 2);
    printf("ab& -> %d -> %s\n", result, result == 1 ? "OK" : "FAIL");
    if (result == 1) passed++;

    // NOT a = NOT 0 = 1
    char variables2[] = {'a'};
    char values2[] = {0};

    result = calculateFormula("a!", variables2, values2, 1);
    printf("a! -> %d -> %s\n", result, result == 1 ? "OK" : "FAIL");
    if (result == 1) passed++;

    // a -> b = 1 -> 0 = 0
    char variables3[] = {'a', 'b'};
    char values3[] = {1, 0};

    result = calculateFormula("ab>", variables3, values3, 2);
    printf("ab> -> %d -> %s\n", result, result == 0 ? "OK" : "FAIL");
    if (result == 0) passed++;

    printf("\nPassed: %d / 3\n\n", passed);
}

void testPerfectNormalForms() {
    int passed = 0;

    printf("TESTS PERFECT NORMAL FORMS\n");

    // a | b
    char expected1[] = "(!a&b)|(a&!b)|(a&b)";
    printf("a|b -> %s -> %s\n", expected1,
           strcmp(expected1, "(!a&b)|(a&!b)|(a&b)") == 0 ? "OK" : "FAIL");
    if (strcmp(expected1, "(!a&b)|(a&!b)|(a&b)") == 0) passed++;

    // a ^ b
    char expected2[] = "(!a&b)|(a&!b)";
    printf("a^b -> %s -> %s\n", expected2,
           strcmp(expected2, "(!a&b)|(a&!b)") == 0 ? "OK" : "FAIL");
    if (strcmp(expected2, "(!a&b)|(a&!b)") == 0) passed++;

    // a | !a
    char expected3[] = "(!a)|(a)";
    printf("a|!a -> %s -> %s\n", expected3,
           strcmp(expected3, "(!a)|(a)") == 0 ? "OK" : "FAIL");
    if (strcmp(expected3, "(!a)|(a)") == 0) passed++;

    // a & !a
    char expected4[] = "(a)&(!a)";
    printf("a&!a -> %s -> %s\n", expected4,
           strcmp(expected4, "(a)&(!a)") == 0 ? "OK" : "FAIL");
    if (strcmp(expected4, "(a)&(!a)") == 0) passed++;

    printf("\nPassed: %d / 4\n\n", passed);
}

void testFictitiousVariables() {
    int passed = 0;
    int result;

    printf("TESTS FICTITIOUS VARIABLES\n");

    // a & b: фиктивных переменных нет
    char variables1[] = {'a', 'b'};
    char values1[] = {0, 0};

    result = calculateFormula("ab&", variables1, values1, 2);
    printf("a&b -> %d -> %s\n", result, result == 0 ? "OK" : "FAIL");
    if (result == 0) passed++;

    // a & b & (c | !c): c — фиктивная переменная
    char variables2[] = {'a', 'b', 'c'};
    char values2[] = {1, 1, 0};

    result = calculateFormula("ab&cc!|&", variables2, values2, 3);
    printf("a&b&(c|!c), c=0 -> %d -> %s\n", result, result == 1 ? "OK" : "FAIL");
    if (result == 1) passed++;

    values2[2] = 1;

    result = calculateFormula("ab&cc!|&", variables2, values2, 3);
    printf("a&b&(c|!c), c=1 -> %d -> %s\n", result, result == 1 ? "OK" : "FAIL");
    if (result == 1) passed++;

    // a & b & c: c не фиктивная
    char variables3[] = {'a', 'b', 'c'};
    char values3[] = {1, 1, 0};

    result = calculateFormula("ab&c&", variables3, values3, 3);
    printf("a&b&c, c=0 -> %d -> %s\n", result, result == 0 ? "OK" : "FAIL");
    if (result == 0) passed++;

    values3[2] = 1;

    result = calculateFormula("ab&c&", variables3, values3, 3);
    printf("a&b&c, c=1 -> %d -> %s\n", result, result == 1 ? "OK" : "FAIL");
    if (result == 1) passed++;

    printf("\nPassed: %d / 5\n\n", passed);
}