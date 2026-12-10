#include "main.h"

BigNumber addition(const BigNumber *left, const BigNumber *right)
{
    BigNumber result;
    int comparison;

    if (left->negative == right->negative) {
        result = number_add_magnitude(left, right);
        result.negative = left->negative;
        number_normalize(&result);
        return result;
    }

    comparison = number_compare_magnitude(left, right);
    if (comparison == 0) {
        number_init(&result);
        number_append_digit(&result, 0);
    } else if (comparison > 0) {
        result = number_subtract_magnitude(left, right);
        result.negative = left->negative;
    } else {
        result = number_subtract_magnitude(right, left);
        result.negative = right->negative;
    }

    number_normalize(&result);
    return result;
}
