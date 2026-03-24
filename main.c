#include <stdio.h>

#include "s21_decimal.h"

int main() {
  s21_decimal tmp;
  s21_decimal num3 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                       0x00000000}};  // 79228162514264337593543950335
  s21_decimal res3 = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF,
                       0x00000000}};  // 79228162514264337593543950335
  int ret = s21_floor(num3, &tmp);
  char buf1[512] = {0};
  char buf2[512] = {0};
  float tmp_fl = 0;
  s21_from_decimal_to_float(tmp, &tmp_fl);
  printf("TMP_FL:\t%f\n", tmp_fl);
  float res_fl = 0;
  s21_from_decimal_to_float(res3, &res_fl);
  printf("RES_FL:\t%f\n", res_fl);
  sprintf(buf1, "%.6E", tmp_fl);
  sprintf(buf2, "%.6E", res_fl);

  printf("BUF1:\t%s\n", buf1);
  printf("BUF2:\t%s\n", buf2);
  printf("RET:\t%d\n", ret);
  return 0;
}