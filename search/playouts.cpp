// The random-playout player Neel found online: 100 playouts of up to 15 random moves per legal move,
// a playout ends at the first random move that is illegal, highest total score wins.
// The snippet came without its step() function, so this uses the real 2048 rules for it.
//   ./playouts runs depth games seed
#include <bits/stdc++.h>
#include <atomic>
#include <thread>
using namespace std;
typedef array<int, 16> B;
static bool stepb(B &b, int m, int &gain) { // 0 up, 1 right, 2 down, 3 left
  bool ch = false; gain = 0;
  for (int l = 0; l < 4; l++) {
    int ix[4]; for (int k = 0; k < 4; k++) { int q = (m == 1 || m == 2) ? 3 - k : k; ix[k] = (m & 1) ? 4 * l + q : 4 * q + l; }
    int o[4] = {0}, n = 0; bool can = false;
    for (int k = 0; k < 4; k++) { int x = b[ix[k]]; if (!x) continue; if (can && o[n - 1] == x) { o[n - 1] *= 2; gain += 2 * x; can = false; } else { o[n++] = x; can = true; } }
    for (int k = 0; k < 4; k++) { if (b[ix[k]] != o[k]) ch = true; b[ix[k]] = o[k]; }
  }
  return ch;
}
static void spawnb(B &b, mt19937_64 &g) { int e[16], n = 0; for (int i = 0; i < 16; i++) if (!b[i]) e[n++] = i; int at = e[g() % n]; b[at] = g() % 10 ? 2 : 4; }
int main(int c, char **v) {
  int runs = atoi(v[1]), depth = atoi(v[2]), N = atoi(v[3]); long seed = atol(v[4]);
  bool sp = !getenv("NOSPAWN"); atomic<int> ix{0}, w{0}, w1{0}; vector<thread> th;
  for (int t = 0; t < 4; t++) th.emplace_back([&] { int i; while ((i = ix++) < N) {
    mt19937_64 g(seed * 1000003 + i); B b{}; spawnb(b, g); spawnb(b, g); int top = 0;
    while (true) {
      int bd = -1; long bs = -1;
      for (int m = 0; m < 4; m++) { B a = b; int s; if (!stepb(a, m, s)) continue; if (sp) spawnb(a, g); long tot = 0;
        for (int r = 0; r < runs; r++) { B x = a; long y = s; for (int d = 0; d < depth; d++) { int q; if (!stepb(x, g() % 4, q)) break; if (sp) spawnb(x, g); y += q; } tot += y; }
        if (tot > bs) { bs = tot; bd = m; } }
      if (bd < 0) break; int s; stepb(b, bd, s); spawnb(b, g); top = *max_element(b.begin(), b.end()); if (top >= 2048) break; }
    w += top >= 2048; w1 += top >= 1024; } });
  for (auto &x : th) x.join();
  printf("runs %d depth %d new tiles %d games %d  1024 %.1f%%  2048 %.1f%%\n", runs, depth, sp, N, 100. * w1 / N, 100. * w / N);
}
