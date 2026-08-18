#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <time.h>
#include "inventario.h"
#include "compras.h"
#include "ventas.h"
#include "reportes.h"
#include "menus.h"

extern struct productos* cabeza;

int main() {
	int i;
	setlocale(LC_ALL, "");
	char resp;
	leerProductos("inventario.txt");										//Funcion que lee el archivo txt y llena el registro
	do{
		system("cls");
		do{
			printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
			printf("\t\t\t\t\t\t\tINICIO\n");
			printf("¿Cómo quieres iniciar el sistema?\n1)Administrador\n2)Empleado\n");
			scanf("%d", &i);
		}while(i<0 || i>2);
		switch(i){
			case 1:
				menuAdministrador();
				break;
			case 2:
				menuEmpleado();
				break;
		}
		printf("¿Deseas repetir el programa? s/n");
		fflush(stdin);
		scanf("%c", &resp);
	}while(resp=='s'||resp=='S');
	return 0;
}

