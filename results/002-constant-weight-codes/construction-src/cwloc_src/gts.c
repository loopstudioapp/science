// gts: group-orbit tabu search for binary constant weight codes A(n,d,w)
// blocks: G-orbits (rep under group G, regular orbit) or free words.
// penalty = sum over unordered word pairs of max(0, |a&b| - lam), lam = w - d/2 (scaled x2)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
typedef uint64_t u64;
static int n, w, d, lam, G = 1, B = 0, maxB, shortok = 0;
static int **perm;            // perm[g][x]
static int *typ;              // 0 = G-orbit, 1 = free
static u64 *rep;              // rep[b]
static u64 **img;             // img[b][g] (G type), img[b][0]=rep for free
static long *tot;             // contribution x2
static long P2;
static int *tin, *tout;       // tabu arrays [b*n+x]
static u64 rs;
static inline u64 rnd(void) { rs ^= rs << 13; rs ^= rs >> 7; rs ^= rs << 17; return rs; }
static inline int pen(u64 a, u64 b) { int k = __builtin_popcountll(a & b) - lam; return k > 0 ? k : 0; }
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + 1e-9 * t.tv_nsec; }
static u64 apply(int g, u64 x) { u64 y = 0; while (x) { int i = __builtin_ctzll(x); x &= x - 1; y |= 1ULL << perm[g][i]; } return y; }
// pair penalty x2 between block b (with images I, rep r, type t) and block c
static long pairp(int t, u64 r, u64 *I, int c) {
  long s = 0;
  if (t == 0) {
    u64 rc = rep[c];
    for (int g = 0; g < G; g++) s += pen(I[g], rc);
    return 2L * s * (typ[c] == 0 ? G : 1);
  } else if (typ[c] == 0) {
    u64 *J = img[c];
    for (int g = 0; g < G; g++) s += pen(J[g], r);
    return 2L * s;
  } else return 2L * pen(r, rep[c]);
}
static long internal(int t, u64 r, u64 *I) {
  if (t) return 0;
  long s = 0;
  for (int g = 1; g < G; g++) if (!shortok || I[g] != r) s += pen(I[g], r);
  return (long)G * s;
}
static long fulltot(int b, int t, u64 r, u64 *I) {
  long s = internal(t, r, I);
  for (int c = 0; c < B; c++) if (c != b) s += pairp(t, r, I, c);
  return s;
}
static u64 randword(void) {
  u64 x = 0; int k = 0;
  while (k < w) { int i = rnd() % n; if (!(x >> i & 1)) { x |= 1ULL << i; k++; } }
  return x;
}
static void setblock(int b, int t, u64 r) {
  typ[b] = t; rep[b] = r;
  if (t == 0) for (int g = 0; g < G; g++) img[b][g] = apply(g, r);
  else img[b][0] = r;
}
static void recompute(void) {
  P2 = 0;
  for (int b = 0; b < B; b++) { tot[b] = fulltot(b, typ[b], rep[b], img[b]); }
  for (int b = 0; b < B; b++) P2 += internal(typ[b], rep[b], img[b]);
  for (int b = 0; b < B; b++) for (int c = b + 1; c < B; c++) P2 += pairp(typ[b], rep[b], img[b], c);
}
static int cmpu(const void *a, const void *b) { u64 x = *(u64 *)a, y = *(u64 *)b; return x < y ? -1 : x > y; }
static int nwords(void) { int s = 0; for (int b = 0; b < B; b++) { if (typ[b]) { s++; continue; } if (!shortok) { s += G; continue; }
  u64 *t = malloc(sizeof(u64) * G); memcpy(t, img[b], sizeof(u64) * G); qsort(t, G, sizeof(u64), cmpu); int k = 1; for (int g = 1; g < G; g++) if (t[g] != t[g - 1]) k++; s += k; free(t); } return s; }
static int check_and_write(const char *pref) {
  int M = nwords();
  u64 *W = malloc(sizeof(u64) * M); int k = 0;
  for (int b = 0; b < B; b++) { if (typ[b]) W[k++] = rep[b]; else { int k0 = k; for (int g = 0; g < G; g++) { int dup = 0; for (int t = k0; t < k; t++) if (W[t] == img[b][g]) { dup = 1; break; } if (!dup) W[k++] = img[b][g]; } } }
  M = k;
  for (int i = 0; i < M; i++) {
    if (__builtin_popcountll(W[i]) != w) { fprintf(stderr, "weight error\n"); free(W); return 0; }
    for (int j = i + 1; j < M; j++) if (__builtin_popcountll(W[i] & W[j]) > lam) { fprintf(stderr, "dist error %d %d\n", i, j); free(W); return 0; }
  }
  char fn[512]; sprintf(fn, "%s_%d_%d_%d_%d.txt", pref, n, d, w, M);
  FILE *f = fopen(fn, "w");
  fprintf(f, "# A(%d,%d,%d) >= %d  gts G=%d blocks=%d\n", n, d, w, M, G, B);
  for (int i = 0; i < M; i++) { int first = 1; for (int x = 0; x < n; x++) if (W[i] >> x & 1) { fprintf(f, first ? "%d" : " %d", x); first = 0; } fprintf(f, "\n"); }
  fclose(f); free(W);
  printf("FOUND %d words -> %s\n", M, fn); fflush(stdout);
  return 1;
}
static void addblock(int t) {
  int b = B++;
  setblock(b, t, randword());
  for (int x = 0; x < n; x++) tin[b * n + x] = tout[b * n + x] = 0;
}
int main(int argc, char **argv) {
  if (argc < 2) { fprintf(stderr, "usage: gts n d w -g groupfile -B nG -F nF -s seedfile -t secs -r seed -o pref -inc g|f -R restartIters -rm k\n"); return 1; }
  n = atoi(argv[1]); d = atoi(argv[2]); w = atoi(argv[3]); lam = w - d / 2;
  char *gf = 0, *sf = 0, *pref = "out"; int nG = 0, nF = 0, inc = 0, rm = 0; double tl = 60; long restart = 2000000; rs = 88172645463325252ULL;
  for (int i = 4; i < argc; i++) {
    if (!strcmp(argv[i], "-g")) gf = argv[++i];
    else if (!strcmp(argv[i], "-B")) nG = atoi(argv[++i]);
    else if (!strcmp(argv[i], "-F")) nF = atoi(argv[++i]);
    else if (!strcmp(argv[i], "-s")) sf = argv[++i];
    else if (!strcmp(argv[i], "-t")) tl = atof(argv[++i]);
    else if (!strcmp(argv[i], "-r")) rs ^= (u64)atoll(argv[++i]) * 0x9E3779B97F4A7C15ULL;
    else if (!strcmp(argv[i], "-o")) pref = argv[++i];
    else if (!strcmp(argv[i], "-inc")) { i++; inc = argv[i][0] == 'g' ? 1 : 2; }
    else if (!strcmp(argv[i], "-R")) restart = atol(argv[++i]);
    else if (!strcmp(argv[i], "-rm")) rm = atoi(argv[++i]);
    else if (!strcmp(argv[i], "-short")) shortok = 1;
  }
  for (int i = 0; i < 20; i++) rnd();
  // group
  if (gf) {
    FILE *f = fopen(gf, "r"); if (!f) { perror(gf); return 1; }
    int cap = 1024; perm = malloc(sizeof(int *) * cap); G = 0;
    while (1) {
      int *p = malloc(sizeof(int) * n); int ok = 1;
      for (int x = 0; x < n; x++) if (fscanf(f, "%d", &p[x]) != 1) { ok = 0; break; }
      if (!ok) { free(p); break; }
      if (G == cap) { cap *= 2; perm = realloc(perm, sizeof(int *) * cap); }
      perm[G++] = p;
    }
    fclose(f);
    for (int x = 0; x < n; x++) if (perm[0][x] != x) { fprintf(stderr, "first perm must be identity\n"); return 1; }
  } else { perm = malloc(sizeof(int *)); perm[0] = malloc(sizeof(int) * n); for (int x = 0; x < n; x++) perm[0][x] = x; G = 1; }
  // seed
  u64 *seed = 0; int ns = 0;
  if (sf) {
    FILE *f = fopen(sf, "r"); char line[4096]; seed = malloc(sizeof(u64) * 100000);
    while (fgets(line, sizeof line, f)) {
      if (line[0] == '#' || line[0] == '\n') continue;
      u64 x = 0; char *p = line; int v, c;
      while (sscanf(p, "%d%n", &v, &c) == 1) { x |= 1ULL << v; p += c; }
      if (x) seed[ns++] = x;
    }
    fclose(f);
  }
  maxB = nG + nF + ns + 4096;
  typ = malloc(sizeof(int) * maxB); rep = malloc(sizeof(u64) * maxB); tot = malloc(sizeof(long) * maxB);
  img = malloc(sizeof(u64 *) * maxB); for (int b = 0; b < maxB; b++) img[b] = malloc(sizeof(u64) * G);
  tin = calloc((size_t)maxB * n, sizeof(int)); tout = calloc((size_t)maxB * n, sizeof(int));
  double t0 = now();
  int *ids = malloc(sizeof(int) * maxB);
  u64 *newimg = malloc(sizeof(u64) * G), *bestimgtmp = malloc(sizeof(u64) * G);
  long *oldp = malloc(sizeof(long) * maxB);
  int bestM = 0;
  long restarts = 0;
restart_label:
  B = 0;
  for (int i = 0; i < ns; i++) { setblock(B, 1, seed[i]); B++; }
  // remove rm random seed words
  for (int k = 0; k < rm && B > 0; k++) { int b = rnd() % B; B--; typ[b] = typ[B]; rep[b] = rep[B]; img[b][0] = rep[b]; }
  for (int i = 0; i < nG; i++) { setblock(B, 0, randword()); B++; }
  for (int i = 0; i < nF; i++) { setblock(B, 1, randword()); B++; }
  memset(tin, 0, sizeof(int) * maxB * n); memset(tout, 0, sizeof(int) * maxB * n);
  recompute();
  long it = 0, bestP = P2, lastimp = 0;
  printf("start: G=%d B=%d words=%d P2=%ld\n", G, B, nwords(), P2); fflush(stdout);
  while (1) {
    it++;
    if ((it & 255) == 0 && now() - t0 > tl) break;
    if (P2 == 0) {
      int M = nwords();
      if (M > bestM) { check_and_write(pref); bestM = M; }
      if (!inc) break;
      addblock(inc == 1 ? 0 : 1);
      recompute(); bestP = P2; lastimp = it;
      printf("inc: B=%d words=%d P2=%ld t=%.1f\n", B, nwords(), P2, now() - t0); fflush(stdout);
      continue;
    }
    if (it - lastimp > restart) {
      restarts++;
      printf("restart %ld (bestP=%ld) t=%.1f\n", restarts, bestP, now() - t0); fflush(stdout);
      goto restart_label;
    }
    // choose conflicting block
    int nc = 0; for (int b = 0; b < B; b++) if (tot[b] > 0) ids[nc++] = b;
    int b = ids[rnd() % nc];
    int t = typ[b]; u64 r = rep[b];
    long base = tot[b];
    long bestd = 1L << 60; int bi = -1, bj = -1, cnt = 0;
    int randmove = (rnd() % 100) < 3;
    if (randmove) {
      u64 in = r, out = ~r & ((n == 64) ? ~0ULL : ((1ULL << n) - 1));
      int k1 = rnd() % w, k2 = rnd() % (n - w);
      while (k1--) in &= in - 1; while (k2--) out &= out - 1;
      bi = __builtin_ctzll(in); bj = __builtin_ctzll(out);
    } else {
      for (u64 in = r; in; in &= in - 1) {
        int i = __builtin_ctzll(in);
        u64 mask = (n == 64) ? ~0ULL : ((1ULL << n) - 1);
        for (u64 out = ~r & mask; out; out &= out - 1) {
          int j = __builtin_ctzll(out);
          u64 r2 = r ^ (1ULL << i) ^ (1ULL << j);
          u64 *I;
          if (t == 0) { for (int g = 0; g < G; g++) newimg[g] = img[b][g] ^ (1ULL << perm[g][i]) ^ (1ULL << perm[g][j]); I = newimg; }
          else { newimg[0] = r2; I = newimg; }
          long nt = fulltot(b, t, r2, I);
          long dl = nt - base;
          int tabu = tout[b * n + i] > it || tin[b * n + j] > it;
          if (tabu && !(P2 + dl < bestP)) continue;
          if (dl < bestd) { bestd = dl; bi = i; bj = j; cnt = 1; }
          else if (dl == bestd && (rnd() % (++cnt)) == 0) { bi = i; bj = j; }
        }
      }
      if (bi < 0) continue;
    }
    // apply move
    u64 r2 = r ^ (1ULL << bi) ^ (1ULL << bj);
    for (int c = 0; c < B; c++) if (c != b) oldp[c] = pairp(t, r, img[b], c);
    long oldint = internal(t, r, img[b]);
    if (t == 0) for (int g = 0; g < G; g++) img[b][g] ^= (1ULL << perm[g][bi]) ^ (1ULL << perm[g][bj]);
    else img[b][0] = r2;
    rep[b] = r2;
    long nt = internal(t, r2, img[b]);
    long dP = nt - oldint;
    for (int c = 0; c < B; c++) if (c != b) { long np = pairp(t, r2, img[b], c); nt += np; long dd = np - oldp[c]; tot[c] += dd; dP += dd; }
    tot[b] = nt; P2 += dP;
    tin[b * n + bi] = it + 5 + rnd() % 10; tout[b * n + bj] = it + 3 + rnd() % 6;
    if (P2 < bestP) { bestP = P2; lastimp = it; }
    if ((it % 20000) == 0) { long sv = P2; recompute(); if (sv != P2) printf("MISMATCH %ld %ld\n", sv, P2); printf("it=%ld P2=%ld bestP=%ld t=%.1f\n", it, P2, bestP, now() - t0); fflush(stdout); }
  }
  printf("end: best words=%d, last P2=%ld its=%ld t=%.1f\n", bestM, P2, it, now() - t0);
  return 0;
}
