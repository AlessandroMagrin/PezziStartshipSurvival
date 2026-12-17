#include "Evento.h"

#include "Astronave.h"
#include "Item.h"
#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

Evento::Evento(const RawEventoData& dati) : dati(dati) {}
int Evento::getId() const { return dati.id; }
const string& Evento::getTipo() const { return dati.tipo; }
const string& Evento::getTitolo() const { return dati.titolo; }
const string& Evento::getNarrazione() const { return dati.narrazione; }
int Evento::getDanno() const { return dati.danno; }
int Evento::getCostoCarburante() const { return dati.costoCarburante; }
int Evento::getRicompensaCrediti() const { return dati.ricompensaCrediti; }

EventoAmbientale::EventoAmbientale(const RawEventoData& dati) : Evento(dati) {}
void EventoAmbientale::risolvi(Astronave& nave) {
    int riduzioneScudi = 0;
    for (const ModuloNave* mod : nave.getModuli()) {
        if (mod != nullptr && mod->getAttivo()) {
            if (dynamic_cast<const ScudoDeflettore*>(mod) != nullptr) {
                riduzioneScudi += max(0, mod->getBonusPassivo());
            }
        }
    }

    int dannoEffettivo = max(0, getDanno() - riduzioneScudi);
    if (dannoEffettivo > 0) {
        nave.modificaScafo(-dannoEffettivo);
    }
    if (getCostoCarburante() > 0) {
        nave.modificaCarburante(-getCostoCarburante());
    }
    if (getRicompensaCrediti() > 0) {
        nave.modificaCrediti(getRicompensaCrediti());
    }
}

EventoIncontro::EventoIncontro(const RawEventoData& dati) : Evento(dati) {}
void EventoIncontro::risolvi(Astronave& nave) {
    for (;;) {
        cout << "1. Combatti  2. Paga 20 crediti  3. Fuggi\nScelta: ";
        string riga;
        if (!getline(cin, riga)) {
            return;
        }
        if (!riga.empty() && riga.back() == '\r') {
            riga.pop_back();
        }

        istringstream iss(riga);
        int scelta = 0;
        iss >> scelta >> ws;
        if (!iss || !iss.eof()) {
            cout << "Scelta non valida.\n";
            continue;
        }

        if (scelta == 1) {
            if (getDanno() > 0) {
                nave.modificaScafo(-getDanno());
            }
            if (getRicompensaCrediti() > 0) {
                nave.modificaCrediti(getRicompensaCrediti());
            }
            return;
        }
        if (scelta == 2) {
            if (nave.getCrediti() < 20) {
                cout << "Crediti insufficienti (servono 20 crediti).\n";
                continue;
            }
            nave.modificaCrediti(-20);
            return;
        }
        if (scelta == 3) {
            int costo = max(0, getCostoCarburante());
            if (nave.getCarburante() < costo) {
                cout << "Carburante insufficiente per fuggire (servono " << costo << ").\n";
                continue;
            }
            if (costo > 0) {
                nave.modificaCarburante(-costo);
            }
            return;
        }

        cout << "Scelta non valida.\n";
    }
}

EventoEquipaggio::EventoEquipaggio(const RawEventoData& dati) : Evento(dati) {}
void EventoEquipaggio::risolvi(Astronave& nave) {
    if (getDanno() > 0) {
        nave.modificaScafo(-getDanno());
    }
    if (getCostoCarburante() > 0) {
        nave.modificaCarburante(-getCostoCarburante());
    }
    if (getRicompensaCrediti() > 0) {
        nave.modificaCrediti(getRicompensaCrediti());
    }
}
