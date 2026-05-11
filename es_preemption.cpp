#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <assert.h>


using namespace std;
/*Consegnare un repository git contenente un algoritmo per la schedulazione con priorità dei processi.
Il programma riceve in input un singolo file input.txt strutturato in questo modo:
N
I1 D1 P1
I2 D2 P2
I3 D3 P3
...
IN DN PN

La prima riga contiene il numero N dei processi. Seguono N righe, per ciascuna delle quali è leggibile l'id del processo (I, primo numero),
la durata (D, secondo numero) e la priorità (P, terzo numero). Il processo a priorità più alta va eseguito per primo,
e a parità di priorità si prende il processo con durata minore. Non c'è pre-emption.

Il programma deve stampare a video la lista degli ID di tutti i processi nell'ordine in cui verranno eseguiti.*/


struct processo{

    int id, durata, prio;


};

int main(){

    ifstream in("input .txt");
    if (!in.is_open()) {
        cerr << "Errore: Non riesco a trovare input.txt!" << endl;
        return 1; // Chiude il programma con un errore
    }

    int tempo=0;
    int n;
    in>>n;

    vector <processo> processi(n);
    vector <processo> lista(n);

    for(int i=0; i<n; i++){
        in>>processi[i].id>>processi[i].durata>>processi[i].prio;
    }

    while(!processi.empty()){

        auto it= max_element(processi.begin(), processi.begin()+tempo, [] (const processo& a, const processo& b ){

            if(a.prio==b.prio)
                return a.durata<b.durata;

            return a.prio>b.prio;
        });

        if(lista.size()>0){
            if(lista[lista.size()-1].id!=(*it).id)
                lista.push_back(*it);}

        if(tempo<n-1)
            tempo++;
        (*it).durata--;

        if((*it).durata==0)
            processi.erase(it);
        

    }

    for(int i=0; i<n; i++){
        cout<<lista[i].id<<" ";
    }



}

