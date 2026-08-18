#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "ventas.h"
#include "inventario.h"
#include "fecha.h"
extern struct productos* cabeza;
struct  venta* cabezaVenta= NULL;

void venderProductos(){
    int opcion=0;
    int clave,cantidad;
    char entrada[4];
    bool valor;
    int ventaNum=generarNumVenta();
    struct productos* resultado;
    mostrarProductosPorCategoriaYTipo();
    do{
        resultado = NULL;
        clave=0;
        cantidad =0;
    	do{
			printf("Ingresa la clave del producto a vender\n");
			scanf("%s", &entrada);								//Se lee la clave del elemento a modificar
			valor=valida(entrada);								//funcion valida que devuelve true si es una letra
		}while(valor==true);
		clave=atoi(entrada);
        resultado=buscarProductoPorClave(clave);
        if (resultado == NULL){
            printf("Producto no encontrado");
        }
        else if(resultado->existencias <= 0){
            printf("Producto sin existencias");
        } else {
            do{
                printf("Cantidad a comprar:");
                scanf("%d",&cantidad);
                if (cantidad > resultado->existencias){
                    printf("solo hay %d existencias\n",resultado->existencias);
                }
            } while (cantidad > resultado->existencias);
            quitarExistencias(clave,cantidad);
            agregarVenta(clave,cantidad,ventaNum);
            printf("¿Deseas agregar otro instrumento a la venta?\n1)si\n0)no\n");
            fflush(stdin);
            scanf("%d",&opcion);
        }
        
	}while (opcion!=0);
    generarTicket();
    mostarticket();
    fflush(stdin);
}

void agregarVenta(int clave,int cantidad,int ventaNum){
    int fechaVenta[]={0,0,0};
    struct venta* nuevo = (struct venta*) malloc(sizeof(struct venta));
    struct venta* actual = cabezaVenta;
    nuevo->canVendida=cantidad;
    obtenerFecha(fechaVenta);
    nuevo->dia=fechaVenta[0];
    nuevo->mes=fechaVenta[1];
    nuevo->anio=fechaVenta[2];
    nuevo->numVenta=ventaNum;
    nuevo->clave=clave;
    nuevo->siguiente=NULL;
    if (cabezaVenta==NULL){
        cabezaVenta = nuevo;
    }else {
    while (actual->siguiente != NULL) {
        actual = actual->siguiente;
    }
    actual->siguiente = nuevo;
    }
    printf("Producto agregado a la venta con éxito\n");
}

int generarNumVenta(){
    unsigned int num;
    srand(time(NULL));
    num=rand()%__INT_MAX__;
}

void mostarticket(){
    char linea[50];
    FILE *ticket;
    ticket = fopen("ticket.txt","r+");
    if (ticket == NULL){
        printf("Error al abrir el archivo\n");
    }else{
        while( fgets ( linea, 50, ticket ) != NULL ){
            printf("%s",linea);
        }
    }
    fclose(ticket);
}

void generarTicket(){
    int totalPz=0;
    double total=0;
    FILE *ticket;
    struct venta* actual = cabezaVenta;
    struct productos* resultado;
    ticket = fopen("ticket.txt","w");
    if(ticket == NULL){
        printf("Error al abrir el archivo\n");
    }else if(actual == NULL){
        printf("Error: carrito vacio\n");
    }else{
		printf("Guardando el ticket...\n");
        fprintf(ticket,"\n");
        fprintf(ticket,"+----------------------------------------------+\n");
        fprintf(ticket,"|                    ticket                    |\n");
        fprintf(ticket,"|Fecha %d/%d/%d   venta#:%d\n",actual->dia,actual->mes,actual->anio,actual->numVenta);
        fprintf(ticket,"|producto                 |cantidad|precio     |\n");
        while (actual != NULL) {
            resultado=buscarProductoPorClave(actual->clave);
            fprintf(ticket,"|%25s|",resultado->nombre);
            fprintf(ticket,"%5d pz|",actual->canVendida);
            fprintf(ticket,"$%-.2f|\n",resultado->precio);

            total=total+actual->canVendida*resultado->precio;
            totalPz=totalPz+actual->canVendida;
            actual = actual->siguiente;
        }
        fprintf(ticket,"+-------------------------+--------+-----------+\n");
        fprintf(ticket,"|                  subtotal %d pz   |$%.2f|\n",totalPz,total);
        fprintf(ticket,"|                    IVA  16%c      |$%.2f|\n",37,total*0.16);
        total=total+total*0.16;
        fprintf(ticket,"|                              Total:|$%.2f|\n",total);
        fprintf(ticket,"+----------------------------------------------+\n");
        printf("Ticket generado con éxito\n");
    }
    fclose(ticket);
}

void borrarticket(){
    while (cabezaVenta->siguiente!=NULL){
        struct venta* actual = cabezaVenta;
        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }
        free(actual);
    }
    free(cabezaVenta);
}
