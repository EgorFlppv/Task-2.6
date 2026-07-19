/*
Заголовочный файл для работы с большими числами

ФИО: Филиппов Егор Ильич
Группа: МК-102
*/

#ifndef BIGNUM_H
#define BIGNUM_H

#include "bits_array.h"
#include <stddef.h>

// Большое число представляется битовым массивом 
typedef BitsArray BigNum;

#define IN
#define OUT

BigNum AllocBigNum(size_t bigNumSize);

void FreeBigNum(BigNum bigNum);

BigNum GetBigNumByStr(IN const char *str, OUT size_t *bigNumSize);

void PrintBigNum(IN BigNum bigNum, size_t bigNumSize);

size_t AddBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res, 
                 size_t bigNum1Size, size_t bigNum2Size);

size_t SubBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res,
                 size_t bigNum1Size, size_t bigNum2Size);

int CompareBigNum(BigNum num1, BigNum num2, size_t size1, size_t size2);

#endif 
