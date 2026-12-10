#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "main.h"

static void out_of_memory(void)
{
    fprintf(stderr, "Error: not enough memory.\n");
    exit(EXIT_FAILURE);
}

void number_init(BigNumber *number)
{
    number->head = NULL;
    number->tail = NULL;
    number->negative = 0;
}

void number_clear(BigNumber *number)
{
    Digit *current = number->head;

    while (current != NULL) {
        Digit *next = current->next;
        free(current);
        current = next;
    }

    number_init(number);
}

void number_append_digit(BigNumber *number, int digit)
{
    Digit *new_digit = malloc(sizeof(Digit));

    if (new_digit == NULL) {
        out_of_memory();
    }

    new_digit->value = digit;
    new_digit->next = NULL;
    new_digit->previous = number->tail;

    if (number->tail != NULL) {
        number->tail->next = new_digit;
    } else {
        number->head = new_digit;
    }

    number->tail = new_digit;
}

void number_prepend_digit(BigNumber *number, int digit)
{
    Digit *new_digit = malloc(sizeof(Digit));

    if (new_digit == NULL) {
        out_of_memory();
    }

    new_digit->value = digit;
    new_digit->previous = NULL;
    new_digit->next = number->head;

    if (number->head != NULL) {
        number->head->previous = new_digit;
    } else {
        number->tail = new_digit;
    }

    number->head = new_digit;
}

void number_normalize(BigNumber *number)
{
    while (number->head != NULL && number->head->value == 0 &&
           number->head != number->tail) {
        Digit *old_head = number->head;
        number->head = old_head->next;
        number->head->previous = NULL;
        free(old_head);
    }

    if (number->head == NULL) {
        number_append_digit(number, 0);
    }

    if (number_is_zero(number)) {
        number->negative = 0;
    }
}

int number_is_zero(const BigNumber *number)
{
    return number->head != NULL && number->head == number->tail &&
           number->head->value == 0;
}

int number_compare_magnitude(const BigNumber *left, const BigNumber *right)
{
    const Digit *left_digit = left->head;
    const Digit *right_digit = right->head;
    int left_length = 0;
    int right_length = 0;

    while (left_digit != NULL) {
        left_length++;
        left_digit = left_digit->next;
    }
    while (right_digit != NULL) {
        right_length++;
        right_digit = right_digit->next;
    }

    if (left_length > right_length) {
        return 1;
    }
    if (left_length < right_length) {
        return -1;
    }

    left_digit = left->head;
    right_digit = right->head;
    while (left_digit != NULL) {
        if (left_digit->value > right_digit->value) {
            return 1;
        }
        if (left_digit->value < right_digit->value) {
            return -1;
        }
        left_digit = left_digit->next;
        right_digit = right_digit->next;
    }

    return 0;
}

BigNumber number_add_magnitude(const BigNumber *left, const BigNumber *right)
{
    BigNumber result;
    const Digit *left_digit = left->tail;
    const Digit *right_digit = right->tail;
    int carry = 0;

    number_init(&result);

    while (left_digit != NULL || right_digit != NULL || carry != 0) {
        int total = carry;

        if (left_digit != NULL) {
            total += left_digit->value;
            left_digit = left_digit->previous;
        }
        if (right_digit != NULL) {
            total += right_digit->value;
            right_digit = right_digit->previous;
        }

        number_prepend_digit(&result, total % 10);
        carry = total / 10;
    }

    number_normalize(&result);
    return result;
}

BigNumber number_subtract_magnitude(const BigNumber *left,
                                   const BigNumber *right)
{
    BigNumber result;
    const Digit *left_digit = left->tail;
    const Digit *right_digit = right->tail;
    int borrow = 0;

    number_init(&result);

    while (left_digit != NULL) {
        int difference = left_digit->value - borrow;

        if (right_digit != NULL) {
            difference -= right_digit->value;
            right_digit = right_digit->previous;
        }

        if (difference < 0) {
            difference += 10;
            borrow = 1;
        } else {
            borrow = 0;
        }

        number_prepend_digit(&result, difference);
        left_digit = left_digit->previous;
    }

    number_normalize(&result);
    return result;
}

int number_parse_prefix(const char *text, BigNumber *number,
                        const char **end)
{
    const char *current = text;
    int has_digit = 0;

    number_init(number);

    if (*current == '-' || *current == '+') {
        number->negative = (*current == '-');
        current++;
    }

    while (*current >= '0' && *current <= '9') {
        number_append_digit(number, *current - '0');
        current++;
        has_digit = 1;
    }

    if (!has_digit) {
        number_clear(number);
        return 0;
    }

    number_normalize(number);
    *end = current;
    return 1;
}

int number_parse(const char *text, BigNumber *number)
{
    const char *end;

    if (!number_parse_prefix(text, number, &end)) {
        return 0;
    }
    if (*end != '\0') {
        number_clear(number);
        return 0;
    }

    return 1;
}

void number_print(const BigNumber *number)
{
    const Digit *current = number->head;

    if (number->negative) {
        putchar('-');
    }

    while (current != NULL) {
        printf("%d", current->value);
        current = current->next;
    }
}

static int is_operator(char symbol)
{
    return symbol == '+' || symbol == '-' ||
           symbol == '*' || symbol == '/';
}

static int calculate(const BigNumber *left, char operation,
                     const BigNumber *right, BigNumber *result)
{
    if (operation == '+') {
        *result = addition(left, right);
    } else if (operation == '-') {
        *result = substraction(left, right);
    } else if (operation == '*') {
        *result = multiplication(left, right);
    } else if (operation == '/') {
        return division(left, right, result);
    } else {
        return 0;
    }

    return 1;
}

static int run_command_line(int argc, char *argv[])
{
    BigNumber left;
    BigNumber right;
    BigNumber result;
    const char *operator_position;
    char operation;

    number_init(&left);
    number_init(&right);
    number_init(&result);

    if (argc == 2) {
        if (!number_parse_prefix(argv[1], &left, &operator_position) ||
            !is_operator(*operator_position) ||
            !number_parse(operator_position + 1, &right)) {
            fprintf(stderr, "Use an expression like: %s 123+45\n", argv[0]);
            number_clear(&left);
            number_clear(&right);
            return 1;
        }
        operation = *operator_position;
    } else if (argc == 4) {
        if (!number_parse(argv[1], &left) ||
            strlen(argv[2]) != 1 || !is_operator(argv[2][0]) ||
            !number_parse(argv[3], &right)) {
            fprintf(stderr, "Use: %s number operator number\n", argv[0]);
            number_clear(&left);
            number_clear(&right);
            return 1;
        }
        operation = argv[2][0];
    } else {
        fprintf(stderr, "Use: %s 123+45 or %s 123 + 45\n", argv[0], argv[0]);
        return 1;
    }

    if (!calculate(&left, operation, &right, &result)) {
        fprintf(stderr, "Error: cannot divide by zero.\n");
        number_clear(&left);
        number_clear(&right);
        return 1;
    }

    number_print(&result);
    putchar('\n');

    number_clear(&left);
    number_clear(&right);
    number_clear(&result);
    return 0;
}

int main(int argc, char *argv[])
{
    int choice;
    char first_text[1024];
    char second_text[1024];
    BigNumber first;
    BigNumber second;
    BigNumber result;

    if (argc > 1) {
        return run_command_line(argc, argv);
    }

    while (1) {
        printf("\nMultiple-Digit Calculator\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division (integer quotient)\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            int character;
            if (feof(stdin)) {
                break;
            }
            printf("Please enter a number.\n");
            while ((character = getchar()) != '\n' && character != EOF) {
                ;
            }
            continue;
        }

        if (choice == 5) {
            printf("Goodbye!\n");
            break;
        }
        if (choice < 1 || choice > 4) {
            printf("Please choose an option from 1 to 5.\n");
            continue;
        }

        printf("Enter first whole number: ");
        if (scanf("%1023s", first_text) != 1) {
            break;
        }
        if (!number_parse(first_text, &first)) {
            printf("Please enter a valid whole number.\n");
            continue;
        }

        printf("Enter second whole number: ");
        if (scanf("%1023s", second_text) != 1) {
            number_clear(&first);
            break;
        }
        if (!number_parse(second_text, &second)) {
            printf("Please enter a valid whole number.\n");
            number_clear(&first);
            continue;
        }

        if (!calculate(&first, choice == 1 ? '+' :
                       choice == 2 ? '-' :
                       choice == 3 ? '*' : '/',
                       &second, &result)) {
            printf("Cannot divide by zero.\n");
        } else {
            printf("Result: ");
            number_print(&result);
            putchar('\n');
            number_clear(&result);
        }

        number_clear(&first);
        number_clear(&second);
    }

    return 0;
}
