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

#define CAMIONES 2
#define EQUIPOS 7

using namespace  std;

int calculafitness(vector<int>cromo,int* capacidad,int* pesos,int* beneficio,int n,
    int m,int grafo[EQUIPOS][EQUIPOS]) {
    int sumap=0;
    for (int i=0;i<CAMIONES;i++) {
        for (int j=0;j<EQUIPOS;j++) {
            int idx=i*n+j;
            sumap+=cromo[idx]*beneficio[j];
        }
    }
    return sumap;
}

bool soportaPeso(vector<int>aux,int capacidad,int *peso) {
    int suma=0;
    for (int i=0;i<aux.size();i++) {
        suma+=aux[i]*peso[i];
    }
    if (suma>capacidad) {
        return true;
    }
    else {
        return false;
    }
}

bool validarDependencias(vector<int>aux,int grafo[EQUIPOS][EQUIPOS]) {
    for (int i=0;i<aux.size();i++) {
        for (int j=0;j<aux.size();j++) {
            if (grafo[i][j]==1 and aux[i]==0 and aux[j]==1) {
                return true;
            }
        }
    }
    return false;
}

bool aberracion(vector<int>ind,int* capacidad,int* pesos,
    int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {
    //dependencias y que no pasen el peso
    for (int i=0;i<CAMIONES;i++) {
        vector<int> aux;
        for (int j=0;j<EQUIPOS;j++) {
            int idx = i*n+j;
            aux.push_back(ind[idx]);
        }
        //validar capacidad
        if (soportaPeso(aux,capacidad[i],pesos)) {
            return true;
        }
        //validar dependencias
        if (validarDependencias(aux,grafo)) {
            return true;
        }
    }

    //no duplicar equipos
    vector<bool>visitado(n,false);
    // for (int i=0;i<n;i++) {
    //     int cantidad=0;
    //     for (int j=0;j<m;j++) {
    //         int idx = j*n+i;
    //         cantidad+=ind[idx];
    //     }
    //     if (cantidad>1) {
    //         return true;
    //     }
    // }
    for (int i=0; i<m;i++) {
        for (int j=0;j<n;j++) {
            int idx = i*n+j;
            if (ind[idx]==1) {
                if (visitado[j]==1) {
                    return true;
                }
                visitado[j]=true;
            }
        }
    }

    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int* capacidad,int* pesos,
    int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],capacidad,pesos,beneficio,n,m,grafo)<<endl;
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
    int* capacidad,int* pesos,int* beneficio,int n,int m,
    int grafo[EQUIPOS][EQUIPOS]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<n*m; i++) {
            int aux = rand()%CAMIONES;
            int idx = aux*n+i;
            individuo.push_back(rand()%2);
        }
        if (!aberracion(individuo,capacidad,pesos,beneficio,n,m,grafo)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int* capacidad,int* pesos,int* beneficio,int n,
    int m,int grafo[EQUIPOS][EQUIPOS]) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],capacidad,pesos,beneficio,n,m,grafo);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],capacidad,pesos,beneficio,n,m,grafo)/sumafitness);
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
   int* capacidad,int* pesos,int* beneficio,int n,int m,
   int grafo[EQUIPOS][EQUIPOS]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,capacidad,pesos,beneficio,n,m,grafo);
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
    int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,capacidad,pesos,beneficio,n,m,grafo))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [capacidad,pesos,beneficio,n,m,grafo](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, capacidad,pesos,beneficio,n,m,grafo);
            sumb += calculafitness(b,capacidad,pesos,beneficio,n,m,grafo);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {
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
        if (!aberracion(padres[i],capacidad,pesos,beneficio,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],capacidad,pesos,beneficio,n,m,grafo))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],capacidad,pesos,beneficio,n,m,grafo)<calculafitness(poblacion[i],capacidad,pesos,beneficio,n,m,grafo))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],capacidad,pesos,beneficio,n,m,grafo)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int* capacidad,int* pesos,int* beneficio,int n,int m,int grafo[EQUIPOS][EQUIPOS]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,capacidad,pesos,beneficio,n,m,grafo);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,capacidad,pesos,beneficio,n,m,grafo);
        cout << endl;
        seleccion(poblacion,padres,capacidad,pesos,beneficio,n,m,grafo);
        casamiento(poblacion,padres,capacidad,pesos,beneficio,n,m,grafo);
        mataclon(poblacion);
        mutacion((poblacion),padres,capacidad,pesos,beneficio,n,m,grafo);
        inversion(poblacion,padres,capacidad,pesos,beneficio,n,m,grafo);

        regenerapoblacion(poblacion,capacidad,pesos,beneficio,n,m,grafo);
        muestrapoblacion(poblacion,capacidad,pesos,beneficio,n,m,grafo);
        muestramejor(poblacion,capacidad,pesos,beneficio,n,m,grafo);
    }
}

int main() {
    int capacidad[CAMIONES]={12,15};
    int pesos[EQUIPOS] = {3,4,5,6,4,7,5};
    int beneficio[EQUIPOS] = {12,18,30,38,35,42,28};

    int grafo[EQUIPOS][EQUIPOS]={
        // A B C D E F G
        {0,0,1,0,0,0,0}, // A
        {0,0,0,1,0,1,0}, // B
        {0,0,0,0,1,0,0}, // C
        {0,0,0,0,0,0,0}, // D
        {0,0,0,0,0,0,0}, // E
        {0,0,0,0,0,0,0}, // F
        {0,0,0,0,0,0,0}  // G
    };
    int n=EQUIPOS;
    int m=CAMIONES;

    mochilaAG(capacidad,pesos,beneficio,n,m,grafo);

    return 0;
}