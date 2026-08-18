#include <stdio.h>
#include <stdbool.h>
#include "menus.h"
#include "inventario.h"
#include "ventas.h"
#include "compras.h"
void menuAdministrador(){
	int i,login;
	bool valor;
	char entrada[4];
	do{
		do{																				//Hace hasta que el ususario ingrese numeros
			printf("Haz iniciado como Administrador, ingresa tu clave\n");
			scanf("%s", &entrada);														//Se lee la variable login
			valor=valida(entrada);														//valor boleano toma el valor de retorno de la funcionvalida que devuelve true si es una letra
		}while(valor==true);
		login = atoi(entrada);															//atoi permite convertir de char[] a entero,login tendra el numero del char entrada
		if(login==4031){																//Si login vale 4031 (clave del administrador)
			do{																			//Hace hasta que se ingrese un numero 1 o 2
				system("cls");
				printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
				printf("\t\t\t\t\t    MENÚ PRINCIPAL (administrador)\n");
				printf("Elige qué ventana quieres elegir\n1)Manejo de inventario\n2)Comprar Unidades\n3)Salir\n");	//Despliega menu de adminstrador
				scanf("%d", &i);														//Lee la eleccion del menu
			}while(i<0 || i>3);															
			switch(i){																	//Swicth par llevar a la opcioin segun la eleccion
				case 1:
					manejoInventario();													//Llama a la funcion manejo de Inventario
					break;
				case 2:
					system("cls");
					printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
					printf("\t\t\t\t\t\t  COMPRAR UNIDADES\n");
					comprarProductos();
					actualizarArchivo("inventario.txt");
					guardarReporteCompra();
					borrarTicketCompra();
					break;
				case 3:
					break;
			}
		}
		else {
			printf("Clave incorrecta\n");
		}
	}while(login!=4031);
}

void menuEmpleado(){
	int i, login;
	bool valor;
	char entrada[4];
	do{
		do{
			printf("Haz iniciado como Empleado, ingresa tu clave\n");				
			scanf("%s", &entrada);										//Se lee variable entrada
			valor=valida(entrada);										//valor boleano toma el valor de retorno de la funcion valida que regresa true si es letra
		}while(valor==true);											//Reppite cada que valor es una true (contiene letras la entrada)
		login = atoi(entrada);											//atoi permite convertit el char[] a entero, login tendra el valor en numero de entrada
		if(login==3391){
			do{
				system("cls");											//limpia consola
				printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
				printf("\t\t\t\t\t      MENÚ PRINCIPAL (empleado)\n");
				printf("Elige qué ventana quieres abrir\n1)Vender\n2)Generar Reportes\n3)Mostrar Inventario\n");
				scanf("%d", &i);
			}while(i<0 || i>3);
			switch(i){
				case 1:
					system("cls");
					printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
					printf("\t\t\t\t\t\t   VENDER UNIDADES\n");
					venderProductos();
					actualizarArchivo("inventario.txt");
					guardarReporteVenta();
					borrarticket();
					break;
				case 2:
					guardarReporteInv();
					//guardarReporteCompra();
            		//guardarReporteVenta();
					break;
				case 3:
					system("cls");
					printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
					printf("\t\t\t\t\t\t  MOSTRAR INVENTARIO\n");
					int opinv;
					do{
						printf("¿Deseas ver el inventario completo o una categoria especifica?\n1.-Completa\n2.-Por tipo y categoria\n");
						scanf("%d", &opinv);
					}while(opinv<1||opinv>2);
					if(opinv==1){
						mostrarInventario();
					}
					else if(opinv==2){
						mostrarProductosPorCategoriaYTipo();
					}
					break;
			}
		}
		else{
			printf("Clave incorrecta\n");
		}
	}while(login!=3391);
}


void manejoInventario(){
	int i,a;
	system("cls");
		printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
		printf("\t\t\t\t\t\t MANEJO DE INVENTARIO\n");
	do{
		printf("¿Qué deseas realizar?\n");
		printf("1)Agregar productos\n2)Modificar producto existente\n");
		scanf("%d", &i);
	}while(i<0 || i>2);
	switch(i){
		case 1:
			agregarProductoNuevo();
			actualizarArchivo("inventario.txt");
			break;
		case 2:
			modificar();
			actualizarArchivo("inventario.txt");
			break;
	}
}
