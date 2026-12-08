/* Hledani vsech zapisu cisla n ve tvaru a^k (k >= 2).
   Cista C logika bez zavislosti na gint, aby sla otestovat i na PC. */
#ifndef MOCNINY_POWERS_H
#define MOCNINY_POWERS_H

#include <stdint.h>

#define MAX_RESULTS 64

typedef struct {
    int64_t base;   /* zaklad (muze byt zaporny) */
    int exp;        /* exponent >= 2 */
} power_t;

/* a^k pro a >= 0; vrati 0 pri preteceni pres limit (vysledek pak v *out
   neplati), jinak 1. */
static int pow_le(uint64_t a, int k, uint64_t limit, uint64_t *out)
{
    uint64_t r = 1;
    for(int i = 0; i < k; i++) {
        if(a != 0 && r > limit / a) return 0;
        r *= a;
    }
    *out = r;
    return 1;
}

/* Celociselna k-ta odmocnina z m (zaokrouhleno dolu). */
static uint64_t iroot(uint64_t m, int k)
{
    uint64_t lo = 0, hi = 1;
    /* hi = 2^(ceil(64/k)), urcite vetsi nez odmocnina */
    int bits = (64 + k - 1) / k;
    hi = (bits >= 64) ? UINT64_MAX : ((uint64_t)1 << bits);
    if(hi > m) hi = m;
    while(lo < hi) {
        uint64_t mid = lo + (hi - lo + 1) / 2;
        uint64_t p;
        if(pow_le(mid, k, m, &p)) lo = mid;
        else hi = mid - 1;
    }
    return lo;
}

/* Najde vsechna a^k = n, |a| >= 2, k >= 2. Seradi od nejmensiho zakladu
   (tj. od nejvetsiho exponentu). Vrati pocet vysledku. Pro n v {-1,0,1}
   vraci 0 - ty resi volajici zvlast. */
static int find_powers(int64_t n, power_t *res)
{
    int neg = n < 0;
    uint64_t m = neg ? (uint64_t)0 - (uint64_t)n : (uint64_t)n;
    int count = 0;
    if(m < 2) return 0;

    for(int k = 63; k >= 2; k--) {
        if(neg && k % 2 == 0) continue;
        uint64_t a = iroot(m, k);
        if(a < 2) continue;
        uint64_t p;
        if(pow_le(a, k, m, &p) && p == m && count < MAX_RESULTS) {
            res[count].base = neg ? -(int64_t)a : (int64_t)a;
            res[count].exp = k;
            count++;
        }
    }
    return count;
}

/* Prevod cisla na text (nezavisi na podpore %lld v printf). */
static char *i64_to_str(int64_t v, char *buf)
{
    char tmp[24];
    int i = 0, j = 0;
    uint64_t m = v < 0 ? (uint64_t)0 - (uint64_t)v : (uint64_t)v;
    do { tmp[i++] = '0' + (m % 10); m /= 10; } while(m);
    if(v < 0) buf[j++] = '-';
    while(i) buf[j++] = tmp[--i];
    buf[j] = 0;
    return buf;
}

#endif
