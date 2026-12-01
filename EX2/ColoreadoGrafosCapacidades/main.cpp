#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 10
#define NUMIND 20
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.3

#define N 7
#define M 4

using namespace  std;

int calculafitness(vector<int>cromo,int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    int sumap=0;
    //recorro las frecuencias
    for (int i=0;i<M ;i++) {
        //recorro las ciudades
        for (int j=0;j<N;j++) {
            int idx = i*N+j;
            if (cromo[idx]==1) {
                sumap+=cromo[idx];
                //sirve para contabilizar una frencuencia una sola vez
                break;
            }
        }
    }
    return sumap;
}

bool validarPeso(vector<int>aux,int capacidad,int* demanda) {
    int acumula=0;
    for (int i=0; i<aux.size(); i++) {
        acumula+=aux[i]*demanda[i];
    }
    if (acumula>capacidad) {
        return true;
    }else {
        return false;
    }
}

bool esIncompatible(vector<int>aux,int grafo[N][N]) {
    for (int i=0; i<N; i++) {
        for (int j=i+1; j<N; j++) {
            if (aux[i]==1 and aux[j]==1 and grafo[i][j]==1) {
                return true;
            }
        }
    }
    return false;
}

bool aberracion(vector<int>ind,int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    //todas las antenas deben de tener una frecuencia asignada
    for (int i=0;i<N;i++) {
        int cantidad=0;
        for (int j=0;j<M;j++) {
            int idx = j*N+i;
            cantidad+=ind[idx];
        }
        if (cantidad!=1) {
            return true;
        }
    }

    //no superar la cantidad asignada
    int acumula=0;
    for (int i=0;i<M;i++) {
        vector<int> aux;
        for (int j=0;j<N;j++) {
            int idx = i*N+j;
            aux.push_back(ind[idx]);
        }
        if (validarPeso(aux,capacidad[i],demanda)) {
            return true;
        }
        //dos antenas conectadas en el grafo no pueden compartir frencuencia
        if (esIncompatible(aux,grafo)) {
            return true;
        }
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],capacidad,demanda,n,m,grafo)<<endl;
    }

}

int decimal(vector<int>ind) {
    int num=0;
    for (int i=0;i<ind.size();i++)
        num+=ind[i]*pow(2,i);
    return num;
}

void mataclon(vector<vector<int>> &poblacion) {
    map<int,vector<int>> indunicos;

    for(int i=0;i<poblacion.size();i++) {
        int dec=decimal(poblacion[i]);
        indunicos[dec]=poblacion[i];
    }
    poblacion.clear();
    for(map<int,vector<int>>::iterator it=indunicos.begin();
        it!=indunicos.end();it++) {
        poblacion.push_back(it->second);
    }
}


void generapoblacion(vector<vector<int>> &poblacion,
    int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    int cont=0;
    int long_cromo = n*m;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo(n*m,0);
        // aqui también cambiar
        for (int i=0; i<n; i++) {
            int frecuencia = rand()%m;
            int idx = frecuencia*n+i;
            individuo[idx]=1;
        }
        if (!aberracion(individuo,capacidad,demanda,n,m,grafo)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    double sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=1.0/calculafitness(poblacion[i],capacidad,demanda,n,m,grafo);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*1.0/calculafitness(poblacion[i],capacidad,demanda,n,m,grafo)/sumafitness);
        supervivencia.push_back(superfit);
    }
}
void cargaruleta(vector<int >supervivencia,int *ruleta) {
    int cont=0;
    for (int i=0;i<supervivencia.size() && cont<100;i++)
        for (int j=0;j<supervivencia[i] && cont<100;j++) {
            ruleta[cont++]=i;
        }
    while (cont<100) {
        ruleta[cont++]=-1;
    }
}



void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
   int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,capacidad,demanda,n,m,grafo);
    cargaruleta(supervivencia,ruleta);
    int npadres=round(poblacion.size()*TSELECCION);

    for (int i=0;i<npadres;i++) {
        int ticket=rand()%100;
        if (ruleta[ticket]!=-1)
            padres.push_back(poblacion[ruleta[ticket]]);
    }
    //muestrapoblacion(padres,paq);
}

void creahijo(vector<int>padre,vector<int>madre,
    vector<int>&hijo) {
    int posi=round(padre.size()*PCASAMIENTO);

    for (int i=0;i<posi;i++)
        hijo.push_back(padre[i]);
    for (int i=posi;i<madre.size();i++)
        hijo.push_back(madre[i]);
}

void casamiento(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,capacidad,demanda,n,m,grafo))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int* capacidad,int* demanda,int n,int m,int grafo[N][N]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [capacidad,demanda,n,m,grafo](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, capacidad,demanda,n,m,grafo);
            sumb += calculafitness(b, capacidad,demanda,n,m,grafo);

            return suma < sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            if (padres[i][gen]==0) padres[i][gen]=1;
            else padres[i][gen]=0;
            cont++;
        }
        if (!aberracion(padres[i],capacidad,demanda,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],capacidad,demanda,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int* capacidad,int* demanda,int n,int m,int grafo[N][N]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],capacidad,demanda,n,m,grafo)>calculafitness(poblacion[i],capacidad,demanda,n,m,grafo))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],capacidad,demanda,n,m,grafo)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int* capacidad,int* demanda,int n,int m,int grafo[N][N]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,capacidad,demanda,n,m,grafo);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        //muestrapoblacion(poblacion,capacidad,demanda,n,m,grafo);
        cout << endl;
        seleccion(poblacion,padres,capacidad,demanda,n,m,grafo);
        casamiento(poblacion,padres,capacidad,demanda,n,m,grafo);
        mataclon(poblacion);
        mutacion((poblacion),padres,capacidad,demanda,n,m,grafo);
        inversion(poblacion,padres,capacidad,demanda,n,m,grafo);

        regenerapoblacion(poblacion,capacidad,demanda,n,m,grafo);
        muestrapoblacion(poblacion,capacidad,demanda,n,m,grafo);
        muestramejor(poblacion,capacidad,demanda,n,m,grafo);
    }
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    //
    // mochilaAG(paq,n,peso);
    //Problema del coloreado de grafo

    //cada empresa dispone de cuatro frecuencias
    //cada una con capacidad de 13 unidades
    int capacidad[M] = {13,13,13,13};

    //cada antena tiene una demanda de ancho de banda
    int demanda[N] = {6,5,4,7,3,5,4};
    int grafo[N][N]={
        //  A B C D E F G
        {0,1,1,0,0,0,0}, //A
        {1,0,1,1,0,0,0}, //B
        {1,1,0,0,1,0,0}, //C
        {0,1,0,0,1,1,0}, //D
        {0,0,1,1,0,0,1}, //E
        {0,0,0,1,0,0,1}, //F
        {0,0,0,0,1,1,0}  //G
    };

    int n=N;
    int m=M;
    mochilaAG(capacidad,demanda,n,m,grafo);

    return 0;
}