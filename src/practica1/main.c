#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Lista.h"

// strcuca
typedef struct {
    unsigned int matricula;
    char nombre[64];
    int semestres;
    float promedio;
} Alumno;

void* crearAlumno(unsigned int matricula, const char *nombre, int semestres, float promedio);
void imprimirAlumno(void *a);
int cmpMatricula(void *a, void *b);
int cmpNombre(void *a, void *b);
int cmpSemestres(void *a, void *b);
int cmpPromedio(void *a, void *b);

//mi main
int main(void) {
    Lista lista;
    lista.inicio = NULL;
    lista.cant = 0;
    lista.imprimir = &imprimirAlumno;
    lista.comparar = &cmpMatricula; 

    int opcion;
    do {
        printf("\n--->MENUu<---\n");
        printf("1. Registrar Alumno\n");
        printf("2. Desplegar Alumnos\n");
        printf("3. Reordenar\n");
        printf("4. Buscar Alumno\n");
        printf("5. Borrar Alumno\n");
        printf("6. Salir del programa\n");
        printf("Opcion: ");
        scanf("%d", &opcion);

        switch(opcion) {
            case 1: {
                unsigned int mat;
                char nombre[64];
                int sem;
                float prom;
               
                printf("Nombre: ");
                scanf(" %[^\n]", nombre);
                printf("Matricula: "); 
                scanf("%u", &mat);
                printf("Semestres: "); 
                scanf("%d", &sem);
                printf("Promedio: "); 
                scanf("%f", &prom);
                
                Alumno tmp;
                tmp.matricula = mat;
                if (buscarDato(lista, &tmp) != NULL) {
                    printf("La Matricula ya existe.\n");
                } else {
                    insertarEnPosicion(&lista, crearAlumno(mat, nombre, sem, prom), lista.cant);
                }
                break;
            }

            case 2:
                mostrarLista(lista);
                break;

            case 3: {
                int respuesta;
                printf("Reordenar por: \n1 =Matricula \n2=Nombre \n3=Semestres \n4=Promedio\n");
                scanf("%d", &respuesta);

                switch(respuesta) {
                    case 1: 
						lista.comparar = &cmpMatricula; 
					
					break;
                    case 2:
						lista.comparar = &cmpNombre;
						break;
                    case 3: 
						lista.comparar = &cmpSemestres; 
						break;
                    case 4: 
						lista.comparar = &cmpPromedio; 
						break;
                    default: 
                        printf("Opcion invalda \n");
                        break;
                }

                Lista aux;
                aux.inicio = NULL; 
                aux.cant = 0;
                aux.imprimir = lista.imprimir;
                aux.comparar = lista.comparar;

                for (Nodo *p = lista.inicio; p; p = p->sig) {
                    insertarOrdenado(&aux.inicio, p->dato, lista.comparar);
                }
				aux.cant++;
                lista = aux;
                break;
            }

            case 4: {
                int crit;
                printf("Buscar por: 1=Matricula  2=Nombre  3=Semestres  4=Promedio\n");
                scanf("%d", &crit);

                Alumno tmp;
                switch(crit) {
                    case 1:
                        printf("Matricula: "); 
                        scanf("%u", &tmp.matricula);
                        lista.comparar = &cmpMatricula;
                        break;
                    case 2:
                        printf("Nombre: "); 
                        scanf(" %[^\n]", tmp.nombre);
                        lista.comparar = &cmpNombre;
                        break;
                    case 3:
                        printf("Semestres: ");
                        scanf("%d", &tmp.semestres);
                        lista.comparar = &cmpSemestres;
                        break;
                    case 4:
                        printf("Promedio: "); 
                        scanf("%f", &tmp.promedio);
                        lista.comparar = &cmpPromedio;
                        break;
                    default:
                        printf("Criterio invalido.\n");
                        break;
                }

                void* encontrado = buscarDato(lista, &tmp);
                if (encontrado) 
					imprimirAlumno(encontrado);
					
				else printf("Alumno no encontrado.\n");
                break;
            }

            case 5: {
				Alumno tmp;
                unsigned int mat;
                printf("Matricula  borrar: "); 
                scanf("%u", &mat);
				tmp.matricula = mat;
                lista.comparar = &cmpMatricula;
                borrarDato(&lista, &tmp);
                break;
            }

            case 6:
                printf("Saliste del programa\n");
                borrarLista(&lista);
                break;

            default:
                printf("Opcion invalida\n");
        }

    } while (opcion != 6);

    return 0;
}


void* crearAlumno(unsigned int matricula, const char *nombre, int semestres, float promedio) {
    Alumno *nuevo = malloc(sizeof(Alumno));
    nuevo->matricula = matricula;
    strcpy(nuevo->nombre, nombre);
    nuevo->semestres = semestres;
    nuevo->promedio = promedio;
    return nuevo;
}

void imprimirAlumno(void *a) {
    Alumno *al = (Alumno*)a;
    printf(" Nombre: %s -> Matricula: %u -> Semestres: %d -> Prom: %.2f", al->nombre,al->matricula, al->semestres, al->promedio);
}

int cmpMatricula(void *a, void *b) {
    Alumno *al1 = (Alumno*)a, *al2 = (Alumno*)b;
    if (al1->matricula < al2->matricula) 
		return -1;
    if (al1->matricula > al2->matricula) 
		return 1;
    return 0;
}

int cmpNombre(void *a, void *b) {
    return strcmp(((Alumno*)a)->nombre, ((Alumno*)b)->nombre);
}

int cmpSemestres(void *a, void *b) {
    return ((Alumno*)a)->semestres - ((Alumno*)b)->semestres;
}

int cmpPromedio(void *a, void *b) {
    Alumno *al1 = (Alumno*)a, *al2 = (Alumno*)b;
    if (al1->promedio < al2->promedio) return -1;
    if (al1->promedio > al2->promedio) return 1;
    return 0;
}
