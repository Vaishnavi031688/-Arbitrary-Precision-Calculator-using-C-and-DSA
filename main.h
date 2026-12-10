#ifndef MAIN_H
#define MAIN_H

#include <stddef.h>

typedef struct Digit {
    int value;
    struct Digit *next;
    struct Digit *previous;
} Digit;

typedef struct {
    Digit *head;
    Digit *tail;
    int negative;
} BigNumber;

void number_init(BigNumber *number);
void number_clear(BigNumber *number);
void number_append_digit(BigNumber *number, int digit);
void number_prepend_digit(BigNumber *number, int digit);
void number_normalize(BigNumber *number);
int number_is_zero(const BigNumber *number);
int number_compare_magnitude(const BigNumber *left, const BigNumber *right);
BigNumber number_add_magnitude(const BigNumber *left, const BigNumber *right);
BigNumber number_subtract_magnitude(const BigNumber *left,
                                    const BigNumber *right);
int number_parse_prefix(const char *text, BigNumber *number,
                        const char **end);
int number_parse(const char *text, BigNumber *number);
void number_print(const BigNumber *number);

BigNumber addition(const BigNumber *left, const BigNumber *right);
BigNumber substraction(const BigNumber *left, const BigNumber *right);
BigNumber multiplication(const BigNumber *left, const BigNumber *right);
int division(const BigNumber *left, const BigNumber *right,
             BigNumber *result);

#endif
