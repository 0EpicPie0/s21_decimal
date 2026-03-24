# s21_decimal

Библиотека на C для работы с десятичным типом `s21_decimal` (аналог decimal): арифметика, сравнение, конвертации и округление.

## Что реализовано

- Арифметика: `s21_add`, `s21_sub`, `s21_mul`, `s21_div`
- Сравнение: `s21_is_less`, `s21_is_less_or_equal`, `s21_is_greater`, `s21_is_greater_or_equal`, `s21_is_equal`, `s21_is_not_equal`
- Конвертации: `s21_from_int_to_decimal`, `s21_from_float_to_decimal`, `s21_from_decimal_to_int`, `s21_from_decimal_to_float`
- Округление и знак: `s21_floor`, `s21_round`, `s21_truncate`, `s21_negate`

Публичный API и типы описаны в `s21_decimal.h`.

## Формат `s21_decimal`

`s21_decimal` хранится в 4 x `int`:

- `bits[0..2]` - 96-битная мантисса
- `bits[3]` - служебные биты (знак в старшем бите и scale), рабочий диапазон scale: `0..28`

`s21_big_decimal` (8 x `int`) используется как внутренний расширенный тип в вычислениях.

## Коды возврата

Перечисление `ErrorCode`:

- `OK` = `0`
- `ERROR_OVERFLOW` = `1`
- `ERROR_UNDERFLOW` = `2`
- `ERROR_ZERO_DIV` = `3`

## Ограничения при конвертации из `float`

Используются константы из `s21_decimal.h`:

- максимум: `79228157791897854723898736640.0f`
- минимум: `0.00000000000000000000000000010000000031710768509710513471352647538147514756461109f`

Значения вне диапазона возвращают ошибку.

## Структура проекта

- `s21_decimal.h` - публичный API, типы, коды ошибок
- `s21_arithmetics.c` - арифметические операции
- `s21_comparison.c` - операции сравнения
- `s21_convert.c`, `s21_convert_h.c` - конвертации
- `s21_rounds.c` - округление/truncate/negate
- `s21_help.c`, `s21_help.h` - внутренние функции и вспомогательная логика
- `tests/` - unit-тесты на базе Check
- `check.c` - запуск тестовых suite
- `main.c` - локальный демонстрационный запуск
- `Makefile` - сборка, тесты, покрытие, форматирование

## Требования

- `gcc` с поддержкой C11
- `make`
- библиотека [Check](https://libcheck.github.io/check/) для unit-тестов (`check.h`, `-lcheck`)
- для отчета покрытия: `gcov`, `gcovr`

## Сборка и запуск

### Собрать библиотеку и demo-бинарь

```bash
make main
./Main
```

### Собрать и запустить тесты

```bash
make test
./test
```

### Проверка под AddressSanitizer

```bash
make sanitize
./SANITIZE
```

### Отчет покрытия

```bash
make gcov_report
```

После выполнения появится файл `gcov_report.html`.

### Форматирование и очистка

```bash
make clang-format
make clean
```

## Быстрый пример использования API

```c
#include <stdio.h>
#include "s21_decimal.h"

int main(void) {
  s21_decimal a, b, sum;
  float out = 0.0f;

  s21_from_int_to_decimal(12, &a);
  s21_from_int_to_decimal(30, &b);

  if (s21_add(a, b, &sum) == OK &&
      s21_from_decimal_to_float(sum, &out) == OK) {
    printf("12 + 30 = %.0f\n", out);
  }

  return 0;
}
```

## Примечание по окружению

Если при `make test` возникает ошибка `fatal error: 'check.h' file not found`, установите библиотеку Check в систему и повторите сборку.
