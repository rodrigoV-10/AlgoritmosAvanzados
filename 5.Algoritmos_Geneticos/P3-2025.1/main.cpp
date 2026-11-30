#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <string>
#include <algorithm>
#define ITERACIONES 10
#define NUMIND 20
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.3

#define NBRARRAS 9
#define ITERACIONES_GRASP 10000
#define CANT_PEDIDOS 8
#define LONGITUD_BARRA 10
#define MAX_GEN NBRARRAS
#define MIN_GEN 1

#define ALFA 0.3

using namespace  std;

struct Barra {
    int id;
    int residuo;
};

int calculafitness(vector<int>cromo,int *pedidos) {
    vector<int> acumulado(NBRARRAS,0);
    for (int i=0; i<cromo.size(); i++) {
        int barra = cromo[i]-1;
        acumulado[barra]+=pedidos[i];
    }
    int incompletas=0;
    int desperdicio=0;
    for (int i=0; i<NBRARRAS; i++) {
        if (acumulado[i]>0 and acumulado[i]<LONGITUD_BARRA) {
            incompletas++;
            desperdicio+=LONGITUD_BARRA-acumulado[i];
        }
    }

    return desperdicio+incompletas;
}

bool aberracion(vector<int>ind,int cantidad_barras,int *pedidos) {
    vector<int>acumulado(NBRARRAS,0);
    //minimizar el desperdicio
    for (int i=0; i<ind.size(); i++) {
        int barra = ind[i]-1;
        acumulado[barra]+=pedidos[i];
    }
    //verificamos qu no supere la capacidad
    for (int i=0; i<NBRARRAS; i++) {
        if (acumulado[i]>LONGITUD_BARRA) {
            return true;
        }
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int *pedidos) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],pedidos)<<endl;
    }

}

string decimal(vector<int>ind) {
    string num="";
    for (int i=0;i<ind.size();i++)
        num+=to_string((ind[i]))+" ";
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

bool compara(Barra a,Barra b) {
    return a.residuo<b.residuo;
}

int buscarRCL(double RCL,vector<Barra>&candidatos) {
    int cont=0;
    for (int i=0; i<candidatos.size(); i++) {
        if (candidatos[i].residuo<=RCL) {
            cont++;
        }
    }
    return cont;
}

void grasp(int *pedidos,int n,vector<int>&individuo) {
    vector<int> residual(NBRARRAS,LONGITUD_BARRA);
    individuo.clear();
    //recorremos la cantidad de pedidos que tenemos
    for (int i=0; i<n; i++) {
        vector<Barra> candidatos;
        //recorremos las barras donde entra el pedido
        //estas son las barras que yo tengo
        for (int j=0; j<NBRARRAS ;j++) {
            if (residual[j]>=pedidos[i]) {
                Barra unaBarra;
                unaBarra.id = j;
                unaBarra.residuo = residual[j]-pedidos[i];
                //no estoy usando una barra, solo estoy evaluando
                candidatos.push_back(unaBarra);
            }
        }
        //si no existen candidatos descartamos la construccion
        //del individuo
        if (candidatos.empty()) {
            individuo.clear();
            return;
        }
        sort(candidatos.begin(),candidatos.end(),compara);
        int beta=candidatos[0].residuo;
        int tao = candidatos[candidatos.size()-1].residuo;
        double RCL = beta+ALFA*(tao-beta);
        int umbral = buscarRCL(RCL,candidatos);
        if (umbral==0)break;
        int indiceAleatorio = rand()%umbral;
        int barra = candidatos[indiceAleatorio].id;
        //actualizamos la longitud de esa barra
        residual[barra]-=pedidos[i];
        //se incrementa +1 por los indices de las barras pues comienza en 0
        //y nosotros manejamos genes diferentes de 0
        individuo.push_back(barra+1);
    }
}

void regenerapoblacion(vector<vector<int>> &poblacion,
        int *pedidos,int cantidad_barras){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [pedidos](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, pedidos);
            sumb += calculafitness(b, pedidos);

            return suma < sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void generapoblacion(vector<vector<int>> &poblacion,
    int *pedidos,int n,int cantidad_barras) {
    int cont=0;
    srand(time(NULL));
    for (int i=0; i<ITERACIONES_GRASP ; i++) {
        vector<int> individuo;
        // aqui también cambiar
        grasp(pedidos,n,individuo);
        if (!aberracion(individuo,cantidad_barras,pedidos)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
    regenerapoblacion(poblacion,pedidos,cantidad_barras);
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int *pedidos,int n,int cantidad_barras) {
    double sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=1.0/calculafitness(poblacion[i],pedidos);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*1.0/calculafitness(poblacion[i],pedidos)/sumafitness);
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
   int *pedidos,int n,int cantidad_barras) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,pedidos,n,cantidad_barras);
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
    int *pedidos, int cantidad_barras) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,cantidad_barras,pedidos))
                    poblacion.push_back(hijo);
            }
        }
}



void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int *pedidos, int cantidad_barras) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]=rand()%NBRARRAS+1;
            cont++;
        }
        if (!aberracion(padres[i],cantidad_barras,pedidos))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int *pedidos, int cantidad_barras) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]= MAX_GEN - padres[i][j] + MIN_GEN;
        }
        if (!aberracion(padres[i],cantidad_barras,pedidos))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int *paq,int peso){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],paq)>calculafitness(poblacion[i],paq))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],paq)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int *pedidos,int n,int cantidad_barras) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,pedidos,n,cantidad_barras);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,pedidos);
        cout << endl;
        seleccion(poblacion,padres,pedidos,n,cantidad_barras);
        casamiento(poblacion,padres,pedidos,cantidad_barras);
        mataclon(poblacion);
        mutacion((poblacion),padres,pedidos,cantidad_barras);
        inversion(poblacion,padres,pedidos,cantidad_barras);

        regenerapoblacion(poblacion,pedidos,cantidad_barras);
        muestrapoblacion(poblacion,pedidos);
        muestramejor(poblacion,pedidos,cantidad_barras);
    }
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    // mochilaAG(paq,n,peso);

    //Se requiere minimizar el desperdicio
    int pedidos[] = {5,2,3,10,3,7,2,10};
    int n = sizeof(pedidos)/sizeof(pedidos[0]);
    int cantidad_barras = NBRARRAS;

    mochilaAG(pedidos,n,cantidad_barras);

    return 0;
}