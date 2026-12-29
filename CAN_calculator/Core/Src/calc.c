#include "calc.h"
#include <string.h>
#include <math.h>


static const char *p;        // where we are in the text
static uint8_t calcError;    // first error found
static int depth;            // how deeply nested we are

static double parseExpr(void);

static void fail(uint8_t e) { if (calcError == CALC_OK) calcError = e; }
static void skipSpaces(void) { while (*p == ' ') p++; }

static double parseNumber(void)
{
    double value = 0, place = 0.1;
    int digits = 0;
    while (*p >= '0' && *p <= '9') { value = value * 10 + (*p++ - '0'); digits++; }
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') { value += (*p++ - '0') * place; place /= 10; digits++; }
    }
    if (digits == 0) fail(CALC_SYNTAX);
    return value;
}

// a number, (...) or sqrt(...), with an optional sign in front
static double parseFactor(void)
{
    double value = 0;
    if (++depth > 32) { fail(CALC_TOO_DEEP); depth--; return 0; }
    skipSpaces();
    if (*p == '-')      { p++; value = -parseFactor(); }
    else if (*p == '+') { p++; value = parseFactor(); }
    else {
        int isSqrt = (strncmp(p, "sqrt", 4) == 0);
        if (isSqrt) { p += 4; skipSpaces(); }
        if (*p == '(') {
            p++;
            value = parseExpr();
            skipSpaces();
            if (*p == ')') p++; else fail(CALC_SYNTAX);
        }
        else if (isSqrt) fail(CALC_SYNTAX);
        else value = parseNumber();
        if (isSqrt) {
            if (value < 0) fail(CALC_NEG_SQRT); else value = sqrt(value);
        }
    }
    depth--;
    return value;
}

// * and /
static double parseTerm(void)
{
    double value = parseFactor();
    for (;;) {
        skipSpaces();
        if (*p == '*') { p++; value *= parseFactor(); }
        else if (*p == '/') {
            p++;
            double d = parseFactor();
            if (d == 0) { fail(CALC_DIV_ZERO); return 0; }
            value /= d;
        }
        else return value;
    }
}

// + and -
static double parseExpr(void)
{
    double value = parseTerm();
    for (;;) {
        skipSpaces();
        if (*p == '+')      { p++; value += parseTerm(); }
        else if (*p == '-') { p++; value -= parseTerm(); }
        else return value;
    }
}

uint8_t calculate(const char *text, float *answer)
{
    p = text; calcError = CALC_OK; depth = 0;
    double value = parseExpr();
    skipSpaces();
    if (*p != '\0') fail(CALC_SYNTAX);          // something left over
    *answer = (float)value;
    if (calcError == CALC_OK && !isfinite(*answer)) fail(CALC_OVERFLOW);
    if (calcError != CALC_OK) *answer = 0;
    return calcError;
}
