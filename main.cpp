#include <iostream>
#include "lib.h"

int main(){
    dron d1,d2,d3;
    d1.LeerArchivo("Examen 1 - Informatica II - 2026\\trajectory_1.dat");    
    d2.LeerArchivo("Examen 1 - Informatica II - 2026\\trajectory_2.dat");
    d3.LeerArchivo("Examen 1 - Informatica II - 2026\\trajectory_3.dat");

    d1.Calculos();
    d2.Calculos();
    d3.Calculos();

    d1.DistanciaMin(d2,1);
    d1.DistanciaMin(d3,2);
    d2.DistanciaMin(d1,1);
    d2.DistanciaMin(d3,2);
    d3.DistanciaMin(d1,1);
    d3.DistanciaMin(d2,2);

    d1.txtInforme(d2,d3);
    

    return 0;

}



