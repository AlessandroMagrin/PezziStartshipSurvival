#include "Astronave.h"

#include "Item.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <limits>

using namespace std;

Astronave::Astronave()
    : scafo(100), scafoMax(100), carburante(60), cibo(30), crediti(100), pesoMax(100) {}

Astronave::~Astronave() {
    moduliInstallati.clear();
    for (Item* item : stiva) {
        delete item;
    }
    stiva.clear();
}

bool Astronave::aggiungiItem(Item* item) {
    if (item == nullptr) {
        return false;
    }
    if (find(stiva.begin(), stiva.end(), item) != stiva.end()) {
        return false;
    }

    double pesoAttuale = 0.0;
    for (const Item* presente : stiva) {
        if (presente != nullptr) {
            pesoAttuale += presente->getPeso();
        }
    }

    if (pesoAttuale + item->getPeso() > static_cast<double>(pesoMax)) {
        return false;
    }

    stiva.push_back(item);
    return true;
}

void Astronave::usaItem(unsigned indice) {
    if (indice >= stiva.size()) {
        cout << "Indice non valido.\n";
        return;
    }

    Item* item = stiva[indice];
    if (item == nullptr) {
        return;
    }

    if (ModuloNave* modulo = dynamic_cast<ModuloNave*>(item)) {
        bool giaInLista =
            find(moduliInstallati.begin(), moduliInstallati.end(), modulo) != moduliInstallati.end();
        if (giaInLista || modulo->getAttivo()) {
            cout << "Modulo gia' installato.\n";
            return;
        }
        modulo->setAttivo(true);
        moduliInstallati.push_back(modulo);
        cout << "Modulo installato: " << modulo->getNome() << '\n';
        return;
    }

    item->usa(*this);

    if (Consumabile* consumabile = dynamic_cast<Consumabile*>(item)) {
        if (consumabile->getCariche() <= 0) {
            stiva.erase(stiva.begin() + static_cast<ptrdiff_t>(indice));
            delete consumabile;
        }
    }
}

void Astronave::effettiFineTurno() {
    for (ModuloNave* modulo : moduliInstallati) {
        if (modulo != nullptr && modulo->getAttivo()) {
            modulo->effettoTurno(*this);
        }
    }
}

void Astronave::mostraStato() const {
    cout << "Scafo: " << scafo << '/' << scafoMax
         << " | Carburante: " << carburante << " | Cibo: " << cibo
         << " | Crediti: " << crediti << '\n';
}

void Astronave::mostraStiva() const {
    if (stiva.empty()) {
        cout << "La stiva e' vuota.\n";
        return;
    }
    for (size_t i = 0; i < stiva.size(); ++i) {
        cout << "[" << i << "] ";
        if (stiva[i] != nullptr) {
            stiva[i]->ispeziona();
        }
    }
}

int Astronave::getScafo() const { return scafo; }
int Astronave::getScafoMax() const { return scafoMax; }
int Astronave::getCarburante() const { return carburante; }
int Astronave::getCibo() const { return cibo; }
int Astronave::getCrediti() const { return crediti; }
int Astronave::getPesoMax() const { return pesoMax; }
const vector<Item*>& Astronave::getStiva() const { return stiva; }
const vector<ModuloNave*>& Astronave::getModuli() const { return moduliInstallati; }

void Astronave::modificaScafo(int quantita) {
    scafo = static_cast<int>(clamp(static_cast<long long>(scafo) + quantita, 0LL, static_cast<long long>(scafoMax)));
}

void Astronave::modificaCarburante(int quantita) {
    carburante = static_cast<int>(clamp(static_cast<long long>(carburante) + quantita, 0LL, static_cast<long long>(numeric_limits<int>::max())));
}

void Astronave::modificaCibo(int quantita) {
    cibo = static_cast<int>(clamp(static_cast<long long>(cibo) + quantita, 0LL, static_cast<long long>(numeric_limits<int>::max())));
}

void Astronave::modificaCrediti(int quantita) {
    crediti = static_cast<int>(clamp(static_cast<long long>(crediti) + quantita, 0LL, static_cast<long long>(numeric_limits<int>::max())));
}
