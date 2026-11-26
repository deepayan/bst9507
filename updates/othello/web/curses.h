/*
 * Web Curses Shim for Emscripten / WebAssembly (UTF-8 & Color Support)
 *
 * Implements the curses API required by Othello (Reversi) in WebAssembly.
 * Maintains an 80x24 Unicode codepoint virtual screen buffer and renders it to
 * the browser DOM with CSS color spans. Uses Emscripten Asyncify for both
 * asynchronous keyboard/button input and real-time animation delays.
 */

#ifndef WEB_CURSES_H
#define WEB_CURSES_H

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <string.h>
#include <emscripten.h>

#define TRUE  1
#define FALSE 0

#define KEY_UP    307
#define KEY_DOWN  308
#define KEY_LEFT  309
#define KEY_RIGHT 310
#define KEY_ENTER 10

#define A_NORMAL   0
#define A_BOLD     1
#define A_BLINK    2
#define A_STANDOUT 4

#define COLOR_PAIR(p) ((p) << 8)
#define COLOR_PAIR_ID(attr) (((attr) >> 8) & 0xFF)
#define COLOR_BLACK   0
#define COLOR_RED     1
#define COLOR_GREEN   2
#define COLOR_YELLOW  3
#define COLOR_WHITE   7
#define COLOR_CYAN    6

typedef struct {
    int nlines;
    int ncols;
    int begin_y;
    int begin_x;
    int cur_y;
    int cur_x;
    int attrs;
} WINDOW;

static WINDOW stdscr_instance = {24, 80, 0, 0, 0, 0, 0};
static WINDOW *stdscr = &stdscr_instance;

static uint32_t term_grid[24][80];
static int      term_attr[24][80];

/* JavaScript DOM interface */
EM_JS(void, js_init_terminal, (), {
    if (!document.getElementById('othello-screen')) {
        let term = document.createElement('pre');
        term.id = 'othello-screen';
        term.className = 'terminal-screen';
        document.body.appendChild(term);
    }
    window.othello_pending_key = null;
    window.othello_send_key = function(code) {
        if (window.othello_key_resolver) {
            let res = window.othello_key_resolver;
            window.othello_key_resolver = null;
            res(code);
        } else {
            window.othello_pending_key = code;
        }
    };
    if (!window.othello_key_handler_installed) {
        window.addEventListener('keydown', function(e) {
            let code = 0;
            if (e.key === 'ArrowUp') { code = 307; e.preventDefault(); }
            else if (e.key === 'ArrowDown') { code = 308; e.preventDefault(); }
            else if (e.key === 'ArrowLeft') { code = 309; e.preventDefault(); }
            else if (e.key === 'ArrowRight') { code = 310; e.preventDefault(); }
            else if (e.key === 'Enter') { code = 10; e.preventDefault(); }
            else if (e.key === ' ' || e.key === 'Spacebar') { code = 32; e.preventDefault(); }
            else if (e.key === 'Escape') { code = 27; e.preventDefault(); }
            else if (e.key.length === 1) { code = e.key.charCodeAt(0); }

            if (code !== 0) {
                window.othello_send_key(code);
            }
        });
        window.othello_key_handler_installed = true;
    }
});

EM_JS(void, js_render_terminal, (const char* html_content), {
    let el = document.getElementById('othello-screen');
    if (el) {
        el.innerHTML = UTF8ToString(html_content);
    }
});

EM_ASYNC_JS(int, js_get_key, (), {
    if (window.othello_pending_key !== null) {
        let k = window.othello_pending_key;
        window.othello_pending_key = null;
        return k;
    }
    return await new Promise(resolve => {
        window.othello_key_resolver = resolve;
    });
});

static inline void web_sleep_ms(int ms) {
    emscripten_sleep(ms);
}

static inline WINDOW* initscr(void) {
    js_init_terminal();
    for (int y = 0; y < 24; y++) {
        for (int x = 0; x < 80; x++) {
            term_grid[y][x] = ' ';
            term_attr[y][x] = 0;
        }
    }
    return stdscr;
}

static inline int endwin(void) { return 0; }
static inline int cbreak(void) { return 0; }
static inline int noecho(void) { return 0; }
static inline int curs_set(int v) { (void)v; return 0; }
static inline int keypad(WINDOW* w, int b) { (void)w; (void)b; return 0; }
static inline int has_colors(void) { return 1; }
static inline int start_color(void) { return 0; }
static inline int init_pair(short p, short f, short b) { (void)p; (void)f; (void)b; return 0; }
static inline int beep(void) { return 0; }

static inline WINDOW* newwin(int nlines, int ncols, int begin_y, int begin_x) {
    WINDOW *w = (WINDOW*)malloc(sizeof(WINDOW));
    w->nlines = nlines;
    w->ncols = ncols;
    w->begin_y = begin_y;
    w->begin_x = begin_x;
    w->cur_y = 0;
    w->cur_x = 0;
    w->attrs = 0;
    return w;
}

static inline int delwin(WINDOW *w) {
    if (w && w != stdscr) free(w);
    return 0;
}

static inline int wclear(WINDOW *w) {
    for (int y = 0; y < w->nlines; y++) {
        for (int x = 0; x < w->ncols; x++) {
            int gy = w->begin_y + y;
            int gx = w->begin_x + x;
            if (gy >= 0 && gy < 24 && gx >= 0 && gx < 80) {
                term_grid[gy][gx] = ' ';
                term_attr[gy][gx] = 0;
            }
        }
    }
    w->cur_y = 0;
    w->cur_x = 0;
    return 0;
}

static inline int clear(void) {
    return wclear(stdscr);
}

static inline int wmove(WINDOW *w, int y, int x) {
    w->cur_y = y;
    w->cur_x = x;
    return 0;
}

static inline int wattrset(WINDOW *w, int a) { w->attrs = a; return 0; }
static inline int wattron(WINDOW *w, int a)  { w->attrs |= a; return 0; }
static inline int wattroff(WINDOW *w, int a) { w->attrs &= ~a; return 0; }

static inline int mvwaddcp(WINDOW *w, int y, int x, uint32_t cp) {
    int gy = w->begin_y + y;
    int gx = w->begin_x + x;
    if (gy >= 0 && gy < 24 && gx >= 0 && gx < 80) {
        term_grid[gy][gx] = cp;
        term_attr[gy][gx] = w->attrs;
    }
    w->cur_y = y;
    w->cur_x = x + 1;
    return 0;
}

static inline int mvwaddch(WINDOW *w, int y, int x, char ch) {
    return mvwaddcp(w, y, x, (unsigned char)ch);
}

/* Decode one UTF-8 codepoint and advance pointer */
static inline uint32_t utf8_next(const unsigned char **p) {
    const unsigned char *s = *p;
    uint32_t cp;
    if (s[0] < 0x80) {
        cp = s[0];
        *p += 1;
    } else if ((s[0] & 0xE0) == 0xC0 && s[1]) {
        cp = ((uint32_t)(s[0] & 0x1F) << 6) | (uint32_t)(s[1] & 0x3F);
        *p += 2;
    } else if ((s[0] & 0xF0) == 0xE0 && s[1] && s[2]) {
        cp = ((uint32_t)(s[0] & 0x0F) << 12) | ((uint32_t)(s[1] & 0x3F) << 6) | (uint32_t)(s[2] & 0x3F);
        *p += 3;
    } else if ((s[0] & 0xF8) == 0xF0 && s[1] && s[2] && s[3]) {
        cp = ((uint32_t)(s[0] & 0x07) << 18) | ((uint32_t)(s[1] & 0x3F) << 12) |
             ((uint32_t)(s[2] & 0x3F) << 6) | (uint32_t)(s[3] & 0x3F);
        *p += 4;
    } else {
        cp = s[0];
        *p += 1;
    }
    return cp;
}

static inline int mvwaddstr(WINDOW *w, int y, int x, const char *str) {
    int cur_col = x;
    const unsigned char *p = (const unsigned char *)str;
    while (*p != '\0') {
        uint32_t cp = utf8_next(&p);
        mvwaddcp(w, y, cur_col++, cp);
    }
    return 0;
}

static inline int wprintw(WINDOW *w, const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    const unsigned char *p = (const unsigned char *)buf;
    while (*p != '\0') {
        uint32_t cp = utf8_next(&p);
        if (cp == '\n') {
            w->cur_y++;
            w->cur_x = 0;
        } else {
            mvwaddcp(w, w->cur_y, w->cur_x, cp);
        }
    }
    return 0;
}

static inline int mvwprintw(WINDOW *w, int y, int x, const char *fmt, ...) {
    wmove(w, y, x);
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    const unsigned char *p = (const unsigned char *)buf;
    while (*p != '\0') {
        uint32_t cp = utf8_next(&p);
        if (cp == '\n') {
            w->cur_y++;
            w->cur_x = x;
        } else {
            mvwaddcp(w, w->cur_y, w->cur_x, cp);
        }
    }
    return 0;
}

static inline int box(WINDOW *w, int v, int h) {
    (void)v; (void)h;
    for (int x = 1; x < w->ncols - 1; x++) {
        mvwaddcp(w, 0, x, 0x2500);               /* ─ */
        mvwaddcp(w, w->nlines - 1, x, 0x2500);   /* ─ */
    }
    for (int y = 1; y < w->nlines - 1; y++) {
        mvwaddcp(w, y, 0, 0x2502);               /* │ */
        mvwaddcp(w, y, w->ncols - 1, 0x2502);    /* │ */
    }
    mvwaddcp(w, 0, 0, 0x250C);                   /* ┌ */
    mvwaddcp(w, 0, w->ncols - 1, 0x2510);        /* ┐ */
    mvwaddcp(w, w->nlines - 1, 0, 0x2514);       /* └ */
    mvwaddcp(w, w->nlines - 1, w->ncols - 1, 0x2518); /* ┘ */
    return 0;
}

static inline int encode_utf8(char *out, uint32_t cp) {
    if (cp == '<') { memcpy(out, "&lt;", 4); return 4; }
    if (cp == '>') { memcpy(out, "&gt;", 4); return 4; }
    if (cp == '&') { memcpy(out, "&amp;", 5); return 5; }
    if (cp < 0x80) {
        out[0] = (char)cp;
        return 1;
    } else if (cp < 0x800) {
        out[0] = (char)(0xC0 | (cp >> 6));
        out[1] = (char)(0x80 | (cp & 0x3F));
        return 2;
    } else if (cp < 0x10000) {
        out[0] = (char)(0xE0 | (cp >> 12));
        out[1] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[2] = (char)(0x80 | (cp & 0x3F));
        return 3;
    } else {
        out[0] = (char)(0xF0 | (cp >> 18));
        out[1] = (char)(0x80 | ((cp >> 12) & 0x3F));
        out[2] = (char)(0x80 | ((cp >> 6) & 0x3F));
        out[3] = (char)(0x80 | (cp & 0x3F));
        return 4;
    }
}

static inline int wrefresh(WINDOW *w) {
    (void)w;
    static char html[24 * 80 * 40];
    int pos = 0;

    for (int y = 0; y < 24; y++) {
        int current_style = 0;
        for (int x = 0; x < 80; x++) {
            uint32_t cp = term_grid[y][x];
            int style = COLOR_PAIR_ID(term_attr[y][x]);

            if (style != current_style) {
                if (current_style > 0) {
                    pos += sprintf(html + pos, "</span>");
                }
                if (style == 2) {
                    pos += sprintf(html + pos, "<span class='piece-white'>");
                } else if (style == 3) {
                    pos += sprintf(html + pos, "<span class='piece-red'>");
                } else if (style == 4) {
                    pos += sprintf(html + pos, "<span class='cursor-hilite'>");
                } else if (style == 5) {
                    pos += sprintf(html + pos, "<span class='grid-line'>");
                }
                current_style = style;
            }

            pos += encode_utf8(html + pos, cp);
        }
        if (current_style > 0) {
            pos += sprintf(html + pos, "</span>");
        }
        html[pos++] = '\n';
    }
    html[pos] = '\0';

    js_render_terminal(html);
    return 0;
}

static inline int refresh(void) {
    return wrefresh(stdscr);
}

static inline int getch(void) {
    return js_get_key();
}

static inline int printw(const char *fmt, ...) {
    char buf[512];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return wprintw(stdscr, "%s", buf);
}

#endif /* WEB_CURSES_H */
