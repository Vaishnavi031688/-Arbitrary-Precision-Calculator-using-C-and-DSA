#include "main.h"

BigNumber substraction(const BigNumber *left, const BigNumber *right)
{
    BigNumber changed_sign = *right;

    if (!number_is_zero(right)) {
        changed_sign.negative = !right->negative;
    }

    return addition(left, &changed_sign);
}
