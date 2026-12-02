﻿/*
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
#include <locale.h>   // для setlocale
#include <time.h>     // для генерации случайных чисел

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
            return -1; // Ошибка ОДЗ (cos(x) == 0)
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
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return 1;
}

// Безопасный ввод целого числа
int read_int(const char* prompt, int* value) {
    printf("%s", prompt);
    if (scanf("%d", value) != 1) {
        printf("Ошибка: введено не целое число.\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    return 1;
}

// ---- ФУНКЦИИ ДЛЯ ПОДЗАДАЧИ 2 ----

// Табулирование: интервал, шаг, количество
void tabulate_interval(int func_choice) {
    double x_min, x_max, dx, res;
    int n;

    if (!read_double("Введите начало интервала (x_min): ", &x_min)) return;
    if (!read_double("Введите конец интервала (x_max): ", &x_max)) return;
    if (!read_int("Введите количество значений (n): ", &n)) return;

    if (n <= 0) {
        printf("Ошибка: количество значений должно быть больше 0.\n");
        return;
    }

    if (n > 1) {
        dx = (x_max - x_min) / (n - 1);
    }
    else {
        dx = 0;
    }

    printf("\n--- Таблица значений ---\n");
    printf("%-15s | %-15s\n", "x", (func_choice == 1) ? "Y(x)" : "V(x)");
    printf("--------------------------------------\n");

    for (int i = 0; i < n; i++) {
        double x = x_min + i * dx;
        if (func_choice == 1) {
            res = calculate_Y(x);
            printf("%-15.6lf | %-15.6lf\n", x, res);
        }
        else {
            if (calculate_V(x, &res) == 0) {
                printf("%-15.6lf | %-15.6lf\n", x, res);
            }
            else {
                printf("%-15.6lf | ОШИБКА ОДЗ\n", x);
            }
        }
    }
}

// Табулирование: заданный набор значений (пункт а)
void tabulate_custom_set(int func_choice) {
    int n;
    if (!read_int("Сколько значений аргумента вы хотите ввести? ", &n)) return;
    if (n <= 0) return;

    printf("\n--- Таблица значений ---\n");
    printf("%-15s | %-15s\n", "x", (func_choice == 1) ? "Y(x)" : "V(x)");
    printf("--------------------------------------\n");

    for (int i = 0; i < n; i++) {
        double x, res;
        printf("Введите x[%d]: ", i + 1);
        if (scanf("%lf", &x) != 1) {
            printf("Ошибка ввода. Пропуск.\n");
            while (getchar() != '\n');
            i--; continue;
        }

        if (func_choice == 1) {
            res = calculate_Y(x);
            printf("%-15.6lf | %-15.6lf\n", x, res);
        }
        else {
            if (calculate_V(x, &res) == 0) {
                printf("%-15.6lf | %-15.6lf\n", x, res);
            }
            else {
                printf("%-15.6lf | ОШИБКА ОДЗ\n", x);
            }
        }
    }
}

// Табулирование: N случайных значений (пункт в)
void tabulate_random(int func_choice) {
    double x_min, x_max, res;
    int n;

    if (!read_double("Введите начало интервала (x_min): ", &x_min)) return;
    if (!read_double("Введите конец интервала (x_max): ", &x_max)) return;
    if (!read_int("Введите количество случайных значений (N): ", &n)) return;

    if (n <= 0) return;
    if (x_min > x_max) {
        double temp = x_min; x_min = x_max; x_max = temp;
    }

    printf("\n--- Таблица значений (Случайные числа) ---\n");
    printf("%-15s | %-15s\n", "x", (func_choice == 1) ? "Y(x)" : "V(x)");
    printf("--------------------------------------\n");

    for (int i = 0; i < n; i++) {
        // Генерация случайного числа от 0 до 1
        double r = (double)rand() / RAND_MAX;
        // Масштабирование в интервал [x_min, x_max]
        double x = x_min + r * (x_max - x_min);

        if (func_choice == 1) {
            res = calculate_Y(x);
            printf("%-15.6lf | %-15.6lf\n", x, res);
        }
        else {
            if (calculate_V(x, &res) == 0) {
                printf("%-15.6lf | %-15.6lf\n", x, res);
            }
            else {
                printf("%-15.6lf | ОШИБКА ОДЗ\n", x);
            }
        }
    }
}

// Меню табулирования для выбранной функции
void menu_tabulation(int func_choice) {
    int choice;
    do {
        printf("\n--- ТАБУЛИРОВАНИЕ %s ---\n", (func_choice == 1) ? "Y(x)" : "V(x)");
        printf("1. Для заданного набора значений (ввод вручную)\n");
        printf("2. На интервале с заданным шагом и количеством (n=10)\n");
        printf("3. Для N случайных значений на интервале\n");
        printf("4. Вернуться в главное меню\n");
        printf("Выберите тип табулирования: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
        case 1: tabulate_custom_set(func_choice); break;
        case 2: tabulate_interval(func_choice); break; // по ТЗ тут n=10, но я сделал запрос n для гибкости
        case 3: tabulate_random(func_choice); break;
        case 4: return;
        default: printf("Неверный пункт.\n");
        }
    } while (1);
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(NULL)); // Инициализация генератора случайных чисел

    int choice;
    double x, result_V;
    int status_V;

    while (1) {
        printf("\n========== ГЛАВНОЕ МЕНЮ ==========\n");
        printf("1. Найти значение функции Y(x)\n");
        printf("2. Найти значение функции V(x)\n");
        printf("3. Табулировать функцию Y(x)\n");
        printf("4. Табулировать функцию V(x)\n");
        printf("5. Выход\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода.\n");
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n');

        switch (choice) {
        case 1: {
            if (!read_double("Введите значение аргумента x для Y(x): ", &x)) break;
            double res_Y = calculate_Y(x);
            printf("Результат: Y(%.4lf) = %.6lf\n", x, res_Y);
            break;
        }
        case 2: {
            if (!read_double("Введите значение аргумента x для V(x): ", &x)) break;
            status_V = calculate_V(x, &result_V);

            if (status_V == -1) {
                printf("ОШИБКА: Выход за область допустимых значений!\n");
                printf("При x < 0 выражение ln|cos(x)| не определено, если cos(x) = 0.\n");
            }
            else {
                printf("Результат: V(%.4lf) = %.6lf\n", x, result_V);
            }
            break;
        }
        case 3:
            menu_tabulation(1); // Меню для Y(x)
            break;
        case 4:
            menu_tabulation(2); // Меню для V(x)
            break;
        case 5:
            printf("Завершение работы программы.\n");
            return 0;
        default:
            printf("Неверный пункт меню.\n");
        }
    }
    return 0;
}