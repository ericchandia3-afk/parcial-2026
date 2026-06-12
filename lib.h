#pragma once

class dron{
    double *T;    //segundos
    double *X;   //metros
    double *Y;
    double *Z;
    int tam;
    double TiempoV=0,DisTotal,VelMax,VelProm=0;
    int idm1=0,idm2=0;//i con la distancias minimas para obtener las coordenadas
    //para d1 idm1=d2 ^ idm2=d3
    //para d2 idm1=d1 ^ idm2=d3
    //para d3 idm1=d1 ^ idm2=d2
    public:
    dron();
    ~dron();
    void LeerArchivo(char archivo[100]);
    //para calcular el tiempo de vuelo tmoare a z como mi altura
    void Calculos(); //calcula TiempoV,DisTotal,VelMax,VelProm
    void DistanciaMin(class dron d,int b);
    void txtInforme(class dron d2,class dron d3);


};