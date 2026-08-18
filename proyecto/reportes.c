#include <stdio.h>
#include "reportes.h"
#include "inventario.h"
#include "fecha.h"
#include "ventas.h"
#include "compras.h"
extern struct productos* cabeza;
extern struct venta* cabezaVenta;
extern struct compra* cabezaCompra;

void mostarReporte(char* nombreReporte){
    char linea[50];
    FILE *archivoReporte;
    archivoReporte = fopen(nombreReporte,"r+");
    if (archivoReporte == NULL){
        printf("Error al abrir el archivo\n");
    }else{
        while( fgets ( linea, 50, archivoReporte ) != NULL ){
            printf("%s",linea);
        }
    }
    fclose(archivoReporte);
}

void guardarReporteInv(){
    int total=0;
    int fechaReporte[]={0,0,0};
    obtenerFecha(fechaReporte);
    FILE *archivoReporte;
    struct productos* actual = cabeza;
    archivoReporte = fopen("ReporteInventario.txt","w+");
    if(archivoReporte == NULL){
        printf("Error al abrir el archivo\n");
    }else if(actual->siguiente == NULL){
        printf("Error: inventario vacio\n");
    }else{
		printf("Guardando el reporte...\n");
        fprintf(archivoReporte,"\n");
        fprintf(archivoReporte,"+--------------------------------------------------------------------------+\n");
        fprintf(archivoReporte,"|                                   Reporte                                |\n");
        fprintf(archivoReporte,"| Fecha: %d/%d/%d                                |\n",fechaReporte[0],fechaReporte[1],fechaReporte[2]);
        fprintf(archivoReporte,"+Clave+   Tipo    + Categoria  + Nombre +  Costo   +  Precio   +Existencias+\n");
        while (actual != NULL) { 
            fprintf(archivoReporte,"|%-5d|",actual->clave);
            fprintf(archivoReporte,"%-11s|",actual->tipo);
            fprintf(archivoReporte,"%-12s|",actual->categoria);
            fprintf(archivoReporte,"%-8.8s|",actual->nombre);
            fprintf(archivoReporte,"%-10.2f|",actual->costo);
            fprintf(archivoReporte,"%-11.2f|",actual->precio);
            fprintf(archivoReporte,"%-3d|\n",actual->existencias);
            total=total+actual->existencias;
            actual = actual->siguiente;
        }
        fprintf(archivoReporte,"+-----+-----------+------------+--------+----------+-----------+----------+\n");
        fprintf(archivoReporte,"+                                                 total de existencias:%d|\n",total);
        fprintf(archivoReporte,"|                            fin reporte                                  |\n");
        fprintf(archivoReporte,"+-------------------------------------------------------------------------+\n");
        printf("Reporte generado con éxito\n");
    }
    fclose(archivoReporte);
}

void guardarReporteVenta(){
    double totalP=0.00;
    FILE *archivoReporte;
    struct venta* actual = cabezaVenta;
    archivoReporte = fopen("ReporteVenta.txt","a");
    if(archivoReporte == NULL){
        printf("Error al abrir el archivo\n");
    }else if(actual==NULL){
        printf("Error: no hay productos vendidos\n");
    }else{
		printf("Guardando el reporte...\n");
        fprintf(archivoReporte,"\n");
        fprintf(archivoReporte,"|                            Reporte Ventas                                |\n");
        fprintf(archivoReporte,"| Fecha: %d/%d/%d                                |\n",actual->dia,actual->mes,actual->anio);
        fprintf(archivoReporte,"+Clave+   Tipo    + Categoria  + Nombre +  Costo   +  Precio   +pzs vendidas+total+\n");
        while (actual != NULL) {
        struct productos* resultado;
        resultado=buscarProductoPorClave(actual->clave);
        fprintf(archivoReporte,"|%d",actual->clave);
        fprintf(archivoReporte,"|%-11s|",resultado->tipo);
        fprintf(archivoReporte,"%-12s|",resultado->categoria);
        fprintf(archivoReporte,"%-8.8s|",resultado->nombre);
        fprintf(archivoReporte,"%-10.2f|",resultado->costo);
        fprintf(archivoReporte,"%-11.2f|",resultado->precio);
        fprintf(archivoReporte,"%5d pz|",actual->canVendida);
        totalP=actual->canVendida*resultado->precio;
        fprintf(archivoReporte,"$%-.2f|\n",totalP);
        actual = actual->siguiente;
	}
    }
    //cierra el archivo para liberar la memoria ocupada.
    fclose(archivoReporte);
}

void guardarReporteCompra(){
    double totalP=0.00;
    FILE *archivoReporte;
    struct compra* actual = cabezaCompra;
    archivoReporte = fopen("ReporteCompra.txt","a");
    if(archivoReporte == NULL){
        printf("Error al abrir el archivo\n");
    }else if(actual==NULL){
        printf("Error: no hay productos comprados\n");
    }else{
		printf("Guardando el reporte...\n");
        fprintf(archivoReporte,"\n");
        fprintf(archivoReporte,"|                               Reporte Compras                                  |\n");
        fprintf(archivoReporte,"| Fecha: %d/%d/%d                                |\n",actual->dia,actual->mes,actual->anio);
        fprintf(archivoReporte,"+Clave+   Tipo    + Categoria  + Nombre +  Costo   +  Precio   +pzs compradas+total+\n");
        while (actual != NULL) {
        struct productos* resultado;
        resultado=buscarProductoPorClave(actual->clave);
        fprintf(archivoReporte,"|%d",actual->clave);
        fprintf(archivoReporte,"|%-11s|",resultado->tipo);
        fprintf(archivoReporte,"%-12s|",resultado->categoria);
        fprintf(archivoReporte,"%-8.8s|",resultado->nombre);
        fprintf(archivoReporte,"%-10.2f|",resultado->costo);
        fprintf(archivoReporte,"%-11.2f|",resultado->precio);
        fprintf(archivoReporte,"%5d pz|",actual->canComprada);
        totalP=actual->canComprada*resultado->precio;
        fprintf(archivoReporte,"$%-5.2f|\n",totalP);
        actual = actual->siguiente;
	}
    }
    //cierra el archivo para liberar la memoria ocupada.
    fclose(archivoReporte);
}
