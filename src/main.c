/*
Основная программа

ФИО: Филиппов Егор Ильич
Группа: МК-102
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "bignum.h"

void printUsage(const char *programName) {
    printf("Использование: %s <hex_число1> <hex_число2>\n", programName);
    printf("Пример: %s FFFFFFFFF 1234567890ABCDEF\n", programName);
    printf("Операции: сложение и вычитание больших чисел\n");
}

void runTests() {
    printf("Тесты\n");
    
    // Тест 1: Сложение 
    printf("Тест 1: Сложение\n");
    size_t size1, size2, resSize;
    BigNum num1 = GetBigNumByStr("FFFFFFFF", &size1);
    BigNum num2 = GetBigNumByStr("1", &size2);
    BigNum res = AllocBigNum(size1 + size2 + 1);
    
    printf("  ");
    PrintBigNum(num1, size1);
    printf(" + ");
    PrintBigNum(num2, size2);
    printf(" = ");
    
    resSize = AddBigNum(num1, num2, res, size1, size2);
    PrintBigNum(res, resSize);
    printf("\n\n");
    
    FreeBigNum(num1);
    FreeBigNum(num2);
    FreeBigNum(res);
    
    // Тест 2: Вычитание 
    printf("Тест 2: Вычитание\n");
    num1 = GetBigNumByStr("100000000", &size1);
    num2 = GetBigNumByStr("1", &size2);
    res = AllocBigNum(size1);
    
    printf("  ");
    PrintBigNum(num1, size1);
    printf(" - ");
    PrintBigNum(num2, size2);
    printf(" = ");
    
    resSize = SubBigNum(num1, num2, res, size1, size2);
    PrintBigNum(res, resSize);
    printf("\n\n");
    
    FreeBigNum(num1);
    FreeBigNum(num2);
    FreeBigNum(res);
   
    // Тест 3: Большие числа 
    printf("Тест 3: Большие числа\n");
    num1 = GetBigNumByStr("DEADBEEFCAFEBABE", &size1);
    num2 = GetBigNumByStr("1234567890ABCDEF", &size2);
    res = AllocBigNum(size1 + size2 + 1);
    
    printf("  ");
    PrintBigNum(num1, size1);
    printf(" + ");
    PrintBigNum(num2, size2);
    printf(" = ");
    
    resSize = AddBigNum(num1, num2, res, size1, size2);
    PrintBigNum(res, resSize);
    printf("\n");
    
    FreeBigNum(num1);
    FreeBigNum(num2);
    FreeBigNum(res);
    
    printf("Конец тестов\n");
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        // Если аргументов нет, запускаем тесты 
        runTests();
        return 0;
    }
    
    if (argc == 2 && (strcmp(argv[1], "-h") == 0 || strcmp(argv[1], "--help") == 0)) {
        printUsage(argv[0]);
        return 0;
    }
    
    if (argc < 3) {
        printUsage(argv[0]);
        return 1;
    }
    
    size_t size1, size2, resSize;
    
    /* Получаем числа из строк */
    BigNum bigNum1 = GetBigNumByStr(argv[1], &size1);
    BigNum bigNum2 = GetBigNumByStr(argv[2], &size2);
    
    if (!bigNum1 || !bigNum2) {
        fprintf(stderr, "Ошибка инициализации чисел\n");
        return 1;
    }
    
    printf("Число 1: ");
    PrintBigNum(bigNum1, size1);
    printf("\n");
    
    printf("Число 2: ");
    PrintBigNum(bigNum2, size2);
    printf("\n\n");
    
    // Сложение
    BigNum sum = AllocBigNum(size1 + size2 + 1);
    printf("Сложение:\n");
    printf("  ");
    PrintBigNum(bigNum1, size1);
    printf("\n+ ");
    PrintBigNum(bigNum2, size2);
    printf("\n= ");
    
    resSize = AddBigNum(bigNum1, bigNum2, sum, size1, size2);
    PrintBigNum(sum, resSize);
    printf("\n\n");
    
    // Вычитание 
    BigNum diff = AllocBigNum(size1 > size2 ? size1 : size2);
    printf("Вычитание:\n");
    
    int cmp = CompareBigNum(bigNum1, bigNum2, size1, size2);
    if (cmp >= 0) {
        printf("  ");
        PrintBigNum(bigNum1, size1);
        printf("\n- ");
        PrintBigNum(bigNum2, size2);
        printf("\n= ");
        
        resSize = SubBigNum(bigNum1, bigNum2, diff, size1, size2);
        PrintBigNum(diff, resSize);
    } else {
        printf("  ");
        PrintBigNum(bigNum2, size2);
        printf("\n- ");
        PrintBigNum(bigNum1, size1);
        printf("\n= ");
        
        resSize = SubBigNum(bigNum2, bigNum1, diff, size2, size1);
        printf("-");
        PrintBigNum(diff, resSize);
    }
    printf("\n");
    
    // Освобождаем память 
    FreeBigNum(bigNum1);
    FreeBigNum(bigNum2);
    FreeBigNum(sum);
    FreeBigNum(diff);
    
    return 0;
}
