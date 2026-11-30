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

#define FILA 3
#define COLUMNA 2

#define MAX_GEN 10
#define MIN_GEN 1

#define RAM_MAX 64
#define vCPUS_MAX 32

using namespace  std;

struct Modulo {
    int id;
    int RAM;
    int CPU;
    int valor;
    bool critico;
};

int calculafitness(vector<int>cromo,vector<Modulo>modulos,int n,int matriz[FILA][COLUMNA]) {
    int sumap=0;
    for (int i=0; i<cromo.size();i++) {
        int idx = cromo[i]-1;
        sumap+=modulos[idx].valor;
    }
    return sumap;
}

bool aberracion(vector<int>ind,vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    //se deben de tener al menos 2 modulos criticos
    int criticos=0;
    int sumaRam=0;
    int sumaNucleos=0;
    vector<bool> visitado(n,false);
    for (int i=0; i<ind.size();i++) {
        if (ind[i]<1 or ind[i]>n) {
            return true;
        }
        int idx = ind[i]-1;
        //verificamos que no se repita un módulo
        if (visitado[idx]) {
            return true;
        }
        visitado[idx]=true;
        criticos+=modulos[idx].critico;
        sumaRam+=modulos[idx].RAM;
        sumaNucleos+=modulos[idx].CPU;
    }
    //que no se encuentren los incompatibles
    for (int i=0;i<FILA;i++) {
        int x = matriz[i][0]-1;
        int y = matriz[i][1]-1;
        if (visitado[x] and visitado[y]) {
            return true;
        }
    }
    if (criticos<2 or sumaNucleos>vCPUS_MAX or sumaRam>RAM_MAX) {
        return true;
    }

    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],modulos,n,matriz)<<endl;
    }

}

string decimal(vector<int>ind) {
    string num="";
    for (int i=0;i<ind.size();i++)
        num+=to_string(ind[i])+" ";
    return num;
}

void mataclon(vector<vector<int>> &poblacion) {
    map<string,vector<int>> indunicos;

    for(int i=0;i<poblacion.size();i++) {
        string dec=decimal(poblacion[i]);
        indunicos[dec]=poblacion[i];
    }
    poblacion.clear();
    for(map<string,vector<int>>::iterator it=indunicos.begin();
        it!=indunicos.end();it++) {
        poblacion.push_back(it->second);
    }
}


void generapoblacion(vector<vector<int>> &poblacion,
    vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        int cantidad=rand()%(MAX_GEN-MIN_GEN+1)+MIN_GEN;
        for (int i=0; i<cantidad; i++)
            individuo.push_back(rand()%n+1);
        if (!aberracion(individuo,modulos,n,matriz)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],modulos,n,matriz);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],modulos,n,matriz)/sumafitness);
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
   vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,modulos,n,matriz);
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
    vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,modulos,n,matriz))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [modulos,n,matriz](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, modulos,n,matriz);
            sumb += calculafitness(b, modulos,n,matriz);
            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]=rand()%n+1;
            cont++;
        }
        if (!aberracion(padres[i],modulos,n,matriz))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]=MAX_GEN-padres[i][j]+MIN_GEN;
        }
        if (!aberracion(padres[i],modulos,n,matriz))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],modulos,n,matriz)<calculafitness(poblacion[i],modulos,n,matriz))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],modulos,n,matriz)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(vector<Modulo>&modulos,int n,int matriz[FILA][COLUMNA]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,modulos,n,matriz);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,modulos,n,matriz);
        cout << endl;
        seleccion(poblacion,padres,modulos,n,matriz);
        casamiento(poblacion,padres,modulos,n,matriz);
        mataclon(poblacion);
        mutacion((poblacion),padres,modulos,n,matriz);
        inversion(poblacion,padres,modulos,n,matriz);

        regenerapoblacion(poblacion,modulos,n,matriz);
        muestrapoblacion(poblacion,modulos,n,matriz);
        muestramejor(poblacion,modulos,n,matriz);
    }
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    //
    // mochilaAG(paq,n,peso);

    vector<Modulo> modulos={
        {1 ,8 ,4 ,180,true },
        {2 ,14,8 ,260,false},
        {3 ,10,4 ,210,false},
        {4 ,12,6 ,250,true },
        {5 ,18,10,310,false},
        {6 ,16,7 ,240,false},
        {7 ,6 ,3 ,150,true },
        {8 ,14,8 ,270,false},
        {9 ,10,5 ,220,true },
        {10,20,9 ,340,false}
    };
    int n = modulos.size();
    int matriz[FILA][COLUMNA] = {
        {2,5},
        {3,8},
        {6,10}
    };

    mochilaAG(modulos,n,matriz);

    return 0;
}