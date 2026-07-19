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

/* Вспомогательная функция для преобразования hex символа в число */
static int HexCharToInt(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

/* Вспомогательная функция для получения размера числа из строки */
static size_t CalculateBigNumSize(const char *str) {
    size_t len = strlen(str);
    /* Пропускаем префикс 0x или 0X если есть */
    if (len >= 2 && str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        str += 2;
        len -= 2;
    }
    
    /* Каждый hex символ = 4 бита */
    /* Нам нужно количество N-битных элементов */
    size_t totalBits = len * 4;
    size_t size = (totalBits + N - 1) / N;
    if (size == 0) size = 1;
    
    return size;
}

BigNum GetBigNumByStr(IN const char *str, OUT size_t *bigNumSize) {
    if (!str || !bigNumSize) return NULL;
    
    /* Пропускаем ведущие пробелы */
    while (isspace(*str)) str++;
    
    /* Вычисляем размер */
    size_t size = CalculateBigNumSize(str);
    *bigNumSize = size;
    
    BigNum bigNum = AllocBigNum(size);
    if (!bigNum) return NULL;
    
    /* Пропускаем 0x префикс */
    if (str[0] == '0' && (str[1] == 'x' || str[1] == 'X')) {
        str += 2;
    }
    
    size_t hexLen = strlen(str);
    size_t bitPosition = 0;
    
    /* Обрабатываем строку справа налево (от младших разрядов) */
    for (int i = hexLen - 1; i >= 0; i--) {
        int digit = HexCharToInt(str[i]);
        if (digit < 0) continue;
        
        /* Каждый hex символ - 4 бита */
        for (int bit = 0; bit < 4; bit++) {
            if (digit & (1 << bit)) {
                /* Получаем текущее значение элемента */
                BitsArrayMaxType current = BitsArrayGet(bigNum, bitPosition / N);
                /* Устанавливаем бит */
                current |= (1ULL << (bitPosition % N));
                BitsArraySet(bigNum, bitPosition / N, current);
            }
            bitPosition++;
        }
    }
    
    return bigNum;
}
