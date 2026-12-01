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

#define N 6
#define M 2

using namespace  std;


int calculafitness(vector<int>cromo,int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    int sumap=0;
    for (int i=0; i<m; i++) {
        for (int j=0; j<n; j++) {
            int idx=i*n+j;
            sumap+=cromo[idx]*beneficio[j];
        }
    }
    return sumap;
}

bool esIncompatible(vector<int>paqs,int grafo[N][N]) {
    for (int i=0;i<N;i++) {
        for (int j=i+1;j<N;j++) {
            if (paqs[i]==1 and paqs[j]==1 and grafo[i][j]==1) {
                return true;
            }
        }
    }
    return false;
}

bool aberracion(vector<int>ind,int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    //1. verificamos la capacidad
    //recorremos cada camion
    vector<bool>visitado(N,false);
    for (int i=0; i<m ; i++) {
        //cada paquete que tiene asignado
        int cont=0;
        for (int j=0;j<n;j++) {
            int idx = i*n+j;
            if (ind[idx]==1) {
                if (visitado[j]) {
                    return true;
                }
                visitado[j]=true;
                cont+=pesos[j];
            }
        }
        if (cont>camiones[i]) {
            return true;
        }
    }

    //2. Incompatibilidades
    //por camion
    for (int i=0; i<M ;i++) {
        //los paquetes que tiene
        vector<int> paqs;
        for (int j=0;j<N;j++) {
            paqs.push_back(ind[j]);
        }
        if (esIncompatible(paqs,grafo)) {
            return true;
        }
    }


    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],camiones,pesos,beneficio,n,m,grafo)<<endl;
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
    int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    int cont=0;
    srand(time(NULL));
    int long_cromo = n*m;
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<long_cromo; i++)
            individuo.push_back(rand()%2);
        if (!aberracion(individuo,camiones,pesos,beneficio,n,m,grafo)) {
            poblacion.push_back(individuo);
            cont++;
        }
        //cout<<cont<<endl;
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],camiones,pesos,beneficio,n,m,grafo);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],camiones,pesos,beneficio,n,m,grafo)/sumafitness);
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
   int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,camiones,pesos,beneficio,n,m,grafo);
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
    int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,camiones,pesos,beneficio,n,m,grafo))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [camiones,pesos,beneficio,n,m,grafo](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, camiones,pesos,beneficio,n,m,grafo);
            sumb += calculafitness(b, camiones,pesos,beneficio,n,m,grafo);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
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
        if (!aberracion(padres[i],camiones,pesos,beneficio,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],camiones,pesos,beneficio,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],camiones,pesos,beneficio,n,m,grafo)<calculafitness(poblacion[i],camiones,pesos,beneficio,n,m,grafo))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],camiones,pesos,beneficio,n,m,grafo)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int* camiones,int* pesos,int* beneficio,int n,int m,int grafo[N][N]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,camiones,pesos,beneficio,n,m,grafo);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        //muestrapoblacion(poblacion,camiones,pesos,beneficio,n,m,grafo);
        cout << endl;
        seleccion(poblacion,padres,camiones,pesos,beneficio,n,m,grafo);
        casamiento(poblacion,padres,camiones,pesos,beneficio,n,m,grafo);
        mataclon(poblacion);
        //mutacion((poblacion),padres,camiones,pesos,beneficio,n,m,grafo);
        //inversion(poblacion,padres,camiones,pesos,beneficio,n,m,grafo);

        regenerapoblacion(poblacion,camiones,pesos,beneficio,n,m,grafo);
        muestrapoblacion(poblacion,camiones,pesos,beneficio,n,m,grafo);
        muestramejor(poblacion,camiones,pesos,beneficio,n,m,grafo);
    }
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    //
    // mochilaAG(paq,n,peso);

    //cantidad que soporta cada camion
    int camiones[M]= {12,15};

    int pesos[N] = {5,8,10,12,4,7};

    int n=N;
    int m=M;

    int beneficio[N] = {20,30,45,50,15,25};

    int grafo[N][N] = {
        {0,1,0,0,0,0},
        {1,0,1,0,0,0},
        {0,1,0,1,0,0},
        {0,0,1,0,1,0},
        {0,0,0,1,0,1},
        {0,0,0,0,1,0}
    };

    mochilaAG(camiones,pesos,beneficio,n,m,grafo);

    return 0;
}