from decimal import Decimal
import time

def inCompFutDec(p: Decimal,i: Decimal, n: Decimal ) -> Decimal:
    return p * ((1+i)**n)

def inCompFutFl(p,i,n) -> float:
    return p * ((1+i)**n)

def inCompPre(f: Decimal, i: Decimal, n: Decimal) -> Decimal:
    return f /  ((1+i)**n)

def sePagUniPre(a: Decimal, i: Decimal, n: Decimal) -> Decimal:
    return a * ((((1+i)**n)- 1) / (((1+i)**n)*i))

def sePagUniPreAnu(a: Decimal, i: Decimal, n: Decimal) -> Decimal:
    return a * ((((1+i)**n) * 1)/ (((1+i)**n) - i))

def sePagUniFt(f: Decimal, i: Decimal, n: Decimal) -> Decimal:
    return f * ((((1+i)**n)- 1) / i)

def sePagUniFtAnu(f: Decimal, i: Decimal, n: Decimal) -> Decimal:
    return f * (i / (((1+i)**n)- 1))

def gradientePos(a: Decimal,i: Decimal,n: Decimal,g: Decimal) -> Decimal:
    pPrim = sePagUniPre(a,i,n)
    pBPrim = (g/i) * (((((1+i)**n)- 1) / i) - n ) * (1/((1+i)**n))
    return pPrim + pBPrim

def gradienteNeg(a: Decimal,i: Decimal,n: Decimal,g: Decimal) -> Decimal:
    pPrim = sePagUniPre(a,i,n)
    pBPrim = (g/i) * (((((1+i)**n)- 1) / i) - n ) * (1/((1+i)**n))
    return pPrim - pBPrim

def intFxPer(i: Decimal,n: Decimal) -> Decimal:
    return i/n

def intFxAnu(i: Decimal,n: Decimal) -> Decimal:
    return (((1+i)**n)- 1) * 100

start = time.perf_counter()
print(inCompFutDec(Decimal(100000), Decimal(0.15), Decimal(1)).quantize(Decimal(1.0000)))
end = time.perf_counter()
print(f"Decimal: {end - start}s")
start = time.perf_counter()
print(inCompFutFl(100000, 0.15, 1))
end = time.perf_counter()
print(f"float: {end - start:.8f}s")
print(inCompPre(Decimal(200),Decimal(0.12),Decimal(4)))
print(sePagUniPre(Decimal(200),Decimal(0.12),Decimal(4)))#607.46
print(sePagUniPreAnu(Decimal(30000),Decimal(0.10),Decimal(4)))
print(sePagUniFt(Decimal(500),Decimal(0.02),Decimal(6)))
print(sePagUniFtAnu(Decimal(40000),Decimal(0.12),Decimal(5)))
print(gradientePos(Decimal(10), Decimal(0.20), Decimal(3), Decimal(10)) +inCompPre(sePagUniPre(Decimal(40), Decimal(0.20), Decimal(4)), Decimal(0.20), Decimal(3)))
print(gradientePos(Decimal(10),Decimal(0.20),Decimal(3),Decimal(10)))
print(gradienteNeg(Decimal(900), Decimal(0.01), Decimal(6), Decimal(50)))
# print(intFxPer();
# print(intFxAnu();