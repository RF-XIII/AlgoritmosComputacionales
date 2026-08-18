#ifndef inventario
#define inventario
#include <stdbool.h>
// Estructura para los productos
struct productos {
    int clave;
    char tipo[12];
    char categoria[15];
    char nombre[30];
    double costo;
    double precio;
    int existencias;
    struct productos *siguiente;
};

void agregarProducto();
void leerProductos(char* nombreArchivo);
void mostrarInventario();
void mostrarInventarioParcial();
void actualizarArchivo(char* nombreArchivo);
void modificar();
bool valida(char numero[4]);
void mostrarProductosPorCategoriaYTipo();
void mostrarProductoPorClave(int clave);
void mostrarProductosPorExistencias(int n);
void agregarProductoNuevo();
void quitarExistencias(int clave,int cantidad);
struct productos* buscarProductoPorClave(int clave);
int generarClave(int itipo, int icategoria);
int obtenerClaveMaxTipo(char tipoC[]);
#endif
