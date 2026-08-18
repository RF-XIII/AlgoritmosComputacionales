#ifndef compras
#define compras
struct compra {
	int numCompra;
	int clave;
	int canComprada;
	double costo;
	int dia;
	int mes;
	int anio;
	double total;
	struct compra *siguiente;
};

void comprarProductos();
void agregarCompra(int clave,int cantidad,double costo,int ventaNum);
void generarTicketCompra();
void mostrarticketCompra();
void borrarTicketCompra();
#endif

