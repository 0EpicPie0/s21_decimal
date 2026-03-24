#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  make_0(result);
  int error = 0;

  int scale1 = get_scale(value_1);
  int scale2 = get_scale(value_2);
  int scale = scale1;

  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  int sign = sign1;

  s21_big_decimal long_val1 = long_convert(value_1);
  s21_big_decimal long_val2 = long_convert(value_2);
  s21_big_decimal long_res = long_init();

  if ((scale1 - scale2) <= 0) {
    normalization(&long_val1, -1 * (scale1 - scale2));
    scale = scale2;
  } else {
    normalization(&long_val2, (scale1 - scale2));
  }

  if ((sign1 && !sign2) || (!sign1 && sign2)) {
    add_bit(long_val1, long_val2, &long_res);
    if (sign1 == 0) {
      sign = 0;
    }
  } else {
    if (less_mantis(long_val1, long_val2)) {
      sub_bit(long_val2, long_val1, &long_res);
      sign = sign2 == 1 ? 0 : 1;
    } else {
      sub_bit(long_val1, long_val2, &long_res);
      sign = sign1 == 1 ? 1 : 0;
    }
  }

  mantis_sc_check(&long_res, &scale, &sign, &error);
  if (!error) {
    for (int i = 0; i < 3; ++i) {
      result->bits[i] |= long_res.bits[i];
    }
  }

  if (!s21_decimal_is_zero(*result)) {
    set_scale(result, scale);
    set_sign(result, sign);
  }

  return error;
}

void mantis_sc_check(s21_big_decimal *long_res, int *scale, int *sign,
                     int *error) {
  s21_big_decimal bitA = long_init();
  bitA.bits[0] = 1u;
  s21_big_decimal buff_long_res = *long_res;
  unsigned int low = 0;

  while (*scale > 28) {
    low = (unsigned)long_res->bits[0] % 10u;
    make_less_scale(long_res);
    (*scale)--;
  }

  if ((((unsigned)long_res->bits[0] % 10) % 2 == 0 && low > 5) ||
      (((unsigned)long_res->bits[0] % 10) % 2 == 1 && low > 4)) {
    add_bit(*long_res, bitA, &buff_long_res);
    *long_res = buff_long_res;
  }
  low = 0;

  for (int i = 3; i < 7; ++i) {
    while (long_res->bits[i] != 0U && *scale != 0U) {
      low = (unsigned)long_res->bits[0];
      make_less_scale(long_res);
      (*scale)--;
    }
  }

  if ((((unsigned)long_res->bits[0] % 10) % 2 == 0 && low % 10 > 5) ||
      (((unsigned)long_res->bits[0] % 10) % 2 == 1 && low % 10 > 4)) {
    add_bit(*long_res, bitA, &buff_long_res);
    *long_res = buff_long_res;
  }
  for (int i = 3; i < 7; ++i) {
    if (long_res->bits[i] != 0U && *sign) {
      *error = 2;
    } else if (long_res->bits[i] != 0U && *sign == 0) {
      *error = 1;
    }
  }
  if (s21_big_decimal_zero(*long_res)) {
    set_LScale(long_res, 0);
    set_LSign(long_res, 0);
    *scale = 0;
    *sign = 0;
  }
}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  make_0(result);

  s21_big_decimal long_val1 = long_convert(value_1);
  s21_big_decimal long_val2 = long_convert(value_2);
  s21_big_decimal long_res = long_init();

  int error = 0;
  int scale1 = get_scale(value_1);
  int scale2 = get_scale(value_2);
  int scale = scale1;

  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  int sign = sign1;

  if ((scale1 - scale2) <= 0) {
    normalization(&long_val1, -1 * (scale1 - scale2));
    scale = scale2;
  } else {
    normalization(&long_val2, (scale1 - scale2));
  }

  if ((!sign1 && !sign2) || (sign1 && sign2)) {
    add_bit(long_val1, long_val2, &long_res);
  } else {
    if (less_mantis(long_val1, long_val2)) {
      sub_bit(long_val2, long_val1, &long_res);
      sign = sign2 == 1 ? 1 : 0;

    } else {
      sub_bit(long_val1, long_val2, &long_res);
      sign = sign1 == 1 ? 1 : 0;
    }
  }
  mantis_sc_check(&long_res, &scale, &sign, &error);
  if (!error) {
    for (int i = 0; i < 3; ++i) result->bits[i] |= long_res.bits[i];
    set_scale(result, scale);
    set_sign(result, sign);
  }

  return error;
}

void add_bit(s21_big_decimal value_1, s21_big_decimal value_2,
             s21_big_decimal *result) {
  *result = long_init();
  unsigned int boolean = 0;

  for (int i = 0;
       i < 32 * (int)(sizeof(s21_big_decimal) / sizeof(unsigned) - 1); ++i) {
    unsigned int res_bit =
        get_LBit(value_1, i) + get_LBit(value_2, i) + boolean;
    boolean = res_bit / 2;
    res_bit %= 2;
    set_LBit(result, i, res_bit);
  }
}

void sub_bit(s21_big_decimal value_1, s21_big_decimal value_2,
             s21_big_decimal *result) {
  unsigned boolean = 0;

  for (int i = 0;
       i < 32 * (int)(sizeof(s21_big_decimal) / sizeof(unsigned) - 1); ++i) {
    int res_bit = get_LBit(value_1, i) - get_LBit(value_2, i) - boolean;
    boolean = (res_bit < 0) ? 1U : 0U;
    res_bit = ((res_bit == -1) || (res_bit == 1)) ? 1U : 0U;
    set_LBit(result, i, (unsigned)res_bit);
  }
}

void normalization(s21_big_decimal *value_1, int norm_val) {
  for (int i = 0; i < norm_val; ++i) {
    *value_1 = shift(*value_1);
  }
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  make_0(result);

  s21_big_decimal long_val1 = long_convert(value_1);
  s21_big_decimal long_val2 = long_convert(value_2);
  s21_big_decimal long_res = long_init();

  int scale1 = get_scale(value_1);
  int scale2 = get_scale(value_2);
  int error = 0;

  int scale = scale1 + scale2;
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  int sign = 0;

  if ((!sign1 && sign2) || (sign1 && !sign2)) {
    sign = 1;
  }
  if (less_mantis(long_val1, long_val2)) {
    mul_bit(long_val2, long_val1, &long_res);
  } else {
    mul_bit(long_val1, long_val2, &long_res);
  }

  mantis_sc_check(&long_res, &scale, &sign, &error);
  if (!error) {
    for (int i = 0; i < 3; ++i) result->bits[i] |= long_res.bits[i];
  }
  if (!s21_decimal_is_zero(value_1) && !s21_decimal_is_zero(value_2)) {
    set_scale(result, scale);
    set_sign(result, sign);
  }

  return error;
}

void mul_bit(s21_big_decimal value_1, s21_big_decimal value_2,
             s21_big_decimal *result) {
  s21_big_decimal long_res = long_init();
  unsigned int boolean = 0;
  for (int i = 0; i < 32 * 7; ++i) {
    if (get_LBit(value_2, 32 * 7 - i - 1) || boolean) {
      boolean++;
      if (get_LBit(value_2, 32 * 7 - i - 1)) {
        add_bit(*result, value_1, &long_res);
        *result = long_res;
      }
      if (32 * 7 - i - 1 != 0) {
        *result = shift_L(*result, 1);
      }
    }
  }
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  make_0(result);

  s21_big_decimal long_val1 = long_convert(value_1);
  s21_big_decimal long_val2 = long_convert(value_2);
  s21_big_decimal long_res = long_init();

  int scale1 = get_scale(value_1);
  int scale2 = get_scale(value_2);
  int error = 0;

  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);

  if (!s21_decimal_is_zero(value_1)) {
    int sign = 0;
    if ((!sign1 && sign2) || (sign1 && !sign2)) {
      sign = 1;
    }
    while (less_mantis(long_val1, long_val2)) {
      long_val1 = shift(long_val1);
      ++scale1;
    }
    set_LScale(&long_val1, scale1);
    int scale = scale1 - scale2;
    while (scale1 - scale2 < 0) {
      long_val1 = shift(long_val1);
      ++scale1;
    }

    set_LScale(&long_res, scale);
    if (!s21_decimal_is_zero(value_1)) {
      div_bit(long_val1, long_val2, &long_res, &error);
      if (error == 5) error = 0;
      scale = get_LScale(long_res);
      mantis_sc_check(&long_res, &scale, &sign, &error);
    }

    if (!error) {
      for (int i = 0; i < 3; ++i) result->bits[i] |= long_res.bits[i];
      set_scale(result, scale);
      set_sign(result, sign);
    }
  }
  return error;
}

void make_less_scale(s21_big_decimal *long_res) {
  s21_big_decimal final = long_init();
  s21_big_decimal ten = long_init();
  ten.bits[0] = 10u;
  div_without_l(*long_res, ten, &final);
  *long_res = final;
}

void div_bit(s21_big_decimal value_1, s21_big_decimal value_2,
             s21_big_decimal *result, int *error) {
  unsigned boolean = 0;

  int scale = get_LScale(*result);

  s21_big_decimal tmp1 = value_1;
  s21_big_decimal tmp2 = value_2;

  s21_big_decimal left = long_init();
  s21_big_decimal res_change = long_init();
  s21_big_decimal tmp_res = long_init();
  s21_big_decimal final = long_init();

  s21_big_decimal bitA = long_init();

  bitA.bits[0] = 1u;
  tmp_res.bits[0] = 1u;

  if (s21_big_decimal_zero(tmp2)) {
    *error = 3;
  }
  while ((!boolean || s21_big_decimal_zero(left) == false) && !*error) {
    if (boolean != 2) {
      boolean = 1;
    }
    if (less_mantis(shift_L(tmp2, 1), tmp1) && boolean != 2) {
      while (less_mantis(shift_L(tmp2, 1), tmp1)) {
        tmp2 = shift_L(tmp2, 1);
        tmp_res = shift_L(tmp_res, 1);
      }
      sub_bit(tmp1, tmp2, &left);
      tmp1 = left;
      if (less_mantis(tmp_res, res_change)) {
        add_bit(res_change, tmp_res, &final);
      } else {
        add_bit(tmp_res, res_change, &final);
      }

      res_change = final;
    } else if ((equal_mantis(tmp2, tmp1) || less_mantis(tmp2, tmp1)) &&
               boolean != 2) {
      sub_bit(tmp1, tmp2, &left);
      tmp1 = left;
      if (less_mantis(bitA, res_change)) {
        add_bit(res_change, bitA, &final);
      } else {
        add_bit(bitA, res_change, &final);
      }
      res_change = final;
    } else if (less_mantis(tmp1, tmp2) || boolean == 2) {
      boolean = 2;
      div_help(&tmp1, &tmp2, &scale, &res_change, &final, error, &tmp_res,
               &left);
    }
    tmp2 = value_2;
    tmp_res = bitA;
  }
  *result = final;
  set_LScale(result, scale);
}

void div_help(s21_big_decimal *tmp1, s21_big_decimal *tmp2, int *scale,
              s21_big_decimal *res_change, s21_big_decimal *final, int *error,
              s21_big_decimal *tmp_res, s21_big_decimal *left) {
  while (less_mantis(*tmp1, *tmp2) && *scale < 28) {
    *tmp1 = shift(*tmp1);
    *res_change = shift(*res_change);
    (*scale)++;
  }
  if (less_mantis(shift_L(*tmp2, 1), *tmp1)) {
    while (less_mantis(shift_L(*tmp2, 1), *tmp1)) {
      *tmp2 = shift_L(*tmp2, 1);
      *tmp_res = shift_L(*tmp_res, 1);
    }
  }
  sub_bit(*tmp1, *tmp2, left);
  if (less_mantis(*tmp_res, *res_change)) {
    add_bit(*res_change, *tmp_res, final);
  } else {
    add_bit(*tmp_res, *res_change, final);
  }
  *res_change = *final;
  if (*scale == 28 && !s21_big_decimal_zero(*left)) {
    *error = 5;
  }
  *tmp1 = *left;
}

void div_without_l(s21_big_decimal value_1, s21_big_decimal value_2,
                   s21_big_decimal *result) {
  unsigned boolean = 0;

  s21_big_decimal tmp1 = value_1;
  s21_big_decimal tmp2 = value_2;

  s21_big_decimal left = long_init();
  s21_big_decimal res_change = long_init();
  s21_big_decimal tmp_res = long_init();
  s21_big_decimal final = long_init();

  s21_big_decimal bitA = long_init();

  bitA.bits[0] = 1u;
  tmp_res.bits[0] = 1u;

  while ((!boolean || s21_big_decimal_zero(left) == false)) {
    boolean = 1;
    if (less_mantis(shift_L(tmp2, 1), tmp1)) {
      while (less_mantis(shift_L(tmp2, 1), tmp1)) {
        tmp2 = shift_L(tmp2, 1);
        tmp_res = shift_L(tmp_res, 1);
      }
      sub_bit(tmp1, tmp2, &left);
      tmp1 = left;
      if (less_mantis(tmp_res, res_change)) {
        add_bit(res_change, tmp_res, &final);
      } else {
        add_bit(tmp_res, res_change, &final);
      }

      res_change = final;
    } else if ((equal_mantis(tmp2, tmp1) || less_mantis(tmp2, tmp1))) {
      sub_bit(tmp1, tmp2, &left);
      tmp1 = left;
      if (less_mantis(bitA, res_change)) {
        add_bit(res_change, bitA, &final);
      } else {
        add_bit(bitA, res_change, &final);
      }
      res_change = final;
    } else if (less_mantis(tmp1, tmp2)) {
      make_null_big_decimal(&left);
    }
    tmp2 = value_2;
    tmp_res = bitA;
  }
  *result = final;
}