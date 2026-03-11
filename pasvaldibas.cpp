/* Uzdevums būtībā ir populārais "Traveling salesman problem (TSP)". Lai to veiktu vislabākais ir izveidot grafu.
Katras pašvaldības koordinātas es saglabāju teksta failā, kura katras rindas struktūra ir: pašvaldības_nosaukums - latitude, longitude.
Virotnes ir pašvaldības, tās es saglabāju vektorā.
Malas ir savienojumi starp pilsētām, katrai pilsētai ar katru, tādēļ tās saglabāju matricā, kur vērtības ir attālumi starp abām pilsētām.
Tā kā precīzi atrisināt TSP ar 42 virotnēm paņemtu ļoti daudz resursus, būtu ļoti ilgi un neracionāli, izmantoju algoritmu, kas atgriež aptuvenu atbildi.*/

#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#define PI 3.14159265358979323846
#define R 6371
using namespace std;

struct pasvaldiba {
    string nosaukums;
    double latitude;
    double longitude;
};
double attalumsStarpPasvaldibam(const pasvaldiba& a, const pasvaldiba& b) { // https://www.youtube.com/watch?v=lSIVK82o2sI
    //parversu par radianiem
    double latA = a.latitude * (PI/180);
    double latB = b.latitude * (PI/180);
    double longA = a.longitude * (PI/180);
    double longB = b.longitude * (PI/180);
    // aprēķinu atšķirības
    double latDif = latB - latA;
    double longDif = longB - longA;
    //ar haversine formulu aprēķinu attālumu
    double s1 = sin(latDif/2);
    double s2 = sin(longDif/2);
    double A = s1 * s1 + cos(latA) * cos(latB) * s2 * s2;
    double C = 2 * atan2(sqrt(A), sqrt(1-A));
    double attalumsKM = R * C;
    return attalumsKM;
}

int main() {
    ifstream in("in.txt");
    if(!in) cout<<0;
    string linija;

    //izveidoju pasvaldibu vektoru
    vector<pasvaldiba> pasvaldibas;
    while(getline(in, linija)) { 
        int i = 0;
        pasvaldiba jaunsIeraksts;
        while(linija[i] != '-') i++;
        jaunsIeraksts.nosaukums = linija.substr(0, i-1);
        int j = i+2;
        while(linija[i] != ',') i++;
        jaunsIeraksts.latitude = stod(linija.substr(j, i-j));
        j = i+2;
        while(linija[i] != '\0') i++;
        jaunsIeraksts.longitude = stod(linija.substr(j));
        pasvaldibas.push_back(jaunsIeraksts);
    }

    //izveidoju malu matricu
    int count = pasvaldibas.size();
    vector<vector<double>> adjMatrix(count, vector<double>(count, 0));
    for(int j = 0; j<count; j++) {
        for(int k = 0; k<count; k++) {
            adjMatrix[j][k] = attalumsStarpPasvaldibam(pasvaldibas[j], pasvaldibas[k]);
        }
    }

    //pats TSP (meklēšu tuvāko, neapmeklēto pilsētu katrā iterācijā)
    int riga = -1;
    for(int i = 0; i<count; i++) {
        if(pasvaldibas[i].nosaukums == "Rīgas valstspilsētas pašvaldība") {
            riga = i;
            break;
        }
    }
    int pasreizejaPasvaldiba = riga;
    double marsrutaGarums = 0;
    vector<pasvaldiba> saraksts;
    vector<bool> apmeklets(count, false);

    apmeklets[pasreizejaPasvaldiba] = true;
    saraksts.push_back(pasvaldibas[pasreizejaPasvaldiba]);
    for (int i = 0; i < count - 1; ++i) {
        int tuvakaPasvaldiba = -1;
        double mazakaisAttalums = 10000000; // nevajadzetu but lielakam par so :)
        for (int p = 0; p<count; p++) {
            if (!apmeklets[p] && adjMatrix[pasreizejaPasvaldiba][p] < mazakaisAttalums) {
               mazakaisAttalums = adjMatrix[pasreizejaPasvaldiba][p];
                tuvakaPasvaldiba = p;
            }
        }
        saraksts.push_back(pasvaldibas[tuvakaPasvaldiba]);
        apmeklets[tuvakaPasvaldiba] = true;
        marsrutaGarums += mazakaisAttalums;
        pasreizejaPasvaldiba = tuvakaPasvaldiba;
    }
    //ejam atpakaļ uz Rīgu
    saraksts.push_back(pasvaldibas[riga]);
    marsrutaGarums += adjMatrix[pasreizejaPasvaldiba][riga];

    //izdrukāju rezultātus
    cout<<"Aptuvens īsākā maršruta garums: "<<marsrutaGarums<<"km"<<endl;
    cout<<"Pašvaldību saraksts secīgi pēc atrastā īsākā maršruta: "<<endl;
    for(auto &p : saraksts) cout<<p.nosaukums<<endl;
    
    in.close();
    return 0;
}