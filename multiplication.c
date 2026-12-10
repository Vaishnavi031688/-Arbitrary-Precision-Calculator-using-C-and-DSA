#include "main.h"

BigNumber multiplication(const BigNumber *left, const BigNumber *right)
{
    BigNumber result;
    int place = 0;

    number_init(&result);
    number_append_digit(&result, 0);

    for (const Digit *right_digit = right->tail;
         right_digit != NULL;
         right_digit = right_digit->previous) {
        BigNumber partial;
        int carry = 0;

        number_init(&partial);
        for (const Digit *left_digit = left->tail;
             left_digit != NULL;
             left_digit = left_digit->previous) {
            int product = left_digit->value * right_digit->value + carry;
            number_prepend_digit(&partial, product % 10);
            carry = product / 10;
        }

        while (carry > 0) {
            number_prepend_digit(&partial, carry % 10);
            carry /= 10;
        }

        for (int zero = 0; zero < place; zero++) {
            number_append_digit(&partial, 0);
        }

        {
            BigNumber sum = number_add_magnitude(&result, &partial);
            number_clear(&result);
            number_clear(&partial);
            result = sum;
        }

        place++;
    }

    result.negative = left->negative != right->negative;
    number_normalize(&result);
    return result;
}
