/*
 * Курсовой проект «Разработка программы табулирования функции»
 * Вариант 1 (Абдуллаева Д. А., 6ИД-262)
 * Подзадача 1.
 * Y(x) = (e^cos x)*cos(sin(x))
 *
 *        | x + 1,  x > 0,75
 * V(x) = | 1 - x^5, 0 <= x <= 0,75
 *        | x + In|cos(x)|, x < 0
 *
 * Подзадача 2. 
 * Задание режима и параметров расчета (интервал, шаг, количество значений). 
 * 1. Добавить в меню расчет значений функции:  
 * а) для заданного набора значений аргумента 𝑥; 
 * б) от заданного значения 𝑥min с заданным шагом 𝑑𝑥 и фиксированным количеством значений (𝑛=10);  
 * в) для 𝑁 произвольных значений в заданном интервале (𝑥min,𝑥max), (случайно выбранных из заданного интервала)
 * 
 * Подзадача 3.
 * Написать программу, которая удаляет все четные элементы  массива и выводит их на экран.
 */

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <time.h>
#include <locale.h>

#define PI 3.14159265358979323846
#define EPS 1e-9

// ================= ФУНКЦИИ КУРСОВОГО ПРОЕКТА =================

double Y(double x) {
    return exp(cos(x)) * cos(sin(x));
}

bool valid_V(double x) {
    return !(x < 0 && fabs(cos(x)) < EPS);
}

double V(double x) {
    if (x > 0.75) return x + 1.0;
    if (x >= 0.0) return 1.0 - pow(x, 5.0);
    return x + log(fabs(cos(x)));
}

void print_res(double x) {
    printf("x=%.4lf | Y(x)=%.6lf | ", x, Y(x));
    if (valid_V(x)) printf("V(x)=%.6lf\n", V(x));
    else printf("V(x)=ОДЗ!\n");
}

void tabulate(double a, double b, double h) {
    for (double x = a; x <= b + EPS; x += h) {
        print_res(x);
    }
}

// ================= ЗАДАНИЕ ПЗ.3 (МАССИВЫ) =================

void lab_pz3() {
    int n;
    printf("\n--- ЛР ПЗ 3: Удаление четных элементов ---\n");
    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка ввода размера.\n");
        while (getchar() != '\n');
        return;
    }

    int* arr = (int*)malloc(n * sizeof(int));
    printf("Введите %d элементов: ", n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Удаленные четные элементы: ");
    int new_n = 0; // Новый размер массива

    // Проходим по массиву
    for (int i = 0; i < n; i++) {
        if (arr[i] % 2 == 0) {
            // Если элемент четный, выводим его
            printf("%d ", arr[i]);
        }
        else {
            // Если нечетный, оставляем его в массиве (сдвигаем влево)
            arr[new_n] = arr[i];
            new_n++;
        }
    }
    printf("\n");

    printf("Массив после удаления четных: ");
    for (int i = 0; i < new_n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    free(arr); // Освобождаем память
}

// ================= ГЛАВНОЕ МЕНЮ =================

int main() {
    setlocale(LC_ALL, "Russian");
    srand((unsigned int)time(NULL));
    int c;

    while (1) {
        printf("\n=== ГЛАВНОЕ МЕНЮ ===\n");
        printf("1. Y(x)\n");
        printf("2. V(x)\n");
        printf("3. Таблица Y\n");
        printf("4. Таблица V\n");
        printf("5. Случайные значения N\n");
        printf("6. ЗАДАНИЕ ПЗ 3 (Массив)\n"); // <-- Добавлено сюда
        printf("7. Выход\n");
        printf("Выбор: ");

        if (scanf("%d", &c) != 1) {
            while (getchar() != '\n');
            continue;
        }
        while (getchar() != '\n'); // Очистка буфера

        if (c == 1 || c == 2) {
            double x; printf("Введите x: ");
            if (scanf("%lf", &x) == 1) {
                while (getchar() != '\n');
                if (c == 1) printf("Y(%.4lf) = %.6lf\n", x, Y(x));
                else if (valid_V(x)) printf("V(%.4lf) = %.6lf\n", x, V(x));
                else printf("Ошибка ОДЗ для V(x)\n");
            }
        }
        else if (c == 3 || c == 4) {
            double a, b, h;
            printf("Введите a, b, h: ");
            if (scanf("%lf %lf %lf", &a, &b, &h) == 3) {
                tabulate(a, b, h);
            }
            while (getchar() != '\n');
        }
        else if (c == 5) {
            int n; double a, b;
            printf("N, x_min, x_max: ");
            if (scanf("%d %lf %lf", &n, &a, &b) == 3) {
                for (int i = 0; i < n; i++) print_res(a + (double)rand() / RAND_MAX * (b - a));
            }
            while (getchar() != '\n');
        }
        else if (c == 6) {
            lab_pz3(); // Вызов задания с массивом
        }
        else if (c == 7) {
            printf("Завершение работы.\n");
            break;
        }
    }
    return 0;
}
