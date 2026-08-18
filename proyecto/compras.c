#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "compras.h"
#include "ventas.h"
#include "inventario.h"
#include "fecha.h"
extern struct productos* cabeza;
struct compra* cabezaCompra=NULL;
double costoAnt=0.0;
void comprarProductos(){
	char opcion;
	int n;
	char cambio;
	char entrada[4];
	bool valor;
    int clave, cantidad;
	double costo;
    int compraNum=generarNumCompra();
    struct productos* resultado;
    do{
    	printf("Existencias minimas de productos a buscar: \n");
    	scanf("%d", &n);
	}while(n<0||n>100);
    mostrarProductosPorExistencias(n);
    do{
        resultado = NULL;
        clave=0;
        costo=0.0;
        cantidad =0;
        //validacion de solo digitos
    	do{
			printf("Ingresa la clave del producto a comprar\n");
			scanf("%s", &entrada);								//Se lee la clave del elemento a modificar
			valor=valida(entrada);								//funcion valida que devuelve true si es una letra
		}while(valor==true);
		clave=atoi(entrada);
        resultado=buscarProductoPorClave(clave);
        if (resultado == NULL){
            printf("Producto no encontrado\n");
        }
        else {
                printf("Cantidad a comprar:\n");
                scanf("%d",&cantidad);
                resultado->existencias=resultado->existencias+cantidad;
                printf("¿El costo cambio?s/n\n");
                fflush(stdin);
                scanf("%c", &cambio);
                if(cambio=='s'||cambio=='S'){
                	printf("Costo anterior: %lf\n", resultado->costo);
                	costoAnt=resultado->costo;
                	printf("Costo nuevo: ");
                	scanf("%lf", &costo);
                	resultado->costo=costo;
                	printf("\nCosto actualizado\n\n");
                	mostrarProductoPorClave(clave);
				}
				else{
					printf("Costo anterior: %lf\n", resultado->costo);
                	costoAnt=resultado->costo;
                	costo=resultado->costo;
                	resultado->costo=costo;
                	printf("\nEl costo no ha cambiado\n\n");
                	mostrarProductoPorClave(clave);
				}
                printf("Se actualizaron las existencias a %d\n\n", resultado->existencias);
            	agregarCompra(clave,cantidad,costo,compraNum);
            	printf("¿Deseas agregar otro instrumento a la compra?s/n\n");
            	fflush(stdin);
            	scanf("%c",&opcion);
        }
	}while (opcion=='s'||opcion=='S');
    generarTicketCompra();
    mostrarticketCompra();
}

int generarNumCompra(){
    unsigned int num;
    srand(time(NULL));
    num=rand()%__INT_MAX__;
}

void agregarCompra(int clave,int cantidad,double costo, int compraNum){
    int fechaCompra[]={0,0,0};
    struct compra* nuevo = (struct compra*) malloc(sizeof(struct compra));
    struct compra* actual = cabezaCompra;
    nuevo->canComprada=cantidad;
    obtenerFecha(fechaCompra);
    nuevo->dia=fechaCompra[0];
    nuevo->mes=fechaCompra[1];
    nuevo->anio=fechaCompra[2];
    nuevo->numCompra=compraNum;
    nuevo->clave=clave;
    nuevo->costo=costo;
    nuevo->siguiente=NULL;
    if (cabezaCompra==NULL){
        cabezaCompra = nuevo;
    }else {
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
    }
    printf("Producto de compra agregado con éxito\n");
}

void mostrarticketCompra(){
    char linea[50];
    FILE *ticket;
    ticket = fopen("ticketCompra.txt","r+");
    if (ticket == NULL){
        printf("Error al abrir el archivo\n");
    }else{
        while( fgets ( linea, 50, ticket ) != NULL ){
            printf("%s",linea);
        }
    }
    fclose(ticket);
}

void generarTicketCompra(){
    int totalPz=0;
    double total=0;
    FILE *ticket;
    struct compra* actual = cabezaCompra;
    struct productos* resultado;
    ticket = fopen("ticketCompra.txt","w");
    if(ticket == NULL){
        printf("Error al abrir el archivo\n");
    }else if(actual == NULL){
        printf("Error: carrito vacio\n");
    }else{
		printf("Guardando el ticket...\n");
        fprintf(ticket,"\n");
        fprintf(ticket,"+-------------------------------------------------------+\n");
        fprintf(ticket,"|                       ticket                      |\n");
        fprintf(ticket,"|Fecha %d/%d/%d   compra#:%d\n",actual->dia,actual->mes,actual->anio,actual->numCompra);
        fprintf(ticket,"|producto            |cantidad|costo      |costo nuevo  |\n");
        while (actual != NULL) {
            resultado=buscarProductoPorClave(actual->clave);
            fprintf(ticket,"|%20s|",resultado->nombre);
            fprintf(ticket,"%5d pz|",actual->canComprada);
            fprintf(ticket,"$%-.2f|\n",costoAnt);
            fprintf(ticket,"$%-7.2f|\n",actual->costo);
            total=total+actual->canComprada*actual->costo;
            totalPz=totalPz+actual->canComprada;
            actual = actual->siguiente;
        }
        fprintf(ticket,"+-------------------------+--------+------------------+\n");
        fprintf(ticket,"|                  subtotal %d pz   |$%.2f|\n",totalPz,total);
        fprintf(ticket,"|                    IVA  16%c      |$%.2f|\n",37,total*0.16);
        total=total+total*0.16;
        fprintf(ticket,"|                             Total:|$%.2f|\n",total);
        fprintf(ticket,"+-----------------------------------------------------+\n");
        printf("Ticket generado con éxito\n");
    }
    fclose(ticket);
}

void borrarTicketCompra(){
	    while (cabezaCompra->siguiente!=NULL){
        struct compra* actual = cabezaCompra;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        free(actual);
    }
    free(cabezaCompra);
}



