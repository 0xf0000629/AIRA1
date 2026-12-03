#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
struct gamestate{
    //state
    int round;
    int population;
    int wheat;
    int cityarea;
    int acreprice;

    //actions
    int bought;
    int sold;
    int fed;
    int planted;

    //results
    int died;
    int movedin;
    bool plague;
    int wheatgain;
    double wheatperacre;
    int losttorats;
};

gamestate g = {0, 100, 2800, 1000, -1, -1, -1, -1, -1, -1, -1, false, -1, -1, -1};
vector <gamestate> history;
bool loss = false;

void validate(string s, int &n){
    int h;
    while (true){
        cout << s << '\n';
        try {
            cin >> h;
            if (h < 0)
                cout << "Can't be negative.";
            else
                break;
        }
        catch (...) {cout << "Enter a number.";}
    }
    n = h;
}

int main(){
    srand(time(0));
    string inp = "";
    cout << "Continue the previous saved game? (y/n)";
    cin >> inp;
    if (inp == "y"){
        ifstream fin("save.hmrb");
        fin >> g.round >> g.population >> g.wheat >> g.cityarea >> g.acreprice;
        gamestate o;
        for (int i=0;i<g.round;i++){
            fin >> o.population >> o.wheat >> o.cityarea >> o.acreprice;
            fin >> o.bought >> o.sold >> o.fed >> o.planted;
            fin >> o.died >> o.movedin >> o.plague >> o.wheatgain >> o.wheatperacre >> o.losttorats;
        }
        history.push_back(o);
    }
    while (true){
        gamestate gprev;
        gamestate gnew = {g.round+1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, false, -1, -1, -1};
        if (g.acreprice == -1) g.acreprice = rand()%10+17;
        if (g.round > 0){
            gprev = history.back();
            cout << "DAY " << g.round << "\n";
            if (gprev.died > 0) cout << "Deaths: " << gprev.died << "\n";
            if (gprev.movedin > 0) cout << "Moved in: " << gprev.movedin << "\n";
            if (gprev.plague) cout << "Plague wiped 50% of the population." << "\n";
            else cout << "No plague." << "\n";
            cout << "City population: " << g.population << '\n';
            cout << "Wheat in storage: " << g.wheat << '\n';
            cout << "Wheat collected: " << gprev.wheatgain << '\n';
            cout << "Wheat per acre: " << gprev.wheatperacre << '\n';
            cout << "Wheat lost to rats: " << gprev.losttorats << '\n';
            cout << "City size: " << g.cityarea << '\n';
            cout << "Acre price: " << g.acreprice << '\n';
        }
        else{
            cout << "DAY " << g.round << "\n";
            cout << "City population: " << g.population << '\n';
            cout << "Wheat in storage: " << g.wheat << '\n';
            cout << "City size: " << g.cityarea << '\n';
            cout << "Acre price: " << g.acreprice << '\n';
        }
        if (loss){
            cout << "You have lost. Too many people died due to starvation.\n";
            break;
        }
        if (g.round == 10){
            double P = 0;
            for (int i=0;i<history.size();i++){
                P += history[i].died;
            }
            P /= history.size();
            double L = g.cityarea/g.population;
            if (P > 0.33 && L < 7){
                cout << "BAD END\n";
                cout << "Due to your incompetence, the city denizens have risen against you and exiled you.";
            } else
            if (P > 0.10 && L < 9){
                cout << "BARE MINIMUM END\n";
                cout << "Despite most people surviving under your rule, nobody wants to see you as a ruler anymore.";
            } else
            if (P > 0.03 && L < 10){
                cout << "DECENT END\n";
                cout << "People are fine with you remaining a ruler. Some dislike you, but can be disregarded.";
            }
            else{
                cout << "GOOD END\n";
                cout << "Everyone is happy with your ruling over the city.";
            }
            break;
        }
        cout << "Continue? (y/n) ";
        cin >> inp;
        if (inp == "n"){
            ofstream fout("save.hmrb");
            fout << g.round << ' ' << g.population << ' ' << g.wheat << ' ' << g.cityarea << ' ' << g.acreprice << '\n';
            for (int i=0;i<history.size();i++){
                gamestate o = history[i];
                fout << o.population << ' ' << o.wheat << ' ' << o.cityarea << ' ' << o.acreprice;
                fout << ' ' << o.bought << ' ' << o.sold << ' ' << o.fed << ' ' << o.planted;
                fout << ' ' << o.died << ' ' << o.movedin << ' ' << o.plague << ' ' << o.wheatgain << ' ' << o.wheatperacre << ' ' << o.losttorats << '\n';
            }
            fout.close();
            break;
        }
        while (true){
            validate("Enter the amount of land you want to buy: ", g.bought);
            if (g.bought * g.acreprice <= g.wheat) break;
            cout << "You do not have enough wheat.\n";
        }
        gnew.wheat = g.wheat - g.bought * g.acreprice;
        gnew.cityarea = g.cityarea + g.bought;
        while (true){
            validate("Enter the amount of wheat you want to sell: ", g.sold);
            if (g.sold <= gnew.cityarea) break;
            cout << "You do not have this many acres of land.\n";
        }
        gnew.cityarea = gnew.cityarea - g.sold;
        while (true){
            validate("Enter the amount of wheat you want to spend on food: ", g.fed);
            if (g.fed <= gnew.wheat) break;
            cout << "You do not have enough wheat.\n";
        }
        gnew.wheat = gnew.wheat - g.fed;
        while (true){
            validate("Enter the amount of wheat you want to plant: ", g.planted);
            if (g.planted <= gnew.cityarea){
                if (g.planted*0.5 <= gnew.wheat){
                    if (g.planted/10 <= g.population) break;
                    else cout << "You do not have enough people to plant this amount.\n";
                }
                else cout << "You do not have enough wheat to use for seeds.\n";
            }
            else cout << "You don't have enough area to plant.\n";
        }
        gnew.wheat = gnew.wheat - g.planted*0.5;

        //results
        double avrg = 0;
        for (int i=0;i<g.planted;i++){
            int grown = rand()%6+1;
            avrg += grown;
            g.wheatgain += grown;
        }
        avrg/=g.planted;
        g.wheatperacre = avrg;
        gnew.wheat += g.wheatgain;
        g.losttorats = rand()%int(0.07*gnew.wheat);
        gnew.wheat -= g.losttorats;
        if (g.fed/20 <= g.population)
            g.died = g.population - g.fed/20;
        else
            gnew.wheat += g.fed - g.population*20;
        if (g.population*0.45 < g.died) loss = true;
        g.movedin = g.died/2+(5-avrg)*gnew.wheat/600+1;

        if (rand()%100 < 15) {g.plague = true; g.died += (g.population-g.died)/2; gnew.population = g.population - g.died;}
        else gnew.population = g.population - g.died;

        if (g.movedin < 0) g.movedin = 0;
        if (g.movedin > 50) g.movedin = 50;
        gnew.population += g.movedin;

        history.push_back(g);
        g = gnew;
    }
}
