#include <time.h>

void obtenerFecha(int fechas[]){
    struct tm tm;
    time_t t=time(NULL);
    tm =*localtime(&t);
    fechas[0] = tm.tm_mday;
    fechas[1] = tm.tm_mon+1;
    fechas[2] = tm.tm_year+1900;
}

