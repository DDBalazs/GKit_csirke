#include "graphics.hpp"
#include <vector>
#include <fstream>
#include <iostream>

using namespace genv;
using namespace std;

struct Csirke {
    Csirke(string fajlnev) {
        ifstream befajl(fajlnev);

        if (!befajl.is_open()) {
            cerr << "Hiba: Nem talalhato a fajl: " << fajlnev << endl;
            v = vector<vector<vector<int>>>();
            return;
        }

        int szel = 0, mag = 0;
        befajl >> szel >> mag;

        v = vector<vector<vector<int>>>(mag, vector<vector<int>>(szel, vector<int>(3)));

        for (int i = 0; i < v.size(); i++) {
            for (int j = 0; j < v[i].size(); j++) {
                befajl >> v[i][j][0] >> v[i][j][1] >> v[i][j][2];
            }
        }

        befajl.close();
    }

    void rajzol() {
        for (int i = 0; i < v.size(); i++) {
            for (int j = 0; j < v[i].size(); j++) {
                gout << move_to(j, i)
                     << color(v[i][j][0], v[i][j][1], v[i][j][2])
                     << dot;
            }
        }
    }

    int szelesseg() {
        if (v.empty()) return 1;
        return v[0].size();
    }

    int magassag() {
        if (v.empty()) return 1;
        return v.size();
    }

private:
    vector<vector<vector<int>>> v;
};

int main()
{
    Csirke csirke("a.kep");

    gout.open(csirke.szelesseg(), csirke.magassag());

    csirke.rajzol();
    gout << refresh;

    event ev;
    while(gin >> ev && ev.keycode != key_escape)
    {
    }
    return 0;
}
