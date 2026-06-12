#include <iostream>
#include <cmath>
#include  "lib.h"

dron::dron(){
    T=nullptr;
    X=nullptr;
    Y=nullptr;
    Z=nullptr;
    idm1=0,idm2=0,TiempoV=0,VelProm=0;
}
dron::~dron(){
    delete []T;
    delete []X;
    delete []Y;
    delete []Z;    
}
void dron::LeerArchivo(char archivo[100]){
    FILE *f;
    f=fopen(archivo,"rb");
    if(f==NULL){
        std::cout<<"No se pudo abrir el archivo"<<std::endl;
        exit(-1);
    }
    int fin;
    fseek(f,0,SEEK_END);
    fin=ftell(f)/sizeof(double);
    fseek(f,0,SEEK_SET);
    
    tam=fin/4;
    T=new double[tam];
    X=new double[tam];
    Y=new double[tam];
    Z=new double[tam];
    int i=0;
    while(ftell(f)<fin*sizeof(double)){
        fread(&T[i],sizeof(double),1,f);   
        fread(&X[i],sizeof(double),1,f);
        fread(&Y[i],sizeof(double),1,f);
        fread(&Z[i],sizeof(double),1,f);
    }
    fclose(f);
}
void dron::Calculos(){

    double XProm=0,YProm=0,ZProm=0,VelInsta;
    for(int i=0;i<tam;i++){
        XProm=XProm+X[i];
        YProm=YProm+Y[i];
        ZProm=ZProm+Z[i];
           
        if(Z[i]!=0.0){
            TiempoV=TiempoV+T[i];
        }
        if(i!=0){
            VelInsta=((X[i]-X[i-1])/(T[i]-T[i-1]))*((X[i]-X[i-1])/(T[i]-T[i-1]))+((Y[i]-Y[i-1])/(T[i]-T[i-1]))*((Y[i]-Y[i-1])/(T[i]-T[i-1]))+((Z[i]-Z[i-1])/(T[i]-T[i-1]))*((Z[i]-Z[i-1])/(T[i]-T[i-1]));
            VelInsta=sqrt(VelInsta);
            VelProm=VelProm+VelInsta;
            if(i==1){
                VelMax=VelInsta;
            }
            else{
                if(VelMax<VelInsta){
                    VelMax=VelInsta;
                }
            }
        }


    }
    XProm=XProm/(tam*1.0);
    YProm=YProm/(tam*1.0);
    ZProm=ZProm/(tam*1.0);
    DisTotal=ZProm*ZProm+YProm*YProm+XProm*XProm;
    DisTotal=sqrt(DisTotal);

    VelProm=VelProm/(tam-1)*1.0;


}
void dron::DistanciaMin(class dron d,int b){
    int i=0;
    double dm,aux;
    for(i=0;i<tam;i++){
        dm=sqrt(X[i]*X[i]+Y[i]*Y[i]+Z[i]*Z[i])-sqrt(d.X[i]*d.X[i]+d.Y[i]*d.Y[i]+d.Z[i]*d.Z[i]);
        if(dm<0){
            dm=dm*(-1.0);
        }
        if(b==1){
            if(i==0){
                idm1=i;
                aux=dm;
            }
            else{
                if(aux>dm){
                    aux=dm;
                    idm1=i;
                }
            }
        }
        else if(b==2){
            if(i==0){
                idm2=i;
                aux=dm;
            }
            else{
                if(aux>dm){
                    aux=dm;
                    idm2=i;
                }
            }
        }


        


    }

}
void dron::txtInforme(class dron d2,class dron d3){
    FILE *ft;
    ft=fopen("informe.txt","w+");
    std::cout<<"Informe generado con exito"<<std::endl;
    fprintf(ft,"\tDRON 1\n\n");
    fprintf(ft,"Tiempo de Vuelo: %lfseg\nDistancia Total Recorrida: %lfm\nVelocidad Maxima: %lfm/s\nVelocidad Promedio: %lfm/s\n\n",TiempoV,DisTotal,VelMax,VelProm);
    fprintf(ft,"\tDRON 2\n\n");
    fprintf(ft,"Tiempo de Vuelo: %lfseg\nDistancia Total Recorrida: %lfm\nVelocidad Maxima: %lfm/s\nVelocidad Promedio: %lfm/s\n\n",d2.TiempoV,d2.DisTotal,d2.VelMax,d2.VelProm);
    fprintf(ft,"\tDRON 3\n\n");
    fprintf(ft,"Tiempo de Vuelo: %lfseg\nDistancia Total Recorrida: %lfm\nVelocidad Maxima: %lfm/s\nVelocidad Promedio: %lfm/s\n\n",d3.TiempoV,d3.DisTotal,d3.VelMax,d3.VelProm);
    
    fprintf(ft,"\nCoordenadas\n\n");
    fprintf(ft,"Distancia minima entre dron 1 y 2 registrado a los %lfseg\nCoordenadas dron 1  x=%lf  y=%lf  z=%lf\nCoordenadas dron 2  x=%lf  y=%lf  z=%lf",T[idm1],X[idm1],Y[idm1],Z[idm1],d2.X[idm1],d2.Y[idm1],d2.Z[idm1]);


    fprintf(ft,"\n\nDistancia minima entre dron 2 y 3 registrado a los %lfseg\nCoordenadas dron 2  x=%lf  y=%lf  z=%lf\nCoordenadas dron 3  x=%lf  y=%lf  z=%lf",d2.T[idm2],d2.X[idm2],d2.Y[idm2],d2.Z[idm2],d3.X[idm2],d3.Y[idm2],d3.Z[idm2]);


    fprintf(ft,"\n\nDistancia minima entre dron 1 y 3 registrado a los %lfseg\nCoordenadas dron 1  x=%lf  y=%lf  z=%lf\nCoordenadas dron 3  x=%lf  y=%lf  z=%lf",T[idm2],X[idm2],Y[idm2],Z[idm2],d3.X[idm2],d3.Y[idm2],d3.Z[idm2]);
}




