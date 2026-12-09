/**
 * Author: Works on My Machine - IIT Delhi
 * License: CC0
 * Description: Gray code of n (consecutive codes differ in one bit) and its inverse.
 * Time: O(\log n)
 */
#pragma once

int gray_code(int n) {
    return n ^ (n >> 1);
}

int inverse_gray_code(int g) {
  int n = 0;
  for(; g; g >>= 1) n ^= g;
  return n;
}
