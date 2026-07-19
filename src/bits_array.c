/**
 * @file bits_array.c
 * @brief Реализация функций битового массива
 * @author Ваше Имя
 * @group Ваша Группа
 */

#include "bits_array.h"
#include <string.h>

/* Количество бит в одном слове */
#define BITS_PER_WORD (sizeof(BitsArrayElementType) * 8)

/* Маска для N бит */
#define N_BIT_MASK ((1ULL << N) - 1)

/* Количество N-битных элементов в одном слове */
#define ELEMENTS_PER_WORD (BITS_PER_WORD / N)

size_t BitsArrayWordsCount(size_t elements) {
    return (elements + ELEMENTS_PER_WORD - 1) / ELEMENTS_PER_WORD;
}

BitsArray BitsArrayAlloc(size_t size) {
    size_t words = BitsArrayWordsCount(size);
    BitsArray array = (BitsArray)malloc(words * sizeof(BitsArrayElementType));
    if (array) {
        memset(array, 0, words * sizeof(BitsArrayElementType));
    }
    return array;
}

void BitsArrayFree(BitsArray bitsArray) {
    free(bitsArray);
}

BitsArrayMaxType BitsArrayGet(BitsArray bitsArray, unsigned int i) {
    unsigned int wordIndex = i / ELEMENTS_PER_WORD;
    unsigned int elementIndex = i % ELEMENTS_PER_WORD;
    unsigned int shift = elementIndex * N;
    
    BitsArrayElementType word = bitsArray[wordIndex];
    return (BitsArrayMaxType)((word >> shift) & N_BIT_MASK);
}

void BitsArraySet(BitsArray bitsArray, unsigned int i, BitsArrayMaxType value) {
    unsigned int wordIndex = i / ELEMENTS_PER_WORD;
    unsigned int elementIndex = i % ELEMENTS_PER_WORD;
    unsigned int shift = elementIndex * N;
    
    /* Очищаем текущий N-битный элемент */
    bitsArray[wordIndex] &= ~(N_BIT_MASK << shift);
    
    /* Устанавливаем новое значение */
    bitsArray[wordIndex] |= ((BitsArrayElementType)(value & N_BIT_MASK) << shift);
}
