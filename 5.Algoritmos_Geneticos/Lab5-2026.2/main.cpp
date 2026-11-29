#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 10
#define NUMIND 20
#define TSELECCION 0.3
#define PCASAMIENTO 0.5
#define TMUTACION 0.3
#define N 10
#define M 64
#define C 32
#define FILA 3
#define COLUMNA 2

using namespace  std;

//Nombre: Rodrigo Valentin Maco Quispe
//Codigo: 20225920

struct Software {
    int id;
    int RAM;
    int CPU;
    int valor;
    bool critico;
};

int calculafitness(vector<int>cromo,vector<Software>modulos,int n,int ram_maxima,int nucleos_maximos) {
    int sumap=0;
    for(int i=0;i<cromo.size();i++) {
        sumap+=cromo[i]*modulos[i].valor;
    }
    return sumap;
}

bool aberracion(vector<int>ind,vector<Software>&modulos,int n,int ram_maxima,
    int nucleos_maximos,int matriz[FILA][COLUMNA]) {
    ////mochilaAG(paq,n,peso);
    //debemos de tener al menos 2 modulos de seguridad criticos
    //debemos evitar los pares (2,5), (3,8) , (6,10)
    //recorremos nuestro cromosoma
    int cont_criticos=0;
    int suma_ram=0;
    int suma_nucleos=0;
    for (int i=0;i<n;i++) {
        //verificamos si es critico
        cont_criticos+= ind[i] and modulos[i].critico;
        //cout<<idx<<endl;
        suma_nucleos+=modulos[i].CPU * ind[i];
        suma_ram+=modulos[i].RAM * ind[i];

    }
    //cout<<"prematriz: "<<endl;
    //otro for para recorrer las incompatibilidades
    //recorremos el cromosoma
     for (int i=0; i<FILA; i++) {
         int x = matriz[i][0]-1;
         int y = matriz[i][1]-1;
         if (ind[x] and ind[y]) {
             return true;
         }
     }
    //cout<<"post"<<endl;
    //seria una aberracion pues no cumple los requisitos
    if (cont_criticos<2 or suma_nucleos>nucleos_maximos or suma_ram>ram_maxima) return true;
    // if (suma_nucleos>nucleos_maximos) return true;
    // if (suma_ram>ram_maxima) return true;
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,vector<Software>&modulos,
    int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],modulos,n,ram_maxima,nucleos_maximos)<<endl;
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
    vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<N; i++)
            individuo.push_back(rand()%2);
        if (!aberracion(individuo,modulos,n,ram_maxima,nucleos_maximos,matriz)) {
            poblacion.push_back(individuo);
            cont++;
        }
        //cout<<cont<<endl;
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],modulos,n,ram_maxima,nucleos_maximos);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],modulos,n,ram_maxima,nucleos_maximos)/sumafitness);
        supervivencia.push_back(superfit);
    }
}
void cargaruleta(vector<int >supervivencia,int *ruleta) {
    int cont=0;
    //modifique el carga ruleta para evitar desborde
    for (int i=0;i<supervivencia.size() and cont<100;i++)
        for (int j=0;j<supervivencia[i] and cont<100;j++) {
            ruleta[cont++]=i;
        }
    while (cont<100) {
        ruleta[cont++]=-1;
    }
}



void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
   vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,modulos,n,ram_maxima,nucleos_maximos);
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
    vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,modulos,n,ram_maxima,nucleos_maximos,matriz))
                    poblacion.push_back(hijo);
            }


        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [modulos,n,ram_maxima,nucleos_maximos](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, modulos,n,ram_maxima,nucleos_maximos);
            sumb += calculafitness(b, modulos,n,ram_maxima,nucleos_maximos);
            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

// void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
//     int *paq, int peso) {
//     int nmutaciones=round(padres[0].size()*TMUTACION);
//     for (int i=0;i<padres.size();i++) {
//         int cont=0;
//         while (cont<nmutaciones) {
//             int gen=rand()%padres[i].size();
//             //aqui hay que cambiar si son numeros enteros
//             if (padres[i][gen]==0) padres[i][gen]=1;
//             else padres[i][gen]=0;
//             cont++;
//         }
//         if (!aberracion(padres[i],peso,paq))
//             poblacion.push_back(padres[i]);
//     }
// }
//
// void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
//     int *paq, int peso) {
//
//     for (int i=0;i<padres.size();i++) {
//         for (int j=0;j<padres[i].size();j++) {
//             //cambiar para numeros enteros
//             if (padres[i][j]==0) padres[i][j]=1;
//             else padres[i][j]=0;
//         }
//         if (!aberracion(padres[i],peso,paq))
//             poblacion.push_back(padres[i]);
//     }
// }

void muestramejor(vector<vector<int>> poblacion,
        vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso (porque ordene en el paso de regenerapoblacion)
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],modulos,n,ram_maxima,nucleos_maximos)<calculafitness(poblacion[i],modulos,n,ram_maxima,nucleos_maximos))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],modulos,n,ram_maxima,nucleos_maximos)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(vector<Software>&modulos,int n,int ram_maxima,int nucleos_maximos,int matriz[FILA][COLUMNA]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,modulos,n,ram_maxima,nucleos_maximos,matriz);
    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,modulos,n,ram_maxima,nucleos_maximos,matriz);
        cout << endl;
        seleccion(poblacion,padres,modulos,n,ram_maxima,nucleos_maximos,matriz);
        casamiento(poblacion,padres,modulos,n,ram_maxima,nucleos_maximos,matriz);
        mataclon(poblacion);
        // mutacion((poblacion),padres,paq,peso);
        // inversion(poblacion,padres,paq,peso);
        regenerapoblacion(poblacion,modulos,n,ram_maxima,nucleos_maximos,matriz);
        //muestrapoblacion(poblacion,modulos,n,ram_maxima,nucleos_maximos);
    }
    //muestramejor(poblacion,modulos,n,ram_maxima,nucleos_maximos,matriz);
    cout<<"Modulos seleccionados : ";
    vector<int> mejor=poblacion[0];
    int sumaRam=0;
    int sumaCPU=0;
    for (int i=0; i<mejor.size(); i++) {
        if (mejor[i]) {
            cout<<i+1<<" ";
            sumaCPU+=modulos[i].CPU ;
            sumaRam+=modulos[i].RAM ;
        }
    }
    cout<<endl<<"Valor operativo total: "<<calculafitness(mejor,modulos,n,ram_maxima,nucleos_maximos)<<endl;
    cout<<"(RAM: "<<sumaRam<<"/64GB, CPU:"<<sumaCPU<<"/32 vCPUs)"<<endl;
    //muestramejor(poblacion,modulos,n,ram_maxima,nucleos_maximos,matriz);
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;

    //mochilaAG(paq,n,peso);
    //debemos de tener al menos 2 modulos de seguridad criticos
    //debemos evitar los pares (2,5), (3,8) , (6,10)
    vector<Software> modulos = {
        {1,  8, 4,180,true },
        { 2,14, 8,260,false},
        { 3,10, 4,210,false},
        {4, 12, 6,250,true },
        {5, 18,10,310,false},
        { 6,16, 7,240,false},
        { 7, 6, 3,150,true },
        { 8,14, 8,270,false},
        { 9,10, 5,220,true },
        {10,20, 9,340,false}
    };

    int matriz[FILA][COLUMNA] = {
        {2,5},
        {3,8},
        {6,10}
    };
    mochilaAG(modulos,N,M,C,matriz);
    return 0;
}