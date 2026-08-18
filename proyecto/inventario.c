#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <locale.h>
#include <ctype.h>
#include <stdbool.h>
#include "inventario.h"
struct productos* cabeza = NULL;
//Variables copia que se utilizan en varias funciones
    int clave;
    char tipo[12];
    char categoria[15];
    char nombre[30];
    double costo;
    double precio;
    int existencias;
    
// Crea una nueva estructura de producto
struct productos* nuevoProducto() {
    struct productos* nuevo = (struct productos*) malloc(sizeof(struct productos));
    nuevo->clave = clave;
    strcpy(nuevo->tipo, tipo);
    strcpy(nuevo->categoria, categoria);
    strcpy(nuevo->nombre, nombre);
    nuevo->costo = costo;
    nuevo->precio = precio;
    nuevo->existencias = existencias;
    nuevo->siguiente = NULL;
    return nuevo;
}

// Añade un nuevo producto del final de la lista enlazada
void agregarProducto() {
    struct productos* nuevo = nuevoProducto();			
    struct productos* actual = cabeza;
    if (actual == NULL) {						//cuando el puntero actual sea nulo (final)
        cabeza = nuevo;							//la cabeza toma el valor del puntero nuevo (actual->siguiente)
        return;									//sale de la funcion
    }
    while (actual->siguiente != NULL) {			//mientras el puntero al siguiente sea diferente de nulo
        actual = actual->siguiente;				//el puntero actual apunta a la direccion siguiente
    }
    actual->siguiente = nuevo;					//El puntero a la direccion siguiente toma el valor del puntero nuevo
}

// Lee los productos de un archivo y los agrega a la lista enlazada
void leerProductos(char* nombreArchivo) {
    FILE* archivo = fopen(nombreArchivo, "r");
    if (archivo == NULL) {
        printf("Error al abrir el archivo\n");
        return;
    }

    // Lee cada l nea del archivo
    while (fscanf(archivo, "%d,%[^,],%[^,],%[^,],%lf,%lf,%d", &clave, tipo, categoria, nombre, &costo, &precio, &existencias) != EOF) {
        agregarProducto(cabeza);
    }

    fclose(archivo);
}

// Muestra los productos en la lista enlazada
void mostrarInventario() {
	struct productos* actual = cabeza;
	printf("|Clave  |Tipo\t        |Categoria\t|Nombre\t\t\t       |Costo\t        |Precio      |Existencias|\n");
	while (actual != NULL) {
		printf("|%-7d", actual->clave);
		printf("|%-15s", actual->tipo);
		printf("|%-15s", actual->categoria);
		printf("|%-30s", actual->nombre);
		printf("|%16.2lf", actual->costo);
		printf("|%12.2lf", actual->precio);
		printf("|%11d|", actual->existencias);
		printf("\n");
		actual = actual->siguiente;
	}
}

//funcion que valida la entrada de solo numeros que devuelte un valor logico, recibe como parametro una cadena de caracteres
bool valida(char numero[4]){
	int i;
	bool valor;					
	for(i=0;i<4;i++){						//Recorrido por la cadena de caracteres
		if(isalpha(numero[i])==0){			//Si el contenido en la posicion i de la cadena es una letra, isalpha devuelve 0 si no es letra
			valor=false;					//el valor logico es falso no es una letra
		}
		else{								//Si no el valor logico es verdadero, es una letra
			valor=true;
		}	
	}
	if(valor==true)					//Si el valor es una letra
		printf("La entrada no fue numérica, intentalo de nuevo\n\n");	//Imprime que la entrada no es valida
	return valor;
}

// Modifica un producto en la lista enlazada con una clave específica
void modificar() {
	char opc;									//variable opc para confirmacion de modificacion
	struct productos* actual = cabeza;			//definimos nuestra variable actual como puntero de producto
	//struct productos* resultado = NULL;
	system("cls");
	printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
	printf("\t\t\t\t\t\t   MODIFICAR PRODUCTO\n");
	mostrarProductosPorCategoriaYTipo();			//Se llama a la funcion de busqueda con parametro cadema de caracteres de categoria y tipo y la direccion en memoria de la variable resultado 
	//Validacion de que la clave sea numerica
	char entrada[4];
	bool valor;
	do{
		printf("Ingresa la clave del producto a modificar\n");
		scanf("%s", &entrada);								//Se lee la clave del elemento a modificar
		valor=valida(entrada);								//funcion valida que devuelve true si es una letra
	}while(valor==true);									//Se valida que la entrada sea numerica 
	clave=atoi(entrada);									//atoi convierte una cadena de caracteres a un entero, clave toma el valor del entero proveniente de la entrada
	int resp;												//Se declara variable resp para seleccionar elemento a modificar
	printf("¿Qué deseas modificar?\n");
	do{
		printf("1.-Nombre\n2.-Existencias\n3.-Costo\n4.-Precio\n5.-Todo lo anterior\n");
		scanf("%d", &resp);
	}while(resp<1||resp>5);
	printf("Clave: %d\n", clave);
	//Recorrido por la lista para pasar el contenido de datos anteriores a las variables correspondientes
	while (actual != NULL) {								//Mientras el apuntador tipo producto actual no sea nulo \0
        if (actual->clave == clave) {						//Si EL apuntador en clave es igual a la clave ingresada por el usuario
            strcpy(nombre, actual->nombre);					//Copia el contenido de nombre del regitro en el apuntador actual en la variable nombre
            costo = actual->costo;							//costo toma el valor del contenido de costro del registro en el apuntador actual
            precio = actual->precio;						//Precio toma el valor del contenido de precio del registro en el apuntador actual
            existencias = actual->existencias;				//existencias toma el valor del contenido de las existencias del registro en el apuntador actual
			break;
        }
        else{
        	actual = actual->siguiente;						//Caso contario aumenta la posicion del puntero actual al siguiente 
		}      
    }
	switch(resp){											//Switch para realizar la modificacion segun sea
		case 1:
				printf("Nombre anterior: %s\n", nombre);	//Imprime el nombre anterior del producto
				printf("Nombre nuevo: ");					//Pide el nombre actual
				fflush(stdin);								//Limpiar el buffer
				fgets(nombre, 30, stdin);					//Lee el nombre actual permitiendo espacios
				break;
		case 2:
				printf("Existencias anteriores: %d\n", existencias);		//Imprime las existencias anteriores
				printf("Existencias nuevas: ");								//Pide las nuevas existencias
				scanf("%d", &existencias);									//Lee las nuevas existencias
				break;
		case 3:
				printf("Costo anterior: %.2lf\n", costo);					//Imprime el costo anterior del producto
				printf("Costo nuevo: ");								//Pide el costo nuevo
				scanf("%lf", &costo);									//Lee el nuevo costo
			break;
		case 4:		
				printf("Precio anterior: %.2lf\n", precio);				//Imprime el precio anterior
				printf("Precio nuevo: ");								//pide el precio nuevo
				scanf("%lf", &precio);									//Lee el nuevo precio
			break;
		case 5:															//Pide todos los casos anteriores a la vez
				printf("Nombre anterior: %s\n", nombre);
				printf("Nombre nuevo: ");
				fflush(stdin);
				fgets(nombre, 30, stdin);
				printf("Existencias anteriores: %d\n",existencias);
				printf("Existencias nuevas: ");
				scanf("%d", &existencias);
				printf("Costo anterior: %lf\n", costo);
				printf("Costo nuevo: ");
				scanf("%lf", &costo);
				printf("Precio anterior: %lf\n", precio);
				printf("Precio nuevo: ");
				scanf("%lf", &precio);		
			break;
		default:
			printf("Opcion no valida");
			break;
		}
	strtok(nombre,"\n");											//Funcion strtok elimina el salto de linea que se guarda al dar enter
	//Algoritmo que hace la modificacion
	while (actual != NULL) {										//mientras el puntero actual no sea nulo
        if (actual->clave == clave) {								//Si la clave del puntero a la estructura de productos es cual a la clave ingresada
            strcpy(actual->nombre, nombre);							//se cambia el nombre anterior por el nuevo
            actual->costo = costo;									//Se cambia el costo anterior por el nuevo
            actual->precio = precio;								//Se cambia el precio anterior por el nuevo
            actual->existencias = existencias;						//Se cambian las existencias anteriores por el nuevo
            break;
        }
        actual = actual->siguiente;									//Avanza el puntero a la direccion siguiente 
    }
    mostrarProductoPorClave(clave);									//busca el elemento modificado por la clave, esta funcion manda a llamar otra que la imprime
}

//Funcion que buscara los productos que cumplan la condicion de ser iguales en categoria y tipo determinada
void mostrarProductosPorCategoriaYTipo() {
    struct productos* actual = cabeza;					//Se declara una variable actual apuntando a la estructura de productos, apuntando a la cabeza (inicio)
    int tipoM, categoriaM, claveObtenida;		//tipoM y categoriaM variables solo de la funcion modificar
    char cat[15], tp[12];						//Variable utilizada en el switch para realizar la busqueda categoria y tipo
	 //Validacion de que se seleccione solo 1 o 2
	do{
    	printf("Selecciona el tipo\n1.-Instrumento\n2.-Accesorio\n");
		scanf("%d", &tipoM);
	}while(tipoM<1||tipoM>2);	
	//validacion de que se ingrese numeros del 1 al 3					
	do{
		printf("Selecciona la categoria:\n");
		printf("0.-Cuerda\n1.-Viento\n2.-Percusión\n3.-Electronicos\n");
		scanf("%d", &categoriaM);
	}while(categoriaM<0||categoriaM>3);			//validacion de que se seleccione solo 1, 2, 3, 4
	tipoM = tipoM*10; 							//Se multiplica para obtener el primer numero de la clave (10 o 20) 	
	claveObtenida = tipoM + categoriaM;			//Se obtiene los dos primeros numeros de la clave (10, 11, 12...)
	//Como se pide el tipo y categoria por numero, nosotros necesitamos que sean en cadena de caracteres para la busqueda
	switch(claveObtenida){
		case 10:
			strcpy(cat,"Cuerda");
			strcpy(tp,"Instrumento");
			break;
		case 11:
			strcpy(cat,"Viento");
			strcpy(tp,"Instrumento");
			break;
		case 12:
			strcpy(cat,"Percusion");
			strcpy(tp,"Instrumento");
			break;
		case 13:
			strcpy(cat,"Electronicos");
			strcpy(tp,"Instrumento");
			break;
		case 20:
			strcpy(cat,"Cuerda");
			strcpy(tp,"Accesorios");
			break;
		case 21:
			strcpy(cat,"Viento");
			strcpy(tp,"Accesorios");
			break;
		case 22:
			strcpy(cat,"Percusion");
			strcpy(tp,"Accesorios");
			break;
		case 23:
			strcpy(cat,"Electronicos");
			strcpy(tp,"Accesorios");
			break;
	}
	system("cls");
	printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
	printf("\t\t\t\t\t      MOSTRAR INVENTARIO PARCIAL\n");
	printf("Inventario de %s de categoria %s\n", tp, cat);
	printf("|Clave  |Tipo\t        |Categoria\t|Nombre\t\t\t       |Costo\t        |Precio      |Existencias|\n");
	while (actual != NULL) {																	//mientras el apuntador actual no sea nulo
        if (strcmp(actual->categoria, cat) == 0 && strcmp(actual->tipo, tp) == 0) {		//compara lo contenido en categoria de la estructura con la categoria de busqueda al igual que el tipo
            mostrarInventarioParcial(actual);
        }
        actual = actual->siguiente;																//El apuntador actual avanza a la direccion siguiente (se repite el ciclo)
    }
}

//Busqueda secuencial por clave
void mostrarProductoPorClave(int clave){
	struct productos* actual = cabeza;					//Se declara una variable actual apuntando a la estructura de productos, apuntando a la cabeza (inicio)
    printf("|Clave  |Tipo\t        |Categoria\t|Nombre\t\t\t       |Costo\t        |Precio      |Existencias|\n");
	while (actual != NULL) {							//mientras el apuntador actual no sea nulo
        if (actual->clave==clave) {						//compara la clave de la lista con la ingresada por el usuario
            mostrarInventarioParcial(actual);			//Funcion que imprimira la coincidencia
        }
        actual = actual->siguiente;						//El apuntador actual avanza a la direccion siguiente (se repite el ciclo)
    }
}
//Busqueda de productos con existencia menor a N
void mostrarProductosPorExistencias(int n){
	struct productos* actual = cabeza;					//Se declara una variable actual apuntando a la estructura de productos, apuntando a la cabeza (inicio)
	printf("|Clave  |Tipo\t        |Categoria\t|Nombre\t\t\t       |Costo\t        |Precio      |Existencias|\n");
	while (actual != NULL) {							//mientras el apuntador actual no sea nulo
        if (actual->existencias<n) {						//compara la clave de la lista con la ingresada por el usuario
            		mostrarInventarioParcial(actual);			//Funcion que imprimira la coincidencia    		
        }
        actual = actual->siguiente;						//El apuntador actual avanza a la direccion siguiente (se repite el ciclo)
    }
}
//Funcion que da formato e imprime el inventario de una seleccion parcial (clave o tipo y categoria)
void mostrarInventarioParcial(struct productos* actual){
    printf("|%-7d", actual->clave);
	printf("|%-15s", actual->tipo);
	printf("|%-15s", actual->categoria);
	printf("|%-30s", actual->nombre);
	printf("|%16.2lf", actual->costo);
	printf("|%12.2lf", actual->precio);
	printf("|%11d|", actual->existencias);
	printf("\n");

}

//Funcion que devuelve el apuntador del producto buscado
struct productos* buscarProductoPorClave(int clave) {
    struct productos* actual = cabeza;
    while (actual != NULL && actual->clave != clave) {
			actual = actual->siguiente;
    }
    return actual;
}

// Actualiza el archivo de texto con los datos de la lista enlazada
void actualizarArchivo(char* nombreArchivo) {
    FILE* archivo = fopen(nombreArchivo, "w");
    if (archivo == NULL) {
        printf("Error al abrir el archivo\n");
        return;
    }

    struct productos* actual = cabeza;
    while (actual != NULL) {
        fprintf(archivo, "%d,%s,%s,%s,%lf,%lf,%d\n", actual->clave, actual->tipo, actual->categoria, actual->nombre, actual->costo, actual->precio, actual->existencias);
        actual = actual->siguiente;
    }

    fclose(archivo);
}

//Funciones Necesarias para añadir un producto nuevo
//Funcion que pregunta al usuario el tipo de producto (intrumento o accesorio y su categoria, y apartir de esos datos llama una funcioin que 
//Genera la clave apartir de la comparacion de las claves ya existentes
void agregarProductoNuevo() {
	int itipo, icategoria;							//Enteros para la seleccion del tipo y categoria
	system("cls");
	printf("\t\t\t\t\t\tTIENDA DE INSTRUMENTOS\n");
	printf("\t\t\t\t\t\tAGREGAR PRODUCTO NUEVO\n");
    do{
    	printf("Tipo: \n1.-Instrumento\n2.-Accesorios\n");
    	scanf("%d", &itipo);							//lee el entero del tipo
	}while(itipo<1||itipo>2);							//Se repite hasta que el ususario ingrese valores 1 o 2
	if(itipo==1){										//Si se eligio 1
		strcpy(tipo, "Instrumento");					//SE 
	}
	else if(itipo==2){
		strcpy(tipo, "Accesorios");
	}
	do{
		printf("Categoria: \n0.-Cuerda\n1.-Viento\n2.-Percusión\n3.-Electrónicas\n");
    	scanf("%d", &icategoria);
	}while(icategoria<0||icategoria>3);
	switch(icategoria){
		case 0:
			strcpy(categoria, "Cuerda");
			break;
		case 1:
			strcpy(categoria, "Viento");
			break;
		case 2:
			strcpy(categoria, "Percusion");
			break;
		case 3:
			strcpy(categoria, "Electronicos");
			break;
	}
    clave=generarClave(itipo, icategoria);							//Funcion generarClave retorna una clave de acuerdo al tipo y categoria sin repetirse
    printf("Clave generada: %d\n", clave);
    printf("Recuerda que elegiste un %s de categoria %s\n", tipo,categoria);
    printf("Nombre: ");
    fflush(stdin);								//Limpiar el buffer
	fgets(nombre, 30, stdin);					//Lee el nombre actual permitiendo espacios
	strtok(nombre,"\n");						//strtok elimina el salto de linea productido por el enter
    printf("Costo: ");
    scanf("%lf", &costo);
    printf("Precio: ");
    scanf("%lf", &precio);
    printf("Existencias: ");
    scanf("%d", &existencias);
    agregarProducto(cabeza);
    mostrarProductoPorClave(clave);
}

int generarClave(int itipo, int icategoria){
	switch(itipo){
		case 1:							//Caso donde el tipo es instrumentos
			clave=1000;
			break;
		case 2:							//Caso donde el tipo es Accesorios
			clave=2000;
			break;
	}
	switch(icategoria){
		case 1:							//Caso donde la categoria es viento (categoria cuerda no hace falta  un caso)
			clave = clave + 100;		
			break;
		case 2:							//Caso donde la categoria es percusion
			clave = clave + 200;
			break;
		case 3:
			clave = clave + 300;		//Caso donde la categoria es Electronicas
			break;
	}//Hasta el momento tenemos determinado las primeras 2 cifras de la clave
	int maximo;										//variable maximo que se usara para tener la clave maxima de un tipo especifico
	if(clave>=1000&&clave<1400){					//1000-1400 rango al que pertenecen los instrumentos
		maximo=obtenerClaveMaxTipo("Instrumento");			//maximo obtiene el valor mas alto del tipo instrumentos
		maximo++;									//EL contador aumenta
		clave=clave+maximo;							//La clave que por el momento llevamos (primeras dos cifras) se le suma el identificador
	}
	else if(clave>=2000&&clave<2400){				//2000-2400 rango al que pertenecen los accesorios
		maximo=obtenerClaveMaxTipo("Accesorios");	//maximo obtiene el valor mas alto del tipo instrumentos
		maximo++;									//EL maximo aumenta en uno
		clave=clave+maximo;							//La clave que por el momento llevamos (primeras dos cifras) se le suma el identificador 
	}
	return clave;
}

int obtenerClaveMaxTipo(char tipoC[]){
	int claveMax = 0;
	struct productos* actual = cabeza;
    while (actual != NULL) {
    	//Con actual->%100 solo contemplamos los ultimos 2 numeros de la sucesion
        if (strcmp(actual->tipo, tipoC) == 0 && actual->clave%100 > claveMax) {			//Si el tipo coincidecon un elementro de la lista y la clave es mayor a la clave maxima
            claveMax = actual->clave%100;												//Ahora la clave maxima tiene el valor de la clave que supero al valor anterior de clave maxima
        }
        actual = actual->siguiente;													//Se aumenta a la posicion siguiente al puntero
    }
    return claveMax;
}
//Funcion que quita las existencias llamda par las ventas
void quitarExistencias(int clave,int cantidad){
	struct productos* actual = cabeza;
	while (actual != NULL) {
        if (actual->clave == clave) {
            actual->existencias = actual->existencias-cantidad;
        }
        actual = actual->siguiente;
    }

}

