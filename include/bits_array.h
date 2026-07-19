/**
 * @file bits_array.h
 * @brief Заголовочный файл битового массива
 * @author Ваше Имя
 * @group Ваша Группа
 */

#ifndef BITS_ARRAY_H
#define BITS_ARRAY_H

#include <stdlib.h>
#include <stdint.h>

/* Тип слова битового массива */
typedef unsigned int BitsArrayElementType;

/* Битовый массив представляется массивом слов */
typedef BitsArrayElementType *BitsArray;

/* Тип, в который поместится любой N-битный кусочек */
typedef unsigned long long BitsArrayMaxType;

#ifndef N
#define N 32
#endif

/**
 * @brief Возвращает i-й N-битный элемент из битового массива
 * @param bitsArray битовый массив
 * @param i индекс элемента
 * @return значение i-го элемента
 */
BitsArrayMaxType BitsArrayGet(BitsArray bitsArray, unsigned int i);

/**
 * @brief Помещает i-й N-битный элемент в битовый массив
 * @param bitsArray битовый массив
 * @param i индекс элемента
 * @param value значение для записи
 */
void BitsArraySet(BitsArray bitsArray, unsigned int i, BitsArrayMaxType value);

/**
 * @brief Выделяет память для битового массива
 * @param size количество элементов
 * @return указатель на выделенный массив
 */
BitsArray BitsArrayAlloc(size_t size);

/**
 * @brief Освобождает память битового массива
 * @param bitsArray битовый массив
 */
void BitsArrayFree(BitsArray bitsArray);

/**
 * @brief Возвращает размер в словах для хранения elements элементов
 * @param elements количество элементов
 * @return размер в словах
 */
size_t BitsArrayWordsCount(size_t elements);

#endif /* BITS_ARRAY_H */
