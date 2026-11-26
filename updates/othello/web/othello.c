/*
 * OTHELLO (Reversi) - WebAssembly (Emscripten) Port
 *
 * Original code written circa 1999-2000 for VAX/VMS and curses by Deepayan Sarkar.
 * Adapted for WebAssembly compilation using Emscripten Asyncify.
 *
 * Preserves the original 8x8 board representation, 8-directional move validation,
 * sequential domino coin-flipping animation, diagonal cursor arrow, and recursive
 * minimax evaluation AI with corner-control heuristics.
 */

#include "curses.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define UP    KEY_UP
#define DOWN  KEY_DOWN
#define LEFT  KEY_LEFT
#define RIGHT KEY_RIGHT

struct table { char x[10][10]; };

char a[10][10];
char name1[40], name2[40];
int step, level, i, j, vi, mm[10][10];
WINDOW *win, *w1, *w2, *w_score;

/* Color pair IDs */
#define PAIR_DEFAULT  1
#define PAIR_WHITE    2
#define PAIR_RED      3
#define PAIR_HILITE   4
#define PAIR_GRID     5

/* Function prototypes */
void show(void);
void draw_cursor(int r, int c);
void initialise(void);
void end(void);
void input(void);
void whitePlay(void);
void blackPlay(void);
void computerPlay(void);
void cmpInput(void);

int rValid(int m, int n, struct table d);
int wValid(int m, int n, struct table d);
struct table rPlay(int m, int n, struct table d);
struct table wPlay(int m, int n, struct table d);
int countDiff(struct table d);
int wEvaluate(int tt, int m, int n, struct table d);
int rEvaluate(int tt, int m, int n, struct table d);

void wleft(void);
void wright(void);
void wup(void);
void wdown(void);
void wLD(void);
void wLU(void);
void wRU(void);
void wRD(void);

void rleft(void);
void rright(void);
void rup(void);
void rdown(void);
void rLD(void);
void rLU(void);
void rRU(void);
void rRD(void);

int getche(void);

int getche(void)
{
    return getch();
}

void show(void)
{
    int ii, jj;

    for (ii = 1; ii <= 8; ii++)
    {
        for (jj = 1; jj <= 8; jj++)
        {
            int y = 2 * ii + 2;
            int x = 4 * jj; /* 3-char cell interior: x, x+1 (center), x+2 (arrow) */

            if (a[ii][jj] == 'b') {
                mvwaddstr(win, y, x, "   ");
            }
            else if (a[ii][jj] == 'w') {
                wattron(win, COLOR_PAIR(PAIR_WHITE));
                mvwaddstr(win, y, x, " ● ");
                wattroff(win, COLOR_PAIR(PAIR_WHITE));
            }
            else if (a[ii][jj] == 'r') {
                wattron(win, COLOR_PAIR(PAIR_RED));
                mvwaddstr(win, y, x, " ○ ");
                wattroff(win, COLOR_PAIR(PAIR_RED));
            }
            else if (a[ii][jj] == '*') {
                wattron(win, COLOR_PAIR(PAIR_HILITE));
                mvwaddstr(win, y, x, " * ");
                wattroff(win, COLOR_PAIR(PAIR_HILITE));
            }
            else if (a[ii][jj] == '|') {
                /* Coin turning animation (yields to browser via emscripten_sleep) */
                const char *frames[] = {" │ ", " ╱ ", " ─ ", " ╲ ", " │ "};
                for (int f = 0; f < 5; f++) {
                    wattron(win, COLOR_PAIR(PAIR_HILITE));
                    mvwaddstr(win, y, x, frames[f]);
                    wattroff(win, COLOR_PAIR(PAIR_HILITE));
                    wrefresh(win);
                    web_sleep_ms(45);
                }
            }
        }
    }

    /* Update live score window if it exists */
    if (w_score) {
        int cw = 0, cr = 0;
        for (ii = 1; ii <= 8; ii++) {
            for (jj = 1; jj <= 8; jj++) {
                if (a[ii][jj] == 'w') cw++;
                if (a[ii][jj] == 'r') cr++;
            }
        }
        wclear(w_score);
        wattron(w_score, COLOR_PAIR(PAIR_GRID));
        box(w_score, 0, 0);
        wattroff(w_score, COLOR_PAIR(PAIR_GRID));
        mvwprintw(w_score, 1, 2, "OTHELLO - SCORE BOARD");
        wattron(w_score, COLOR_PAIR(PAIR_WHITE));
        mvwprintw(w_score, 3, 2, "%-12s (●): %2d", name1, cw);
        wattroff(w_score, COLOR_PAIR(PAIR_WHITE));
        wattron(w_score, COLOR_PAIR(PAIR_RED));
        mvwprintw(w_score, 4, 2, "%-12s (○): %2d", name2, cr);
        wattroff(w_score, COLOR_PAIR(PAIR_RED));
        mvwprintw(w_score, 6, 2, "Controls:");
        mvwprintw(w_score, 7, 2, "Arrows / u d l r : Move");
        mvwprintw(w_score, 8, 2, "Enter / Space    : Place");
        mvwprintw(w_score, 9, 2, "q / ESC          : Quit");
        wrefresh(w_score);
    }

    wrefresh(win);
}

void draw_cursor(int r, int c)
{
    int y = 2 * r + 2;
    int x = 4 * c;

    wattron(win, COLOR_PAIR(PAIR_HILITE));
    /* Place diagonal arrow pointer at right side of cell (matching original 2 + 4*j) */
    mvwaddstr(win, y, x + 2, "↖");
    if (a[r][c] == 'b') {
        mvwaddstr(win, y, x + 1, "·");
    }
    wattroff(win, COLOR_PAIR(PAIR_HILITE));
    wrefresh(win);
}

void initialise(void)
{
    int ii, jj;

    win     = newwin(21, 39, 2, 2);
    w_score = newwin(11, 35, 3, 43);
    w1      = newwin(2, 35, 15, 43);
    w2      = newwin(2, 35, 18, 43);

    keypad(stdscr, TRUE);
    keypad(win, TRUE);

    wattrset(w1, COLOR_PAIR(PAIR_HILITE));
    wattrset(w2, COLOR_PAIR(PAIR_WHITE));

    wclear(win);

    /* Column labels A-H centered directly over each cell (col = 4*jj + 1) */
    for (jj = 1; jj <= 8; jj++) {
        mvwaddch(win, 2, 4 * jj + 1, 'A' + (jj - 1));
    }

    /* Render perfectly aligned UTF-8 grid starting at column 3 */
    wattron(win, COLOR_PAIR(PAIR_GRID));
    mvwaddstr(win, 3, 3, "┌───┬───┬───┬───┬───┬───┬───┬───┐");
    for (ii = 1; ii <= 8; ii++) {
        int y = 2 * ii + 2;
        wattroff(win, COLOR_PAIR(PAIR_GRID));
        mvwaddch(win, y, 1, '0' + ii);
        wattron(win, COLOR_PAIR(PAIR_GRID));
        mvwaddstr(win, y, 3, "│   │   │   │   │   │   │   │   │");
        if (ii < 8) {
            mvwaddstr(win, y + 1, 3, "├───┼───┼───┼───┼───┼───┼───┼───┤");
        }
    }
    mvwaddstr(win, 19, 3, "└───┴───┴───┴───┴───┴───┴───┴───┘");
    wattroff(win, COLOR_PAIR(PAIR_GRID));

    for (ii = 0; ii < 10; ii++)
        for (jj = 0; jj < 10; jj++)
            a[ii][jj] = 'b';

    /* Standard initial Othello layout */
    a[4][4] = a[5][5] = 'w';
    a[4][5] = a[5][4] = 'r';

    i = 4;
    j = 4;

    show();
}

void end(void)
{
    WINDOW *ww;
    int cc, cw, cr, cb, ii, jj;

    beep();

    if (w1) { delwin(w1); w1 = NULL; }
    if (w2) { delwin(w2); w2 = NULL; }
    if (w_score) { delwin(w_score); w_score = NULL; }

    cw = cr = cb = 0;
    for (ii = 1; ii <= 8; ii++)
    {
        for (jj = 1; jj <= 8; jj++)
        {
            if (a[ii][jj] == 'w') cw++;
            if (a[ii][jj] == 'r') cr++;
            if (a[ii][jj] == 'b') cb++;
            a[ii][jj] = 'b';
            show();
            web_sleep_ms(18);
        }
    }

    cc = 1;
    for (ii = 1; ii <= 8; ii++)
    {
        for (jj = 1; jj <= 8; jj++)
        {
            if (cc <= cw) a[ii][jj] = 'w';
            if (cc > 64 - cr) a[ii][jj] = 'r';
            show();
            web_sleep_ms(18);
            cc++;
        }
    }

    ww = newwin(11, 35, 10, 43);
    wattron(ww, COLOR_PAIR(PAIR_GRID));
    box(ww, 0, 0);
    wattroff(ww, COLOR_PAIR(PAIR_GRID));

    mvwprintw(ww, 1, 12, "GAME OVER");
    mvwprintw(ww, 3, 4, "%s (●): %d", name1, cw);
    mvwprintw(ww, 4, 4, "%s (○): %d", name2, cr);

    wattron(ww, COLOR_PAIR(PAIR_HILITE));
    if (cw < cr)
        mvwprintw(ww, 6, 4, ">>> %s WINS! <<<", name2);
    else if (cw > cr)
        mvwprintw(ww, 6, 4, ">>> %s WINS! <<<", name1);
    else
        mvwprintw(ww, 6, 4, ">>> DRAW GAME! <<<");
    wattroff(ww, COLOR_PAIR(PAIR_HILITE));

    mvwprintw(ww, 8, 3, "Press Restart to play again.");
    wrefresh(ww);

    getche();
    delwin(ww);
    delwin(win);
    endwin();
    exit(0);
}

void input(void)
{
    int c;

    wclear(w1);
    mvwprintw(w1, 0, 0, "Choose square & press Enter.");
    wrefresh(w1);

    show();
    draw_cursor(i, j);

    c = getche();
    while (c != 10 && c != 13 && c != KEY_ENTER && c != ' ')
    {
        if (c == 'q' || c == 'Q' || c == 27)
            end();

        if (c == UP    || c == 'u' || c == 'k') i--;
        if (c == DOWN  || c == 'd' || c == 'j') i++;
        if (c == LEFT  || c == 'l' || c == 'h') j--;
        if (c == RIGHT || c == 'r')             j++;

        if (i < 1) i = 1;
        if (j < 1) j = 1;
        if (i > 8) i = 8;
        if (j > 8) j = 8;

        show();
        draw_cursor(i, j);

        c = getche();
    }

    /* Clear cursor before executing move */
    show();
}

/* =========================================================================
 * Move Execution in 8 Directions (with sequential coin-turning animation)
 * ========================================================================= */

void wleft(void)
{
    int ii = i, jj = j, kk;
    if (jj <= 2 || a[ii][jj - 1] != 'r') return;
    kk = jj - 1;
    while (kk > 1 && a[ii][kk] == 'r') kk--;
    if (a[ii][kk] != 'w') return;

    while (jj > kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'w';
        show();
        jj--;
    }
    vi = 1;
}

void wright(void)
{
    int ii = i, jj = j, kk;
    if (jj >= 7 || a[ii][jj + 1] != 'r') return;
    kk = jj + 1;
    while (kk < 8 && a[ii][kk] == 'r') kk++;
    if (a[ii][kk] != 'w') return;

    while (jj < kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'w';
        show();
        jj++;
    }
    vi = 1;
}

void wup(void)
{
    int ii = i, jj = j, kk;
    if (ii <= 2 || a[ii - 1][jj] != 'r') return;
    kk = ii - 1;
    while (kk > 1 && a[kk][jj] == 'r') kk--;
    if (a[kk][jj] != 'w') return;

    while (ii > kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'w';
        show();
        ii--;
    }
    vi = 1;
}

void wdown(void)
{
    int ii = i, jj = j, kk;
    if (ii >= 7 || a[ii + 1][jj] != 'r') return;
    kk = ii + 1;
    while (kk < 8 && a[kk][jj] == 'r') kk++;
    if (a[kk][jj] != 'w') return;

    while (ii < kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'w';
        show();
        ii++;
    }
    vi = 1;
}

void wLD(void)
{
    int ii = i, jj = j, k = 1;
    if (jj <= 2 || ii >= 7 || a[ii + 1][jj - 1] != 'r') return;
    while (k < 8 && (jj - k) > 1 && (ii + k) < 8 && a[ii + k][jj - k] == 'r') k++;
    if (a[ii + k][jj - k] != 'w') return;

    for (int m = 0; m < k; m++) {
        a[ii + m][jj - m] = '|';
        show();
        a[ii + m][jj - m] = 'w';
        show();
    }
    vi = 1;
}

void wLU(void)
{
    int ii = i, jj = j, k = 1;
    if (jj <= 2 || ii <= 2 || a[ii - 1][jj - 1] != 'r') return;
    while (k < 8 && (jj - k) > 1 && (ii - k) > 1 && a[ii - k][jj - k] == 'r') k++;
    if (a[ii - k][jj - k] != 'w') return;

    for (int m = 0; m < k; m++) {
        a[ii - m][jj - m] = '|';
        show();
        a[ii - m][jj - m] = 'w';
        show();
    }
    vi = 1;
}

void wRU(void)
{
    int ii = i, jj = j, k = 1;
    if (jj >= 7 || ii <= 2 || a[ii - 1][jj + 1] != 'r') return;
    while (k < 8 && (jj + k) < 8 && (ii - k) > 1 && a[ii - k][jj + k] == 'r') k++;
    if (a[ii - k][jj + k] != 'w') return;

    for (int m = 0; m < k; m++) {
        a[ii - m][jj + m] = '|';
        show();
        a[ii - m][jj + m] = 'w';
        show();
    }
    vi = 1;
}

void wRD(void)
{
    int ii = i, jj = j, k = 1;
    if (jj >= 7 || ii >= 7 || a[ii + 1][jj + 1] != 'r') return;
    while (k < 8 && (jj + k) < 8 && (ii + k) < 8 && a[ii + k][jj + k] == 'r') k++;
    if (a[ii + k][jj + k] != 'w') return;

    for (int m = 0; m < k; m++) {
        a[ii + m][jj + m] = '|';
        show();
        a[ii + m][jj + m] = 'w';
        show();
    }
    vi = 1;
}

/* Red / Computer directions */

void rleft(void)
{
    int ii = i, jj = j, kk;
    if (jj <= 2 || a[ii][jj - 1] != 'w') return;
    kk = jj - 1;
    while (kk > 1 && a[ii][kk] == 'w') kk--;
    if (a[ii][kk] != 'r') return;

    while (jj > kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'r';
        show();
        jj--;
    }
    vi = 1;
}

void rright(void)
{
    int ii = i, jj = j, kk;
    if (jj >= 7 || a[ii][jj + 1] != 'w') return;
    kk = jj + 1;
    while (kk < 8 && a[ii][kk] == 'w') kk++;
    if (a[ii][kk] != 'r') return;

    while (jj < kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'r';
        show();
        jj++;
    }
    vi = 1;
}

void rup(void)
{
    int ii = i, jj = j, kk;
    if (ii <= 2 || a[ii - 1][jj] != 'w') return;
    kk = ii - 1;
    while (kk > 1 && a[kk][jj] == 'w') kk--;
    if (a[kk][jj] != 'r') return;

    while (ii > kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'r';
        show();
        ii--;
    }
    vi = 1;
}

void rdown(void)
{
    int ii = i, jj = j, kk;
    if (ii >= 7 || a[ii + 1][jj] != 'w') return;
    kk = ii + 1;
    while (kk < 8 && a[kk][jj] == 'w') kk++;
    if (a[kk][jj] != 'r') return;

    while (ii < kk) {
        a[ii][jj] = '|';
        show();
        a[ii][jj] = 'r';
        show();
        ii++;
    }
    vi = 1;
}

void rLD(void)
{
    int ii = i, jj = j, k = 1;
    if (jj <= 2 || ii >= 7 || a[ii + 1][jj - 1] != 'w') return;
    while (k < 8 && (jj - k) > 1 && (ii + k) < 8 && a[ii + k][jj - k] == 'w') k++;
    if (a[ii + k][jj - k] != 'r') return;

    for (int m = 0; m < k; m++) {
        a[ii + m][jj - m] = '|';
        show();
        a[ii + m][jj - m] = 'r';
        show();
    }
    vi = 1;
}

void rLU(void)
{
    int ii = i, jj = j, k = 1;
    if (jj <= 2 || ii <= 2 || a[ii - 1][jj - 1] != 'w') return;
    while (k < 8 && (jj - k) > 1 && (ii - k) > 1 && a[ii - k][jj - k] == 'w') k++;
    if (a[ii - k][jj - k] != 'r') return;

    for (int m = 0; m < k; m++) {
        a[ii - m][jj - m] = '|';
        show();
        a[ii - m][jj - m] = 'r';
        show();
    }
    vi = 1;
}

void rRU(void)
{
    int ii = i, jj = j, k = 1;
    if (jj >= 7 || ii <= 2 || a[ii - 1][jj + 1] != 'w') return;
    while (k < 8 && (jj + k) < 8 && (ii - k) > 1 && a[ii - k][jj + k] == 'w') k++;
    if (a[ii - k][jj + k] != 'r') return;

    for (int m = 0; m < k; m++) {
        a[ii - m][jj + m] = '|';
        show();
        a[ii - m][jj + m] = 'r';
        show();
    }
    vi = 1;
}

void rRD(void)
{
    int ii = i, jj = j, k = 1;
    if (jj >= 7 || ii >= 7 || a[ii + 1][jj + 1] != 'w') return;
    while (k < 8 && (jj + k) < 8 && (ii + k) < 8 && a[ii + k][jj + k] == 'w') k++;
    if (a[ii + k][jj + k] != 'r') return;

    for (int m = 0; m < k; m++) {
        a[ii + m][jj + m] = '|';
        show();
        a[ii + m][jj + m] = 'r';
        show();
    }
    vi = 1;
}

/* =========================================================================
 * Player Turns
 * ========================================================================= */

void whitePlay(void)
{
    struct table hh;
    wclear(w2);

    vi = 0;
    for (int r = 1; r <= 8; r++)
        for (int c = 1; c <= 8; c++)
            hh.x[r][c] = a[r][c];

    for (int r = 1; r <= 8; r++)
        for (int c = 1; c <= 8; c++)
            if (wValid(r, c, hh) == 1) vi = 1;

    if (vi == 0) {
        wclear(w1);
        mvwprintw(w1, 0, 0, "%s has no valid move (Pass)", name1);
        wrefresh(w1);
        web_sleep_ms(800);

        int red_has_move = 0;
        for (int r = 1; r <= 8; r++)
            for (int c = 1; c <= 8; c++)
                if (rValid(r, c, hh) == 1) red_has_move = 1;

        if (!red_has_move) {
            end();
        }
        return;
    }

    wclear(w2);
    mvwprintw(w2, 0, 0, "%s to play (●)", name1);
    wrefresh(w2);

label1:
    vi = 0;
    input();
    if (a[i][j] != 'b') {
        wclear(w1);
        mvwprintw(w1, 0, 0, "Square occupied! Try again.");
        wrefresh(w1);
        goto label1;
    }

    wleft();
    wright();
    wup();
    wdown();
    wRU();
    wLU();
    wLD();
    wRD();

    if (vi == 0) {
        wclear(w1);
        mvwprintw(w1, 0, 0, "Invalid move! Try again.");
        wrefresh(w1);
        goto label1;
    }
}

void blackPlay(void)
{
    struct table hh;
    wclear(w2);

    vi = 0;
    for (int r = 1; r <= 8; r++)
        for (int c = 1; c <= 8; c++)
            hh.x[r][c] = a[r][c];

    for (int r = 1; r <= 8; r++)
        for (int c = 1; c <= 8; c++)
            if (rValid(r, c, hh) == 1) vi = 1;

    if (vi == 0) {
        wclear(w1);
        mvwprintw(w1, 0, 0, "%s has no valid move (Pass)", name2);
        wrefresh(w1);
        web_sleep_ms(800);

        int white_has_move = 0;
        for (int r = 1; r <= 8; r++)
            for (int c = 1; c <= 8; c++)
                if (wValid(r, c, hh) == 1) white_has_move = 1;

        if (!white_has_move) {
            end();
        }
        return;
    }

    wclear(w2);
    mvwprintw(w2, 0, 0, "%s to play (○)", name2);
    wrefresh(w2);

label1:
    vi = 0;
    input();
    if (a[i][j] != 'b') {
        wclear(w1);
        mvwprintw(w1, 0, 0, "Square occupied! Try again.");
        wrefresh(w1);
        goto label1;
    }

    rleft();
    rright();
    rup();
    rdown();
    rRU();
    rLU();
    rLD();
    rRD();

    if (vi == 0) {
        wclear(w1);
        mvwprintw(w1, 0, 0, "Invalid move! Try again.");
        wrefresh(w1);
        goto label1;
    }
}

/* =========================================================================
 * Move Validity Testing
 * ========================================================================= */

int rValid(int m, int n, struct table d)
{
    int ii, jj;

    if (d.x[m][n] == 'b')
    {
        if (n > 2 && d.x[m][n - 1] == 'w') {
            jj = n - 1;
            while (jj > 1 && d.x[m][jj] == 'w') jj--;
            if (d.x[m][jj] == 'r') return 1;
        }
        if (n < 7 && d.x[m][n + 1] == 'w') {
            jj = n + 1;
            while (jj < 8 && d.x[m][jj] == 'w') jj++;
            if (d.x[m][jj] == 'r') return 1;
        }
        if (m > 2 && d.x[m - 1][n] == 'w') {
            ii = m - 1;
            while (ii > 1 && d.x[ii][n] == 'w') ii--;
            if (d.x[ii][n] == 'r') return 1;
        }
        if (m < 7 && d.x[m + 1][n] == 'w') {
            ii = m + 1;
            while (ii < 8 && d.x[ii][n] == 'w') ii++;
            if (d.x[ii][n] == 'r') return 1;
        }
        if (m > 2 && n > 2 && d.x[m - 1][n - 1] == 'w') {
            ii = 1;
            while (ii < 8 && (m - ii) > 1 && (n - ii) > 1 && d.x[m - ii][n - ii] == 'w') ii++;
            if (d.x[m - ii][n - ii] == 'r') return 1;
        }
        if (m < 7 && n > 2 && d.x[m + 1][n - 1] == 'w') {
            ii = 1;
            while (ii < 8 && (m + ii) < 8 && (n - ii) > 1 && d.x[m + ii][n - ii] == 'w') ii++;
            if (d.x[m + ii][n - ii] == 'r') return 1;
        }
        if (m > 2 && n < 7 && d.x[m - 1][n + 1] == 'w') {
            ii = 1;
            while (ii < 8 && (m - ii) > 1 && (n + ii) < 8 && d.x[m - ii][n + ii] == 'w') ii++;
            if (d.x[m - ii][n + ii] == 'r') return 1;
        }
        if (m < 7 && n < 7 && d.x[m + 1][n + 1] == 'w') {
            ii = 1;
            while (ii < 8 && (m + ii) < 8 && (n + ii) < 8 && d.x[m + ii][n + ii] == 'w') ii++;
            if (d.x[m + ii][n + ii] == 'r') return 1;
        }
    }
    return 0;
}

int wValid(int m, int n, struct table d)
{
    int ii, jj;

    if (d.x[m][n] == 'b')
    {
        if (n > 2 && d.x[m][n - 1] == 'r') {
            jj = n - 1;
            while (jj > 1 && d.x[m][jj] == 'r') jj--;
            if (d.x[m][jj] == 'w') return 1;
        }
        if (n < 7 && d.x[m][n + 1] == 'r') {
            jj = n + 1;
            while (jj < 8 && d.x[m][jj] == 'r') jj++;
            if (d.x[m][jj] == 'w') return 1;
        }
        if (m > 2 && d.x[m - 1][n] == 'r') {
            ii = m - 1;
            while (ii > 1 && d.x[ii][n] == 'r') ii--;
            if (d.x[ii][n] == 'w') return 1;
        }
        if (m < 7 && d.x[m + 1][n] == 'r') {
            ii = m + 1;
            while (ii < 8 && d.x[ii][n] == 'r') ii++;
            if (d.x[ii][n] == 'w') return 1;
        }
        if (m > 2 && n > 2 && d.x[m - 1][n - 1] == 'r') {
            ii = 1;
            while (ii < 8 && (m - ii) > 1 && (n - ii) > 1 && d.x[m - ii][n - ii] == 'r') ii++;
            if (d.x[m - ii][n - ii] == 'w') return 1;
        }
        if (m < 7 && n > 2 && d.x[m + 1][n - 1] == 'r') {
            ii = 1;
            while (ii < 8 && (m + ii) < 8 && (n - ii) > 1 && d.x[m + ii][n - ii] == 'r') ii++;
            if (d.x[m + ii][n - ii] == 'w') return 1;
        }
        if (m > 2 && n < 7 && d.x[m - 1][n + 1] == 'r') {
            ii = 1;
            while (ii < 8 && (m - ii) > 1 && (n + ii) < 8 && d.x[m - ii][n + ii] == 'r') ii++;
            if (d.x[m - ii][n + ii] == 'w') return 1;
        }
        if (m < 7 && n < 7 && d.x[m + 1][n + 1] == 'r') {
            ii = 1;
            while (ii < 8 && (m + ii) < 8 && (n + ii) < 8 && d.x[m + ii][n + ii] == 'r') ii++;
            if (d.x[m + ii][n + ii] == 'w') return 1;
        }
    }
    return 0;
}

/* =========================================================================
 * Hypothetical Move Simulation for AI Tree Search
 * ========================================================================= */

struct table rPlay(int m, int n, struct table d)
{
    int k, mm_idx;

    if (n > 2 && d.x[m][n - 1] == 'w') {
        k = n - 1;
        while (k > 1 && d.x[m][k] == 'w') k--;
        if (d.x[m][k] == 'r') {
            for (mm_idx = n - 1; mm_idx > k; mm_idx--) d.x[m][mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (n < 7 && d.x[m][n + 1] == 'w') {
        k = n + 1;
        while (k < 8 && d.x[m][k] == 'w') k++;
        if (d.x[m][k] == 'r') {
            for (mm_idx = n + 1; mm_idx < k; mm_idx++) d.x[m][mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (m > 2 && d.x[m - 1][n] == 'w') {
        k = m - 1;
        while (k > 1 && d.x[k][n] == 'w') k--;
        if (d.x[k][n] == 'r') {
            for (mm_idx = m - 1; mm_idx > k; mm_idx--) d.x[mm_idx][n] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (m < 7 && d.x[m + 1][n] == 'w') {
        k = m + 1;
        while (k < 8 && d.x[k][n] == 'w') k++;
        if (d.x[k][n] == 'r') {
            for (mm_idx = m + 1; mm_idx < k; mm_idx++) d.x[mm_idx][n] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (n > 2 && m < 7 && d.x[m + 1][n - 1] == 'w') {
        k = 1;
        while (k < 8 && (n - k) > 1 && (m + k) < 8 && d.x[m + k][n - k] == 'w') k++;
        if (d.x[m + k][n - k] == 'r') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m + mm_idx][n - mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (n > 2 && m > 2 && d.x[m - 1][n - 1] == 'w') {
        k = 1;
        while (k < 8 && (n - k) > 1 && (m - k) > 1 && d.x[m - k][n - k] == 'w') k++;
        if (d.x[m - k][n - k] == 'r') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m - mm_idx][n - mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (n < 7 && m > 2 && d.x[m - 1][n + 1] == 'w') {
        k = 1;
        while (k < 8 && (n + k) < 8 && (m - k) > 1 && d.x[m - k][n + k] == 'w') k++;
        if (d.x[m - k][n + k] == 'r') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m - mm_idx][n + mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    if (n < 7 && m < 7 && d.x[m + 1][n + 1] == 'w') {
        k = 1;
        while (k < 8 && (n + k) < 8 && (m + k) < 8 && d.x[m + k][n + k] == 'w') k++;
        if (d.x[m + k][n + k] == 'r') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m + mm_idx][n + mm_idx] = 'r';
            d.x[m][n] = 'r';
        }
    }
    return d;
}

struct table wPlay(int m, int n, struct table d)
{
    int k, mm_idx;

    if (n > 2 && d.x[m][n - 1] == 'r') {
        k = n - 1;
        while (k > 1 && d.x[m][k] == 'r') k--;
        if (d.x[m][k] == 'w') {
            for (mm_idx = n - 1; mm_idx > k; mm_idx--) d.x[m][mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (n < 7 && d.x[m][n + 1] == 'r') {
        k = n + 1;
        while (k < 8 && d.x[m][k] == 'r') k++;
        if (d.x[m][k] == 'w') {
            for (mm_idx = n + 1; mm_idx < k; mm_idx++) d.x[m][mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (m > 2 && d.x[m - 1][n] == 'r') {
        k = m - 1;
        while (k > 1 && d.x[k][n] == 'r') k--;
        if (d.x[k][n] == 'w') {
            for (mm_idx = m - 1; mm_idx > k; mm_idx--) d.x[mm_idx][n] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (m < 7 && d.x[m + 1][n] == 'r') {
        k = m + 1;
        while (k < 8 && d.x[k][n] == 'r') k++;
        if (d.x[k][n] == 'w') {
            for (mm_idx = m + 1; mm_idx < k; mm_idx++) d.x[mm_idx][n] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (n > 2 && m < 7 && d.x[m + 1][n - 1] == 'r') {
        k = 1;
        while (k < 8 && (n - k) > 1 && (m + k) < 8 && d.x[m + k][n - k] == 'r') k++;
        if (d.x[m + k][n - k] == 'w') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m + mm_idx][n - mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (n > 2 && m > 2 && d.x[m - 1][n - 1] == 'r') {
        k = 1;
        while (k < 8 && (n - k) > 1 && (m - k) > 1 && d.x[m - k][n - k] == 'r') k++;
        if (d.x[m - k][n - k] == 'w') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m - mm_idx][n - mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (n < 7 && m > 2 && d.x[m - 1][n + 1] == 'r') {
        k = 1;
        while (k < 8 && (n + k) < 8 && (m - k) > 1 && d.x[m - k][n + k] == 'r') k++;
        if (d.x[m - k][n + k] == 'w') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m - mm_idx][n + mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    if (n < 7 && m < 7 && d.x[m + 1][n + 1] == 'r') {
        k = 1;
        while (k < 8 && (n + k) < 8 && (m + k) < 8 && d.x[m + k][n + k] == 'r') k++;
        if (d.x[m + k][n + k] == 'w') {
            for (mm_idx = 1; mm_idx < k; mm_idx++) d.x[m + mm_idx][n + mm_idx] = 'w';
            d.x[m][n] = 'w';
        }
    }
    return d;
}

/* =========================================================================
 * AI Evaluation and Decision Making (Minimax Search)
 * ========================================================================= */

int countDiff(struct table d)
{
    int ii, jj, rc = 0, wc = 0;
    for (ii = 1; ii <= 8; ii++)
        for (jj = 1; jj <= 8; jj++) {
            if (d.x[ii][jj] == 'w') wc++;
            if (d.x[ii][jj] == 'r') rc++;
        }
    return (rc - wc);
}

int wEvaluate(int tt, int m, int n, struct table d)
{
    int count, ii, jj, sc, maxsc = -100;

    d = wPlay(m, n, d);

    if (rValid(1, 1, d) == 1 || rValid(1, 8, d) == 1 ||
        rValid(8, 8, d) == 1 || rValid(8, 1, d) == 1)
        return 30;

    if (tt == 0) return countDiff(d);

    count = 0;
    for (ii = 1; ii <= 8; ii++)
        for (jj = 1; jj <= 8; jj++)
            if (rValid(ii, jj, d) == 1) {
                count++;
                sc = rEvaluate(tt - 1, ii, jj, d);
                if (sc > maxsc) maxsc = sc;
            }

    if (count == 0) return countDiff(d);
    else return maxsc;
}

int rEvaluate(int tt, int m, int n, struct table d)
{
    int count, ii, jj, sc, minsc = 100;

    d = rPlay(m, n, d);

    if (wValid(1, 1, d) == 1 || wValid(1, 8, d) == 1 ||
        wValid(8, 8, d) == 1 || wValid(8, 1, d) == 1)
        return -30;

    if (tt == 0) return countDiff(d);

    count = 0;
    for (ii = 1; ii <= 8; ii++)
        for (jj = 1; jj <= 8; jj++)
            if (wValid(ii, jj, d) == 1) {
                count++;
                sc = wEvaluate(tt - 1, ii, jj, d);
                if (sc < minsc) minsc = sc;
            }

    if (count == 0) return countDiff(d);
    else return minsc;
}

void cmpInput(void)
{
    int ii, jj, maxi = -1000;
    struct table d;

    for (int r = 1; r <= 8; r++)
        for (int c = 1; c <= 8; c++)
            d.x[r][c] = a[r][c];

    if (rValid(1, 1, d) == 1) { i = 1; j = 1; vi = 1; return; }
    if (rValid(8, 8, d) == 1) { i = 8; j = 8; vi = 1; return; }
    if (rValid(1, 8, d) == 1) { i = 1; j = 8; vi = 1; return; }
    if (rValid(8, 1, d) == 1) { i = 8; j = 1; vi = 1; return; }

    vi = 0;
    for (int r = 1; r <= 8; r++)
    {
        for (int c = 1; c <= 8; c++)
        {
            mm[r][c] = -1000;
            if (rValid(r, c, d) == 1)
            {
                vi = 1;
                a[r][c] = '*';
                show();
                web_sleep_ms(50);
                mm[r][c] = rEvaluate(level, r, c, d);
                a[r][c] = 'b';
                show();
            }
            if (mm[r][c] > maxi)
                maxi = mm[r][c];
        }
    }

    if (vi == 0) {
        wclear(w1);
        mvwprintw(w1, 0, 0, "Computer has no valid move (Pass)");
        wrefresh(w1);
        web_sleep_ms(800);

        int white_has_move = 0;
        for (int r = 1; r <= 8; r++)
            for (int c = 1; c <= 8; c++)
                if (wValid(r, c, d) == 1) white_has_move = 1;

        if (!white_has_move) {
            end();
        }
        return;
    }

    for (ii = 1; ii <= 8; ii++)
        for (jj = 1; jj <= 8; jj++)
            if (mm[ii][jj] == maxi) {
                i = ii;
                j = jj;
            }
}

void computerPlay(void)
{
    wclear(w2);
    mvwprintw(w2, 0, 0, "Computer is thinking...");
    wrefresh(w2);

    cmpInput();

    if (vi != 0) {
        rleft();
        rright();
        rup();
        rdown();
        rRU();
        rLU();
        rLD();
        rRD();
    }
}

/* =========================================================================
 * Main Program and Interactive Screen Menu
 * ========================================================================= */

int main(void)
{
    initscr();

    WINDOW *menu = newwin(18, 56, 3, 12);
    wattron(menu, COLOR_PAIR(PAIR_GRID));
    box(menu, 0, 0);
    wattroff(menu, COLOR_PAIR(PAIR_GRID));

    wattron(menu, COLOR_PAIR(PAIR_HILITE));
    mvwprintw(menu, 1, 14, "O T H E L L O  (1999)");
    wattroff(menu, COLOR_PAIR(PAIR_HILITE));
    mvwprintw(menu, 2, 10, "Classic Reversi by Deepayan Sarkar");
    mvwprintw(menu, 3, 4, "────────────────────────────────────────────────");

    mvwprintw(menu, 5, 6, "Press [1] to Play against COMPUTER");
    mvwprintw(menu, 6, 6, "Press [2] for Two-Player HUMAN mode");
    wrefresh(menu);

    int against_computer = 1;
    int k = getche();
    while (k != '1' && k != '2') {
        k = getche();
    }
    if (k == '2') against_computer = 0;

    int human_first = 1;
    level = 2;

    if (against_computer) {
        strcpy(name1, "Player");
        strcpy(name2, "Computer");

        mvwprintw(menu, 8, 6, "Select AI Level (Difficulty):");
        mvwprintw(menu, 9, 8, "[1] Easy   [2] Medium   [3] Hard   [4] Deep");
        wrefresh(menu);

        int lk = getche();
        while (lk < '1' || lk > '4') {
            lk = getche();
        }
        level = lk - '0';

        mvwprintw(menu, 11, 6, "Who plays first?");
        mvwprintw(menu, 12, 8, "[1] Player   (●)");
        mvwprintw(menu, 13, 8, "[2] Computer (○)");
        wrefresh(menu);

        int fk = getche();
        while (fk != '1' && fk != '2') {
            fk = getche();
        }
        if (fk == '2') human_first = 0;
    } else {
        strcpy(name1, "Player 1");
        strcpy(name2, "Player 2");
    }

    delwin(menu);
    clear();
    refresh();

    initialise();

    if (against_computer) {
        if (!human_first) {
            computerPlay();
        }
        while (1) {
            whitePlay();
            computerPlay();
        }
    } else {
        while (1) {
            whitePlay();
            blackPlay();
        }
    }

    end();
    return 0;
}
