/**
 * @file bignum.c
 * @brief Реализация функций для работы с большими числами
 * @author Ваше Имя
 * @group Ваша Группа
 */

#include "bignum.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>

BigNum AllocBigNum(size_t bigNumSize) {
    return BitsArrayAlloc(bigNumSize);
}

void FreeBigNum(BigNum bigNum) {
    BitsArrayFree(bigNum);
}
