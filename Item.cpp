#include "Item.h"

#include "Astronave.h"
#include <iostream>

using namespace std;

EntitaGioco::EntitaGioco(const RawItemData& dati)
    : id(dati.id), nome(dati.nome), descrizione(dati.descrizione) {}
int EntitaGioco::getId() const { return id; }
const string& EntitaGioco::getNome() const { return nome; }
const string& EntitaGioco::getDescrizione() const { return descrizione; }

Item::Item(const RawItemData& dati) : EntitaGioco(dati), dati(dati) {}
const string& Item::getTipo() const { return dati.tipo; }
double Item::getPeso() const { return dati.peso; }
int Item::getValore() const { return dati.valore; }
int Item::getPotenza() const { return dati.potenza; }
int Item::getCariche() const { return dati.cariche; }
int Item::getConsumoEnergia() const { return dati.consumoEnergia; }
int Item::getBonusPassivo() const { return dati.bonusPassivo; }
int Item::getIllegalita() const { return dati.illegalita; }

Consumabile::Consumabile(const RawItemData& dati) : Item(dati), cariche(dati.cariche) {}
int Consumabile::getCariche() const { return cariche; }
void Consumabile::setCariche(int nuoveCariche) { cariche = nuoveCariche; }

ModuloNave::ModuloNave(const RawItemData& dati)
    : Item(dati), attivo(false), bonusPassivo(dati.bonusPassivo) {}
bool ModuloNave::getAttivo() const { return attivo; }
void ModuloNave::setAttivo(bool nuovoStato) { attivo = nuovoStato; }
int ModuloNave::getBonusPassivo() const { return bonusPassivo; }

KitRiparazione::KitRiparazione(const RawItemData& dati) : Consumabile(dati) {}
void KitRiparazione::usa(Astronave& nave) {
    if (cariche <= 0) {
        return;
    }
    nave.modificaScafo(getPotenza());
    setCariche(cariche - 1);
    cout << "Usato " << nome << " (+" << getPotenza() << " scafo, cariche residue: " << cariche << ").\n";
}
void KitRiparazione::ispeziona() const {
    cout << "[Kit Riparazione] " << nome << " | Peso: " << getPeso()
         << " | Potenza: +" << getPotenza() << " scafo | Cariche: " << cariche
         << " | Valore: " << getValore() << " | " << descrizione << '\n';
}

CellaCarburante::CellaCarburante(const RawItemData& dati) : Consumabile(dati) {}
void CellaCarburante::usa(Astronave& nave) {
    if (cariche <= 0) {
        return;
    }
    nave.modificaCarburante(getPotenza());
    setCariche(cariche - 1);
    cout << "Usata " << nome << " (+" << getPotenza() << " carburante, cariche residue: " << cariche << ").\n";
}
void CellaCarburante::ispeziona() const {
    cout << "[Cella Carburante] " << nome << " | Peso: " << getPeso()
         << " | Potenza: +" << getPotenza() << " carburante | Cariche: " << cariche
         << " | Valore: " << getValore() << " | " << descrizione << '\n';
}

Razione::Razione(const RawItemData& dati) : Consumabile(dati) {}
void Razione::usa(Astronave& nave) {
    if (cariche <= 0) {
        return;
    }
    nave.modificaCibo(getPotenza());
    setCariche(cariche - 1);
    cout << "Consumata " << nome << " (+" << getPotenza() << " cibo, cariche residue: " << cariche << ").\n";
}
void Razione::ispeziona() const {
    cout << "[Razione] " << nome << " | Peso: " << getPeso()
         << " | Potenza: +" << getPotenza() << " cibo | Cariche: " << cariche
         << " | Valore: " << getValore() << " | " << descrizione << '\n';
}

ScudoDeflettore::ScudoDeflettore(const RawItemData& dati) : ModuloNave(dati) {}
void ScudoDeflettore::usa(Astronave&) {
    cout << "Modulo " << nome << ": viene installato tramite opzione di installazione.\n";
}
void ScudoDeflettore::ispeziona() const {
    cout << "[Scudo Deflettore] " << nome << " | Peso: " << getPeso()
         << " | Bonus passivo: -" << bonusPassivo << " danno"
         << " | Stato: " << (attivo ? "installato" : "non installato")
         << " | Valore: " << getValore() << " | " << descrizione << '\n';
}
void ScudoDeflettore::effettoTurno(Astronave&) {}

EstrattoreMinerario::EstrattoreMinerario(const RawItemData& dati) : ModuloNave(dati) {}
void EstrattoreMinerario::usa(Astronave&) {
    cout << "Modulo " << nome << ": viene installato tramite opzione di installazione.\n";
}
void EstrattoreMinerario::ispeziona() const {
    cout << "[Estrattore Minerario] " << nome << " | Peso: " << getPeso()
         << " | Consumo energia: " << getConsumoEnergia() << " carburante"
         << " | Potenza: +" << getPotenza() << " crediti"
         << " | Stato: " << (attivo ? "installato" : "non installato")
         << " | Valore: " << getValore() << " | " << descrizione << '\n';
}
void EstrattoreMinerario::effettoTurno(Astronave& nave) {
    if (!attivo) {
        return;
    }
    int costo = getConsumoEnergia();
    if (nave.getCarburante() < costo) {
        cout << nome << ": carburante insufficiente per estrarre.\n";
        return;
    }
    nave.modificaCarburante(-costo);
    nave.modificaCrediti(getPotenza());
    cout << nome << ": consumati " << costo << " carburante, ottenuti +" << getPotenza() << " crediti.\n";
}

Merce::Merce(const RawItemData& dati) : Item(dati), illegalita(dati.illegalita) {}
int Merce::getIllegalita() const { return illegalita; }
void Merce::usa(Astronave&) {
    cout << "La merce \"" << nome << "\" non e' utilizzabile.\n";
}
void Merce::ispeziona() const {
    cout << "[Merce] " << nome << " | Peso: " << getPeso()
         << " | Valore: " << getValore() << " | Illegalita': " << illegalita
         << " | " << descrizione << '\n';
}

MerceContrabbando::MerceContrabbando(const RawItemData& dati) : Merce(dati) {}
void MerceContrabbando::usa(Astronave&) {
    cout << "La merce di contrabbando \"" << nome << "\" non e' utilizzabile.\n";
}
void MerceContrabbando::ispeziona() const {
    cout << "[Merce Contrabbando] " << nome << " | Peso: " << getPeso()
         << " | Valore: " << getValore() << " | Illegalita': " << illegalita
         << " | " << descrizione << '\n';
}
