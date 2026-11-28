// oc: enumerate regular G-orbits of w-subsets with internal distance >= d (DFS with pruning),
// build compatibility graph, max clique local search. Output best code.
// usage: oc n d w groupfile L outprefix [-t secs] [-K maxorbits] [-r seed] [-p0 point]
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64;
static int n, w, d, lam, G, p0 = 0;
static int **perm, **pinv;
static u64 (*tab)[8][256];
static u64 rs = 0x1234567;
static inline u64 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }
static inline u64 img(int g, u64 x) { u64 y = 0; for (int k = 0; k < 8 && x; k++, x >>= 8) y |= tab[g][k][x & 255]; return y; }
static int *cnt; // per g
static int S[64], inS[64];
static u64 *reps; static long nreps = 0, cap = 0, maxK = 200000;
static long leaves = 0;
static int nfix = 0; static u64 *fix; static int **fx; static int *nfx; static int *fcnt; static int splitk = 0, splitm = 1;
static int NW = 0; static u64 *cx; static u64 *lev; // lev[(depth*(lam+1)+j)*NW + i]
#define LEV(dp,j) (lev + ((size_t)(dp) * (lam + 1) + (j)) * NW)
static int levadd(int dp, int x) { // from level dp to dp+1 adding point x; return 0 if conflict
  u64 *c = cx + (size_t)x * NW; u64 *top = LEV(dp, lam);
  for (int i = 0; i < NW; i++) if (top[i] & c[i]) return 0;
  for (int j = 0; j <= lam; j++) { u64 *a = LEV(dp, j), *b = j ? LEV(dp, j - 1) : 0, *o = LEV(dp + 1, j);
    for (int i = 0; i < NW; i++) o[i] = (a[i] & ~c[i]) | (b ? (b[i] & c[i]) : 0); }
  return 1;
}
static void leaf(void) {
  u64 m = 0; for (int i = 0; i < w; i++) m |= 1ULL << S[i];
  leaves++;
  for (int g = 1; g < G; g++) {
    if (p0 >= 0 && !((m >> pinv[g][p0]) & 1)) continue; // g(S) contains p0 iff ginv(p0) in S
    u64 y = img(g, m); if (y < m) return;
  }
  for (int g = 0; g < G && nfix; g++) { u64 y = g ? img(g, m) : m; for (int j = 0; j < nfix; j++) if (__builtin_popcountll(y & fix[j]) > lam) return; }
  if (nreps == cap) { cap = cap ? cap * 2 : 1024; reps = realloc(reps, sizeof(u64) * cap); }
  reps[nreps++] = m;
}
static void dfs(int k, int start) {
  if (k == w) { leaf(); return; }
  if (nreps >= maxK) return;
  for (int x = start; x <= n - (w - k); x++) {
    if (x == p0) continue;
    if (k == (p0 >= 0 ? 1 : 0) && (x % splitm) != splitk) continue;
    // fixed words
    if (nfix && !levadd(k, x)) continue;
    // add x
    int ok = 1;
    int g;
    for (g = 1; g < G; g++) {
      int a = perm[g][x], b = pinv[g][x];
      int inc = inS[a] + inS[b] + (a == x);
      cnt[g] += inc;
      if (cnt[g] > lam) { ok = 0; g++; break; }
    }
    if (ok) {
      inS[x] = 1; S[k] = x;
      dfs(k + 1, x + 1);
      inS[x] = 0;
    }
    for (int h = 1; h < g; h++) { int a = perm[h][x], b = pinv[h][x]; cnt[h] -= inS[a] + inS[b] + (a == x); }
  }
}
int main(int argc, char **argv) {
  if (argc < 7) { fprintf(stderr, "usage\n"); return 1; }
  n = atoi(argv[1]); d = atoi(argv[2]); w = atoi(argv[3]); lam = w - d / 2;
  char *gf = argv[4]; int L = atoi(argv[5]); char *pref = argv[6]; double tl = 60;
  for (int i = 7; i < argc; i++) {
    if (!strcmp(argv[i], "-t")) tl = atof(argv[++i]);
    else if (!strcmp(argv[i], "-K")) maxK = atol(argv[++i]);
    else if (!strcmp(argv[i], "-r")) rs ^= (u64)atoll(argv[++i]) * 0x9E3779B97F4A7C15ULL;
    else if (!strcmp(argv[i], "-p0")) p0 = atoi(argv[++i]);
    else if (!strcmp(argv[i], "-split")) { splitk = atoi(argv[++i]); splitm = atoi(argv[++i]); }
    else if (!strcmp(argv[i], "-fix")) {
      FILE *ff = fopen(argv[++i], "r"); char line[4096]; fix = malloc(sizeof(u64) * 200000);
      while (fgets(line, sizeof line, ff)) { if (line[0] == '#' || line[0] == '\n') continue; u64 x = 0; char *p = line; int v, c; while (sscanf(p, "%d%n", &v, &c) == 1) { x |= 1ULL << v; p += c; } if (x) fix[nfix++] = x; }
      fclose(ff);
    }
  }
  for (int i = 0; i < 20; i++) rnd();
  FILE *f = fopen(gf, "r"); int c2 = 1024; perm = malloc(sizeof(int *) * c2); G = 0;
  while (1) { int *p = malloc(sizeof(int) * n), ok = 1; for (int x = 0; x < n; x++) if (fscanf(f, "%d", &p[x]) != 1) { ok = 0; break; }
    if (!ok) { free(p); break; } if (G == c2) { c2 *= 2; perm = realloc(perm, sizeof(int *) * c2); } perm[G++] = p; }
  fclose(f);
  if (getenv("OC_SHUFFLE")) {
    int sg[64], si[64]; for (int x = 0; x < n; x++) sg[x] = x;
    for (int x = n - 1; x > 0; x--) { int y = rnd() % (x + 1); int t = sg[x]; sg[x] = sg[y]; sg[y] = t; }
    for (int x = 0; x < n; x++) si[sg[x]] = x;
    int *tmp = malloc(sizeof(int) * n);
    for (int g = 0; g < G; g++) { for (int x = 0; x < n; x++) tmp[x] = sg[perm[g][si[x]]]; memcpy(perm[g], tmp, sizeof(int) * n); }
  }
  pinv = malloc(sizeof(int *) * G); tab = malloc(sizeof(*tab) * G);
  for (int g = 0; g < G; g++) { pinv[g] = malloc(sizeof(int) * n); for (int x = 0; x < n; x++) pinv[g][perm[g][x]] = x;
    for (int k = 0; k < 8; k++) for (int v = 0; v < 256; v++) { u64 y = 0; for (int b = 0; b < 8; b++) if (v >> b & 1) { int x = k * 8 + b; if (x < n) y |= 1ULL << perm[g][x]; } tab[g][k][v] = y; } }
  // choose p0 in the largest point orbit if not given: point with largest orbit
  cnt = calloc(G, sizeof(int));
  fcnt = calloc(nfix + 1, sizeof(int)); nfx = calloc(n, sizeof(int)); fx = malloc(sizeof(int *) * n);
  for (int x = 0; x < n; x++) { fx[x] = malloc(sizeof(int) * (nfix + 1)); for (int j = 0; j < nfix; j++) if (fix[j] >> x & 1) fx[x][nfx[x]++] = j; }
  NW = (nfix + 63) / 64; if (NW == 0) NW = 1;
  cx = calloc((size_t)n * NW, sizeof(u64)); lev = calloc((size_t)66 * (lam + 1) * NW, sizeof(u64));
  for (int x = 0; x < n; x++) for (int j = 0; j < nfix; j++) if (fix[j] >> x & 1) cx[(size_t)x * NW + j / 64] |= 1ULL << (j % 64);
  for (int j = 0; j < nfix; j++) LEV(0, 0)[j / 64] |= 1ULL << (j % 64);
  if (p0 >= 0 && nfix) { levadd(0, p0); }
  double t0 = now();
  if (p0 >= 0) {
  inS[p0] = 1; S[0] = p0;
  for (int g = 1; g < G; g++) cnt[g] = (perm[g][p0] == p0);
  dfs(1, 0);
  } else dfs(0, 0);
  fprintf(stderr, "G=%d good orbits K=%ld leaves=%ld t=%.1f\n", G, nreps, leaves, now() - t0);
  long K = nreps;
  t0 = now(); // time limit applies to graph+clique phase
  if (K == 0) { printf("RESULT clique=0 words=0 fixed=%d total=%d L=%d\n", nfix, nfix, L); return 0; }
  // images
  u64 *I = malloc(sizeof(u64) * K * G);
  for (long a = 0; a < K; a++) for (int g = 0; g < G; g++) I[a * G + g] = img(g, reps[a]);
  long WD = (K + 63) / 64;
  u64 *adj = calloc((size_t)K * WD, sizeof(u64));
  long edges = 0;
  for (long a = 0; a < K; a++) {
    u64 ra = reps[a];
    for (long b = a + 1; b < K; b++) {
      u64 *Ib = I + b * G; int ok = 1;
      for (int g = 0; g < G; g++) if (__builtin_popcountll(ra & Ib[g]) > lam) { ok = 0; break; }
      if (ok) { adj[a * WD + b / 64] |= 1ULL << (b % 64); adj[b * WD + a / 64] |= 1ULL << (a % 64); edges++; }
    }
    if (now() - t0 > tl * 0.6) { fprintf(stderr, "graph build timeout at a=%ld\n", a); K = a; break; }
  }
  fprintf(stderr, "edges=%ld density=%.4f t=%.1f\n", edges, K > 1 ? 2.0 * edges / ((double)K * (K - 1)) : 0, now() - t0);
  // clique local search
  int *C = malloc(sizeof(int) * K), csz = 0, *best = malloc(sizeof(int) * K), bsz = 0;
  int *inC = calloc(K, sizeof(int)); int *tabu = calloc(K, sizeof(int));
  int *missc = calloc(K, sizeof(int)); // number of clique members not adjacent
  long it = 0; int rsts = 0, lastimp = 0; int patience = getenv("OC_PAT") ? atoi(getenv("OC_PAT")) : (K < 2000 ? 200 : 40);
  while (now() - t0 < tl && rsts - lastimp < patience) {
    rsts++;
    // restart
    csz = 0; memset(inC, 0, sizeof(int) * K); memset(missc, 0, sizeof(int) * K);
    long v0 = rnd() % K; long steps = 0;
    #define ADD(v) do { C[csz++] = v; inC[v] = 1; for (long u = 0; u < K; u++) if (u != (v) && !((adj[(long)(v) * WD + u / 64] >> (u % 64)) & 1)) missc[u]++; } while (0)
    ADD(v0);
    if (csz > bsz) { bsz = csz; memcpy(best, C, sizeof(int) * csz); lastimp = rsts; }
    while (steps < 20000 && now() - t0 < tl) {
      steps++; it++;
      // candidates with missc==0 not in C
      long cand = -1, nc = 0;
      for (long u = 0; u < K; u++) if (!inC[u] && missc[u] == 0 && tabu[u] <= it) { nc++; if (rnd() % nc == 0) cand = u; }
      if (cand >= 0) { ADD(cand); if (csz > bsz) { bsz = csz; lastimp = rsts; memcpy(best, C, sizeof(int) * csz); fprintf(stderr, "clique %d words %d t=%.1f\n", bsz, bsz * G, now() - t0); } continue; }
      // swap: vertex with missc==1
      long sw = -1; nc = 0;
      for (long u = 0; u < K; u++) if (!inC[u] && missc[u] == 1 && tabu[u] <= it) { nc++; if (rnd() % nc == 0) sw = u; }
      if (sw < 0) break;
      // find the clique member not adjacent to sw, remove it
      int pos = -1; for (int i = 0; i < csz; i++) { long v = C[i]; if (!((adj[sw * WD + v / 64] >> (v % 64)) & 1)) { pos = i; break; } }
      long v = C[pos]; C[pos] = C[--csz]; inC[v] = 0; tabu[v] = it + 7 + rnd() % 10;
      for (long u = 0; u < K; u++) if (u != v && !((adj[v * WD + u / 64] >> (u % 64)) & 1)) missc[u]--;
      ADD(sw);
    }
  }
  printf("RESULT G=%d K=%ld clique=%d words=%d fixed=%d total=%d L=%d\n", G, K, bsz, bsz * G, nfix, nfix + bsz * G, L);
  if (bsz * G > 0) {
    char fn[512]; sprintf(fn, "%s_%d_%d_%d_%d.txt", pref, n, d, w, nfix + bsz * G);
    FILE *o = fopen(fn, "w"); fprintf(o, "# A(%d,%d,%d) >= %d oc G=%d orbits=%d\n", n, d, w, bsz * G, G, bsz);
    for (int j = 0; j < nfix; j++) { u64 m = fix[j]; int first = 1; for (int x = 0; x < n; x++) if (m >> x & 1) { fprintf(o, first ? "%d" : " %d", x); first = 0; } fprintf(o, "\n"); }
    for (int i = 0; i < bsz; i++) for (int g = 0; g < G; g++) { u64 m = I[(long)best[i] * G + g]; int first = 1; for (int x = 0; x < n; x++) if (m >> x & 1) { fprintf(o, first ? "%d" : " %d", x); first = 0; } fprintf(o, "\n"); }
    fclose(o);
  }
  return 0;
}
