#ifndef BASES_H
#define BASES_H

#define MAX_EXPRESSION 4096

void convertOperator(char first[], char second[], char operation, int basis, char result[]);

int convertFormulaToBasis(char formula[], int count, int basis, char result[]);

#endif