/*
Заголовочный файл битового массива

ФИО: Филиппов Егор Ильич
Группа: МК-102
*/

#ifndef BITS_ARRAY_H
#define BITS_ARRAY_H

#include <stdlib.h>
#include <stdint.h>

#ifndef N
#define N 32
#endif

// Маска для N бит
#define N_BIT_MASK ((1ULL << N) - 1)

// Количество N-битных элементов в одном слове
#define ELEMENTS_PER_WORD (sizeof(BitsArrayElementType) * 8 / N)

// Тип слова битового массива 
typedef unsigned int BitsArrayElementType;

// Битовый массив представляется массивом слов 
typedef BitsArrayElementType *BitsArray;

// Тип, в который поместится любой N-битный кусочек 
typedef unsigned long long BitsArrayMaxType;

BitsArrayMaxType BitsArrayGet(BitsArray bitsArray, unsigned int i);

void BitsArraySet(BitsArray bitsArray, unsigned int i, BitsArrayMaxType value);

BitsArray BitsArrayAlloc(size_t size);

void BitsArrayFree(BitsArray bitsArray);

size_t BitsArrayWordsCount(size_t elements);

#endif
