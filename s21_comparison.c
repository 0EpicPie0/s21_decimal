#include "s21_decimal.h"

int s21_is_less(s21_decimal decimal1, s21_decimal decimal2) {
  int res = 0;
  res = s21_is_greater_or_equal(decimal1, decimal2);
  res = res ? 0 : 1;
  return res;
}

int s21_is_greater(s21_decimal decimal1, s21_decimal decimal2) {
  int res = 0;
  s21_big_decimal long_val1 = long_convert(decimal1);
  s21_big_decimal long_val2 = long_convert(decimal2);
  int scale1 = get_scale(decimal1);
  int scale2 = get_scale(decimal2);
  if ((scale1 - scale2) <= 0) {
    normalization(&long_val1, -1 * (scale1 - scale2));
  } else {
    normalization(&long_val2, (scale1 - scale2));
  }
  int sign1 = get_sign(decimal1);
  int sign2 = get_sign(decimal2);
  if ((sign1 && sign2)) {
    res = less_mantis(long_val1, long_val2);
  } else if (!sign1 && !sign2) {
    res = less_mantis(long_val2, long_val1);
  } else {
    res = (sign1) ? 0 : 1;
  }
  return res;
}

int s21_is_equal(s21_decimal decimal1, s21_decimal decimal2) {
  int res = 1;
  s21_big_decimal long_val1 = long_convert(decimal1);
  s21_big_decimal long_val2 = long_convert(decimal2);
  int scale1 = get_scale(decimal1);
  int scale2 = get_scale(decimal2);
  if ((scale1 - scale2) <= 0) {
    normalization(&long_val1, -1 * (scale1 - scale2));
  } else {
    normalization(&long_val2, (scale1 - scale2));
  }
  int sign1 = get_sign(decimal1);
  int sign2 = get_sign(decimal2);
  if (sign1 != sign2) {
    res = 0;
  }
  for (int i = 0; i < 3; ++i) {
    if (long_val1.bits[i] != long_val2.bits[i]) res = 0;
  }
  if (s21_decimal_is_zero(decimal1) && s21_decimal_is_zero(decimal2)) {
    res = 1;
  }
  return res;
}

int s21_is_greater_or_equal(s21_decimal decimal1, s21_decimal decimal2) {
  return (s21_is_greater(decimal1, decimal2) ||
          s21_is_equal(decimal1, decimal2));
}

int s21_is_less_or_equal(s21_decimal decimal1, s21_decimal decimal2) {
  return (s21_is_less(decimal1, decimal2) || s21_is_equal(decimal1, decimal2));
}

int s21_is_not_equal(s21_decimal val1, s21_decimal val2) {
  bool status = false;
  if (s21_is_equal(val1, val2) != true) {
    status = true;
  }
  return status;
}