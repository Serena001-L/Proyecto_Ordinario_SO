
#include <ncurses.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define NUM_OPCIONES 6
#define NUM_PLANIFICADORES 5
#define MENU_ALTO 16
#define MENU_ANCHO 50

// Opciones del menu principal
char *opciones[NUM_OPCIONES] = {
    "Concurrencia",
    "Planificadores",
    "Gestion de archivos",
    "Gestion de memoria",
    "Dispositivos E/S",
    "Salir"
};

// Opciones de planificadores
char *planificadores[NUM_PLANIFICADORES] = {
    "FCFS",
    "SJF",
    "Round Robin",
    "SRTF",
    "Regresar"
};

typedef struct {
    int id;
    int rafaga;
    int espera;
} Proceso;


// ==========================================
// FUNCION PARA MOSTRAR EL MENU
// ==========================================

void dibujar_menu(WINDOW *menu, char **items,
                  int cantidad, int seleccion,
                  const char *titulo) {

    werase(menu);
    box(menu, 0, 0);

    wattron(menu, COLOR_PAIR(3) | A_BOLD);
    mvwprintw(menu, 2, 13, "SISTEMA OPERATIVO");
    wattroff(menu, COLOR_PAIR(3) | A_BOLD);

    mvwprintw(menu, 3, 10, "%s", titulo);
    mvwhline(menu, 4, 2, ACS_HLINE, 46);

    for (int i = 0; i < cantidad; i++) {

        if (i == seleccion) {
            wattron(menu, COLOR_PAIR(1) | A_BOLD);
            mvwprintw(menu, 6 + i, 10, "> %-25s", items[i]);
            wattroff(menu, COLOR_PAIR(1) | A_BOLD);
        } else {
            wattron(menu, COLOR_PAIR(2));
            mvwprintw(menu, 6 + i, 10, "  %-25s", items[i]);
            wattroff(menu, COLOR_PAIR(2));
        }
    }

    mvwprintw(menu, 14, 5, "Usa ARRIBA/ABAJO y ENTER");

    wrefresh(menu);
}


// ==========================================
// ALGORITMO FCFS
// ==========================================

void ejecutar_fcfs() {

    Proceso p[] = {
        {1, 10, 0},
        {2, 10, 0},
        {3, 10, 0}
    };

    int n = 3;
    float total_espera = 0;
    int tiempo_actual = 0;

    clear();

    mvprintw(2, 10, "==========================================");
    mvprintw(3, 10, "       ALGORITMO FCFS");
    mvprintw(4, 10, "==========================================");

    mvprintw(6, 5,
        "Orden de llegada: P1 (10ms), P2 (10ms), P3 (10ms)");

    refresh();

    for (int i = 0; i < n; i++) {

        mvprintw(9, 5,
            "[Presiona ENTER para cargar el proceso P%d a la CPU]",
            p[i].id);

        refresh();

        int tecla;

        do {
            tecla = getch();
        } while (tecla != '\n' && tecla != '\r' &&
                 tecla != KEY_ENTER);

        p[i].espera = tiempo_actual;

        clear();

        mvprintw(2, 10, "       EJECUCION FCFS");

        mvprintw(5, 5,
            "> [Tiempo %d ms] P%d obtiene la CPU.",
            tiempo_actual, p[i].id);

        mvprintw(7, 5,
            "> Ejecutando P%d por %d ms...",
            p[i].id, p[i].rafaga);

        tiempo_actual += p[i].rafaga;

        total_espera += p[i].espera;

        mvprintw(9, 5,
            "> [Tiempo %d ms] P%d termina su ejecucion.",
            tiempo_actual, p[i].id);

        mvprintw(11, 5,
            "> Tiempo que P%d paso esperando: %d ms",
            p[i].id, p[i].espera);

        refresh();
        getch();

        clear();
    }

    mvprintw(3, 10, "==========================================");
    mvprintw(4, 10, "             RESUMEN FINAL");
    mvprintw(5, 10, "==========================================");

    mvprintw(8, 10,
        "Tiempo de espera promedio: %.2f ms",
        total_espera / n);

    mvprintw(11, 10,
        "Tiempo total de ejecucion: %d ms",
        tiempo_actual);

    mvprintw(14, 10,
        "Presiona una tecla para regresar...");

    refresh();
    getch();
}


// ==========================================
// FUNCION PARA EL MENU DE PLANIFICADORES
// ==========================================

void menu_planificadores() {

    int seleccion = 0;
    int tecla;

    while (1) {

        clear();

        int alto, ancho;
        getmaxyx(stdscr, alto, ancho);

        if (alto < MENU_ALTO || ancho < MENU_ANCHO) {
            mvprintw(0, 0,
                "Aumenta el tamano de la terminal.");
            refresh();
            getch();
            continue;
        }

        int inicio_y = (alto - MENU_ALTO) / 2;
        int inicio_x = (ancho - MENU_ANCHO) / 2;

        WINDOW *menu = newwin(
            MENU_ALTO,
            MENU_ANCHO,
            inicio_y,
            inicio_x
        );

        keypad(menu, TRUE);

        dibujar_menu(
            menu,
            planificadores,
            NUM_PLANIFICADORES,
            seleccion,
            "MENU DE PLANIFICADORES"
        );

        tecla = wgetch(menu);

        delwin(menu);

        switch (tecla) {

            case KEY_UP:
                seleccion--;

                if (seleccion < 0)
                    seleccion = NUM_PLANIFICADORES - 1;

                break;

            case KEY_DOWN:
                seleccion++;

                if (seleccion >= NUM_PLANIFICADORES)
                    seleccion = 0;

                break;

            case 10:
            case 13:
            case KEY_ENTER:

                switch (seleccion) {

                    case 0:
                        // FCFS
                        ejecutar_fcfs();
                        break;

                    case 1:
                        clear();
                        mvprintw(5, 10,
                            "ALGORITMO SJF");
                        mvprintw(7, 10,
                            "Pendiente de implementar.");
                        mvprintw(10, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 2:
                        clear();
                        mvprintw(5, 10,
                            "ALGORITMO ROUND ROBIN");
                        mvprintw(7, 10,
                            "Pendiente de implementar.");
                        mvprintw(10, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 3:
                        clear();
                        mvprintw(5, 10,
                            "ALGORITMO SRTF");
                        mvprintw(7, 10,
                            "Pendiente de implementar.");
                        mvprintw(10, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 4:
                        return;
                }

                break;
        }
    }
}


// ==========================================
// MENU PRINCIPAL
// ==========================================

void mostrar_menu() {

    int seleccion = 0;
    int tecla;

    while (1) {

        clear();

        int alto, ancho;
        getmaxyx(stdscr, alto, ancho);

        if (alto < MENU_ALTO || ancho < MENU_ANCHO) {
            mvprintw(0, 0,
                "Aumenta el tamano de la terminal.");
            refresh();

            tecla = getch();

            if (tecla == 'q' || tecla == 27)
                return;

            continue;
        }

        int inicio_y = (alto - MENU_ALTO) / 2;
        int inicio_x = (ancho - MENU_ANCHO) / 2;

        WINDOW *menu = newwin(
            MENU_ALTO,
            MENU_ANCHO,
            inicio_y,
            inicio_x
        );

        keypad(menu, TRUE);

        dibujar_menu(
            menu,
            opciones,
            NUM_OPCIONES,
            seleccion,
            "Menu principal"
        );

        tecla = wgetch(menu);

        delwin(menu);

        switch (tecla) {

            case KEY_UP:
                seleccion--;

                if (seleccion < 0)
                    seleccion = NUM_OPCIONES - 1;

                break;

            case KEY_DOWN:
                seleccion++;

                if (seleccion >= NUM_OPCIONES)
                    seleccion = 0;

                break;

            case 10:
            case 13:
            case KEY_ENTER:

                switch (seleccion) {

                    case 0:
                        clear();
                        mvprintw(5, 10,
                            "Modulo de Concurrencia");
                        mvprintw(8, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 1:
                        menu_planificadores();
                        break;

                    case 2:
                        clear();
                        mvprintw(5, 10,
                            "Modulo de Gestion de archivos");
                        mvprintw(8, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 3:
                        clear();
                        mvprintw(5, 10,
                            "Modulo de Gestion de memoria");
                        mvprintw(8, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 4:
                        clear();
                        mvprintw(5, 10,
                            "Modulo de Dispositivos E/S");
                        mvprintw(8, 10,
                            "Presiona una tecla para regresar.");
                        refresh();
                        getch();
                        break;

                    case 5:
                        return;
                }

                break;
        }
    }
}


// ==========================================
// FUNCION PRINCIPAL
// ==========================================

int main() {

    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        use_default_colors();

        init_pair(1, COLOR_WHITE, COLOR_BLUE);
        init_pair(2, COLOR_YELLOW, -1);
        init_pair(3, COLOR_CYAN, -1);
    }

    mostrar_menu();

    endwin();

    return 0;
}


