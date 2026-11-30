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


#define M 9
#define N 7

using namespace  std;

//todas las ciudades deben de tener un cable conectado
//solamente pueden instalar cables entre ciudades que tengan una conexion
//no es necesario que todas las ciudades esten comunicadas un único camino
//se desea minimizar la cantidad de cables instalados

int calculafitness(vector<int>cromo,int n,int aristas[M][2]) {
    int sumap=0;
    for (int i=0; i<cromo.size();i++) {
        sumap+=cromo[i];
    }
    return sumap;
}

bool aberracion(vector<int>ind,int n,int aristas[M][2]) {
    vector<bool>visitado(N,false);
    //si alguna ciudad no tiene un cable es una aberracion
    for (int i=0;i<ind.size();i++) {
        if (ind[i]==1) {
            int origen = aristas[i][0];
            int destino = aristas[i][1];
            visitado[origen]=true;
            visitado[destino]=true;
        }
    }
    //recorrer las ciudades
    for (int i=0; i<N; i++) {
        if (!visitado[i]) {
            return true;
        }
    }

    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int n,int aristas[M][2]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],n,aristas)<<endl;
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
    int n,int aristas[M][2]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<n; i++)
            individuo.push_back(rand()%2);
        if (!aberracion(individuo,n,aristas)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int n,int aristas[M][2]) {
    double sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=1.0/calculafitness(poblacion[i],n,aristas);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*1.0/calculafitness(poblacion[i],n,aristas)/sumafitness);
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
   int n,int aristas[M][2] ) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,n,aristas);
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
    int n,int aristas[M][2]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,n,aristas))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int n,int aristas[M][2]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [n,aristas](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, n,aristas);
            sumb += calculafitness(b, n,aristas);

            return suma < sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int n,int aristas[M][2]) {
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
        if (!aberracion(padres[i],n,aristas))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int n,int aristas[M][2]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],n,aristas))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int n,int aristas[M][2]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],n,aristas)>calculafitness(poblacion[i],n,aristas))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],n,aristas)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int n,int aristas[M][2]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,n,aristas);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        //muestrapoblacion(poblacion,n,aristas);
        cout << endl;
        seleccion(poblacion,padres,n,aristas);
        casamiento(poblacion,padres,n,aristas);
        mataclon(poblacion);
        mutacion((poblacion),padres,n,aristas);
        inversion(poblacion,padres,n,aristas);

        regenerapoblacion(poblacion,n,aristas);
        //muestrapoblacion(poblacion,n,aristas);
        muestramejor(poblacion,n,aristas);
    }
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    //
    // mochilaAG(paq,n,peso);

    //el problea cambia pues cada gen del cromosoma representará una arista

    int aristas[M][2] = {
        {0,1},  // A-B
        {0,2},  // A-C
        {1,2},  // B-C
        {1,3},  // B-D
        {2,4},  // C-E
        {3,4},  // D-E
        {3,5},  // D-F
        {4,6},  // E-G
        {5,6}   // F-G
    };
    int n = M;
    //todas las ciudades deben de tener un cable conectado
    //solamente pueden instalar cables entre ciudades que tengan una conexion
    //no es necesario que todas las ciudades esten comunicadas un único camino
    //se desea minimizar la cantidad de cables instalados
    mochilaAG(n,aristas);

    return 0;
}