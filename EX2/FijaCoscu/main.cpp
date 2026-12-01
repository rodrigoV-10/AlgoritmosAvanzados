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

#define N 10
#define RAM 64
#define vCPUs 32

#define FILAS 3
#define COLUMNAS 2

#define MAX_GEN 10
#define MIN_GEN 1

using namespace  std;

struct Modulos {
    int id;
    int ram;
    int cpu;
    int valor;
    bool critrico;
};

int calculafitness(vector<int>cromo,vector<Modulos>modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    int sumap=0;
    for (int i=0;i<cromo.size();i++) {
        int indice = cromo[i]-1; //desfase de 1 porque el arreglo empieza en 0
        sumap+=modulos[indice].valor;
    }
    return sumap;
}

bool aberracion(vector<int>ind,vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    //no superar la RAM
    int criticos=0,peso=0,acumularCPU=0;
    vector<bool> visitado(n,false);
    for (int i=0;i<ind.size();i++) {
        int idx = ind[i]-1;
        if (modulos[idx].critrico) {
            criticos++;
        }
        //verificar que no se repita un modulo
        if (visitado[idx]) {
            return true;
        }
        visitado[idx]=true;
        peso+=modulos[idx].ram;
        acumularCPU+=modulos[idx].cpu;
    }
    if (criticos<2 or peso>RAM or acumularCPU>vCPUs) {
        return true;
    }
    //no tienen que estar modulos incompatibles
    for (int i=0;i<FILAS;i++) {
        int x=incompatibilidades[i][0]-1;
        int y=incompatibilidades[i][1]-1;
        if (visitado[x] and visitado[y]) {
            return true;
        }
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],modulos,n,incompatibilidades)<<endl;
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
    vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        int cantidad = rand()%(MAX_GEN-MIN_GEN+1)+MIN_GEN;
        for (int i=0; i<cantidad; i++)
            individuo.push_back(rand()%n+1);
        if (!aberracion(individuo,modulos,n,incompatibilidades)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],modulos,n,incompatibilidades);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],modulos,n,incompatibilidades)/sumafitness);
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
   vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,modulos,n,incompatibilidades);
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
    vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,modulos,n,incompatibilidades))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [modulos,n,incompatibilidades](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, modulos,n,incompatibilidades);
            sumb += calculafitness(b, modulos,n,incompatibilidades);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]=rand()%n+1;
            cont++;
        }
        if (!aberracion(padres[i],modulos,n,incompatibilidades))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]=MAX_GEN-padres[i][j]+MIN_GEN;
        }
        if (!aberracion(padres[i],modulos,n,incompatibilidades))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],modulos,n,incompatibilidades)<calculafitness(poblacion[i],modulos,n,incompatibilidades))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],modulos,n,incompatibilidades)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(vector<Modulos>&modulos,int n,int incompatibilidades[FILAS][COLUMNAS]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,modulos,n,incompatibilidades);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,modulos,n,incompatibilidades);
        cout << endl;
        seleccion(poblacion,padres,modulos,n,incompatibilidades);
        casamiento(poblacion,padres,modulos,n,incompatibilidades);
        mataclon(poblacion);
        mutacion((poblacion),padres,modulos,n,incompatibilidades);
        inversion(poblacion,padres,modulos,n,incompatibilidades);

        regenerapoblacion(poblacion,modulos,n,incompatibilidades);
        muestrapoblacion(poblacion,modulos,n,incompatibilidades);
        muestramejor(poblacion,modulos,n,incompatibilidades);
    }
}

int main() {
    int incompatibilidades[FILAS][COLUMNAS]={
        {2,5},
        {3,8},
        {6,10}
    };
    vector<Modulos> modulos={
        { 1, 8, 4,180, true},
        { 2,14, 8,260,false},
        { 3,10, 4,210,false},
        { 4,12, 6,250, true},
        { 5,18,10,310,false},
        { 6,16, 7,240,false},
        { 7, 6, 3,150, true},
        { 8,14, 8,270,false},
        { 9,10, 5,220, true},
        {10,20, 9,340,false}
    };

    int n=N;

    mochilaAG(modulos,n,incompatibilidades);

    return 0;
}