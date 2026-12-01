#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <stdlib.h>


#define PI 3.14159265358979323846

// ==========================================
// 1. РЕАЛИЗАЦИЯ МАТЕМАТИЧЕСКИХ ФУНКЦИЙ
// ==========================================

// Функция F1(x) = e^(cos(x)) * cos(sin(x))
double F1(double x) {
    return exp(cos(x)) * cos(sin(x));
}

// Функция F2(x) - кусочно-заданная
double F2(double x) {
    // Проверка области допустимых значений (ОДЗ) для логарифма и косинуса
    // ln|cos(x)| не существует, если cos(x) == 0 (в точках pi/2 + pi*k)
    if (x < 0 && fabs(cos(x)) < 1e-9) {
        printf("Ошибка: x = %.4f выходит за область допустимых значений (cos(x) = 0).\n", x);
        return NAN; // Возвращаем "Not A Number"
    }

    if (x > 0.75) {
        return x + 1.0;
    }
    else if (x >= 0.0 && x <= 0.75) {
        return 1.0 - pow(x, 5);
    }
    else { // x < 0
        return x + log(fabs(cos(x)));
    }
}

// ==========================================
// 2. ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ДЛЯ ВЫВОДА
// ==========================================

void printHeader(char funcName) {
    printf("\n----------------------------------------\n");
    printf("|   x       |      %c(x)               |\n", funcName);
    printf("----------------------------------------\n");
}

void printRow(double x, double y) {
    printf("| %9.4f | %20.6f |\n", x, y);
}

void printFooter() {
    printf("----------------------------------------\n");
}

// ==========================================
// 3. ГЛАВНАЯ ФУНКЦИЯ (МЕНЮ)
// ==========================================

int main() {
    
    int choice;
    double x, xn, xk, h;
    int n;

    printf("Добро пожаловать в программу анализа функций!\n");

    while (1) {
        printf("\n========== ГЛАВНОЕ МЕНЮ ==========\n");
        printf("1. Вычислить F1(x) для заданного x\n");
        printf("2. Вычислить F2(x) для заданного x\n");
        printf("3. Табулировать F1(x) на интервале с шагом h\n");
        printf("4. Табулировать F2(x) на интервале с шагом h\n");
        printf("5. Вычислить F1(x) для N случайных значений в интервале\n");
        printf("6. Вычислить F2(x) для N случайных значений в интервале\n");
        printf("7. Вычислить F1(x) для N значений с фиксированным шагом (по заданию 2б)\n");
        printf("0. Завершение работы\n");
        printf("Выберите пункт меню: ");

        if (scanf("%d", &choice) != 1) {
            printf("Ошибка ввода. Введите число.\n");
            while (getchar() != '\n'); // Очистка буфера
            continue;
        }

        switch (choice) {
        case 1: // Подзадача 1.1
            printf("Введите значение x: ");
            scanf("%lf", &x);
            printf("F1(%.4f) = %.6f\n", x, F1(x));
            break;

        case 2: // Подзадача 1.2
            printf("Введите значение x: ");
            scanf("%lf", &x);
            double res = F2(x);
            if (!isnan(res)) {
                printf("F2(%.4f) = %.6f\n", x, res);
            }
            break;

        case 3: // Подзадача 1.3
            printf("Введите начало интервала (xn): ");
            scanf("%lf", &xn);
            printf("Введите конец интервала (xk): ");
            scanf("%lf", &xk);
            printf("Введите шаг (h): ");
            scanf("%lf", &h);

            if (h <= 0) {
                printf("Ошибка: шаг должен быть положительным!\n");
                break;
            }

            printHeader('F');
            printf("|           | Функция F1(x)            |\n"); // Уточнение заголовка
            for (x = xn; x <= xk + 1e-9; x += h) { // 1e-9 для компенсации погрешности float
                printRow(x, F1(x));
            }
            printFooter();
            break;

        case 4: // Подзадача 1.4
            printf("Введите начало интервала (xn): ");
            scanf("%lf", &xn);
            printf("Введите конец интервала (xk): ");
            scanf("%lf", &xk);
            printf("Введите шаг (h): ");
            scanf("%lf", &h);

            if (h <= 0) {
                printf("Ошибка: шаг должен быть положительным!\n");
                break;
            }

            printHeader('F');
            printf("|           | Функция F2(x)            |\n");
            for (x = xn; x <= xk + 1e-9; x += h) {
                double y = F2(x);
                if (!isnan(y)) {
                    printRow(x, y);
                }
                else {
                    printf("| %9.4f |        ОШИБКА (ОДЗ)      |\n", x);
                }
            }
            printFooter();
            break;

        case 5: // Подзадача 2 (в) - Случайные значения F1
            printf("Введите начало интервала (xmin): ");
            scanf("%lf", &xn);
            printf("Введите конец интервала (xmax): ");
            scanf("%lf", &xk);
            printf("Введите количество значений (N): ");
            scanf("%d", &n);

            printHeader('F');
            printf("|           | Функция F1(x) [Случайно] |\n");
            for (int i = 0; i < n; i++) {
                // Генерация случайного числа от xn до xk
                double rand_x = xn + (double)rand() / RAND_MAX * (xk - xn);
                printRow(rand_x, F1(rand_x));
            }
            printFooter();
            break;

        case 6: // Подзадача 2 (в) - Случайные значения F2
            printf("Введите начало интервала (xmin): ");
            scanf("%lf", &xn);
            printf("Введите конец интервала (xmax): ");
            scanf("%lf", &xk);
            printf("Введите количество значений (N): ");
            scanf("%d", &n);

            printHeader('F');
            printf("|           | Функция F2(x) [Случайно] |\n");
            for (int i = 0; i < n; i++) {
                double rand_x = xn + (double)rand() / RAND_MAX * (xk - xn);
                double y = F2(rand_x);
                if (!isnan(y)) {
                    printRow(rand_x, y);
                }
                else {
                    printf("| %9.4f |        ОШИБКА (ОДЗ)      |\n", rand_x);
                }
            }
            printFooter();
            break;

        case 7: // Подзадача 2 (б) - Фиксированное количество N=10
            printf("Введите начальное значение (xmin): ");
            scanf("%lf", &xn);
            printf("Введите шаг (dx): ");
            scanf("%lf", &h);

            printf("Расчет для N=10 значений:\n");
            printHeader('F');
            printf("|           | Функция F1(x)            |\n");
            for (int i = 0; i < 10; i++) {
                x = xn + i * h;
                printRow(x, F1(x));
            }
            printFooter();
            break;

        case 0:
            printf("Завершение работы программы...\n");
            return 0;

        default:
            printf("Неверный пункт меню. Попробуйте снова.\n");
        }
    }

    return 0;
}