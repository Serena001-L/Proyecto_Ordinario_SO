#include <ncurses.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <locale.h>

enum {
    PAR_SELECCION = 1,
    PAR_TITULO = 2,
    PAR_ESTADO = 3
};
// Función reutilizable para mostrar un menú centrado y devolver el índice elegido
static int centrar_x(int ancho_disponible, const char* texto) {
    int len = (int)strlen(texto);
    return (ancho_disponible > len) ? (ancho_disponible - len) / 2 : 0;
}
static void dibujar_barra_superior(int max_x, const char* subtitulo) {
    attron(A_BOLD);
    if (has_colors()) attron(COLOR_PAIR(PAR_TITULO));

    mvhline(0, 0, ' ', max_x);
    const char* izq = " SO // MENU INTERACTIVO";
    mvprintw(0, 0, "%s", izq);

    if (subtitulo && (int)strlen(subtitulo) + (int)strlen(izq) + 2 < max_x) {
        mvprintw(0, max_x - (int)strlen(subtitulo) - 2, "%s", subtitulo);
    }

    if (has_colors()) attroff(COLOR_PAIR(PAR_TITULO));
    attroff(A_BOLD);
}
static void dibujar_barra_inferior(int max_y, int max_x, bool permitir_escape) {
    if (max_y < 2) return;

    if (has_colors()) attron(COLOR_PAIR(PAR_ESTADO));
    mvhline(max_y - 1, 0, ' ', max_x);

    const char* ayuda = permitir_escape
        ? " [Flechas / 1-9] Mover-Elegir   [Enter] Abrir   [q / ESC] Regresar "
        : " [Flechas / 1-9] Mover-Elegir   [Enter] Abrir   [6] Salir ";

    mvprintw(max_y - 1, centrar_x(max_x, ayuda), "%s", ayuda);

    if (has_colors()) attroff(COLOR_PAIR(PAR_ESTADO));
}
int mostrar_menu(const char* titulo, const char* opciones[], int total_opciones, bool permitir_escape) {
    int seleccionada = 0;
    int tecla;

    while (true) {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        erase();
        dibujar_barra_superior(max_x, permitir_escape ? "SUBMENU" : "MENU PRINCIPAL");
        dibujar_barra_inferior(max_y, max_x, permitir_escape);
        refresh();

        int ancho_caja = max_x - 8;
        if (ancho_caja < 28) ancho_caja = max_x - 2;
        if (ancho_caja > 64) ancho_caja = 64;
        if (ancho_caja < 10) ancho_caja = max_x;

        int alto_caja = total_opciones + 5;
        int max_alto_util = max_y - 4;
        if (max_alto_util < 5) max_alto_util = 5;
        if (alto_caja > max_alto_util) alto_caja = max_alto_util;

        int pos_y = (max_y - alto_caja) / 2;
        int pos_x = (max_x - ancho_caja) / 2;
        if (pos_y < 1) pos_y = 1;
        if (pos_x < 0) pos_x = 0;

        WINDOW* win = newwin(alto_caja, ancho_caja, pos_y, pos_x);
        keypad(win, TRUE);
        box(win, 0, 0);

        int ancho_util = (ancho_caja > 4) ? ancho_caja - 4 : ancho_caja;
        wattron(win, A_BOLD);
        if (has_colors()) wattron(win, COLOR_PAIR(PAR_TITULO));
        mvwprintw(win, 1, 2 + centrar_x(ancho_util, titulo), "%s", titulo);
        if (has_colors()) wattroff(win, COLOR_PAIR(PAR_TITULO));
        wattroff(win, A_BOLD);

        if (ancho_caja > 2) {
            mvwhline(win, 2, 1, ACS_HLINE, ancho_caja - 2);
        }

        int fila_inicio = 3;
        int filas_visibles = alto_caja - 4;
        for (int i = 0; i < total_opciones && i < filas_visibles; i++) {
            int fila = fila_inicio + i;
            char etiqueta[180];
            snprintf(etiqueta, sizeof(etiqueta), " %s %d. %s",
                     (i == seleccionada) ? "▸" : " ",
                     i + 1,
                     opciones[i]);

            char fila_completa[256];
            snprintf(fila_completa, sizeof(fila_completa), "%-*.*s",
                     ancho_util, ancho_util, etiqueta);

            if (i == seleccionada) {
                wattron(win, A_BOLD);
                if (has_colors()) wattron(win, COLOR_PAIR(PAR_SELECCION));
                else wattron(win, A_REVERSE);
            }
            mvwprintw(win, fila, 2, "%s", fila_completa);

            if (i == seleccionada) {
                wattroff(win, A_BOLD);
                if (has_colors()) wattroff(win, COLOR_PAIR(PAR_SELECCION));
                else wattroff(win, A_REVERSE);
            }
        }

        wrefresh(win);
        int tecla = wgetch(win);
        delwin(win);

        if (tecla == KEY_RESIZE) {
            continue;
        } else if (tecla == KEY_UP) {
            seleccionada = (seleccionada - 1 + total_opciones) % total_opciones;
        } else if (tecla == KEY_DOWN) {
            seleccionada = (seleccionada + 1) % total_opciones;
        } else if (tecla == 10 || tecla == KEY_ENTER) {
            return seleccionada;
        } else if (tecla >= '1' && tecla <= '9') {
            int idx = tecla - '1';
            if (idx < total_opciones) {
                return idx;
            }
        } else if (permitir_escape && (tecla == 'q' || tecla == 'Q' || tecla == 27)) {
            return total_opciones - 1;
        }
    }
}

void mostrar_pantalla_tema(const char* tema) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    erase();
    dibujar_barra_superior(max_x, "DETALLE DEL MODULO");
    dibujar_barra_inferior(max_y, max_x, true);

    char msg[180];
    snprintf(msg, sizeof(msg), "Modulo seleccionado: %s", tema);
    const char* pie = "Presiona cualquier tecla para continuar...";
    int fila_centro = max_y / 2;
    if (fila_centro < 2) fila_centro = 2;

    attron(A_BOLD);
    mvprintw(fila_centro - 1, centrar_x(max_x, msg), "%s", msg);
    attroff(A_BOLD);
    mvprintw(fila_centro + 1, centrar_x(max_x, pie), "%s", pie);
    
    refresh();
    getch();
}

void menu_concurrencia() {
    const char* opciones_concurrencia[] = {
        "Semaforos",
        "Monitores",
        "Regresar"
    };
    int total = 3;

    while (true) {
        int eleccion = mostrar_menu("CONCURRENCIA", opciones_concurrencia, total,true);

        switch (eleccion) {
            case 0:
                mostrar_pantalla_tema("Concurrencia -> Semaforos");
                break;
            case 1:
                mostrar_pantalla_tema("Concurrencia -> Monitores");
                break;
            case 2:
                return; // Vuelve al menú principal
        }
    }
}

int main() {
    setlocale(LC_ALL, "");

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(PAR_SELECCION, COLOR_WHITE, COLOR_BLUE);
        init_pair(PAR_TITULO, COLOR_CYAN, COLOR_BLACK);
        init_pair(PAR_ESTADO, COLOR_BLACK, COLOR_WHITE);
    }

    const char* opciones_principales[] = {
        "Concurrencia",
        "Planificadores",
        "Gestion de archivos",
        "Gestion de memoria",
        "Dispositivos de E/S",
        "Salir"
    };
    int total_principales = 6;
    bool salir = false;

    while (!salir) {
        int eleccion = mostrar_menu("FUNDAMENTOS DE SISTEMAS OPERATIVOS", opciones_principales, total_principales,false);

        switch (eleccion) {
            case 0:
                menu_concurrencia();
                break;
            case 1:
                mostrar_pantalla_tema("Planificadores");
                break;
            case 2:
                mostrar_pantalla_tema("Gestion de archivos");
                break;
            case 3:
                mostrar_pantalla_tema("Gestion de memoria");
                break;
            case 4:
                mostrar_pantalla_tema("Dispositivos de E/S");
                break;
            case 5:
                salir = true;
                break;
        }
    }

    endwin();
    return 0;
}
