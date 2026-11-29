#include <ncurses.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <locale.h>

// Función reutilizable para mostrar un menú centrado y devolver el índice elegido
static int centrar_x(int max_x, const char* texto) {
    int len = (int)strlen(texto);
    return (max_x > len) ? (max_x - len) / 2 : 0;
}
int mostrar_menu(const char* titulo, const char* opciones[], int total_opciones, bool permitir_escape) {
    int seleccionada = 0;
    int tecla;

    while (true) {
        int max_y, max_x;
        getmaxyx(stdscr, max_y, max_x);

        // [CAMBIO] Antes usabas clear(); erase() suele parpadear menos
        erase();

        // [CAMBIO] Calculo de fila base protegido para ventanas pequenas
        int fila_base = (max_y / 2) - (total_opciones / 2);
        if (fila_base < 2) {
            fila_base = 2;
        }

        // [CAMBIO] Titulo centrado usando centrar_x()
        mvprintw(fila_base - 2, centrar_x(max_x, titulo), "%s", titulo);

        // Dibujar opciones
        for (int i = 0; i < total_opciones; i++) {
            int fila = fila_base + i;
            if (fila >= max_y - 2) { // [NUEVO] Evita escribir sobre la instruccion inferior
                break;
            }

            // [CAMBIO] Se anadio el indicador '>' a la opcion seleccionada
            char linea[160];
            snprintf(linea, sizeof(linea), "%s %s", (i == seleccionada) ? ">" : " ", opciones[i]);
            int col = centrar_x(max_x, linea);

            if (i == seleccionada) {
                if (has_colors()) {
                    attron(COLOR_PAIR(1) | A_BOLD);
                } else {
                    attron(A_REVERSE | A_BOLD);
                }
                mvprintw(fila, col, "%s", linea);
                if (has_colors()) {
                    attroff(COLOR_PAIR(1) | A_BOLD);
                } else {
                    attroff(A_REVERSE | A_BOLD);
                }
            } else {
                mvprintw(fila, col, "%s", linea);
            }
        }

        // [CAMBIO] Instruccion inferior actualizada con atajos numericos y regreso
        const char* inst = permitir_escape
            ? "Usa flechas o 1-9, Enter para elegir, q/ESC para regresar"
            : "Usa flechas o 1-9 y presiona Enter";
        if (max_y > 1) {
            mvprintw(max_y - 2, centrar_x(max_x, inst), "%s", inst);
        }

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
            // [NUEVO] Seleccion directa con teclas numericas '1' a '9'
            case '1': case '2': case '3':
            case '4': case '5': case '6':
            case '7': case '8': case '9': {
                int idx = tecla - '1';
                if (idx < total_opciones) {
                    return idx;
                }
                break;
            }
            // [NUEVO] Regresar con 'q', 'Q' o ESC (27) cuando permitir_escape es true
            case 'q':
            case 'Q':
            case 27:
                if (permitir_escape) {
                    return total_opciones - 1;
                }
                break;
            default:
                break;
        }
    }
}

void mostrar_pantalla_tema(const char* tema) {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    erase();
    char msg[160];
    snprintf(msg, sizeof(msg), "Modulo seleccionado: %s", tema);
    const char* pie = "Presiona cualquier tecla para continuar...";

    mvprintw(max_y / 2, centrar_x(max_x, msg), "%s", msg);
    mvprintw(max_y / 2 + 2, centrar_x(max_x, pie), "%s", pie);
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
        int eleccion = mostrar_menu("--- CONCURRENCIA ---", opciones_concurrencia, total,true);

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
        init_pair(1, COLOR_WHITE, COLOR_BLUE);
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
        int eleccion = mostrar_menu("--- FUNDAMENTOS DE SISTEMAS OPERATIVOS ---", opciones_principales, total_principales,false);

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
