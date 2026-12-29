#ifndef CALC_H
#define CALC_H

#include <stdint.h>

// Status codes returned by calculate()
enum {
    CALC_OK,         // 0: worked
    CALC_DIV_ZERO,   // 1: divide by zero
    CALC_SYNTAX,     // 2: not a valid expression
    CALC_NEG_SQRT,   // 3: square root of a negative number
    CALC_TOO_DEEP,   // 4: too many nested brackets or signs
    CALC_OVERFLOW    // 5: answer too big
};

uint8_t calculate(const char *text, float *answer);

#endif
