/**
 * @file bignum.h
 * @brief Заголовочный файл для работы с большими числами
 * @author Ваше Имя
 * @group Ваша Группа
 */

#ifndef BIGNUM_H
#define BIGNUM_H

#include "bits_array.h"
#include <stddef.h>

/* Большое число представляется битовым массивом */
typedef BitsArray BigNum;

#define IN
#define OUT

/**
 * @brief Выделяет память для хранения большого числа
 * @param bigNumSize размер числа в элементах
 * @return указатель на большое число
 */
BigNum AllocBigNum(size_t bigNumSize);

/**
 * @brief Освобождает память большого числа
 * @param bigNum большое число
 */
void FreeBigNum(BigNum bigNum);

/**
 * @brief Выделяет память и инициализирует большое число из шестнадцатеричной строки
 * @param str строка с шестнадцатеричным числом
 * @param bigNumSize выходной параметр - размер числа
 * @return большое число
 */
BigNum GetBigNumByStr(IN const char *str, OUT size_t *bigNumSize);

/**
 * @brief Выводит большое число в шестнадцатеричном формате
 * @param bigNum большое число
 * @param bigNumSize размер числа
 */
void PrintBigNum(IN BigNum bigNum, size_t bigNumSize);

/**
 * @brief Сложение двух больших чисел
 * @param bigNum1 первое слагаемое
 * @param bigNum2 второе слагаемое
 * @param res результат
 * @param bigNum1Size размер первого числа
 * @param bigNum2Size размер второго числа
 * @return размер результата
 */
size_t AddBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res, 
                 size_t bigNum1Size, size_t bigNum2Size);

/**
 * @brief Вычитание двух больших чисел (bigNum1 - bigNum2)
 * @param bigNum1 уменьшаемое
 * @param bigNum2 вычитаемое
 * @param res результат
 * @param bigNum1Size размер первого числа
 * @param bigNum2Size размер второго числа
 * @return размер результата
 */
size_t SubBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res,
                 size_t bigNum1Size, size_t bigNum2Size);

/**
 * @brief Сравнивает два больших числа
 * @param num1 первое число
 * @param num2 второе число
 * @param size1 размер первого числа
 * @param size2 размер второго числа
 * @return 1 если num1 > num2, -1 если num1 < num2, 0 если равны
 */
int CompareBigNum(BigNum num1, BigNum num2, size_t size1, size_t size2);

#endif /* BIGNUM_H */
