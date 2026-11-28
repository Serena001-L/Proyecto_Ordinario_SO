#include <ncurses.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>

// Función reutilizable para mostrar un menú centrado y devolver el índice elegido
int mostrar_menu(const char* titulo, const char* opciones[], int total_opciones) {
    int seleccionada = 0;
    int tecla;

    while (true) {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        clear();

        // Título centrado
        mvprintw(max_y / 2 - (total_opciones / 2) - 3, (max_x - (int)strlen(titulo)) / 2, "%s", titulo);

        // Dibujar opciones
        for (int i = 0; i < total_opciones; i++) {
            int fila = (max_y / 2) - (total_opciones / 2) + i;
            int col = (max_x - (int)strlen(opciones[i])) / 2;

            if (i == seleccionada) {
                if (has_colors()) {
                    attron(COLOR_PAIR(1) | A_BOLD);
                } else {
                    attron(A_REVERSE | A_BOLD);
                }
                mvprintw(fila, col, "%s", opciones[i]);
                if (has_colors()) {
                    attroff(COLOR_PAIR(1) | A_BOLD);
                } else {
                    attroff(A_REVERSE | A_BOLD);
                }
            } else {
                mvprintw(fila, col, "%s", opciones[i]);
            }
        }

        // Instrucción inferior
        const char* inst = "Usa las flechas (Arriba/Abajo) y presiona Enter";
        mvprintw(max_y - 2, (max_x - (int)strlen(inst)) / 2, "%s", inst);

        refresh();

        tecla = getch();

        switch (tecla) {
            case KEY_UP:
                seleccionada--;
                if (seleccionada < 0) {
                    seleccionada = total_opciones - 1;
                }
                break;
            case KEY_DOWN:
                seleccionada++;
                if (seleccionada >= total_opciones) {
                    seleccionada = 0;
                }
                break;
            case 10: // Enter ('\n')
            case KEY_ENTER:
                return seleccionada;
            default:
                break;
        }
    }
}

void mostrar_pantalla_tema(const char* tema) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    clear();
    char msg[128];
    snprintf(msg, sizeof(msg), "Modulo seleccionado: %s", tema);
    const char* pie = "Presiona cualquier tecla para continuar...";

    mvprintw(max_y / 2, (max_x - (int)strlen(msg)) / 2, "%s", msg);
    mvprintw(max_y / 2 + 2, (max_x - (int)strlen(pie)) / 2, "%s", pie);
    refresh();
    getch();
}

void menu_concurrencia() {
    const char* opciones_concurrencia[] = {
        "1.- Semaforos",
        "2.- Monitores",
        "3.- Regresar"
    };
    int total = 3;

    while (true) {
        int eleccion = mostrar_menu("--- CONCURRENCIA ---", opciones_concurrencia, total);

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
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);

    if (has_colors()) {
        start_color();
        init_pair(1, COLOR_WHITE, COLOR_BLUE);
    }

    const char* opciones_principales[] = {
        "1.- Concurrencia",
        "2.- Planificadores",
        "3.- Gestion de archivos",
        "4.- Gestion de memoria",
        "5.- Dispositivos de E/S",
        "6.- Salir"
    };
    int total_principales = 6;

    while (true) {
        int eleccion = mostrar_menu("--- FUNDAMENTOS DE SISTEMAS OPERATIVOS ---", opciones_principales, total_principales);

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
                goto salir_programa;
        }
    }

salir_programa:
    endwin();
    return 0;
}
