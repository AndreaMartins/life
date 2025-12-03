#include <unistd.h>
#include <stdlib.h>

/* ---------------------------------------------
   Devuelve el estado de una celda (1 viva, 0 muerta)
   Si la celda está fuera del tablero, devuelve 0
----------------------------------------------*/
int get_cell(char *board, int w, int h, int x, int y)
{
    if (x < 0 || y < 0 || x >= w || y >= h)
        return 0;  // Fuera del tablero → considerada muerta
    return board[y * w + x];  // Valor de la celda
}

/* ---------------------------------------------
   Calcula la siguiente generación del tablero
   Aplicando las reglas del Game of Life
----------------------------------------------*/
char *next_generation(char *board, int w, int h)
{
    // Crear un tablero nuevo vacío
    char *new = calloc(w * h, 1);
    if (!new)
        return NULL;

    // Recorremos todas las celdas
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
        {
            int alive = board[y * w + x]; // Estado actual de la celda
            int neighbors = 0;

            // Contar los 8 vecinos alrededor de la celda
            neighbors += get_cell(board, w, h, x-1, y-1);
            neighbors += get_cell(board, w, h, x,   y-1);
            neighbors += get_cell(board, w, h, x+1, y-1);
            neighbors += get_cell(board, w, h, x-1, y);
            neighbors += get_cell(board, w, h, x+1, y);
            neighbors += get_cell(board, w, h, x-1, y+1);
            neighbors += get_cell(board, w, h, x,   y+1);
            neighbors += get_cell(board, w, h, x+1, y+1);

            // Aplicar las reglas del Game of Life
            if (alive) // Celda viva
                new[y * w + x] = (neighbors == 2 || neighbors == 3);
            else       // Celda muerta
                new[y * w + x] = (neighbors == 3);
        }
    }
    return new; // Retorna el tablero siguiente
}

/* ---------------------------------------------
   Imprime el tablero final en stdout
   'O' → celda viva
   ' ' → celda muerta
----------------------------------------------*/
void print_board(char *board, int w, int h)
{
    for (int y = 0; y < h; y++)
    {
        for (int x = 0; x < w; x++)
            putchar(board[y * w + x] ? 'O' : ' '); // Elegir caracter según celda
        putchar('\n'); // Salto de línea al final de cada fila
    }
}

int main(int ac, char **av)
{
    if (ac != 4) // Revisar que se pasen los 3 argumentos
        return 1;

    int w = atoi(av[1]); // Ancho del tablero
    int h = atoi(av[2]); // Alto del tablero
    int it = atoi(av[3]); // Número de iteraciones del Game of Life

    // Crear tablero vacío
    char *board = calloc(w * h, 1);
    if (!board)
        return 1;

    // Posición inicial del lápiz
    int pen_down = 0; // 0 = arriba, 1 = abajo
    int x = 0, y = 0; // Coordenadas iniciales (0,0)

    char buf[1024]; // Buffer para leer stdin
    int r;

    // -------------------------------
    // Leer comandos hasta EOF
    // -------------------------------
    while ((r = read(0, buf, 1024)) > 0) // read devuelve >0 mientras haya datos
    {
        for (int i = 0; i < r; i++)
        {
            char c = buf[i]; // Comando actual

            if (c == 'x')                 // Cambiar estado del lápiz
                pen_down = !pen_down;     // Alterna arriba/abajo
            else if (c == 'w' && y > 0)  // Mover arriba
                y--;
            else if (c == 's' && y < h - 1) // Mover abajo
                y++;
            else if (c == 'a' && x > 0)  // Mover izquierda
                x--;
            else if (c == 'd' && x < w - 1) // Mover derecha
                x++;

            // Si el lápiz está abajo, dibujar celda viva
            if (pen_down)
                board[y * w + x] = 1;
        }
    }

    // -------------------------------
    // Aplicar las iteraciones del Game of Life
    // -------------------------------
    while (it--)
    {
        char *new = next_generation(board, w, h); // Calcula siguiente generación
        free(board);  // Liberar memoria del tablero viejo
        board = new;  // Reemplazar por el nuevo
    }

    // -------------------------------
    // Imprimir el tablero final
    // -------------------------------
    print_board(board, w, h);

    free(board); // Liberar memoria final
    return 0;
}

