#include "main.h"

int division(const BigNumber *left, const BigNumber *right,
             BigNumber *result)
{
    BigNumber remainder;

    if (number_is_zero(right)) {
        return 0;
    }

    number_init(result);
    number_init(&remainder);

    for (const Digit *digit = left->head; digit != NULL; digit = digit->next) {
        int quotient_digit = 0;
        BigNumber next_remainder;

        number_append_digit(&remainder, digit->value);
        number_normalize(&remainder);

        while (number_compare_magnitude(&remainder, right) >= 0) {
            next_remainder = number_subtract_magnitude(&remainder, right);
            number_clear(&remainder);
            remainder = next_remainder;
            quotient_digit++;
        }

        number_append_digit(result, quotient_digit);
    }

    result->negative = left->negative != right->negative;
    number_normalize(result);
    number_clear(&remainder);
    return 1;
}
