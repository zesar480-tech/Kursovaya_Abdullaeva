#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <locale.h>
#include <time.h>

#define EPS 1e-9
#define KOL_10 10
#define G_W 60
#define G_H 21
typedef double (*TFunc)(double x, double a, double b);

/* Прототипы функций */
double func_y(double x, double a, double b);
double func_v(double x, double a, double b);
int func_odz(TFunc f, double x);
int func_posl_nomer(double xn, double xk, double h, int type);
int func_stolb(double x, double x0, double x1);
int func_stroka(double y, double ymin, double ymax);
double func_rand(double xmin, double xmax);
int is_even_element(double val);
static void trim_newline(char* s);
int read_int(int* out);
int read_double(double* out);
int read_doubles(double* arr, int count);
int read_int_double_double(int* n_out, double* d1_out, double* d2_out);


int main(void) {
    TFunc f = func_y;
    double a = 1, b = 1;
    double x, xn, xk, h;
    int type, choice, sub, n;
    int i_start, i_end, i, j;
    double gy[G_W];
    int gok[G_W];
    double ymin, ymax;
    int first, c0, r0;
    double* arr, * even_arr, * odd_arr;
    int even_cnt, odd_cnt;

    setlocale(LC_CTYPE, "RUS");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned int)time(NULL));

    printf("************************************************************\n");
    printf("*          Курсовой проект по дисциплине ОПиА              *\n");
    printf("*     Тема: Разработка программы анализа функций           *\n");
    printf("*          Сделала: студентка группы бИД-262               *\n");
    printf("*                  Абдуллаева Динара                       *\n");
    printf("*                      Вариант 1                           *\n");
    printf("************************************************************\n");
    printf("Функции варианта 1:\n");
    printf("  Y(x) = e^(cos(x)) * cos(sin(x))\n");
    printf("  V(x) = | x + 1,             при x > 0.75\n");
    printf("         | 1 - x^5,           при 0 <= x <= 0.75\n");
    printf("         | x + ln|cos(x)|,    при x < 0\n");
    printf("Дробные числа вводите через ТОЧКУ, например: 0.5\n\n");

    do {
        printf("\n================ ГЛАВНОЕ МЕНЮ ================\n");
        if (f == func_y)
            printf("Выбрана функция: Y(x) = e^(cos(x)) * cos(sin(x))\n");
        else
            printf("Выбрана функция: V(x) (кусочно-заданная)\n");

        printf("1. Выбрать функцию (Y или V)\n");
        printf("2. Подзадача 1: значение в точке\n");
        printf("3. Подзадача 1: таблица на промежутке\n");
        printf("4. Подзадача 1: график\n");
        printf("5. Подзадача 2: значения для набора x (10 точек, вручную, случайно)\n");
        printf("6. Массив и удаление чётных элементов\n");
        printf("0. Выход\n");
        printf("Ваш выбор: ");

        if (!read_int(&choice)) {
            printf("Ошибка: нужно ввести целое число, а не букву/символ. Повторите ввод.\n");
            continue;
        }

        switch (choice) {
        case 1:
            printf("1. Y(x) = e^(cos(x)) * cos(sin(x))\n");
            printf("2. V(x) - кусочно-заданная\n");
            printf("Ваш выбор: ");
            if (!read_int(&sub)) {
                printf("Ошибка: нужно ввести число 1 или 2. Функция не изменена.\n");
                break;
            }
            if (sub == 1) f = func_y;
            else if (sub == 2) f = func_v;
            else printf("Нет такого пункта\n");
            break;

        case 2:
            printf("Введите x: ");
            if (!read_double(&x)) {
                printf("Ошибка: нужно ввести число (дробное через точку).\n");
                break;
            }
            if (func_odz(f, x)) {
                printf("f(%lf) = %lf\n", x, f(x, a, b));
            }
            else {
                printf("x = %lf не входит в ОДЗ\n", x);
            }
            break;

        case 3:
            printf("Введите начало, конец и шаг через пробел: ");
            {
                double vals[3];
                if (!read_doubles(vals, 3)) {
                    printf("Ошибка: нужно ввести три числа через пробел.\n");
                    break;
                }
                xn = vals[0]; xk = vals[1]; h = vals[2];
            }
            printf("Вид промежутка: 1-(xn;xk), 2-[xn;xk), 3-(xn;xk], 4-[xn;xk]: ");
            if (!read_int(&type)) {
                printf("Ошибка: нужно ввести число от 1 до 4.\n");
                break;
            }
            if (h <= 0 || xn >= xk || type < 1 || type > 4) {
                printf("Ошибка ввода параметров промежутка\n");
                break;
            }
            i_start = (type == 1 || type == 3) ? 1 : 0;
            i_end = func_posl_nomer(xn, xk, h, type);
            if (i_start > i_end) {
                printf("На промежутке нет точек с таким шагом\n");
                break;
            }
            printf("|      x       |      f(x)       |\n");
            for (i = i_start; i <= i_end; i++) {
                x = xn + i * h;
                if (func_odz(f, x))
                    printf("| %12lf | %15lf |\n", x, f(x, a, b));
                else
                    printf("| %12lf | %15s |\n", x, "вне ОДЗ");
            }
            break;

        case 4:
            printf("Введите начало и конец отрезка через пробел: ");
            {
                double vals[2];
                if (!read_doubles(vals, 2)) {
                    printf("Ошибка: нужно ввести два числа.\n");
                    break;
                }
                xn = vals[0]; xk = vals[1];
            }
            if (xn >= xk) {
                printf("Ошибка: начало должно быть меньше конца\n");
                break;
            }
            first = 1; ymin = ymax = 0;
            for (j = 0; j < G_W; j++) {
                x = xn + j * (xk - xn) / (G_W - 1);
                gok[j] = func_odz(f, x);
                if (gok[j]) {
                    gy[j] = f(x, a, b);
                    if (first || gy[j] < ymin) ymin = gy[j];
                    if (first || gy[j] > ymax) ymax = gy[j];
                    first = 0;
                }
            }
            if (first) {
                printf("Нет точек в ОДЗ, график не построить\n");
                break;
            }
            c0 = (xn <= 0 && xk >= 0) ? func_stolb(0, xn, xk) : -1;
            r0 = (ymin <= 0 && ymax >= 0) ? func_stroka(0, ymin, ymax) : -1;
            printf("y от %lf (внизу) до %lf (вверху)\n", ymin, ymax);
            for (i = 0; i < G_H; i++) {
                for (j = 0; j < G_W; j++) {
                    if (gok[j] && func_stroka(gy[j], ymin, ymax) == i)
                        printf("*");
                    else if (j == c0 && i == r0)
                        printf("+");
                    else if (j == c0)
                        printf("|");
                    else if (i == r0)
                        printf("-");
                    else
                        printf(" ");
                }
                printf("\n");
            }
            printf("x от %lf (слева) до %lf (справа)\n", xn, xk);
            break;

        case 5:
            printf("1. 10 значений с заданным шагом\n");
            printf("2. Ввести набор x вручную\n");
            printf("3. N случайных значений\n");
            printf("Ваш выбор: ");
            if (!read_int(&sub)) {
                printf("Ошибка: введите число 1, 2 или 3.\n");
                break;
            }
            if (sub == 1) {
                printf("Введите начальное x и шаг: ");
                {
                    double vals[2];
                    if (!read_doubles(vals, 2)) {
                        printf("Ошибка: введите два числа.\n");
                        break;
                    }
                    xn = vals[0]; h = vals[1];
                }
                if (h == 0) { printf("Шаг не может быть 0\n"); break; }
                printf("|  N |      x       |      f(x)       |\n");
                for (i = 0; i < KOL_10; i++) {
                    x = xn + i * h;
                    if (func_odz(f, x))
                        printf("| %2d | %12lf | %15lf |\n", i + 1, x, f(x, a, b));
                    else
                        printf("| %2d | %12lf | %15s |\n", i + 1, x, "вне ОДЗ");
                }
            }
            else if (sub == 2) {
                printf("Сколько будет x? ");
                if (!read_int(&n) || n < 1) {
                    printf("Ошибка: количество должно быть положительным целым.\n");
                    break;
                }
                for (i = 1; i <= n; i++) {
                    printf("x%d = ", i);
                    if (!read_double(&x)) {
                        printf("   Ошибка: нужно число, пропуск.\n");
                        continue;
                    }
                    if (func_odz(f, x))
                        printf("   f(%lf) = %lf\n", x, f(x, a, b));
                    else
                        printf("   x = %lf вне ОДЗ\n", x);
                }
            }
            else if (sub == 3) {
                printf("Введите N, xmin, xmax: ");
                {
                    int nn; double d1, d2;
                    if (!read_int_double_double(&nn, &d1, &d2)) {
                        printf("Ошибка: нужно целое N и два числа xmin, xmax.\n");
                        break;
                    }
                    n = nn; xn = d1; xk = d2;
                }
                if (n < 1 || xn >= xk) { printf("Ошибка параметров\n"); break; }
                printf("|  N |      x       |      f(x)       |\n");
                for (i = 1; i <= n; i++) {
                    x = func_rand(xn, xk);
                    if (func_odz(f, x))
                        printf("| %2d | %12lf | %15lf |\n", i, x, f(x, a, b));
                    else
                        printf("| %2d | %12lf | %15s |\n", i, x, "вне ОДЗ");
                }
            }
            break;

        case 6:
            printf("Введите N (размер массива): ");
            if (!read_int(&n) || n < 1) {
                printf("Ошибка: N должно быть целым > 0.\n");
                break;
            }
            arr = (double*)malloc(n * sizeof(double));
            even_arr = (double*)malloc(n * sizeof(double));
            odd_arr = (double*)malloc(n * sizeof(double));
            if (!arr || !even_arr || !odd_arr) {
                printf("Не хватило памяти\n");
                free(arr); free(even_arr); free(odd_arr);
                break;
            }
            printf("Введите %d элементов массива:\n", n);
            for (i = 0; i < n; i++) {
                printf("a[%d] = ", i + 1);
                if (!read_double(&arr[i])) {
                    printf("Ошибка: нужно число. Элемент заменён на 0.\n");
                    arr[i] = 0.0;
                }
            }

            even_cnt = 0; odd_cnt = 0;
            for (i = 0; i < n; i++) {
                if (is_even_element(arr[i])) {
                    even_arr[even_cnt++] = arr[i];
                }
                else {
                    odd_arr[odd_cnt++] = arr[i];
                }
            }

            printf("\nУдалённые чётные элементы (%d шт.):\n", even_cnt);
            for (i = 0; i < even_cnt; i++) printf("%lf ", even_arr[i]);
            printf("\n");

            printf("Оставшийся массив после удаления чётных (%d шт.):\n", odd_cnt);
            for (i = 0; i < odd_cnt; i++) printf("%lf ", odd_arr[i]);
            printf("\n");

            free(arr); free(even_arr); free(odd_arr);
            break;

        case 0:
            printf("Работа завершена\n");
            break;

        default:
            printf("Нет такого пункта\n");
            break;
        }
    } while (choice != 0);

    return 0;
}

static void trim_newline(char* s) {
    s[strcspn(s, "\r\n")] = '\0';
}

int read_int(int* out) {
    char buf[256];
    char* end, * p;
    long v;
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    trim_newline(buf);

    p = buf;
    while (*p == ' ' || *p == '\t') p++;

    v = strtol(p, &end, 10);
    while (*end == ' ' || *end == '\t') end++;

    if (end == p || *end != '\0') return 0;
    *out = (int)v;
    return 1;
}

int read_double(double* out) {
    char buf[256];
    char* end, * p;
    double v;
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    trim_newline(buf);

    p = buf;
    while (*p == ' ' || *p == '\t') p++;

    v = strtod(p, &end);
    while (*end == ' ' || *end == '\t') end++;

    if (end == p || *end != '\0') return 0;
    if (isnan(v) || isinf(v)) return 0;
    *out = v;
    return 1;
}

int read_doubles(double* arr, int count) {
    char buf[512];
    char* p, * end;
    int i = 0;

    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    trim_newline(buf);

    p = buf;
    while (i < count) {
        while (*p == ' ' || *p == '\t') p++;
        if (*p == '\0') break;

        double v = strtod(p, &end);
        if (end == p) return 0;
        if (isnan(v) || isinf(v)) return 0;

        arr[i++] = v;
        p = end;
    }

    while (*p == ' ' || *p == '\t') p++;
    if (*p != '\0') return 0;

    return (i == count) ? 1 : 0;
}

int read_int_double_double(int* n_out, double* d1_out, double* d2_out) {
    char buf[512];
    char* p, * end;
    long nv;
    double d1, d2;

    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    trim_newline(buf);

    p = buf;
    while (*p == ' ' || *p == '\t') p++;

    nv = strtol(p, &end, 10);
    if (end == p) return 0;
    p = end;

    while (*p == ' ' || *p == '\t') p++;
    d1 = strtod(p, &end);
    if (end == p) return 0;
    p = end;

    while (*p == ' ' || *p == '\t') p++;
    d2 = strtod(p, &end);
    if (end == p) return 0;
    p = end;

    while (*p == ' ' || *p == '\t') p++;
    if (*p != '\0') return 0;

    *n_out = (int)nv;
    *d1_out = d1;
    *d2_out = d2;
    return 1;
}

double func_y(double x, double a, double b) {
    (void)a; (void)b;
    return exp(cos(x)) * cos(sin(x));
}

double func_v(double x, double a, double b) {
    (void)a; (void)b;
    if (x > 0.75) {
        return x + 1.0;
    }
    else if (x >= 0.0 && x <= 0.75) {
        return 1.0 - pow(x, 5.0);
    }
    else {
        return x + log(fabs(cos(x)));
    }
}

int func_odz(TFunc f, double x) {
    if (f == func_v && x < 0) {
        if (fabs(cos(x)) < EPS) return 0;
    }
    return 1;
}

int func_posl_nomer(double xn, double xk, double h, int type) {
    double s = (xk - xn) / h;
    int m = (int)floor(s + EPS);
    if ((type == 1 || type == 2) && fabs(s - m) < EPS) m--;
    return m;
}

int func_stolb(double x, double x0, double x1) {
    return (int)((x - x0) / (x1 - x0) * (G_W - 1) + 0.5);
}

int func_stroka(double y, double ymin, double ymax) {
    if (ymax - ymin < EPS) return G_H / 2;
    return (int)((ymax - y) / (ymax - ymin) * (G_H - 1) + 0.5);
}

double func_rand(double xmin, double xmax) {
    return xmin + (xmax - xmin) * rand() / RAND_MAX;
}

int is_even_element(double val) {
    long long iv = (long long)round(val);
    if (fabs(val - iv) < EPS) {
        return (iv % 2 == 0);
    }
    return (((long long)val) % 2 == 0);
}
