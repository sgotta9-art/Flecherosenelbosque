#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// tamanio maximo que puede tener el bosque
#define TAM_MAX 20
// hasta donde llega la flecha
#define DIST_FLECHA 5
// cuantos rounds son por partida
#define ROUNDS 3
// cuantos rounds hay que ganar
#define GANAR 2
// probabilidad de que salga un arbol
#define PROB_ARBOL 20

// lo que puede haber en cada celda
#define LIBRE '.'
#define ARBOL 'X'

// el tablero
char bosque[TAM_MAX][TAM_MAX];
int tam; // tamanio del bosque

// donde esta cada jugador
int fil1, col1;
int fil2, col2;

// cuantos rounds gano cada uno
int pts1, pts2;

// funciones
int pedirTam();
int pedirQuienEmpieza();
int hacerBosque();
int verBosque(int ultJug, int ultAcc);
int estaAdentro(int f, int c);
int mover(int *f, int *c, int df, int dc, int fr, int cr);
int disparar(int f, int c, int fr, int cr, int df, int dc);
int hacerTurno(int jug, int *uj, int *ua);
int hacerRound(int *turno);
int hacerPartida();

int main() {
    srand(time(NULL));

    printf("=== ARQUEROS EN EL BOSQUE ===\n\n");

    pts1 = 0;
    pts2 = 0;

    pedirTam();
    hacerPartida();

    return 0;
}

// le pido al usuario el tamanio y me fijo que este bien
int pedirTam() {
    do {
        printf("Tamanio del bosque (5 a %d): ", TAM_MAX);
        scanf("%d", &tam);
        if (tam < 5 || tam > TAM_MAX)
            printf("tiene que ser entre 5 y %d\n", TAM_MAX);
    } while (tam < 5 || tam > TAM_MAX);
    return 0;
}

// pregunto quien empieza
int pedirQuienEmpieza() {
    int op;
    printf("\nQuien empieza? 1 o 2: ");
    scanf("%d", &op);
    while (op != 1 && op != 2) {
        printf("solo 1 o 2: ");
        scanf("%d", &op);
    }
    return op;
}

// genero el bosque con arboles al azar
// el j1 arranca abajo a la izq y el j2 arriba a la der
int hacerBosque() {
    int i, j;

    fil1 = tam - 1; col1 = 0;
    fil2 = 0;       col2 = tam - 1;

    for (i = 0; i < tam; i++) {
        for (j = 0; j < tam; j++) {
            // donde estan los jugadores no puede haber arbol
            if ((i == fil1 && j == col1) || (i == fil2 && j == col2)) {
                bosque[i][j] = LIBRE;
            } else {
                if (rand() % 100 < PROB_ARBOL)
                    bosque[i][j] = ARBOL;
                else
                    bosque[i][j] = LIBRE;
            }
        }
    }
    return 0;
}

// muestro el tablero con los jugadores y el puntaje
int verBosque(int ultJug, int ultAcc) {
    int i, j;

    // letras de las columnas
    printf("\n   ");
    for (j = 0; j < tam; j++)
        printf(" %c", 'A' + j);
    printf("\n");

    for (i = 0; i < tam; i++) {
        printf("%2d ", i + 1);
        for (j = 0; j < tam; j++) {
            if (i == fil1 && j == col1)
                printf(" 1");
            else if (i == fil2 && j == col2)
                printf(" 2");
            else
                printf(" %c", bosque[i][j]);
        }
        printf("\n");
    }

    printf("\nRounds ganados -> J1: %d | J2: %d\n", pts1, pts2);

    // muestro que hizo el ultimo jugador
    if (ultJug != 0) {
        printf("ultima jugada: jugador %d ", ultJug);
        if (ultAcc == 1) {
            int fa = (ultJug == 1) ? fil1 : fil2;
            int ca = (ultJug == 1) ? col1 : col2;
            printf("se movio a %d-%c\n", fa + 1, 'A' + ca);
        } else if (ultAcc == 2) {
            printf("disparo\n");
        }
    }
    printf("\n");
    return 0;
}

// me fijo si la posicion esta dentro del tablero
int estaAdentro(int f, int c) {
    return f >= 0 && f < tam && c >= 0 && c < tam;
}

// muevo el jugador una casilla, retorna 1 si pudo moverse
int mover(int *f, int *c, int df, int dc, int fr, int cr) {
    int nf = *f + df;
    int nc = *c + dc;

    if (!estaAdentro(nf, nc)) {
        printf("no se puede, esta fuera del tablero\n");
        return 0;
    }
    if (bosque[nf][nc] == ARBOL) {
        printf("no se puede, hay un arbol\n");
        return 0;
    }
    if (nf == fr && nc == cr) {
        printf("no se puede, esta el rival\n");
        return 0;
    }

    *f = nf;
    *c = nc;
    return 1;
}

// disparo la flecha, retorna 1 si le dio al rival
int disparar(int f, int c, int fr, int cr, int df, int dc) {
    int paso;
    int fx = f;
    int cx = c;

    for (paso = 1; paso <= DIST_FLECHA; paso++) {
        fx += df;
        cx += dc;

        if (!estaAdentro(fx, cx))
            break;

        // si hay arbol la flecha no pasa
        if (bosque[fx][cx] == ARBOL) {
            printf("la flecha choco con un arbol en %d-%c\n", fx+1, 'A'+cx);
            break;
        }

        if (fx == fr && cx == cr) {
            printf("IMPACTO! le dio al rival!\n");
            return 1;
        }
    }

    printf("la flecha no llego\n");
    return 0;
}

// manejo el turno de un jugador
// primero se mueve con wasd despues dispara con wasd
int hacerTurno(int jug, int *uj, int *ua) {
    char tecla;
    int ok;
    int df, dc;
    int *mf, *mc, fr, cr;

    if (jug == 1) {
        mf = &fil1; mc = &col1;
        fr = fil2;  cr = col2;
    } else {
        mf = &fil2; mc = &col2;
        fr = fil1;  cr = col1;
    }

    *uj = jug;

    // primero muevo
    printf("Jugador %d en %d-%c\n", jug, *mf+1, 'A'+ *mc);
    printf("mover: W=arriba S=abajo A=izq D=der\n");

    ok = 0;
    do {
        printf("tecla: ");
        scanf(" %c", &tecla);

        if      (tecla=='w' || tecla=='W') { df=-1; dc= 0; }
        else if (tecla=='s' || tecla=='S') { df= 1; dc= 0; }
        else if (tecla=='a' || tecla=='A') { df= 0; dc=-1; }
        else if (tecla=='d' || tecla=='D') { df= 0; dc= 1; }
        else {
            printf("usa W A S D\n");
            continue;
        }

        ok = mover(mf, mc, df, dc, fr, cr);

    } while (!ok);

    *ua = 1;

    // ahora disparo
    printf("disparar: W=arriba S=abajo A=izq D=der\n");

    // actualizo rival por si se movio
    if (jug == 1) { fr = fil2; cr = col2; }
    else          { fr = fil1; cr = col1; }

    do {
        printf("tecla: ");
        scanf(" %c", &tecla);

        if      (tecla=='w' || tecla=='W') { df=-1; dc= 0; }
        else if (tecla=='s' || tecla=='S') { df= 1; dc= 0; }
        else if (tecla=='a' || tecla=='A') { df= 0; dc=-1; }
        else if (tecla=='d' || tecla=='D') { df= 0; dc= 1; }
        else {
            printf("usa W A S D\n");
            continue;
        }
        break;
    } while (1);

    *ua = 2;

    return disparar(*mf, *mc, fr, cr, df, dc);
}

// juego un round hasta que alguien impacte al otro
int hacerRound(int *turno) {
    int uj = 0, ua = 0;
    int gan;

    // bosque nuevo para cada round
    hacerBosque();

    printf("\n--- ROUND NUEVO ---\n");
    printf("J1: %d - J2: %d\n\n", pts1, pts2);

    while (1) {
        verBosque(uj, ua);

        if (hacerTurno(*turno, &uj, &ua)) {
            gan = *turno;
            if (gan == 1) pts1++;
            else          pts2++;

            verBosque(uj, ua);
            printf("gano el jugador %d este round!\n", gan);
            break;
        }

        // cambio de turno
        if (*turno == 1) *turno = 2;
        else             *turno = 1;
    }
    return 0;
}

// controlo la partida, 3 rounds o hasta que alguien llegue a 2
int hacerPartida() {
    int turno;
    int ronda = 1;

    turno = pedirQuienEmpieza();

    while (ronda <= ROUNDS && pts1 < GANAR && pts2 < GANAR) {
        printf("\n=== ROUND %d de %d ===\n", ronda, ROUNDS);
        hacerRound(&turno);
        ronda++;
    }

    printf("\n=== FIN ===\n");
    if (pts1 >= GANAR)
        printf("gano el jugador 1!\n");
    else
        printf("gano el jugador 2!\n");
    printf("resultado: J1 %d - J2 %d\n", pts1, pts2);

    return 0;
}