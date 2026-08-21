import 'dart:math';

//interes compuesto
//dado un presente
double inCompFut(double p, double i, double n) {
  return p * pow(1 + i, n);
}

//dado un futuro
double inCompPre(double f, double i, double n) {
  return f / pow(1 + i, n);
}

//serie de pagos uniforme presente
//presente
double sePagUniPre(double a, double i, double n) {
  return a * ((pow(1 + i, n) - 1) / (pow(1 + i, n) * i));
}

//anualidad
double sePagUniPreAnu(double a, double i, double n) {
  return a * ((pow(1 + i, n) * i) / (pow(1 + i, n) - 1));
}

//serie de pagos uniforme futuro
//futuro
double sePagUniFt(double a, double i, double n) {
  return a * ((pow(1 + i, n) - 1) / i);
}

//anualidad
double sePagUniFtAnu(double f, double i, double n) {
  return f * (i / (pow(1 + i, n) - 1));
}

//serie de gradientes
double gradientePos(double a, double i, double n, double g) {
  double pPrim = sePagUniPre(a, i, n);
  double pBPrim =
      (g / i) * (((pow(1 + i, n) - 1) / i) - n) * (1 / (pow(1 + i, n)));
  return pPrim + pBPrim;
}

double gradienteNeg(double a, double i, double n, double g) {
  double pPrim = sePagUniPre(a, i, n);
  double pBPrim =
      (g / i) * (((pow(1 + i, n) - 1) / i) - n) * (1 / (pow(1 + i, n)));
  return pPrim - pBPrim;
}

//interes efectivo
//por periodo
double intFxPer(double i, double n) {
  return i / n;
}

//anual
double intFxAnu(double i, double n) {
  return (pow(1 + i, n) - 1) * 100;
}

void main() {
  print(inCompFut(100000, 0.15, 1));
  //print(inCompPre(200,0.12,4));
  //print(sePagUniPre(200,0.12,4));//607.46
  //print(sePagUniPreAnu(30000,0.10,4));
  //print(sePagUniFt(500,0.02,6));
  //print(sePagUniFtAnu(40000,0.12,5));
  //print(gradientePos(10, 0.20, 3, 10) +inCompPre(sePagUniPre(40, 0.20, 4), 0.20, 3));
  //print(gradientePos(10,0.20,3,10)
  //print(gradienteNeg(900, 0.01, 6, 50));
  //print(intFxPer();
  //print(intFxAnu();
}
/*
class econom {
  double? presente, futuro, interes, periodo;

  econom(this.futuro, this.interes, this.periodo, this.presente);

  double inCompFut(double p, double i, double n) {
    return p * pow(1 + i, n);
  }
}
*/
