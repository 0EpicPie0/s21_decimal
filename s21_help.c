#include "s21_decimal.h"

s21_big_decimal long_convert(s21_decimal val1) {
  s21_big_decimal big = {
      {val1.bits[0], val1.bits[1], val1.bits[2], 0, 0, 0, 0, val1.bits[3]}};
  return big;
}

//------------------------------------------- Гетты
int get_sign(s21_decimal val) {
  int res = (int)(((unsigned)val.bits[3] >> 31) & 1u);
  return res;
}

int get_scale(s21_decimal val) {
  set_sign(&val, 0);
  (val.bits[3]) >>= 16;
  int scale = val.bits[3] & 0b1000000000011111;
  return scale;
}

int get_LSign(s21_big_decimal val) {
  int res = !!(val.bits[3] & (1u));
  return res;
}

int get_bit(s21_decimal val, int bit) {
  return (val.bits[bit / 32] & (1u << (bit - 32 * (bit / 32)))) > 0;
}

int get_LScale(s21_big_decimal val) {
  int scale = (val.bits[7] & 2147483647) >> 16;
  return scale;
}

int get_LBit(s21_big_decimal val, int bit) {
  return (val.bits[bit / 32] & (1u << (bit - 32 * (bit / 32)))) > 0;
}

void s21_decimal_get_inf(s21_decimal *dst) {
  dst->bits[0] = 0xFFFFFFFF;
  dst->bits[1] = 0xFFFFFFFF;
  dst->bits[2] = 0xFFFFFFFF;
  dst->bits[3] = 0xFFFFFFFF;
}

void s21_decimal_get_zero(s21_decimal *dst) {
  dst->bits[0] = 0;
  dst->bits[1] = 0;
  dst->bits[2] = 0;
  dst->bits[3] = 0;
}

//------------------------------------------- Сетты
void set_sign(s21_decimal *val, int sign) {
  if (sign) {
    val->bits[3] = 2147483648U | val->bits[3];
  } else {
    val->bits[3] = val->bits[3] & ~(2147483648U);
  }
}

void set_scale(s21_decimal *val, int scale) {
  int sign = get_sign(*val);
  if (scale >= 0 && scale <= 28) {
    val->bits[3] = 0;
    scale <<= 16;
    val->bits[3] |= scale;
  }
  if (sign) set_sign(val, 1);
}

void set_bit(s21_decimal *decimal, int bit, int val) {
  if (get_bit(*decimal, bit) && val == 0) {
    decimal->bits[bit / 32] &= ~(1u << 31 | 1 << (bit - 32 * (bit / 32)));
  } else if (!get_bit(*decimal, bit) && val == 1) {
    decimal->bits[bit / 32] |= 1 << (bit - 32 * (bit / 32));
  }
}

void set_LSign(s21_big_decimal *val, int sign) {
  if (sign) {
    val->bits[3] = 1 | val->bits[3];
  } else {
    val->bits[3] = val->bits[3] >> 1 << 1;
  }
}

void set_LScale(s21_big_decimal *val, int scale) {
  int sign = get_LSign(*val);
  if (scale >= 0 && scale <= 28) {
    val->bits[7] = 0;
    scale <<= 16;
    val->bits[7] |= scale;
  }
  if (sign) set_LSign(val, 1);
}

void set_LBit(s21_big_decimal *big_decimal, int bit, int val) {
  if (get_LBit(*big_decimal, bit) && val == 0) {
    big_decimal->bits[bit / 32] &= ~(1u << 31 | 1 << (bit - 32 * (bit / 32)));
  } else if (!get_LBit(*big_decimal, bit) && val == 1) {
    big_decimal->bits[bit / 32] |= 1 << (bit - 32 * (bit / 32));
  }
}

//------------------------------------------- Шифты
s21_big_decimal shift(s21_big_decimal val1) {
  add_bit(shift_L(val1, 3), shift_L(val1, 1), &val1);
  return val1;
}

s21_big_decimal shift_L(s21_big_decimal val, int val_shift) {
  unsigned boolean = 0;
  for (int i = 0; i < 7; ++i) {
    unsigned tmp = val.bits[i];

    val.bits[i] <<= val_shift;
    val.bits[i] |= boolean;
    boolean = (tmp >> (32 - val_shift));
  }
  return val;
}

//------------------------------------------- Иниты
s21_big_decimal long_init() {
  s21_big_decimal dec = {{0, 0, 0, 0, 0, 0, 0, 0}};
  return dec;
}

s21_decimal small_init() {
  s21_decimal dec = {{0, 0, 0, 0}};
  return dec;
}

void s21_decimal_init(s21_decimal *dst) {
  dst->bits[0] = 0;
  dst->bits[1] = 0;
  dst->bits[2] = 0;
  dst->bits[3] = 0;
}

//-------------------------------------------
void make_0(s21_decimal *dec) {
  for (int i = 0; i < 4; ++i) {
    dec->bits[i] = 0u;
  }
}

void make_null_big_decimal(s21_big_decimal *dec) {
  for (int i = 0; i < 8; ++i) {
    dec->bits[i] = 0;
  }
}

//------------------------------------------- проверки
bool s21_decimal_is_zero(s21_decimal dst) {
  bool status = false;
  if (dst.bits[0] == 0 && dst.bits[1] == 0 && dst.bits[2] == 0) {
    status = true;
  }
  return status;
}

bool s21_big_decimal_zero(s21_big_decimal dst) {
  bool status = false;
  if (dst.bits[0] == 0 && dst.bits[1] == 0 && dst.bits[2] == 0 &&
      dst.bits[3] == 0 && dst.bits[4] == 0 && dst.bits[5] == 0 &&
      dst.bits[6] == 0) {
    status = true;
  }
  return status;
}

int equal_mantis(s21_big_decimal decimal1, s21_big_decimal decimal2) {
  int res = 1;
  for (int i = 0; i < 7; ++i) {
    if (decimal1.bits[i] == decimal2.bits[i]) {
      continue;
    } else {
      res = 0;
    }
  }
  return res;
}

int less_mantis(s21_big_decimal decimal1, s21_big_decimal decimal2) {
  int res = 0;
  for (int i = 0; i < 7; ++i) {
    if (decimal1.bits[i] == decimal2.bits[i]) {
      continue;
    } else {
      res = (unsigned)decimal1.bits[i] < (unsigned)decimal2.bits[i] ? 1 : 0;
    }
  }
  return res;
}