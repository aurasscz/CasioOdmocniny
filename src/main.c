/* Mocniny - doplnek pro Casio fx-9860GIII (gint / fxSDK)
 *
 * Zadas cele cislo a program vypise, jakou mocninou je, napr.
 *   16 = 2^4
 *   16 = 4^2
 *
 * Ovladani:
 *   0-9      psani cisla
 *   (-)      zaporne cislo
 *   DEL      smazat posledni cislici
 *   AC/ON    smazat vse
 *   EXE      spocitat
 *   nahoru/dolu  posouvani vysledku (kdyz se nevejdou)
 *   EXIT     konec (MENU = hlavni menu)
 */

#include <gint/display.h>
#include <gint/keyboard.h>
#include <gint/gint.h>
#include <string.h>
#include "powers.h"

#define MAX_DIGITS 18   /* |n| < 10^18 se vejde do 64 bitu */
#define LINE_H     8    /* vyska radku v pixelech */
#define RES_TOP    24   /* y prvniho radku vysledku */
#define RES_LINES  5    /* kolik radku vysledku se vejde na displej */

static char input[MAX_DIGITS + 2];   /* "-" + cislice + '\0' */
static int input_len = 0;

static char lines[MAX_RESULTS + 4][32];
static int line_count = 0;
static int scroll = 0;
static int computed = 0;

static void add_line(char const *s)
{
    if(line_count < (int)(sizeof lines / sizeof *lines)) {
        strncpy(lines[line_count], s, sizeof lines[0] - 1);
        lines[line_count][sizeof lines[0] - 1] = 0;
        line_count++;
    }
}

static int64_t parse_input(void)
{
    int i = 0, neg = 0;
    int64_t v = 0;
    if(input[0] == '-') { neg = 1; i = 1; }
    for(; input[i]; i++) v = v * 10 + (input[i] - '0');
    return neg ? -v : v;
}

static void compute(void)
{
    char nb[24], bb[24], buf[40];
    power_t res[MAX_RESULTS];

    line_count = 0;
    scroll = 0;
    computed = 1;

    int digits = input_len - (input[0] == '-');
    if(digits == 0) {
        add_line("Nejdriv zadej cislo.");
        return;
    }

    int64_t n = parse_input();
    i64_to_str(n, nb);

    if(n == 0) { add_line("0 = 0^k  (k>0)"); return; }
    if(n == 1) { add_line("1 = 1^k  (lib. k)"); add_line("1 = a^0  (a!=0)"); return; }
    if(n == -1) { add_line("-1 = (-1)^k"); add_line("    (k liche)"); return; }

    int c = find_powers(n, res);
    if(c == 0) {
        add_line("Neni mocnina");
        add_line("cele cislo.");
        strcpy(buf, nb); strcat(buf, " = ");
        if(n < 0) { strcat(buf, "("); strcat(buf, nb); strcat(buf, ")"); }
        else strcat(buf, nb);
        strcat(buf, "^1");
        add_line(buf);
        return;
    }

    for(int i = 0; i < c; i++) {
        i64_to_str(res[i].base, bb);
        char eb[8];
        i64_to_str(res[i].exp, eb);
        buf[0] = 0;
        strcat(buf, "= ");
        if(res[i].base < 0) { strcat(buf, "("); strcat(buf, bb); strcat(buf, ")"); }
        else strcat(buf, bb);
        strcat(buf, "^");
        strcat(buf, eb);
        add_line(buf);
    }
}

static void draw(void)
{
    dclear(C_WHITE);

    /* Titulek */
    drect(0, 0, DWIDTH - 1, 8, C_BLACK);
    dtext_opt(DWIDTH / 2, 1, C_WHITE, C_NONE, DTEXT_CENTER, DTEXT_TOP,
        "MOCNINY  a^k", -1);

    /* Vstupni radek */
    char shown[MAX_DIGITS + 4];
    strcpy(shown, input);
    if(!computed) strcat(shown, "_");
    dtext(1, 12, C_BLACK, shown);
    dline(0, 21, DWIDTH - 1, 21, C_BLACK);

    if(!computed) {
        dtext(1, RES_TOP,          C_BLACK, "Zadej cislo, EXE.");
        dtext(1, RES_TOP + LINE_H, C_BLACK, "(-) zaporne, DEL maz.");
        dtext(1, RES_TOP + 3*LINE_H + 1, C_BLACK, "EXIT = konec");
    }
    else {
        for(int i = 0; i < RES_LINES && scroll + i < line_count; i++)
            dtext(1, RES_TOP + i * LINE_H, C_BLACK, lines[scroll + i]);

        /* Sipky, kdyz jsou dalsi radky */
        if(scroll > 0)
            dtext(DWIDTH - 6, RES_TOP, C_BLACK, "^");
        if(scroll + RES_LINES < line_count)
            dtext(DWIDTH - 6, RES_TOP + (RES_LINES - 1) * LINE_H, C_BLACK, "v");
    }

    dupdate();
}

static void start_new_input(void)
{
    if(computed) {
        computed = 0;
        input_len = 0;
        input[0] = 0;
    }
}

int main(void)
{
    /* Po navratu z main() (klavesa EXIT) jit do menu tak, aby slo doplnek
       spustit znovu. Bez tohoto se ho OS pri dalsim vyberu pokusi jen
       "obnovit", on se hned zase ukonci a vypada to, ze nejde spustit. */
    gint_setrestart(1);

    /* Pri opakovanem spusteni zacit vzdy s cistym stavem */
    input_len = 0;
    input[0] = 0;
    line_count = 0;
    scroll = 0;
    computed = 0;

    while(1) {
        draw();
        key_event_t ev = getkey();
        int key = ev.key;
        int d = keycode_digit(key);

        if(key == KEY_EXIT) break;

        if(d >= 0) {
            start_new_input();
            int digits = input_len - (input[0] == '-');
            /* zadna uvodni nula pred dalsi cislici */
            if(digits == 1 && input[input_len - 1] == '0') input_len--;
            if(digits < MAX_DIGITS) {
                input[input_len++] = '0' + d;
                input[input_len] = 0;
            }
        }
        else if(key == KEY_NEG || key == KEY_MINUS) {
            start_new_input();
            if(input[0] == '-') {
                memmove(input, input + 1, input_len);
                input_len--;
            }
            else {
                memmove(input + 1, input, input_len + 1);
                input[0] = '-';
                input_len++;
            }
        }
        else if(key == KEY_DEL) {
            computed = 0;
            if(input_len > 0) input[--input_len] = 0;
        }
        else if(key == KEY_ACON) {
            computed = 0;
            input_len = 0;
            input[0] = 0;
        }
        else if(key == KEY_EXE) {
            compute();
        }
        else if(key == KEY_UP && computed) {
            if(scroll > 0) scroll--;
        }
        else if(key == KEY_DOWN && computed) {
            if(scroll + RES_LINES < line_count) scroll++;
        }
    }

    return 1;
}
