/*
 * Курсовой проект «Разработка программы табулирования функции»
 * Подзадача 1. Вариант 1 (Абдуллаева Д. А., 6ИД-262)
 *
 * Y(x) = (e^cos x)*cos(sin(x))
 *
 *        | x + 1,  x > 0,75
 * V(x) = | 1 - x^5, 0 <= x <= 0,75
 *        | x + In|cos(x)|, x < 0
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <locale.h>   

#define PI 3.14159265358979323846
#define EPS 1e-9

 // Функция для вычисления Y(x) = e^(cos(x)) * cos(sin(x))
    double calculate_Y(double x) {
    return exp(cos(x)) * cos(sin(x));
}

// Функция для вычисления V(x) (кусочно-заданная)
// Возвращает 0 при успехе, -1 при ошибке (деление на 0 / логарифм нуля)
int calculate_V(double x, double* result) {
    if (x > 0.75) {
        *result = x + 1.0;
        return 0;
    }
    else if (x >= 0.0 && x <= 0.75) {
        *result = 1.0 - pow(x, 5.0);
        return 0;
    }
    else { // x < 0
        double cos_x = cos(x);
        if (fabs(cos_x) < EPS) {
            return -1; // Ошибка ОДЗ
        }
        *result = x + log(fabs(cos_x));
        return 0;
    }
}

// Безопасный ввод вещественного числа
int read_double(const char* prompt, double* value) {
    printf("%s", prompt);
    if (scanf("%lf", value) != 1) {
        printf("Ошибка: введено не число.\n");
        // Очистка буфера ввода
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    // Удаляем остаток строки (на случай лишних символов)
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return 1;
}

int main() {
    setlocale(LC_ALL, "Russian");
    int choice;
    double x, result_V;
    int status_V;

    while (1) {
        printf("\n=== МЕНЮ ===\n");
        printf("1. Найти значение функции Y(x)\n");
        printf("2. Найти значение функции V(x)\n");
        printf("3. Выход\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            continue;
        }
        // Очистка буфера после выбора
        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        switch (choice) {
        case 1: {
            if (!read_double("Введите значение аргумента x для Y(x): ", &x)) {
                break;
            }
            double res_Y = calculate_Y(x);
            printf("Результат: Y(%.4lf) = %.6lf\n", x, res_Y);
            break;
        }
        case 2: {
            if (!read_double("Введите значение аргумента x для V(x): ", &x)) {
                break;
            }
            status_V = calculate_V(x, &result_V);

            if (status_V == -1) {
                printf("ОШИБКА: Выход за область допустимых значений!\n");
                printf("При x < 0 выражение ln|cos(x)| не определено, если cos(x) = 0.\n");
                printf("Например, x = PI/2. Проверьте введённое значение.\n");
            }
            else {
                printf("Результат: V(%.4lf) = %.6lf\n", x, result_V);
            }
            break;
        }
        case 3:
            printf("Завершение работы программы.\n");
            return 0;

        default:
            printf("Неверный пункт меню. Попробуйте снова.\n");
        }
    }
    return 0;
}
