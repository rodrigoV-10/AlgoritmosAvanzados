#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <string>
#include <algorithm>
#define ITERACIONES 10
#define NUMIND 10
#define TSELECCION 0.5
#define PCASAMIENTO 0.4
#define TMUTACION 0.3

#define CANT_SERVIDORES 4
#define MAX_GEN 4
#define MIN_GEN 1

using namespace  std;

int calculafitness(vector<int>cromo,int *tareas) {
    //Para evaluar la calidad de solución
    //1. Se calcula la carga total de un servidor
    //2. Se identifica la carga máxima, es decir el servidor más ocupado
    //3. Minimizar la carga máxima
    vector<int> acumulado(CANT_SERVIDORES,0);

    for (int i=0;i<cromo.size();i++) {
        int servidor = cromo[i]-1; //por el tema de los indices en los arreglos
        acumulado[servidor]+=tareas[i];
    }
    //realizo una comparacion
    int mayor=0;
    for (int i=0;i<CANT_SERVIDORES;i++) {
        if (acumulado[i]>mayor) {
            mayor=acumulado[i];
        }
    }
    return mayor;
}

//si me salgo del rango es decir 0 o mayor que 4 entonces es una aberración
bool aberracion(vector<int>ind,vector<int>&servidores,int *tareas) {
    for (int i=0;i<ind.size();i++) {
        if (ind[i]<1 or ind[i]>CANT_SERVIDORES) {
            return true;
        }
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int *paq) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],paq)<<endl;
    }

}

string decimal(vector<int>ind) {
    string cadena="";
    for (int i=0;i<ind.size();i++)
        cadena+=to_string(ind[i])+" ";
    return cadena;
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
    int *tareas,int n,vector<int>&servidores) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<n; i++)
            individuo.push_back(rand()%CANT_SERVIDORES+1);
        if (!aberracion(individuo,servidores,tareas)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int *tareas,int n,vector<int>&servidores) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],tareas);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],tareas)/sumafitness);
        supervivencia.push_back(superfit);
    }
}
void cargaruleta(vector<int >supervivencia,int *ruleta) {
    int cont=0;
    for (int i=0;i<supervivencia.size() and cont<100;i++)
        for (int j=0;j<supervivencia[i] and cont<100;j++) {
            ruleta[cont++]=i;
        }
    while (cont<100) {
        ruleta[cont++]=-1;
    }
}



void seleccion(vector<vector<int>>poblacion,vector<vector<int>> &padres,
   int *tareas,int n,vector<int>&servidores ) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,tareas,n,servidores);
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
    int *tareas, vector<int>&servidores) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,servidores,tareas))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int *tareas,vector<int>&servidores){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [tareas](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, tareas);
            sumb += calculafitness(b, tareas);

            return suma < sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int *tareas,vector<int>&servidores) {
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]=rand()%CANT_SERVIDORES+1;
            cont++;
        }
        if (!aberracion(padres[i],servidores,tareas))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int *tareas,vector<int>&servidores) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]= MAX_GEN - padres[i][j] + MIN_GEN;
        }
        if (!aberracion(padres[i],servidores,tareas))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int *tareas,vector<int>&servidores){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],tareas)>calculafitness(poblacion[i],tareas))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],tareas)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int *tareas,int n,vector<int>&servidores) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,tareas,n,servidores);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        //muestrapoblacion(poblacion,tareas);
        cout << endl;
        seleccion(poblacion,padres,tareas,n,servidores);
        casamiento(poblacion,padres,tareas,servidores);
        mataclon(poblacion);
        mutacion((poblacion),padres,tareas,servidores);
        inversion(poblacion,padres,tareas,servidores);

        regenerapoblacion(poblacion,tareas,servidores);
        muestrapoblacion(poblacion,tareas);
        muestramejor(poblacion,tareas,servidores);
    }
    cout << endl;
    vector<int> mejor=poblacion[0];
    vector<int> acumulado(CANT_SERVIDORES,0);
    for (int i=0; i < mejor.size(); i++) {
        int servidor = mejor[i]-1;
        acumulado[servidor]+=tareas[i];
    }
    for (int i=0; i < CANT_SERVIDORES; i++) {
        cout<<"Servidor: "<<i+1<<" "<<acumulado[i]<<endl;
    }
}

int main() {
    //un cromosoma tiene la longitud de las tareas
    //en cada indice de ese cromosoma van valores del 1 al 4
    //estos indican en que servidores se encuentran
    //Se muestran valores de 25 hasta 30
    int tareas[]={15,10,8,20,5,12,18,7};
    int n=sizeof(tareas)/sizeof(tareas[0]);
    vector<int>servidores(CANT_SERVIDORES,0);

    mochilaAG(tareas,n,servidores);

    return 0;
}