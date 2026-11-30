#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 50
#define NUMIND 20
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.3

#define MAQUINAS 5
#define OPERADORES 7

#define MAX_GEN 5
#define MIN_GEN 1

using namespace  std;

int calculafitness(vector<int>cromo,vector<int>Maquinas,vector<int>Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    int sumap=0;
    for (int i=0; i<cromo.size();i++) {
        int maq = cromo[i]-1;
        sumap+=matriz[i][maq];
    }
    return sumap;
}

bool aberracion(vector<int>ind,vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    //Cada maquina soporta una cantidad maxima de operadores
    vector<int> acumulado(MAQUINAS,0);
    //aqui acumulo lo que hay por maquina
    for (int i=0;i<ind.size();i++) {
        int maq = ind[i]-1;//hay un desfase por los indices
        //contamos los operadores
        acumulado[maq]++;
    }
    //Luego verifico que no se pase de su tope
    for (int i=0;i<acumulado.size();i++) {
        if (acumulado[i]>Maquinas[i]) {
            return true;
        }
    }
    //Para que la linea de produccion este active al menos debe de haber un operador
    for (int i=0;i<acumulado.size();i++) {
        if (acumulado[i]==0) {
            return true;
        }
    }

    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],Maquinas,Operadores,n,matriz)<<endl;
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
    vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    int cont=0;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<n; i++)
            individuo.push_back(rand()%MAQUINAS+1);
        if (!aberracion(individuo,Maquinas,Operadores,n,matriz)) {
            poblacion.push_back(individuo);
            cont++;
        }
        //cout<<cont<<endl;
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],Maquinas,Operadores,n,matriz);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],Maquinas,Operadores,n,matriz)/sumafitness);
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
   vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,Maquinas,Operadores,n,matriz);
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
    vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,Maquinas,Operadores,n,matriz))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [Maquinas,Operadores,n,matriz](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a,Maquinas,Operadores,n,matriz);
            sumb += calculafitness(b, Maquinas,Operadores,n,matriz);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    if (padres.empty()) return;
    int nmutaciones=round(padres[0].size()*TMUTACION);
    for (int i=0;i<padres.size();i++) {
        int cont=0;
        while (cont<nmutaciones) {
            int gen=rand()%padres[i].size();
            //aqui hay que cambiar si son numeros enteros
            padres[i][gen]=rand()%MAQUINAS+1;
            cont++;
        }
        if (!aberracion(padres[i],Maquinas,Operadores,n,matriz))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            padres[i][j]=MAX_GEN - padres[i][j] + MIN_GEN;
        }
        if (!aberracion(padres[i],Maquinas,Operadores,n,matriz))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],Maquinas,Operadores,n,matriz)<calculafitness(poblacion[i],Maquinas,Operadores,n,matriz))
            mejor=i;

    cout << endl<<"La mejor solucion tiene como ganancia:" << calculafitness(poblacion[mejor],Maquinas,Operadores,n,matriz)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(vector<int>&Maquinas,vector<int>&Operadores,int n,int matriz[OPERADORES][MAQUINAS]) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,Maquinas,Operadores,n,matriz);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        muestrapoblacion(poblacion,Maquinas,Operadores,n,matriz);
        cout << endl;
        seleccion(poblacion,padres,Maquinas,Operadores,n,matriz);
        casamiento(poblacion,padres,Maquinas,Operadores,n,matriz);
        mataclon(poblacion);
        mutacion((poblacion),padres,Maquinas,Operadores,n,matriz);
        inversion(poblacion,padres,Maquinas,Operadores,n,matriz);

        regenerapoblacion(poblacion,Maquinas,Operadores,n,matriz);
        // muestrapoblacion(poblacion,paq);
        //muestramejor(poblacion,Maquinas,Operadores,n,matriz);
    }
    vector<int>mejor=poblacion[0];
    cout<<"La mejor solucion tiene como ganancia: "<<calculafitness(mejor,Maquinas,Operadores,n,matriz)<<endl;
}

int main() {
    // int paq[]={1,2,2,12,4};
    // int n=sizeof(paq)/sizeof(paq[0]);
    // int peso=15;
    vector<int>Maquinas(MAQUINAS);
    //cada maquina soporta una cantidad máxima de operadores
    Maquinas={2,3,1,4,3};
    vector<int>Operadores(OPERADORES);
    int n = Operadores.size();
    //mochilaAG(paq,n,peso);
    int matriz[OPERADORES][MAQUINAS]={
        {3,4,5,3,6},
        {3,2,1,2,5},
        {1,8,5,3,1},
        {3,6,4,6,3},
        {8,2,10,4,9},
        {7,6,3,2,3},
        {4,5,1,3,6}
    };
    mochilaAG(Maquinas,Operadores,n,matriz);

    return 0;
}