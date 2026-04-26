#include<iostream>
#include<vector>

using namespace std;

struct ElementoFC {
    int key;
    int pred;
    int suc;
    bool exists;
};

//De esta forma sabemos los sucesores y predecesores que vamos a subir.
pair<int, int> encontrar_suc_pre(int key, vector<ElementoFC>& listaInferior) {
    int pred= -1; int suc= -1;
    for(int i=0; i<listaInferior.size(); i++) {
        if(listaInferior[i].key <= key) pred =i;
        if(listaInferior[i].key>=key && suc==-1) suc = i;
    }
    return {pred, suc};
}


//Construimos la lista aumentada
vector<ElementoFC> junte_listas(const vector<int>& vec, vector<ElementoFC>& listaInferior) {
    vector<int> tomar;
    for (int i=1; i< listaInferior.size(); i+=2) {
        tomar.push_back(listaInferior[i].key);
    }

    vector<ElementoFC> resultado;
    int i=0; int j=0;
    while(i < vec.size() || j<tomar.size() ) {
        ElementoFC e;

        bool tomarDeVec = (j >= tomar.size()) || (i < vec.size() && vec[i] <= tomar[j]);

        if(tomarDeVec) {
            e.key = vec[i++];
            e.exists = false;
        }else {
            e.key = tomar[j++];
            e.exists = true;
        }

        auto [p, s] = encontrar_suc_pre(e.key, listaInferior);

        e.pred= p;
        e.suc = s;

        resultado.push_back(e);
    }

    return resultado;

}

void imprimir(const string& nombre, const vector<ElementoFC>& M) {
    cout<< nombre<< ":\n";
    cout<<" idx | key | pred | suc  | exists\n";
    cout<<" ----|-----|------|------|-------\n";
    for(int i=0; i<(int)M.size(); i++) {
        cout<<"  [" << i << "]"
            << "  " << M[i].key
            << "  " << M[i].pred
            << "  " << M[i].suc
            << "  " << (M[i].exists ? "true" : "false")
            << "\n";
    }
    cout<< "\n";
}



int main() {
    vector<int> L1= {0,6,9,12,13,18,19,23};
    vector<int> L2= {4,5,10,15,16,23,25,27};
    vector<int> L3= {1,2,7,8,11,21,24,28};

    vector<ElementoFC> M3;
    for(int x: L3) {
        M3.push_back({x,-1,-1,false});
    }


    vector<ElementoFC> M2 = junte_listas(L2,M3);

    vector<ElementoFC> M1 = junte_listas(L1, M2);

    imprimir("M3 ", M3);
    imprimir("M2 (L2 + promovidos de M3)", M2);
    imprimir("M1 (L1 + promovidos de M2)", M1);

    return 0;

}
