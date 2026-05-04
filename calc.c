#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Точность (знаков после запятой) для всех чисел и результата.
// Можно изменить при компиляции: gcc -DSCALE=...
#ifndef SCALE
#define SCALE 6
#endif

// Приоритет оператора (чем выше, тем раньше выполняется)
int get_priority(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    if (op == '^') return 3;
    return 0;
}

// Проверка левой ассоциативности: '^' – правоассоциативен (возвращает 0), остальные – левоассоциативны (1)
int is_left_assoc(char op) {
    return op != '^';
}

int main() {
    char line[1024];
    if (!fgets(line, sizeof(line), stdin))
        return 1;

    char output[4096];       // строка для постфиксной записи
    int  out_pos = 0;        // текущая позиция в output
    char op_stack[1024];     // стек операторов и скобок
    int  op_sp = 0;          // вершина стека операторов

    // ----------  Преобразование из инфикс в постфикс запись ----------
    for (int i = 0; line[i] != '\0'; i++) {
        char c = line[i];

        // Пропускаем пробелы, табуляции и переводы строк
        if (c == ' ' || c == '\n' || c == '\t')
            continue;

        // Если встретили цифру или точку – это число
        if (isdigit(c) || c == '.') {
            // Преобразуем подстроку, начиная с текущей позиции, в double
            char *end;
            double num = strtod(&line[i], &end);
            // end указывает на первый символ после числа
            // Вычисляем длину числа в исходной строке
            int len = end - &line[i];
            // Пропускаем это число: i += len - 1, так как после continue цикл сделает i++
            i += len - 1;
            // Записываем число в output с фиксированной точностью SCALE
            // sprintf возвращает количество записанных символов (без '\0')
            out_pos += sprintf(&output[out_pos], "%.*f ", SCALE, num);
            continue;
        }

        // Открывающая скобка – кладём в стек операторов
        if (c == '(') {
            op_stack[op_sp++] = c;
            continue;
        }

        // Закрывающая скобка – выталкиваем все операторы до открывающей скобки
        if (c == ')') {
            while (op_sp > 0 && op_stack[op_sp - 1] != '(') {
                output[out_pos++] = op_stack[--op_sp];
                output[out_pos++] = ' ';
            }
            op_sp--;  // убираем '('
            continue;
        }

        // Оператор + - * / ^
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            int cur_prio = get_priority(c);

            // Выталкиваем из стека все операторы с более высоким приоритетом,
            // а также с равным приоритетом, если текущий оператор левоассоциативен
            while (op_sp > 0 && op_stack[op_sp - 1] != '(') {
                char top = op_stack[op_sp - 1];
                int  top_prio = get_priority(top);

                if (top_prio > cur_prio ||
                    ((top_prio == cur_prio) && is_left_assoc(c))) {
                    output[out_pos++] = top;
                    output[out_pos++] = ' ';
                    op_sp--;
                } else {
                    break;
                }
            }
            op_stack[op_sp++] = c;  // текущий оператор в стек
            continue;
        }

    }

    // После обработки всей строки выталкиваем оставшиеся в стеке операторы
    while (op_sp > 0) {
        output[out_pos++] = op_stack[--op_sp];
        output[out_pos++] = ' ';
    }

    // Убираем последний пробел (out_pos > 0, так как выражение непустое)
    if (out_pos > 0 && output[out_pos - 1] == ' ') {
        out_pos--;
    }
    output[out_pos] = '\0';   // завершаем строку

    // ----------- Вывод постфиксной записи перед вычислением ----------

    printf("%s = ", output);

    // ----------  Вычисление постфиксного выражения ----------
    double val_stack[1024];   // стек для чисел
    int    val_sp = 0;        // вершина стека чисел

    // Разбиваем output по пробелам на токены
    char *token = strtok(output, " ");
    while (token != NULL) {
        // Если токен – число (начинается с цифры или точки)
        if (isdigit(token[0]) || token[0] == '.') {
            val_stack[val_sp++] = atof(token);
        } else {
            // Токен – оператор: снимаем два верхних числа
            double b = val_stack[--val_sp];
            double a = val_stack[--val_sp];
            double res;

            switch (token[0]) {
                case '+': res = a + b; break;
                case '-': res = a - b; break;
                case '*': res = a * b; break;
                case '/': res = a / b; break;
                case '^': res = pow(a, b); break;
            }
            val_stack[val_sp++] = res;  // результат возвращаем в стек
        }
        token = strtok(NULL, " ");   // следующий токен
    }

    // Выводим результат с заданной точностью и переводим строку
    printf("%.*f\n", SCALE, val_stack[0]);

    return 0;
}