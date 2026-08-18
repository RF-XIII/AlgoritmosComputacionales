#ifndef ventas
#define ventas

struct venta {
	int numVenta;
	int clave;
	int canVendida;
	int dia;
	int mes;
	int anio;
	double total;
	struct venta *siguiente;
};

void venderProductos();
void agregarVenta(int clave,int cantidad,int ventaNum);
int generarNumVenta();
void generarTicket();
void mostarticket();
void borrarticket();
#endif

