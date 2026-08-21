def vp(vf,i,n):
    return vf/(1+i)**n

def vpn(cashflow,interes):
    total = 0.0
    for i in range(0,len(cashflow)):
        total += vp(cashflow[i],interes,i)
    return total

print(vp(100,0.1,1))
print(vp(i=0.1,vf=100,n=1))

cashflow = [-100, -30, 10, 40, 50, 45, 20]
interes = 0.035
print(vpn(cashflow, interes))
