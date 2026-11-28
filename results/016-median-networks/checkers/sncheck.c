// Independent exhaustive sorting-network checker (0-1 principle with block prefix reduction).
// Usage: sncheck <network-file> [partition-file] [n]
// network-file: any text; all "(a,b)" or "[a,b]" pairs in order are comparators (min->a, max->b, a<b required).
// partition-file: one block per line, wires separated by spaces/commas. Wires not listed become singleton blocks.
// Soundness: prefix = comparators inside a block whose two wires have not yet been touched by a cross-block
// comparator; these commute with every earlier cross comparator, so network == prefix ; rest.
// Exact output set of each block's prefix computed by brute force over 2^m inputs; product of the block
// sets is a superset of (equal to) the prefix outputs; all of it is pushed through the rest bit-parallel.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <omp.h>

typedef uint64_t vw __attribute__((vector_size(64)));
#define LANES 512
#define MAXN 64
#define MAXC 4000

static int nc, ca[MAXC], cb[MAXC];
static int n = 0;
static int blk[MAXN];
static int nb;
static int bm[MAXN];            // block sizes
static int bw[MAXN][MAXN];      // block wires
static uint32_t *bout[MAXN];    // block output patterns (local bits)
static long bcnt[MAXN];

static char *slurp(const char *fn) {
    FILE *f = fopen(fn, "rb"); if (!f) { perror(fn); exit(2); }
    fseek(f, 0, SEEK_END); long L = ftell(f); fseek(f, 0, SEEK_SET);
    char *s = malloc(L + 1); if (fread(s, 1, L, f) != (size_t)L) exit(2); s[L] = 0; fclose(f); return s;
}

int main(int argc, char **argv) {
    if (argc < 2) { fprintf(stderr, "usage\n"); return 2; }
    char *s = slurp(argv[1]);
    // parse pairs
    for (char *p = s; *p; p++) {
        if (*p == '(' || *p == '[') {
            char *q = p + 1; while (*q == ' ') q++;
            if (!isdigit((unsigned char)*q)) continue;
            int a = strtol(q, &q, 10); while (*q == ' ') q++;
            if (*q != ',') continue; q++; while (*q == ' ') q++;
            if (!isdigit((unsigned char)*q)) continue;
            int b = strtol(q, &q, 10); while (*q == ' ') q++;
            if (*q != ')' && *q != ']') continue;
            if (a >= b) { fprintf(stderr, "non-standard comparator (%d,%d)\n", a, b); return 2; }
            if (b >= MAXN) { fprintf(stderr, "wire too large\n"); return 2; }
            ca[nc] = a; cb[nc] = b; nc++;
            if (b + 1 > n) n = b + 1;
            p = q;
        }
    }
    int median = (argc > 4 && strcmp(argv[4], "median") == 0);
    if (argc > 3 && atoi(argv[3]) > 0) { int nn = atoi(argv[3]); if (nn < n) { fprintf(stderr, "n too small\n"); return 2; } n = nn; }
    for (int i = 0; i < n; i++) blk[i] = -1;
    nb = 0;
    if (argc > 2 && strcmp(argv[2], "-") != 0) {
        char *t = slurp(argv[2]);
        char *line = strtok(t, "\n");
        while (line) {
            int m = 0; char *q = line;
            while (*q) {
                if (isdigit((unsigned char)*q)) {
                    int w = strtol(q, &q, 10);
                    if (w >= n || blk[w] != -1) { fprintf(stderr, "bad partition wire %d\n", w); return 2; }
                    blk[w] = nb; bw[nb][m++] = w;
                } else q++;
            }
            if (m) { if (m > 26) { fprintf(stderr, "block too big\n"); return 2; } bm[nb++] = m; }
            line = strtok(NULL, "\n");
        }
    }
    for (int i = 0; i < n; i++) if (blk[i] == -1) { blk[i] = nb; bw[nb][0] = i; bm[nb++] = 1; }
    // split prefix / rest
    int cont[MAXN] = {0};
    static int isPre[MAXC];
    int nrest = 0;
    static int ra[MAXC], rb[MAXC];
    for (int k = 0; k < nc; k++) {
        int a = ca[k], b = cb[k];
        if (blk[a] == blk[b] && !cont[a] && !cont[b]) isPre[k] = 1;
        else { isPre[k] = 0; cont[a] = cont[b] = 1; ra[nrest] = a; rb[nrest] = b; nrest++; }
    }
    // block outputs
    double logprod = 0;
    for (int B = 0; B < nb; B++) {
        int m = bm[B]; int loc[MAXN];
        for (int i = 0; i < m; i++) loc[bw[B][i]] = i;
        int pa[MAXC], pb[MAXC], np = 0;
        for (int k = 0; k < nc; k++) if (isPre[k] && blk[ca[k]] == B) { pa[np] = loc[ca[k]]; pb[np] = loc[cb[k]]; np++; }
        uint64_t N = 1ull << m;
        uint8_t *seen = calloc(N, 1);
        for (uint64_t x = 0; x < N; x++) {
            uint64_t y = x;
            for (int k = 0; k < np; k++) {
                uint64_t ba = (y >> pa[k]) & 1, bb = (y >> pb[k]) & 1;
                if (ba && !bb) y ^= (1ull << pa[k]) | (1ull << pb[k]);
            }
            seen[y] = 1;
        }
        long c = 0; for (uint64_t x = 0; x < N; x++) c += seen[x];
        bout[B] = malloc(sizeof(uint32_t) * c); c = 0;
        for (uint64_t x = 0; x < N; x++) if (seen[x]) bout[B][c++] = x;
        bcnt[B] = c; free(seen);
        logprod += log10((double)c);
    }
    fprintf(stderr, "n=%d comparators=%d prefix=%d rest=%d blocks=%d log10(patterns)=%.3f\n", n, nc, nc - nrest, nrest, nb, logprod);
    // choose lane blocks: greedily largest-count-first? choose blocks until product >= 2^15 (cap 2^21)
    int order[MAXN]; for (int i = 0; i < nb; i++) order[i] = i;
    // sort blocks by count descending
    for (int i = 0; i < nb; i++) for (int j = i + 1; j < nb; j++) if (bcnt[order[j]] > bcnt[order[i]]) { int t = order[i]; order[i] = order[j]; order[j] = t; }
    int isLane[MAXN] = {0}; double lp = 1; int nlane = 0; int laneB[MAXN];
    for (int pass = 0; pass < 2; pass++)
        for (int ii = 0; ii < nb; ii++) {
            int B = order[nb - 1 - ii]; // smallest first
            if (isLane[B]) continue;
            if (lp * bcnt[B] <= (1 << 21) && (lp < (1 << 15))) { isLane[B] = 1; lp *= bcnt[B]; laneB[nlane++] = B; }
        }
    long ncomb = (long)llround(lp);
    long nchunk = (ncomb + LANES - 1) / LANES;
    // lane wires
    int lw[MAXN], nlw = 0; for (int i = 0; i < nlane; i++) for (int j = 0; j < bm[laneB[i]]; j++) lw[nlw++] = bw[laneB[i]][j];
    vw *pre = aligned_alloc(64, sizeof(vw) * nchunk * (nlw ? nlw : 1));
    memset(pre, 0, sizeof(vw) * nchunk * (nlw ? nlw : 1));
    for (long c = 0; c < nchunk * LANES; c++) {
        long comb = c < ncomb ? c : ncomb - 1; // pad with last combination
        long r = comb; int wi = 0;
        for (int i = 0; i < nlane; i++) {
            int B = laneB[i]; long d = r % bcnt[B]; r /= bcnt[B];
            uint32_t pat = bout[B][d];
            for (int j = 0; j < bm[B]; j++, wi++)
                if ((pat >> j) & 1) ((uint64_t *)&pre[(c / LANES) * nlw + wi])[(c % LANES) / 64] |= 1ull << (c % 64);
        }
    }
    // per-lane weight masks GE[c][t] = lanes with lane-weight >= t
    int NT = n + 2;
    vw *GE = aligned_alloc(64, sizeof(vw) * nchunk * NT); memset(GE, 0, sizeof(vw) * nchunk * NT);
    for (long c = 0; c < nchunk * LANES; c++) {
        long comb = c < ncomb ? c : ncomb - 1; long r = comb; int wt = 0;
        for (int i = 0; i < nlane; i++) { int B = laneB[i]; long d = r % bcnt[B]; r /= bcnt[B]; wt += __builtin_popcount(bout[B][d]); }
        for (int t = 0; t <= wt && t < NT; t++) ((uint64_t *)&GE[(c / LANES) * NT + t])[(c % LANES) / 64] |= 1ull << (c % 64);
    }
    int m1 = (n - 1) / 2, m2 = n / 2; // odd: m1==m2 median wire; even: pair (n/2-1, n/2)
    if (median) fprintf(stderr, "median mode: wires %d %d\n", m1, m2);
    int outerB[MAXN], nout = 0; for (int i = 0; i < nb; i++) if (!isLane[i]) outerB[nout++] = i;
    double outerTot = 1; for (int i = 0; i < nout; i++) outerTot *= bcnt[outerB[i]];
    long nouter = (long)llround(outerTot);
    fprintf(stderr, "lane combos=%ld chunks=%ld outer=%ld total vectors=%.3e\n", ncomb, nchunk, nouter, (double)nouter * nchunk * LANES);
    volatile int fail = 0; long failOuter = -1; int failChunk = -1;
    double t0 = omp_get_wtime();
    long done = 0;
#pragma omp parallel
    {
        vw x[MAXN];
#pragma omp for schedule(dynamic, 64)
        for (long o = 0; o < nouter; o++) {
            if (fail) continue;
            long r = o; int wo = 0;
            for (int i = 0; i < nout; i++) {
                int B = outerB[i]; long d = r % bcnt[B]; r /= bcnt[B];
                uint32_t pat = bout[B][d]; wo += __builtin_popcount(pat);
                for (int j = 0; j < bm[B]; j++) { vw z = {0}; x[bw[B][j]] = ((pat >> j) & 1) ? ~z : z; }
            }
            vw err = {0};
            vw save[MAXN];
            for (int i = 0; i < n; i++) save[i] = x[i];
            for (long c = 0; c < nchunk; c++) {
                for (int i = 0; i < n; i++) x[i] = save[i];
                for (int i = 0; i < nlw; i++) x[lw[i]] = pre[c * nlw + i];
                for (int k = 0; k < nrest; k++) {
                    vw p = x[ra[k]], q = x[rb[k]];
                    x[ra[k]] = p & q; x[rb[k]] = p | q;
                }
                vw e = {0};
                if (!median) { for (int i = 0; i + 1 < n; i++) e |= x[i] & ~x[i + 1]; }
                else {
                    // expected: rank r output is 1 iff total weight >= n - r
                    vw z = {0};
                    int t1 = n - m2 - wo; // need lane weight >= t1 for rank m2 (upper) to be 1
                    int t0 = n - m1 - wo; // rank m1 (lower)
                    vw ge1 = t1 <= 0 ? ~z : (t1 >= NT ? z : GE[c * NT + t1]);
                    vw ge0 = t0 <= 0 ? ~z : (t0 >= NT ? z : GE[c * NT + t0]);
                    if (m1 == m2) e = x[m1] ^ ge1;
                    else { e = ((x[m1] & x[m2]) ^ ge0) | ((x[m1] | x[m2]) ^ ge1); }
                }
                uint64_t any = 0; for (int l = 0; l < LANES / 64; l++) any |= e[l];
                if (any) {
#pragma omp critical
                    { fail = 1; failOuter = o; failChunk = c; }
                    break;
                }
                err |= e;
            }
            if (omp_get_thread_num() == 0 && (o & 1023) == 0) {
                double el = omp_get_wtime() - t0;
                fprintf(stderr, "\r progress %.2f%% elapsed %.0fs   ", 100.0 * o / nouter * omp_get_num_threads(), el);
            }
        }
    }
    (void)done;
    fprintf(stderr, "\n");
    if (fail) { printf("FAIL: not a sorting network (outer %ld chunk %d)\n", failOuter, failChunk); return 1; }
    printf("OK: sorts all %.6e prefix-output vectors (n=%d, size=%d) time %.1fs\n", (double)nouter * ncomb, n, nc, omp_get_wtime() - t0);
    return 0;
}
