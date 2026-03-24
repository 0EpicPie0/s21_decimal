#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  ErrorCode status = OK;
  if (result == NULL) {
    status = ERROR_OVERFLOW;
  } else {
    float tmp = 0;
    s21_from_decimal_to_float(value, &tmp);
    tmp = floorf(tmp);
    s21_from_float_to_decimal(tmp, result);
  }

  return status;
}

int s21_truncate(s21_decimal value,
                 s21_decimal *result) {  // fixed check on bits[0] < 10
  s21_big_decimal val1 = long_convert(value);
  s21_big_decimal val2 = long_init();
  s21_big_decimal long_res = long_init();
  val2.bits[0] = 10u;
  int res = 0;
  if (result) {
    int scale = get_scale(value);
    int sign = get_sign(value);
    for (int i = 0; i < scale; ++i) {
      if ((unsigned)val1.bits[0] < 10u && val1.bits[1] == 0 &&
          val1.bits[2] == 0) {
        make_null_big_decimal(&val1);
      } else {
        div_without_l(val1, val2, &long_res);
        val1 = long_res;
      }
    }
    for (int i = 0; i < 3; ++i) {
      result->bits[i] = val1.bits[i];
    }
    set_scale(result, 0);
    set_sign(result, sign);
  } else {
    res = 1;
  }
  return res;
}

int s21_round(s21_decimal value, s21_decimal *result) {  // fixed
  s21_big_decimal val1 = long_convert(value);
  s21_big_decimal val2 = long_init();
  s21_big_decimal long_res = long_init();
  int scale = get_scale(value);
  int sign = get_sign(value);
  val2.bits[0] = 10u;
  for (int i = 0; i < scale; ++i) {
    if (i == scale - 1) {
      div_without_l(val1, val2, &long_res);
      unsigned int remainder = (unsigned)val1.bits[0] % 10;
      if (remainder >= 5u) {
        val2.bits[0] = 1u;
        add_bit(long_res, val2, &long_res);
      }
    } else {
      div_without_l(val1, val2, &long_res);
    }
    val1 = long_res;
  }

  for (int i = 0; i < 4; ++i) {
    result->bits[i] = val1.bits[i];
  }
  set_sign(result, sign);
  set_scale(result, 0);

  return 0;
}

int s21_negate(s21_decimal value, s21_decimal *result) {  // FIXED
  if (s21_decimal_is_zero(value) == false) {
    int val_sign = get_sign(value);
    *result = value;
    if (val_sign == 1) {
      set_sign(result, 0);
    } else {
      set_sign(result, 1);
    }
  }
  return 0;
}