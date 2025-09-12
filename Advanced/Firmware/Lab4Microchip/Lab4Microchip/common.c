/*
 * common.c
 *
 * Created: 30/08/2025 6:32:23 pm
 *  Author: Johnny Vu
 */

#include "common.h"

int64_t integer_square_root(uint64_t value)
{
    uint64_t op         = value;
    uint64_t result     = 0;
    uint64_t test_value = (uint64_t)1 << 62; /* second-to-top bit */

    while (test_value > op) {
        test_value >>= 2;
    }

    while (test_value != 0) {
        if (op >= result + test_value) {
            op     -= result + test_value;
            result  = (result >> 1) + test_value;
        } else {
            result >>= 1;
        }
        test_value >>= 2;
    }
    return (int64_t)result;
}
