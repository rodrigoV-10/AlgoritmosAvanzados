#include <iostream>
#include <vector>
#include <map>
#include <ctime>
#include <cmath>
#include <algorithm>
#define ITERACIONES 80
#define NUMIND 16
#define TSELECCION 0.5
#define PCASAMIENTO 0.5
#define TMUTACION 0.3

#define NTAREAS 9
#define NAGENTES 3
#define PRESUPUESTO 90

using namespace  std;

//maximizar ganancia total
//respetando el presupuesto
int calculafitness(vector<int>cromo,int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    int sumap=0;
    for (int i=0;i<NAGENTES;i++) {
        for (int j=0;j<NTAREAS;j++) {
            int idx = i*NTAREAS+j;
            if (cromo[idx]==1) {
                sumap+=cromo[idx]*ganancias[i][j];
            }
        }
    }
    return sumap;
}

bool validarCosto(vector<int>aux,int costos[NAGENTES][NTAREAS],int presupuesto,int pos) {
    int acumula=0;
    for (int i=0;i<aux.size();i++) {
        acumula+=aux[i]*costos[pos][i];
    }
    if (acumula>presupuesto) {
        return true;
    }
    return false;
}

bool aberracion(vector<int>ind,int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    //cada tarea debe ser asignada a un solo agente
    //chapamos un agente
    vector<bool> visited(tareas,false);
    for (int i=0;i<agentes;i++) {
        //nos movemos en sus tareas
        for (int j=0;j<tareas;j++) {
            int idx=i*tareas+j;
            if (ind[idx]==1) {
                if (visited[j]==1) {
                    return true;
                }
                visited[j]=true;
            }
        }
    }


    //no pasarnos del presupuestos
    for (int i=0;i<agentes;i++) {
        vector<int>aux;
        for (int j=0;j<tareas;j++) {
            int idx=i*tareas+j;
            aux.push_back(ind[idx]);
        }
        int pos=i;
        if (validarCosto(aux,costos,PRESUPUESTO,pos)) {
            return true;
        }
    }
    return false;
}

void muestrapoblacion(vector<vector<int>>poblacion,int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    for(int i=0;i<poblacion.size();i++) {
        for(int j=0;j<poblacion[i].size();j++) {
            cout<<poblacion[i][j]<<" ";
        }
        cout<<" fo="<< calculafitness(poblacion[i],costos,ganancias,agentes,tareas)<<endl;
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
    int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    int cont=0;
    int long_cromo=agentes*tareas;
    srand(time(NULL));
    while (cont<NUMIND) {
        vector<int> individuo;
        // aqui también cambiar
        for (int i=0; i<long_cromo; i++) {
            individuo.push_back(rand()%2);
        }
        if (!aberracion(individuo,costos,ganancias,agentes,tareas)) {
            poblacion.push_back(individuo);
            cont++;
        }
    }
}

void calculasupervivencia(vector<vector<int>>poblacion,
    vector<int> &supervivencia,int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    int sumafitness=0;

    for(int i=0;i<poblacion.size();i++)
        sumafitness+=calculafitness(poblacion[i],costos,ganancias,agentes,tareas);
    for (int i=0;i<poblacion.size();i++) {
        int superfit;
        superfit=round(100*(double)calculafitness(poblacion[i],costos,ganancias,agentes,tareas)/sumafitness);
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
   int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    int ruleta[100]{-1};
    vector<int>supervivencia;
    calculasupervivencia(poblacion,supervivencia,costos,ganancias,agentes,tareas);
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
    int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {

    for(int i=0;i<padres.size();i++)
        for(int j=0;j<padres.size();j++) {
            if (i!=j) {
                vector<int>hijo;
                creahijo(padres[i],padres[j],hijo);
                if (!aberracion(hijo,costos,ganancias,agentes,tareas))
                    poblacion.push_back(hijo);
            }
        }
}


void regenerapoblacion(vector<vector<int>> &poblacion,
        int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas){
    mataclon(poblacion);
    // se evita emplear variables globales
    sort(poblacion.begin(), poblacion.end(),
         [costos,ganancias,agentes,tareas](const vector<int>& a, const vector<int>& b) {
            int suma=0, sumb=0;
            suma += calculafitness(a, costos,ganancias,agentes,tareas);
            sumb += calculafitness(b, costos,ganancias,agentes,tareas);

            return suma > sumb;
         });
    if (poblacion.size()>NUMIND)
        poblacion.erase(poblacion.begin()+NUMIND,poblacion.end());

}

void mutacion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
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
        if (!aberracion(padres[i],costos,ganancias,agentes,tareas))
            poblacion.push_back(padres[i]);
    }
}

void inversion(vector<vector<int>> &poblacion,vector<vector<int>>padres,
    int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {

    for (int i=0;i<padres.size();i++) {
        for (int j=0;j<padres[i].size();j++) {
            //cambiar para numeros enteros
            if (padres[i][j]==0) padres[i][j]=1;
            else padres[i][j]=0;
        }
        if (!aberracion(padres[i],costos,ganancias,agentes,tareas))
            poblacion.push_back(padres[i]);
    }
}

void muestramejor(vector<vector<int>> poblacion,
        int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas){
    int mejor=0;
    // puede mejorarse ya que esta muestra mejor lo busca en toda la poblaciÃ³n
    // desde luego se puede asumir que es la posiciÃ³n 0 para nuestro caso
    for(int i=0;i<poblacion.size();i++)
        if(calculafitness(poblacion[mejor],costos,ganancias,agentes,tareas)<calculafitness(poblacion[i],costos,ganancias,agentes,tareas))
            mejor=i;

    cout << endl<<"La mejor solucion es:" << calculafitness(poblacion[mejor],costos,ganancias,agentes,tareas)<<endl;
    for(int i=0;i<poblacion[mejor].size();i++)
        cout << poblacion[mejor][i] << "  ";

    cout << endl;
    //return peso-calculafitness(poblacion[mejor],paq);
}

void mochilaAG(int costos[NAGENTES][NTAREAS],int ganancias[NAGENTES][NTAREAS],int agentes,int tareas) {
    vector<vector<int>> poblacion;
    generapoblacion(poblacion,costos,ganancias,agentes,tareas);

    for(int i=0;i<ITERACIONES;i++) {
        vector<vector<int>>padres;
        //muestrapoblacion(poblacion,costos,ganancias,agentes,tareas);
        cout << endl;
        seleccion(poblacion,padres,costos,ganancias,agentes,tareas);
        casamiento(poblacion,padres,costos,ganancias,agentes,tareas);
        mataclon(poblacion);
        //mutacion((poblacion),padres,costos,ganancias,agentes,tareas);
        //inversion(poblacion,padres,costos,ganancias,agentes,tareas);

        regenerapoblacion(poblacion,costos,ganancias,agentes,tareas);
        //muestrapoblacion(poblacion,costos,ganancias,agentes,tareas);
        muestramejor(poblacion,costos,ganancias,agentes,tareas);
    }
}

int main() {

    int costos[NAGENTES][NTAREAS]={
        {43,50,38,33,39,39,59,54,45},
        {21,42,23,51,28,16,52,19,36},
        {25,54,17,32,20,58,40,28,48}
    };

    int ganancias[NAGENTES][NTAREAS]={
        {30,23,59,9,38,30,51,16,38},
        {16,12,43,47,37,5,30,19,49},
        {16,29,19,41,25,48,40,29,48}
    };

    int agentes=NAGENTES;
    int tareas=NTAREAS;

    mochilaAG(costos,ganancias,agentes,tareas);

    return 0;
}