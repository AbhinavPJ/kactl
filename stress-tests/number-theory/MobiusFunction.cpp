#include "../utilities/template.h"

#include "../../content/number-theory/MobiusFunction.h"

int bruteMobius(int n) {
  int sign = 1;
  for (int p = 2; p <= n / p; ++p) {
    if (n % p != 0)
      continue;
    n /= p;
    if (n % p == 0)
      return 0;
    sign = -sign;
  }
  return n > 1 ? -sign : sign;
}

int main() {
  const int limit = 100000;
  vector<int> mu = mobiusSieve(limit);
  assert(static_cast<int>(mu.size()) == limit + 1);
  assert(mu[0] == 0 && mu[1] == 1);
  for (int i = 1; i <= limit; ++i)
    assert(mu[i] == bruteMobius(i));
  cout << "Tests passed!" << endl;
}
