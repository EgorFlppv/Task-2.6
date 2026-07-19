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

void PrintBigNum(IN BigNum bigNum, size_t bigNumSize) {
    if (!bigNum || bigNumSize == 0) {
        printf("0");
        return;
    }
    
    /* Находим старший ненулевой элемент */
    int startIndex = -1;
    for (size_t i = bigNumSize; i > 0; i--) {
        if (BitsArrayGet(bigNum, i - 1) != 0) {
            startIndex = (int)(i - 1);
            break;
        }
    }
    
    if (startIndex == -1) {
        printf("0");
        return;
    }
    
    /* Выводим старший элемент без ведущих нулей */
    printf("%llX", (unsigned long long)BitsArrayGet(bigNum, startIndex));
    
    /* Выводим остальные элементы с ведущими нулями */
    for (int i = startIndex - 1; i >= 0; i--) {
        printf("%0*llX", (N + 3) / 4, (unsigned long long)BitsArrayGet(bigNum, i));
    }
}

size_t AddBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res,
                 size_t bigNum1Size, size_t bigNum2Size) {
    size_t maxSize = (bigNum1Size > bigNum2Size) ? bigNum1Size : bigNum2Size;
    size_t resultSize = maxSize + 1; /* +1 для возможного переполнения */
    
    BitsArrayMaxType carry = 0;
    size_t i;
    
    for (i = 0; i < maxSize; i++) {
        BitsArrayMaxType val1 = (i < bigNum1Size) ? BitsArrayGet(bigNum1, i) : 0;
        BitsArrayMaxType val2 = (i < bigNum2Size) ? BitsArrayGet(bigNum2, i) : 0;
        
        BitsArrayMaxType sum = val1 + val2 + carry;
        carry = (sum >> N) & 1;
        BitsArraySet(res, i, sum & N_BIT_MASK);
    }
    
    /* Обрабатываем последний перенос */
    if (carry) {
        BitsArraySet(res, i, carry);
        return resultSize;
    }
    
    return maxSize;
}

int CompareBigNum(BigNum num1, BigNum num2, size_t size1, size_t size2) {
    /* Сравниваем размеры */
    if (size1 > size2) return 1;
    if (size1 < size2) return -1;
    
    /* Размеры равны, сравниваем поэлементно от старшего к младшему */
    for (size_t i = size1; i > 0; i--) {
        BitsArrayMaxType val1 = BitsArrayGet(num1, i - 1);
        BitsArrayMaxType val2 = BitsArrayGet(num2, i - 1);
        
        if (val1 > val2) return 1;
        if (val1 < val2) return -1;
    }
    
    return 0;
}

size_t SubBigNum(IN BigNum bigNum1, IN BigNum bigNum2, OUT BigNum res,
                 size_t bigNum1Size, size_t bigNum2Size) {
    /* Предполагаем, что bigNum1 >= bigNum2 */
    size_t maxSize = bigNum1Size;
    
    BitsArrayMaxType borrow = 0;
    
    for (size_t i = 0; i < maxSize; i++) {
        BitsArrayMaxType val1 = BitsArrayGet(bigNum1, i);
        BitsArrayMaxType val2 = (i < bigNum2Size) ? BitsArrayGet(bigNum2, i) : 0;
        
        BitsArrayMaxType diff = val1 - val2 - borrow;
        
        if (val1 < (val2 + borrow)) {
            borrow = 1;
            diff += (1ULL << N);
        } else {
            borrow = 0;
        }
        
        BitsArraySet(res, i, diff & N_BIT_MASK);
    }
    
    /* Находим реальный размер результата (убираем ведущие нули) */
    size_t resultSize = maxSize;
    while (resultSize > 1 && BitsArrayGet(res, resultSize - 1) == 0) {
        resultSize--;
    }
    
    return resultSize;
}
